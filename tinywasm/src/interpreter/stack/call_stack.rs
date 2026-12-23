use core::ops::ControlFlow;

use super::BlockType;
use crate::interpreter::values::*;
use crate::Trap;
use crate::{unlikely, Error};

use alloc::{rc::Rc, vec::Vec};
use tinywasm_types::{
    Instruction, LocalAddr, ModuleInstanceAddr, ValType, ValueCounts, ValueCountsSmall, WasmFunction, WasmValue,
};

pub(crate) const MAX_CALL_STACK_SIZE: usize = 1024;
pub(crate) const INITIAL_CALL_STACK_CAPACITY: usize = 64;
pub(crate) const LOCALS_32_SIZE: usize = 1024 * 8;
pub(crate) const LOCALS_64_SIZE: usize = 1024 * 8;
pub(crate) const LOCALS_128_SIZE: usize = 1024 * 2;
pub(crate) const LOCALS_REF_SIZE: usize = 256;

#[derive(Debug)]
pub(crate) struct CallStack {
    stack: Vec<CallFrame>,
}

impl CallStack {
    #[inline]
    pub(crate) fn new(initial_frame: CallFrame) -> Self {
        let mut stack = Vec::with_capacity(INITIAL_CALL_STACK_CAPACITY);
        stack.push(initial_frame);
        Self { stack }
    }

    #[inline(always)]
    pub(crate) fn pop(&mut self) -> Option<CallFrame> {
        self.stack.pop()
    }

    #[inline(always)]
    pub(crate) fn push(&mut self, call_frame: CallFrame) -> ControlFlow<Option<Error>> {
        if unlikely((self.stack.len() + 1) >= MAX_CALL_STACK_SIZE) {
            return ControlFlow::Break(Some(Trap::CallStackOverflow.into()));
        }
        self.stack.push(call_frame);
        ControlFlow::Continue(())
    }
}

#[derive(Debug)]
pub(crate) struct CallFrame {
    instr_ptr: usize,
    func_instance: Rc<WasmFunction>,
    block_ptr: u32,
    stack_ptr: StackLocation,
    locals_base: StackLocation,
    module_addr: ModuleInstanceAddr,
}

#[derive(Debug)]
pub(crate) struct LocalsStack {
    pub(crate) locals_32: Vec<Value32>,
    pub(crate) locals_64: Vec<Value64>,
    pub(crate) locals_128: Vec<Value128>,
    pub(crate) locals_ref: Vec<ValueRef>,
}

#[inline(always)]
fn push_bucket<T: Copy + Default>(locals: &mut Vec<T>, stack: &mut Vec<T>, pc: u16, lc: u32) -> u32 {
    let base = locals.len();
    let lc = lc as usize;
    if lc == 0 {
        return base as u32;
    }
    let pc = pc as usize;
    if pc > 0 {
        let split = stack.len() - pc;
        locals.extend_from_slice(&stack[split..]);
        stack.truncate(split);
    }
    if lc > pc {
        locals.resize(base + lc, T::default());
    }
    base as u32
}

#[inline(always)]
fn replace_bucket<T: Copy + Default>(locals: &mut Vec<T>, base: u32, stack: &mut Vec<T>, pc: u16, lc: u32) {
    let base = base as usize;
    locals.truncate(base);
    let lc = lc as usize;
    if lc == 0 {
        return;
    }
    let pc = pc as usize;
    if pc > 0 {
        let split = stack.len() - pc;
        locals.extend_from_slice(&stack[split..]);
        stack.truncate(split);
    }
    if lc > pc {
        locals.resize(base + lc, T::default());
    }
}

impl LocalsStack {
    #[inline]
    pub(crate) fn new() -> Self {
        Self {
            locals_32: Vec::with_capacity(LOCALS_32_SIZE),
            locals_64: Vec::with_capacity(LOCALS_64_SIZE),
            locals_128: Vec::with_capacity(LOCALS_128_SIZE),
            locals_ref: Vec::with_capacity(LOCALS_REF_SIZE),
        }
    }

    #[inline(always)]
    pub(crate) fn get<T: InternalValue>(&self, base: StackLocation, local_index: LocalAddr) -> T {
        T::local_get(self, base, local_index)
    }

    #[inline(always)]
    pub(crate) fn set<T: InternalValue>(&mut self, base: StackLocation, local_index: LocalAddr, value: T) {
        T::local_set(self, base, local_index, value)
    }

    #[inline(always)]
    pub(crate) fn truncate(&mut self, to: StackLocation) {
        self.locals_32.truncate(to.s32 as usize);
        self.locals_64.truncate(to.s64 as usize);
        self.locals_128.truncate(to.s128 as usize);
        self.locals_ref.truncate(to.sref as usize);
    }

    #[inline]
    pub(crate) fn push_params(&mut self, params: &[WasmValue], lc: ValueCounts) -> StackLocation {
        let base = StackLocation {
            s32: self.locals_32.len() as u32,
            s64: self.locals_64.len() as u32,
            s128: self.locals_128.len() as u32,
            sref: self.locals_ref.len() as u32,
        };
        for p in params {
            match p.into() {
                TinyWasmValue::Value32(v) => self.locals_32.push(v),
                TinyWasmValue::Value64(v) => self.locals_64.push(v),
                TinyWasmValue::Value128(v) => self.locals_128.push(v),
                TinyWasmValue::ValueRef(v) => self.locals_ref.push(v),
            }
        }
        self.locals_32.resize(base.s32 as usize + lc.c32 as usize, Default::default());
        self.locals_64.resize(base.s64 as usize + lc.c64 as usize, Default::default());
        self.locals_128.resize(base.s128 as usize + lc.c128 as usize, Default::default());
        self.locals_ref.resize(base.sref as usize + lc.cref as usize, Default::default());
        base
    }

    #[inline(always)]
    pub(crate) fn push_from_values(
        &mut self,
        values: &mut super::ValueStack,
        pc: ValueCountsSmall,
        lc: ValueCounts,
    ) -> StackLocation {
        StackLocation {
            s32: push_bucket(&mut self.locals_32, &mut values.stack_32, pc.c32, lc.c32),
            s64: push_bucket(&mut self.locals_64, &mut values.stack_64, pc.c64, lc.c64),
            s128: push_bucket(&mut self.locals_128, &mut values.stack_128, pc.c128, lc.c128),
            sref: push_bucket(&mut self.locals_ref, &mut values.stack_ref, pc.cref, lc.cref),
        }
    }

    #[inline(always)]
    pub(crate) fn replace_from_values(
        &mut self,
        base: StackLocation,
        values: &mut super::ValueStack,
        pc: ValueCountsSmall,
        lc: ValueCounts,
    ) {
        replace_bucket(&mut self.locals_32, base.s32, &mut values.stack_32, pc.c32, lc.c32);
        replace_bucket(&mut self.locals_64, base.s64, &mut values.stack_64, pc.c64, lc.c64);
        replace_bucket(&mut self.locals_128, base.s128, &mut values.stack_128, pc.c128, lc.c128);
        replace_bucket(&mut self.locals_ref, base.sref, &mut values.stack_ref, pc.cref, lc.cref);
    }
}

impl CallFrame {
    #[inline(always)]
    pub(crate) fn instr_ptr(&self) -> usize {
        self.instr_ptr
    }

    #[inline(always)]
    pub(crate) fn incr_instr_ptr(&mut self) {
        self.instr_ptr += 1;
    }

    #[inline(always)]
    pub(crate) fn jump(&mut self, offset: usize) {
        self.instr_ptr += offset;
    }

    #[inline(always)]
    pub(crate) fn module_addr(&self) -> ModuleInstanceAddr {
        self.module_addr
    }

    #[inline(always)]
    pub(crate) fn block_ptr(&self) -> u32 {
        self.block_ptr
    }

    #[inline(always)]
    pub(crate) fn stack_ptr(&self) -> StackLocation {
        self.stack_ptr
    }

    #[inline(always)]
    pub(crate) fn locals_base(&self) -> StackLocation {
        self.locals_base
    }

    #[inline(always)]
    pub(crate) fn results(&self) -> &[ValType] {
        &self.func_instance.ty.results
    }

    #[inline(always)]
    pub(crate) fn fetch_instr(&self) -> &Instruction {
        &self.func_instance.instructions[self.instr_ptr]
    }

    /// Break to a block at the given index (relative to the current frame)
    /// Returns `None` if there is no block at the given index (e.g. if we need to return, this is handled by the caller)
    #[inline(always)]
    pub(crate) fn break_to(
        &mut self,
        break_to_relative: u32,
        values: &mut super::ValueStack,
        blocks: &mut super::BlockStack,
    ) -> Option<()> {
        let break_to = blocks.get_relative_to(break_to_relative, self.block_ptr)?;

        // instr_ptr points to the label instruction, but the next step
        // will increment it by 1 since we're changing the "current" instr_ptr
        match break_to.ty {
            BlockType::Loop => {
                // this is a loop, so we want to jump back to the start of the loop
                self.instr_ptr = break_to.instr_ptr;

                // We also want to push the params to the stack
                values.truncate_keep(break_to.stack_ptr, break_to.params);

                // check if we're breaking to the loop
                if break_to_relative != 0 {
                    // we also want to trim the label stack to the loop (but not including the loop)
                    blocks.truncate(blocks.len() as u32 - break_to_relative);
                    return Some(());
                }
            }

            BlockType::Block | BlockType::If | BlockType::Else => {
                // this is a block, so we want to jump to the next instruction after the block ends
                // We also want to push the block's results to the stack
                values.truncate_keep(break_to.stack_ptr, break_to.results);

                // (the inst_ptr will be incremented by 1 before the next instruction is executed)
                self.instr_ptr = break_to.instr_ptr + break_to.end_instr_offset as usize;

                // we also want to trim the label stack, including the block
                blocks.truncate(blocks.len() as u32 - (break_to_relative + 1));
            }
        }

        Some(())
    }

    #[inline(always)]
    pub(crate) fn new_raw(
        wasm_func_inst: Rc<WasmFunction>,
        owner: ModuleInstanceAddr,
        locals_base: StackLocation,
        block_ptr: u32,
        stack_ptr: StackLocation,
    ) -> Self {
        Self { instr_ptr: 0, func_instance: wasm_func_inst, module_addr: owner, block_ptr, stack_ptr, locals_base }
    }

    #[inline(always)]
    pub(crate) fn instructions(&self) -> &[Instruction] {
        &self.func_instance.instructions
    }
}

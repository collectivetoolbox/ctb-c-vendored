// Patched for Collective Toolbox (under this file's existing MIT OR Apache-2.0 license):
// add opaque mcontext_t pointer typedef for 32/64-bit PowerPC Darwin.
//! Header: `machine/_mcontext.h`

cfg_if! {
    if #[cfg(any(target_arch = "x86", target_arch = "x86_64"))] {
        pub use crate::i386::_mcontext::*;
    } else if #[cfg(any(target_arch = "arm", target_arch = "aarch64"))] {
        pub use crate::arm::_mcontext::*;
    } else if #[cfg(any(target_arch = "powerpc", target_arch = "powerpc64"))] {
        pub enum __darwin_mcontext {}
        pub type mcontext_t = *mut __darwin_mcontext;
    } else {
        // Unsupported arch
    }
}

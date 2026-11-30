use std::collections::VecDeque;
use std::io::{Error, Result};
use std::os::unix::io::{AsRawFd, BorrowedFd};
use std::sync::mpsc::{Sender, SyncSender};
use std::time::Duration;

use sctk::reexports::calloop::channel::Channel;
use sctk::reexports::calloop::{EventLoop, channel};
use sctk::reexports::client::globals::registry_queue_init;
use sctk::reexports::client::{Connection, EventQueue};

use crate::state::{SelectionTarget, State};

/// Spawn a clipboard worker, which dispatches its own `EventQueue` without
/// contending with `winit` for `ReadEventsGuard` on the shared `Connection`.
pub fn spawn(
    name: String,
    display: Connection,
    rx_chan: Channel<Command>,
    worker_replier: Sender<Result<String>>,
    init_tx: SyncSender<()>,
) -> Option<std::thread::JoinHandle<()>> {
    std::thread::Builder::new()
        .name(name)
        .spawn(move || {
            worker_impl(display, rx_chan, worker_replier, init_tx);
        })
        .ok()
}

/// Clipboard worker thread command.
#[derive(Eq, PartialEq)]
pub enum Command {
    /// Store data to a clipboard.
    Store(String),
    /// Store data to a primary selection.
    StorePrimary(String),
    /// Load data from a clipboard.
    Load,
    /// Load primary selection.
    LoadPrimary,
    /// Shutdown the worker.
    Exit,
}

fn poll_fd_readable(fd: BorrowedFd<'_>) -> bool {
    let mut pfd = libc::pollfd {
        fd: fd.as_raw_fd(),
        events: libc::POLLIN,
        revents: 0,
    };
    let rc = unsafe { libc::poll(&mut pfd, 1, 0) };
    rc > 0 && (pfd.revents & (libc::POLLIN | libc::POLLHUP | libc::POLLERR)) != 0
}

/// Dispatch pending events already read into `event_queue` by `winit`.
/// Only reads from the Wayland socket directly when `read_socket` is true
/// (while the main `winit` thread is blocked inside `Clipboard::load` with
/// `prepared_reads == 0`).
fn pump_wayland(
    connection: &Connection,
    event_queue: &mut EventQueue<State>,
    state: &mut State,
    read_socket: bool,
) -> Result<()> {
    let _ = connection.flush();
    event_queue
        .dispatch_pending(state)
        .map_err(|err| Error::other(err.to_string()))?;
    if read_socket {
        if let Some(guard) = event_queue.prepare_read() {
            if poll_fd_readable(guard.connection_fd()) {
                let _ = guard.read();
            }
        }
        event_queue
            .dispatch_pending(state)
            .map_err(|err| Error::other(err.to_string()))?;
        let _ = connection.flush();
    }
    Ok(())
}

/// Handle clipboard requests.
fn worker_impl(
    connection: Connection,
    rx_chan: Channel<Command>,
    reply_tx: Sender<Result<String>>,
    init_tx: SyncSender<()>,
) {
    let (globals, mut event_queue) = match registry_queue_init(&connection) {
        Ok(data) => data,
        Err(_) => {
            let _ = init_tx.send(());
            return;
        }
    };

    let mut event_loop = EventLoop::<State>::try_new().unwrap();
    let loop_handle = event_loop.handle();

    let mut state = match State::new(&globals, &event_queue.handle(), loop_handle.clone(), reply_tx)
    {
        Some(state) => state,
        None => {
            let _ = init_tx.send(());
            return;
        }
    };

    // Complete initial seat/keyboard/data-device roundtrip synchronously while
    // the caller on the main winit thread has `prepared_reads == 0`.
    let _ = event_queue.roundtrip(&mut state);
    let _ = connection.flush();
    let _ = init_tx.send(());

    let pending_cmds = std::rc::Rc::new(std::cell::RefCell::new(VecDeque::new()));
    let pending_cmds_cb = pending_cmds.clone();

    loop_handle
        .insert_source(rx_chan, move |event, _, _| {
            if let channel::Event::Msg(cmd) = event {
                pending_cmds_cb.borrow_mut().push_back(cmd);
            }
        })
        .unwrap();

    loop {
        let timeout = if state.loading {
            Duration::from_millis(5)
        } else {
            Duration::from_millis(20)
        };
        if event_loop.dispatch(Some(timeout), &mut state).is_err() {
            break;
        }

        let read_socket = state.loading;
        if pump_wayland(&connection, &mut event_queue, &mut state, read_socket).is_err() {
            break;
        }

        while let Some(cmd) = pending_cmds.borrow_mut().pop_front() {
            match cmd {
                Command::StorePrimary(contents) => {
                    state.store_selection(SelectionTarget::Primary, contents);
                },
                Command::Store(contents) => {
                    state.store_selection(SelectionTarget::Clipboard, contents);
                },
                Command::Load if state.data_device_manager_state.is_some() => {
                    match state.load_selection(SelectionTarget::Clipboard) {
                        Ok(()) => state.loading = true,
                        Err(err) => {
                            let _ = state.reply_tx.send(Err(err));
                        },
                    }
                },
                Command::LoadPrimary if state.data_device_manager_state.is_some() => {
                    match state.load_selection(SelectionTarget::Primary) {
                        Ok(()) => state.loading = true,
                        Err(err) => {
                            let _ = state.reply_tx.send(Err(err));
                        },
                    }
                },
                Command::Load | Command::LoadPrimary => {
                    let _ = state
                        .reply_tx
                        .send(Err(Error::other("requested selection is not supported")));
                },
                Command::Exit => state.exit = true,
            }
        }

        let _ = connection.flush();

        if state.exit {
            break;
        }
    }
}

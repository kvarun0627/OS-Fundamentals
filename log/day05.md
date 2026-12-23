# Day 5: File Descriptors, Pipes and Signals (2026-12-21 → 2026-12-23)

## Built (all in ~/playground)
- **mycat.c**: raw `open`/`read`/`write`/`close`; reads a file, or stdin if no argument is given.
- **Syscall cost experiment**: BUFSIZE 1 vs 4096 → 20.4 s vs 0.014 s (sys time 18.6 s). That's ~1 µs per syscall, so fewer, bigger reads win.
- **mywc.c**: lines/words/bytes, matches `wc`. Fixed the last-word-without-newline bug.
- **mytee.c**: `-a` for append (O_APPEND vs O_TRUNC). Fixed the `strcmp == 0` bug.
- **pipe1.c**: parent → child message through a pipe.
- **pipe_demo.c**: `ls | wc -l` by hand with pipe + fork + dup2 + exec. It hung (the parent forgot to close the pipe ends) and was fixed. Checked `/proc/self/fd`: no leaked fds.
- **sig_demo.c**: a SIGINT handler with `sigaction` setting a `volatile sig_atomic_t` flag for a clean shutdown.
  Ctrl+C and `kill -INT` → goodbye; `kill -9` → no goodbye; `sigaction(SIGKILL)` → `Invalid argument`.
- **crashkid.c**: a child segfaults; the parent sleeps, then `waitpid` → `WIFSIGNALED`, `WTERMSIG` = 11.
  Saw a real zombie: `Z+ [crashkid] <defunct>`.
- **SIGPIPE**: `yes | head -3` → PIPESTATUS `141 0` (128+13). Ctrl+C on sleep → `$?` = 130 (128+2).

## Learned
- fd = a ticket number. 0/1/2 = stdin/stdout/stderr; `open` returns the lowest free number (3).
- `read` returns n (only buf[0..n-1] is fresh), 0 = EOF (never more), -1 = error. It **waits** if there's no data yet.
- Each syscall = a switch from user mode to kernel mode (~1 µs).
- O_TRUNC = erase once at open. O_APPEND = every write goes to the end of the file.
- pipe: fds[0] = read end, fds[1] = write end. `dup2(old, new)` makes `new` point where `old` points. exec keeps fds.
- EOF on a pipe only when **all** write ends are closed (the kernel counts references) → forgetting a close = deadlock.
- **Three tables**: FD table (per process, **copied** by fork) → open file entry (offset/"bookmark", **shared** after fork)
  → inode (the file itself, shared). Separate `open()` calls = separate offsets.
- The offset is the position **in the file**. The code position (rip) is per process and is NOT shared.
- **Signals**: the kernel taps a process on the shoulder. The default is usually "die". `sigaction` replaces it with a handler
  (a function address, `sa_handler = on_ctrl_c` with no `()`). SIGKILL/SIGSTOP can't be caught.
- `volatile` = re-read from memory every time. `sig_atomic_t` = written in one step (never half-written).
- **printf in a handler is a bug**: the signal can arrive in the middle of main's printf → the handler's printf touches the
  same buffer (scrambled output) or waits for the lock main holds (deadlock). The handler only sets a flag.
- `waitpid` = sleep until the child ends, collect its "receipt" (status), remove the zombie.
  `WIFEXITED`/`WEXITSTATUS` vs `WIFSIGNALED`/`WTERMSIG` (WEXITSTATUS on a killed child = meaningless 0).
- Bash: killed by signal N → exit status 128+N.

## Quiz
~8.5/13 first round, all fixed in the retry. Weak spots: O_TRUNC (once at open), what's copied vs shared after fork.

## Interview Qs I can answer
- What happens when you press Ctrl+C?
- Why is printf in a signal handler a bug?
- How does `ls | wc -l` work under the hood? Why would it hang if a pipe end isn't closed?
- Why can't SIGKILL be caught?
- What's a zombie, and how does a parent know its child crashed?
- After fork, do parent and child share the file offset?

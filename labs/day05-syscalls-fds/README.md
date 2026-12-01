# Day 5: File Descriptors, Pipes and Signals

## Read
- TLPI ch 4–5 (File I/O), ch 20–22 (Signals), ch 44 (Pipes and FIFOs)
- The three tables: per-process FD table → open file table → inode table
- Async-signal-safety (`man 7 signal-safety`)

## Build
Use **raw syscalls only** (`open`/`read`/`write`/`close`), no `stdio`:
1. `mycat.c`: concatenates files, or stdin if no arguments are given
2. `mywc.c`: lines, words, bytes
3. `mytee.c`: with `-a` for append
4. `pipe_demo.c`: run `ls | wc -l` by hand using `pipe` + `fork` + `dup2` + `exec`.
   This is the core of your shell.
5. `sig_demo.c`: a `SIGINT` handler using `sigaction` that sets a `volatile sig_atomic_t` flag
   for a clean shutdown.

## Done when
- [ ] `pipe_demo` works with no leaked FDs (check `ls -l /proc/<pid>/fd`)
- [ ] You can explain why `printf` inside a signal handler is a bug

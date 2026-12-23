# Day 5: File Descriptors, Pipes and Signals

## Read
- [ ] TLPI ch 4–5 (File I/O), ch 20–22 (Signals), ch 44 (Pipes and FIFOs) *(optional reading)*
- [x] The three tables: per-process FD table → open file table → inode table *(fork copies FD table, shares bookmark/offset + inode; separate open() = separate offsets)*
- [x] Async-signal-safety (`man 7 signal-safety`) *(printf = buffer + lock → scrambled output / deadlock; write() is safe)*

## Build
Use **raw syscalls only** (`open`/`read`/`write`/`close`), no `stdio`:
- [x] 1. `mycat.c`: concatenates files, or stdin if no arguments are given *(one file + stdin; multi-file is optional)*
- [x] 2. `mywc.c`: lines, words, bytes *(matches `wc`; last-word-without-newline bug found and fixed)*
- [x] 3. `mytee.c`: with `-a` for append *(O_TRUNC vs O_APPEND, strcmp == 0 bug fixed)*
- [x] 4. `pipe_demo.c`: run `ls | wc -l` by hand using `pipe` + `fork` + `dup2` + `exec`.
   This is the core of your shell.
- [x] 5. `sig_demo.c`: a `SIGINT` handler using `sigaction` that sets a `volatile sig_atomic_t` flag
   for a clean shutdown. *(Ctrl+C and kill -INT → goodbye; kill -9 → none; sigaction(SIGKILL) → EINVAL)*

## Extra (not in README)
- [x] Syscall cost measured: mycat BUFSIZE 1 vs 4096 → 20.4 s vs 0.014 s (sys time dominates)
- [x] `WIFSIGNALED`: detect a child killed by a signal; a real zombie in `ps` *(carried from Day 3; crashkid.c → signal 11, ps showed Z+ <defunct>)*
- [x] SIGPIPE: why `./prog | head` kills prog *(yes | head -3 → PIPESTATUS 141 0; Ctrl+C sleep → 130; rule 128+N)*

## Done when
- [x] `pipe_demo` works with no leaked FDs (check `ls -l /proc/<pid>/fd`) *(56 = `ls | wc -l`; hit and fixed the forgotten-close deadlock; /proc/self/fd showed only 0→pipe, 1/2→pts)*
- [x] You can explain why `printf` inside a signal handler is a bug

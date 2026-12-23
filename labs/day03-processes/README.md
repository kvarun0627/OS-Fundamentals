# Day 3: The Process Abstraction

## Read
- [ ] OSTEP ch 4–6 (Processes, Process API, Limited Direct Execution) *(optional reading, free online)*
- [x] User mode vs kernel mode, traps, the syscall instruction *(Day 5: `time` user vs sys)*
- [x] Context switches *(covered on Day 4)*
- [x] `fork`, `exec`, `waitpid` (taught hands-on)

## Build
- [ ] 1. `strace -f ls` and `strace -c ls`: annotate what each syscall does in your log. *(carried over → catch-up)*
- [ ] 2. `forker.c`: fork N children; each child `exec`s a different command; the parent reaps all
   of them and prints each exit status (`WIFEXITED`, `WEXITSTATUS`, `WIFSIGNALED`). *(carried over → catch-up)*
- [ ] 3. `zombie.c`: create a zombie and inspect it with `ps -o pid,ppid,stat,cmd`.
   Then create an orphan and watch it get reparented. *(orphan seen in fork4; zombie → catch-up)*
- [x] 4. Measure the cost of a syscall *(Day 5: mycat with BUFSIZE 1 vs 4096 → 20.4 s vs 0.014 s, ~1 µs per syscall)*

## Extra (not in README)
- [x] PIDs, parent/child, `getpid`/`getppid`, `ps`
- [x] fork in a loop → 2^n; fork bomb
- [x] Separate memory after fork (same address, different values)
- [x] exec replaces the program, same PID; `argc`/`argv` and how they reach `main`
- [x] `minish.c`: a mini shell with fork/exec/wait + `cd`/`exit` builtins
- [x] The stdout buffer, and fork duplicating it

> Carried over to Day 5: user vs kernel mode + syscall cost (measured with `read` buffer sizes),
> `WIFSIGNALED` + zombie in `ps` (with signals). `strace -f/-c` is skipped as optional.

## Done when
- [x] You can explain why `fork()` returns twice
- [ ] You can explain what a context switch saves and restores *(idea covered; details in catch-up)*

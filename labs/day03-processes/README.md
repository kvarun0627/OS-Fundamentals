# Day 3: The Process Abstraction

## Read
- OSTEP ch 4–6 (Processes, Process API, Limited Direct Execution)
- User mode vs kernel mode, traps, the syscall instruction, context switches
- `man 2 fork`, `man 3 exec`, `man 2 waitpid`

## Build
1. `strace -f ls` and `strace -c ls`: annotate what each syscall does in your log.
2. `forker.c`: fork N children; each child `exec`s a different command; the parent reaps all
   of them and prints each exit status (`WIFEXITED`, `WEXITSTATUS`, `WIFSIGNALED`).
3. `zombie.c`: create a zombie and inspect it with `ps -o pid,ppid,stat,cmd`.
   Then create an orphan and watch it get reparented.
4. Measure the cost of a syscall (`getppid` in a loop) vs a plain function call.

## Done when
- [ ] You can explain why `fork()` returns twice
- [ ] You can explain what a context switch saves and restores

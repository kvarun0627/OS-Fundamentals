# Day 3: Processes (fork, exec, wait)

## Built
- `minish.c`: a mini shell. It loops: prompt → read a line (`fgets`) → split into words
  (`strtok`) → fork → the child execs the command → the parent waits and prints the exit
  code. Builtins: `cd` (via `chdir`, in the parent) and `exit`.
- Smaller experiments: `me.c` (PIDs), `fork1-4.c`, `exec1.c`, `showargs.c`, `run1.c`.

## Learned
- **Program vs process**: a program is a file on disk (a recipe). A process is that
  program running (a cook). Each process has a **PID**, its own memory, and a parent.
  My shell (bash) is the parent of everything I run.
- **`fork()`** clones the calling process. Both copies continue from the line after
  fork (the CPU's "bookmark" is copied too, so the child doesn't re-run the code above).
  It returns **0 in the child** and **the child's PID in the parent** (-1 on failure).
  - fork in a loop of n rounds → 2^n processes (each existing process copies itself).
  - Infinite fork loop = **fork bomb**.
- **Separate memory**: after fork, `&x` is the SAME address in both processes, but they
  hold different values. Addresses are per-process (virtual memory: same flat number,
  different building). Day 8 covers this.
- **No guaranteed order** after fork: the kernel's scheduler decides who runs.
- **`waitpid(pid, &status, 0)`** makes the parent pause until that child ends.
  `WEXITSTATUS(status)` gives the child's exit code (0 = success). bash shows it as `$?`.
  - **Orphan**: the parent died first; the child is adopted by PID 1.
  - **Zombie**: the child finished, but the parent never waited; it shows as `<defunct>`.
- **`exec`** (`execvp(name, args)`) turns the current process into another program:
  same PID, but all memory is replaced using the new program's ELF packing list. It
  never returns if it works. `args` is an array of string pointers ending with NULL.
- **`argc`/`argv`**: bash splits my typed line into words → passes the list to exec →
  the kernel copies the words onto the new program's stack → startup code calls
  `main(argc, argv)`. `argv[0]` is the program's name.
- **Builtins**: `cd` can't be a separate program, because a child changing its own
  folder doesn't change the parent's. So the shell does `chdir` itself, without forking.
  The same goes for `exit`.
- **Buffer**: printf doesn't write to the screen immediately (the `write` syscall is
  slow). It copies the text into a small array in my process's memory (the buffer), and
  libc sends it all at once: on `\n` (terminal), when full, at exit, or on
  `fflush(stdout)`. Proof: `printf("hello"); sleep(3);` shows nothing for 3 s.
  Because fork copies memory, it **copies the buffer too**: `printf("A"); fork();`
  prints A twice. Rule: `fflush(stdout)` before `fork()`.
- Bugs I hit: comparing strings with `==` (compares addresses; use `strcmp`); a child
  doing `continue` and becoming a second shell (a child must only exec, or exit);
  calling `chdir` twice (each call really moves you).

## Interview Qs I can answer
1. **What happens when you type `ls` in a shell?**
   The shell reads and splits the line, forks; the child calls exec("ls", args), and the
   kernel loads ls's ELF into that process; the parent waitpid()s, then prints the
   next prompt.
2. **What does fork return, and why is it different in parent and child?**
3. **Why is `cd` a shell builtin?**
4. **What are zombie and orphan processes?**
5. **After fork, do parent and child share memory?** No. Each gets its own copy, even
   though the addresses look identical (virtual memory).

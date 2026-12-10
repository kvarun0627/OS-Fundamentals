# Day 2: Memory Layout, Syscalls, ELF

## Did
- `layout.c`: printed the addresses of code, constants, globals, heap and stack, and
  read `/proc/self/maps`.
- Wrote to a string literal on purpose, and got a segfault.
- Watched the program's syscalls with `strace`, and read the ELF packing list with
  `readelf`.

## Learned
- Every process has the same memory layout:
  code → constants → globals (data/bss) → heap → libraries → stack.
- Each region has permissions (r/w/x). Breaking them: the **CPU** catches it, alerts
  the **kernel**, and the kernel kills the program with **SIGSEGV** (segfault).
  `const` is only a compile-time check, but page permissions are enforced by the hardware.
- ASLR shifts the regions to random addresses on each run, but the distances inside
  a region stay the same.
- **Syscall** = asking the kernel to do something (slow, so do it rarely).
  - `brk`: grow the heap. malloc grabs 132 KB at once, then hands out small pieces.
  - `mmap`: get a new, separate block of memory (big mallocs, loading libraries).
  - `strace`: lists every syscall a program makes.
- `printf`/`malloc` live in **libc**, a shared user-space library, not the kernel.
  printf buffers text and eventually calls `write`.
- **ELF** = the format of a program file. It includes a packing list (`LOAD` entries)
  that tells the kernel which part goes where in memory, with which permissions.

## Interview Qs I can answer
1. **What happens when you run `./program`?**
   The shell creates a new process (fork) and loads the program into it (exec). The
   kernel reads the ELF packing list and maps each part with its permissions. The loader
   (ld-linux) maps in libc, a stack is set up, and execution jumps to the entry point,
   which eventually calls `main`.
2. **Stack vs heap vs globals?**
   | | What lives there | Lifetime | Who frees it |
   |---|---|---|---|
   | Stack | local variables, function calls | until the function returns | automatic |
   | Heap | malloc/new | until you free it | you |
   | Globals | global/static variables | the whole program | never (until exit) |
   The stack is small (~8 MB), so deep recursion causes a stack overflow.
3. **What is a segfault?**
   The program touches memory with the wrong permission (e.g. writing to read-only)
   or an address with nothing mapped at all (e.g. a NULL dereference). The CPU catches
   it, alerts the kernel, and the kernel kills the process with SIGSEGV.
4. **How does malloc get memory?**
   Syscalls are slow, so malloc asks the kernel for a big chunk at once and hands out
   small pieces itself. Small requests grow the heap via `brk`. Big ones (over ~128 KB)
   get their own block via `mmap`.

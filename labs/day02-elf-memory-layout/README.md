# Day 2: How a Program Becomes a Process

## Read
- [ ] CS:APP ch 7 (Linking): skim symbols, relocation, static vs dynamic linking *(carried over → catch-up, light)*
- [x] The ELF format: segments, `.text`, `.data`, `.bss`, `.rodata`
- [ ] The ELF format: sections vs segments (`readelf -S`) *(carried over → catch-up)*
- [x] Process memory layout: text, data, bss, heap, mmap region, stack; ASLR
- [x] x86-64 System V calling convention: argument registers, stack frames, `rbp`/`rsp` *(catch-up: fact.c in gdb)*

## Build
- [x] 1. `layout.c`: print the addresses of a global, a const, a local, a heap allocation, and a
   function. Then print `/proc/self/maps` and label which region each lives in.
- [ ] 1b. Also a `static` variable *(small, catch-up)*
- [ ] 2. Run `readelf -h -S -l`, `nm` and `objdump -d` on your binary. Find `main` in the disassembly.
   *(`readelf -h -l` done; `-S`, `nm` and `objdump` carried over → catch-up)*
- [x] 3. In gdb, break inside a recursive function and use `bt`, `info frame` and `x/8gx $rsp`
   to draw the stack frames on paper. *(catch-up: 48-byte frames, saved rip/rbp, plus stack overflow with deep.c)*
- [ ] 4. Compile once with `-static` and once dynamically. Compare sizes and `ldd` output.
   Run `LD_DEBUG=libs ./layout`. *(carried over → catch-up)*

## Extra (not in README)
- [x] Page permissions r/w/x/p, W^X, 4 KB pages; a segfault from writing to a string literal
- [x] Syscalls: `strace`, `brk`, `mmap`; malloc grabs 132 KB at once
- [x] libc (user space) vs the kernel; printf → `write`, buffering

> Skipped as optional (decided on 2026-12-21, to keep momentum): `readelf -S`, `nm`, `objdump -d`,
> static vs dynamic linking, `ldd`, `LD_DEBUG`. Come back to them anytime; they're tool tours, not core concepts.

## Done when
- [x] You can explain every line of `/proc/self/maps` for your program
- [ ] You can explain what the dynamic loader (`ld-linux.so`) does before `main` *(partly; finish in catch-up)*

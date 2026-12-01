# Day 2: How a Program Becomes a Process

## Read
- CS:APP ch 7 (Linking): skim symbols, relocation, static vs dynamic linking
- The ELF format: sections vs segments, `.text`, `.data`, `.bss`, `.rodata`
- Process memory layout: text, data, bss, heap, mmap region, stack; ASLR
- x86-64 System V calling convention: argument registers, stack frames, `rbp`/`rsp`

## Build
1. `layout.c`: print the addresses of a global, a static, a `const`, a local, a heap
   allocation, and a function. Then print `/proc/self/maps` and label which region each lives in.
2. Run `readelf -h -S -l`, `nm` and `objdump -d` on your binary. Find `main` in the disassembly.
3. In gdb, break inside a recursive function and use `bt`, `info frame` and `x/8gx $rsp`
   to draw the stack frames on paper.
4. Compile once with `-static` and once dynamically. Compare sizes and `ldd` output.
   Run `LD_DEBUG=libs ./bin/layout`.

## Done when
- [ ] You can explain every line of `/proc/self/maps` for your program
- [ ] You can explain what the dynamic loader (`ld-linux.so`) does before `main`

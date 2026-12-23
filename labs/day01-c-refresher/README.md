# Day 1: C Refresher for Systems Programming

## Read
- [x] Pointers, pointer arithmetic, `void *`, arrays vs pointers
- [x] Structs, padding/alignment (`sizeof`, `offsetof`), function pointers
- [x] `malloc`/`realloc`/`free` semantics: what `realloc` does on failure
- [x] Make basics
- [x] gdb: `break`, `run`, `next`, `step`, `bt`, `print`, `x/16xb` *(done in catch-up: crash.c, plus hex and little endian)*

## Build
- [x] 1. Implement every TODO in `vec.c` until `make test` passes.
- [x] 2. `make valgrind`: no leaks, no invalid reads.
- [x] 3. Write `list.h` / `list.c` yourself: a **doubly linked list** with `push_front`, `push_back`,
   `remove`, and a `list_foreach(list, fn)` that takes a function pointer. Add `test_list.c`
   and a Makefile rule.
- [x] 4. Stretch: implement a Linux-kernel-style *intrusive* list (`struct list_head` + `container_of`).
   You'll see this exact pattern again on Day 17.

## Extra (not in README)
- [x] Address vs contents (`&b.link` vs `b.link.next`), `_Alignof`
- [x] O(1) remove vs O(n) find → LRU cache = hashmap + DLL

## Done when
- [x] `make test` passes with ASan + UBSan
- [x] `make valgrind` is clean
- [x] Linked list implemented and tested
- [x] You can explain `container_of` on a whiteboard

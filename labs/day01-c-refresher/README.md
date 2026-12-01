# Day 1: C Refresher for Systems Programming

## Read
- Pointers, pointer arithmetic, `void *`, arrays vs pointers
- Structs, padding/alignment (`sizeof`, `offsetof`), function pointers
- `malloc`/`realloc`/`free` semantics: what `realloc` does on failure
- Make basics and gdb: `break`, `run`, `next`, `step`, `bt`, `print`, `x/16xb`

## Build
1. Implement every TODO in `vec.c` until `make test` passes.
2. `make valgrind`: no leaks, no invalid reads.
3. Write `list.h` / `list.c` yourself: a **doubly linked list** with `push_front`, `push_back`,
   `remove`, and a `list_foreach(list, fn)` that takes a function pointer. Add `test_list.c`
   and a Makefile rule.
4. Stretch: implement a Linux-kernel-style *intrusive* list (`struct list_head` + `container_of`).
   You'll see this exact pattern again on Day 17.

## Done when
- [ ] `make test` passes with ASan + UBSan
- [ ] `make valgrind` is clean
- [ ] Linked list implemented and tested
- [ ] You can explain `container_of` on a whiteboard

# Day 1: C Refresher

## Built
- `vec.c`: a generic dynamic array (any element type), using byte arithmetic to find
  element i (`data + i * elem_size`), `realloc` to grow (capacity doubling), `memmove`
  to shift elements, and `memcpy` to copy them in and out.
- `list.c`: a doubly linked list with push/pop at both ends, find, O(1) remove, and foreach
  (a function pointer).
- All tests pass. ASan and valgrind are clean (0 leaks, 0 errors).

## Learned
- Pointers = addresses. `*p` reads the contents, `&x` gives the address. The heap is
  memory you allocate and must free.
- Linux's own linked list is **intrusive**: the prev/next pointers are sewn inside each
  struct (`struct list_head`). To get back to the full struct from those pointers,
  subtract the member's position: `(char*)ptr - offsetof(type, member)`. This is the
  kernel's `container_of`.
- Struct padding and alignment decide the member positions (e.g. `link` lands at byte 24
  in `struct student`, and the struct is 40 bytes).
- Function pointers = how the kernel plugs in drivers (`file_operations`).

## Interview Qs I can answer
- How does a dynamic array grow, and why is push amortized O(1)?
- Why is removing a node from a DLL O(1) but finding it O(n)? (LRU cache = hashmap + DLL)
- How does the Linux kernel implement linked lists?

# Day 8: Virtual Memory

## Read
- OSTEP ch 13–22 (Address spaces → Swapping policies). Prioritize 18–20 on paging, TLBs and multi-level tables.
- CS:APP ch 9
- x86-64 4-level page tables (PGD → PUD → PMD → PTE), huge pages

## Build
1. `mmap_demo.c`: anonymous, file-backed, `MAP_SHARED` vs `MAP_PRIVATE`. Show that a
   `MAP_SHARED` file mapping writes through to disk.
2. `cow.c`: allocate 500 MB and touch it, `fork`, then have the child write to it. Measure
   minor page faults before and after with `getrusage` or `/usr/bin/time -v`.
3. `tlb.c`: OSTEP ch 19 homework. Measure TLB miss cost by striding through pages.
4. `perf stat -e page-faults,dTLB-load-misses ./bin/tlb` (perf may not work in WSL; try it in the VM).

## Done when
- [ ] You can walk a virtual address through 4 levels of page tables on paper
- [ ] You can explain what happens, step by step, on a page fault

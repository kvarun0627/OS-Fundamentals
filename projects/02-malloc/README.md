# mymalloc: A Memory Allocator in C

> Week 2 · Days 9–10

A thread-safe drop-in replacement for `malloc`/`free`/`calloc`/`realloc`, loadable into
unmodified programs with `LD_PRELOAD`.

## Features
- [ ] Bump allocator on `sbrk` (milestone 1). `ls` runs on it!
- [ ] Block headers + implicit free list, first-fit
- [ ] Splitting + coalescing (boundary tags)
- [ ] Segregated free lists by size class
- [ ] `mmap` for large allocations (≥ 128 KiB)
- [ ] Thread safety (global lock → per-thread arenas as a stretch goal)
- [ ] Runs `ls`, `python3`, `git status` under `LD_PRELOAD`

## Build and Test
```bash
make test           # unit tests with LD_PRELOAD
make preload-demo   # real programs running on your allocator
```

## Benchmarks
_Fill in: a table/graph of ops/sec and peak RSS vs glibc for small, mixed and large workloads._

## Design
_Fill in: a block layout diagram (header, payload, footer), free-list structure, the
fragmentation trade-offs you made._

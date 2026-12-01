# Day 11: Threads and Locks

## Read
- OSTEP ch 26–29 (Concurrency intro, Thread API, Locks, Locked data structures)
- C11 atomics and memory ordering basics (`<stdatomic.h>`)
- How a pthread mutex uses the **futex** syscall (fast path in user space, slow path in the kernel)

## Build
1. `race.c`: 8 threads each increment a shared counter 1M times. Show the wrong result.
2. Fix it three ways and time each version:
   - a `pthread_mutex_t`
   - an `atomic_fetch_add`
   - your own spinlock using `atomic_flag_test_and_set`
3. `make clean && make SAN=thread` on the broken version: read the ThreadSanitizer report.
4. `strace -f -e futex ./bin/race_mutex`: watch the futex calls happen under contention.

## Done when
- [ ] A timing table (mutex vs atomic vs spinlock, at 1/2/4/8 threads) in your log
- [ ] You can explain when a spinlock beats a mutex, and when it is a disaster

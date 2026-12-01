# Day 12: Condition Variables, Deadlock and Thread Pools

## Read
- OSTEP ch 30–32 (Condition variables, Semaphores, Common concurrency bugs)
- The four conditions for deadlock, and lock ordering

## Build
1. `bqueue.c` / `bqueue.h`: a bounded blocking queue (mutex + two condvars, `not_full` and `not_empty`).
   Explain why a `while` loop around `pthread_cond_wait` is mandatory.
2. `threadpool.c` / `threadpool.h`: N workers pull `(fn, arg)` jobs from the queue.
   API: `tp_create(n)`, `tp_submit(tp, fn, arg)`, `tp_wait(tp)`, `tp_destroy(tp)`.
   **Copy this into Project 3 (HTTP server) on Day 14.**
3. `deadlock.c`: write a deadlock on purpose, attach gdb, inspect it with `thread apply all bt`, then fix it
   with lock ordering.

Note: this lab is multi-file, so replace the generic Makefile with your own rule (see day01's Makefile).

## Done when
- [ ] Thread pool stress test (100k jobs) passes under `SAN=thread`
- [ ] You can explain the difference between a semaphore and a condition variable

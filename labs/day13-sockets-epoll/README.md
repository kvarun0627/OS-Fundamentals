# Day 13: Sockets and I/O Multiplexing

## Read
- Beej's Guide to Network Programming (whole thing, it's short)
- TLPI ch 56–61 (Sockets), ch 63 (Alternative I/O models)
- `man 7 epoll`: level-triggered vs edge-triggered; the C10K problem

## Build
An echo server, written three ways:
1. `echo_fork.c`: one process per connection
2. `echo_thread.c`: one thread per connection
3. `echo_epoll.c`: a single thread with non-blocking sockets and `epoll`

Write a small load generator, or use `for i in $(seq 1000); do nc localhost 9000 & done`.
Record memory use (RSS) and throughput for each version in your log.

## Done when
- [ ] The epoll server handles 1000+ concurrent connections
- [ ] You can explain why edge-triggered mode requires reading until `EAGAIN`

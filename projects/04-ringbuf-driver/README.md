# ringbuf: A Linux Character Device Driver

> Week 3 · Day 18 · Build and run inside the **VM** (it needs kernel headers)

A loadable kernel module that exposes `/dev/ringbuf`: a fixed-size kernel ring buffer with
blocking and non-blocking I/O, wait queues and an `ioctl` interface.

## Features
- [ ] `misc_register` → `/dev/ringbuf` created automatically
- [ ] `read`/`write` with correct wrap-around
- [ ] Blocking semantics via wait queues; `O_NONBLOCK` → `-EAGAIN`
- [ ] Interruptible sleeps (Ctrl-C on a blocked `cat` works)
- [ ] `ioctl`: clear, get count, get size, resize
- [ ] Safe with many concurrent readers and writers
- [ ] Stretch: `.poll` so it works with `select`/`epoll`; per-open-file buffers; `/proc` stats

## Build and Test
```bash
make            # builds ringbuf.ko + test_ringbuf
make load       # insmod
./test_ringbuf
# Manual demo:
cat /dev/ringbuf &          # blocks
echo "hello" > /dev/ringbuf # cat wakes up and prints it
make unload
```

## Design
_Fill in: buffer layout, locking strategy, why a mutex rather than a spinlock, the wait queue flow._

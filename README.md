# OS Fundamentals: 21 Days of Systems Programming in C

A hands-on, 3-week path from C and processes up to Linux kernel modules and a container
runtime. Every day has a lab; each week ends in a showcase project.

## Projects
| # | Project | What it shows | Status |
|---|---|---|---|
| 1 | [mysh](projects/01-mysh): Unix shell | processes, `fork`/`exec`, pipes, signals, job control | ⬜ |
| 2 | [mymalloc](projects/02-malloc): memory allocator | virtual memory, `sbrk`/`mmap`, fragmentation, `LD_PRELOAD` | ⬜ |
| 3 | [httpd](projects/03-httpd): HTTP server | `epoll`, sockets, thread pool, `sendfile`, benchmarking | ⬜ |
| 4 | [ringbuf](projects/04-ringbuf-driver): char device driver | kernel modules, wait queues, `ioctl`, kernel locking | ⬜ |
| 5 | [minictr](projects/05-container): container runtime | namespaces, `pivot_root`, cgroups v2 | ⬜ |

## Roadmap and Progress
### Week 1: C, Processes and the Syscall Boundary
- [ ] Day 1: [C refresher](labs/day01-c-refresher): generic vector, linked list, gdb, valgrind
- [ ] Day 2: [ELF and memory layout](labs/day02-elf-memory-layout)
- [ ] Day 3: [Processes](labs/day03-processes): fork/exec/wait, strace
- [ ] Day 4: [Scheduling](labs/day04-scheduler-sim): scheduler simulator
- [ ] Day 5: [FDs, pipes, signals](labs/day05-syscalls-fds)
- [ ] Days 6–7: ⭐ **Project 1: mysh**

### Week 2: Memory, Concurrency and I/O
- [ ] Day 8: [Virtual memory](labs/day08-virtual-memory)
- [ ] Days 9–10: ⭐ **Project 2: mymalloc**
- [ ] Day 11: [Threads and locks](labs/day11-threads-locks)
- [ ] Day 12: [Condvars, deadlock, thread pool](labs/day12-sync-threadpool)
- [ ] Day 13: [Sockets and epoll](labs/day13-sockets-epoll)
- [ ] Day 14: ⭐ **Project 3: httpd**

### Week 3: Inside the Linux Kernel
- [ ] Day 15: [File systems](labs/day15-filesystems)
- [ ] Day 16: [Build and boot your own kernel](labs/day16-kernel-build)
- [ ] Day 17: [Kernel modules](labs/day17-kernel-modules)
- [ ] Day 18: ⭐ **Project 4: ringbuf driver**
- [ ] Day 19: [Custom syscall, tracing, namespaces, cgroups](labs/day19-syscalls-namespaces)
- [ ] Days 20–21: ⭐ **Project 5: minictr (capstone)**

## Getting Started
**Work inside Linux, not Windows.** Use WSL2 Ubuntu for Weeks 1–2 and a Linux VM for Week 3
(kernel modules need matching kernel headers, which WSL2 doesn't provide).

```bash
# Inside WSL: keep the repo in the Linux filesystem (much faster than /mnt/d,
# and kernel builds break on paths that contain spaces).
cp -r "/mnt/d/OS Fundamentals" ~/os-fundamentals && cd ~/os-fundamentals
bash setup/setup-ubuntu.sh

cd labs/day01-c-refresher
make test          # fails until you implement vec.c; that's Day 1
```

### Build conventions (`common.mk`)
| Command | Effect |
|---|---|
| `make` | debug build with AddressSanitizer + UBSan |
| `make SAN=thread` | ThreadSanitizer |
| `make SAN=` | no sanitizers (for valgrind) |
| `make OPT=-O2 SAN=` | optimized build for benchmarks |
| `make test` | run the tests for a lab or project |

Any `foo.c` you drop into a lab folder is built to `bin/foo` automatically.

## Repository Layout
```
common.mk            shared compiler flags and sanitizers
labs/dayNN-*/        daily exercises (README = tasks + "done when" checklist)
projects/NN-*/       showcase projects (src/, tests/, README with features and design)
log/                 daily learning log (copy log/TEMPLATE.md)
setup/               toolchain install script
.github/workflows/   CI: builds everything, including the kernel modules
```

## Resources
- [OSTEP](https://pages.cs.wisc.edu/~remzi/OSTEP/): *Operating Systems: Three Easy Pieces* (free)
- *The Linux Programming Interface*, Michael Kerrisk
- *Computer Systems: A Programmer's Perspective*, ch 7 and 9
- [The Linux Kernel Module Programming Guide](https://github.com/sysprog21/lkmpg)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [Elixir cross-referencer](https://elixir.bootlin.com/linux/latest/source) for reading kernel source
- Next step after 21 days: [MIT 6.1810 xv6 labs](https://pdos.csail.mit.edu/6.1810/)

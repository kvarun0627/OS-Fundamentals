# Day 17: Kernel Modules

Requires kernel headers that match your running kernel, so use the VM, not WSL2.

## Read
- *The Linux Kernel Module Programming Guide* (sysprog21 on GitHub): chapters up to /proc
- `kmalloc` vs `vmalloc`, GFP flags; kernel `list_head`; spinlock vs mutex in kernel context
- Why there's no libc, no floating point, and a tiny (16 KB) stack in the kernel

## Build
1. `hello.c` (provided): `make`, `sudo insmod hello.ko who=world`, `dmesg | tail`, `sudo rmmod hello`.
2. Add a module parameter that sets how many times to print.
3. `procs.c`: create `/proc/myps`, which lists every process's PID, command name and state using
   `for_each_process` under `rcu_read_lock()`. Use the `seq_file` API.
   Add it to `obj-m` in the Makefile.

## Done when
- [ ] `cat /proc/myps` works and the module unloads cleanly (no oops in `dmesg`)
- [ ] You can explain why you can't sleep while holding a spinlock

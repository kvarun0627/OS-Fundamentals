# Day 19: Adding a Syscall, Tracing, Namespaces and cgroups

## Read
- How syscalls are wired up: `arch/x86/entry/syscalls/syscall_64.tbl`, `SYSCALL_DEFINEn`
- `ftrace` (`/sys/kernel/tracing`), `perf trace`, and an intro to eBPF (`bpftrace` one-liners)
- `man 7 namespaces`, `man 7 pid_namespaces`, `man 7 cgroups` (focus on cgroup **v2**)

## Build
1. In your Day 16 kernel tree, add `sys_hello(const char __user *msg)`, which copies the string
   from user space and `pr_info`s it. Rebuild, then call it from `call_hello.c` using
   `syscall(<nr>, "hi")`. Build `call_hello.c` with `-static` and copy it into the initramfs.
2. Use ftrace's `function_graph` tracer to see the call path of your syscall.
3. Play with namespaces from the shell, in preparation for the capstone:
   ```bash
   sudo unshare --pid --fork --mount-proc --uts bash
   hostname container; ps aux     # only 2 processes visible
   ```
4. cgroup v2: create `/sys/fs/cgroup/demo`, set `memory.max`, put a shell in it, and run a
   program that allocates memory until it gets OOM-killed.

## Done when
- [ ] Your custom syscall works from user space
- [ ] You can explain the difference between a namespace (what you can *see*) and a cgroup (what you can *use*)

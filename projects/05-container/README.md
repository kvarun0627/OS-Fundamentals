# minictr: A Container Runtime in C

> Week 3 · Days 20–21 · Capstone

A minimal Docker-like runtime built directly on Linux primitives: namespaces for isolation,
`pivot_root` for the filesystem and cgroups v2 for resource limits.

## Features
- [ ] PID namespace: the command runs as PID 1
- [ ] UTS namespace: its own hostname
- [ ] Mount namespace + `pivot_root` into an Alpine rootfs; its own `/proc`
- [ ] IPC namespace
- [ ] cgroup v2 limits: `--mem` (`memory.max`), `--cpus` (`cpu.max`)
- [ ] Clean cgroup teardown; exit code propagated
- [ ] Stretch: network namespace + veth pair + NAT; user namespace (rootless); dropped
      capabilities; seccomp filter; overlayfs for copy-on-write layers

## Build and Run
```bash
make rootfs     # downloads the Alpine minirootfs
make
sudo ./bin/minictr --rootfs ./rootfs --hostname box --mem 64M --cpus 0.5 /bin/sh
make test       # isolation checks (needs sudo)
```

## Demo Ideas for the README
- `ps aux` inside shows only 2 processes
- A memory hog getting OOM-killed at 64 MB
- `top` on the host showing the container capped at 50% CPU

## Design
_Fill in: a diagram of the clone → cgroup setup → pivot_root → exec sequence and the
parent/child sync pipe; how this compares to what runc does._

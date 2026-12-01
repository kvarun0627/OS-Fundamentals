# Day 16: Build and Boot Your Own Kernel

Do this inside a **Linux VM or native Linux** (WSL2 works for compiling, and QEMU runs there
too, but it is slow without KVM).

## Read
- The source tree layout: `kernel/`, `mm/`, `fs/`, `drivers/`, `arch/x86/`, `include/linux/`
- `struct task_struct` (`include/linux/sched.h`); syscall entry (`arch/x86/entry/entry_64.S`)
- Browse with https://elixir.bootlin.com

## Build: kernel + BusyBox initramfs in QEMU
```bash
# 1. Get a stable kernel (shallow clone keeps it small)
git clone --depth 1 --branch v6.12 https://git.kernel.org/pub/scm/linux/kernel/git/stable/linux.git
cd linux
make defconfig
make -j"$(nproc)"            # takes 10-40 min the first time
cd ..

# 2. Minimal root filesystem using busybox-static
mkdir -p initramfs/{bin,proc,sys,dev}
cp /bin/busybox initramfs/bin/
for c in sh ls cat echo mount dmesg ps; do ln -sf busybox initramfs/bin/$c; done
cat > initramfs/init <<'EOF'
#!/bin/sh
mount -t proc proc /proc
mount -t sysfs sys /sys
mount -t devtmpfs dev /dev
echo "Hello from my own kernel: $(cat /proc/version)"
exec /bin/sh
EOF
chmod +x initramfs/init
(cd initramfs && find . | cpio -o -H newc | gzip) > initramfs.cpio.gz

# 3. Boot it (Ctrl-A then X to quit)
qemu-system-x86_64 -kernel linux/arch/x86/boot/bzImage -initrd initramfs.cpio.gz \
    -append "console=ttyS0" -nographic -m 512M
```

## Then modify it
Add `pr_info("Hello from <your name>'s kernel!\n");` in `init/main.c` (`start_kernel`),
rebuild, reboot, and find the line in `dmesg`.

## Done when
- [ ] Your modified kernel boots in QEMU
- [ ] You can trace a `write()` call from glibc → `syscall` instruction → `entry_SYSCALL_64` → `ksys_write`

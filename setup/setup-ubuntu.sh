#!/usr/bin/env bash
# One-time toolchain install for Ubuntu (WSL2 or a VM).
#   bash setup/setup-ubuntu.sh
set -euo pipefail

sudo apt-get update
sudo apt-get install -y \
    build-essential make gcc clang clang-format gdb valgrind \
    strace ltrace git man-db manpages-dev manpages-posix-dev \
    linux-tools-common linux-tools-generic \
    wrk curl netcat-openbsd \
    libfuse3-dev fuse3 pkg-config \
    qemu-system-x86 flex bison bc libelf-dev libssl-dev cpio busybox-static

# Kernel headers for building modules. On WSL2 there is no matching
# linux-headers package, so this fails there; that's expected.
# Do Week 3 kernel work in the QEMU VM (see labs/day16-kernel-build/README.md).
if ! sudo apt-get install -y "linux-headers-$(uname -r)"; then
    echo
    echo ">> No headers for kernel $(uname -r) (normal on WSL2)."
    echo ">> Use the QEMU/VirtualBox VM for kernel modules in Week 3."
fi

echo
echo "Toolchain ready:"
gcc --version | head -1
make --version | head -1
gdb --version | head -1

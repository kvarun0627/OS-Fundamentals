#!/usr/bin/env bash
# Downloads an Alpine Linux mini root filesystem (~3 MB) into ./rootfs
set -eu
cd "$(dirname "$0")/.."
[[ -d rootfs/bin ]] && { echo "rootfs already present"; exit 0; }

VER=3.20.3
URL="https://dl-cdn.alpinelinux.org/alpine/v${VER%.*}/releases/x86_64/alpine-minirootfs-${VER}-x86_64.tar.gz"

mkdir -p rootfs
curl -fL "$URL" | tar -xz -C rootfs
echo "rootfs ready: $(ls rootfs | tr '\n' ' ')"

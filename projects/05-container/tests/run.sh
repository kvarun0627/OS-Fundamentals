#!/usr/bin/env bash
# Container isolation checks. Requires root and ./rootfs (make rootfs).
set -u
cd "$(dirname "$0")/.."
C="sudo ./bin/minictr --rootfs ./rootfs --hostname testbox"
pass=0; fail=0
expect() { if [[ "$2" == "$3" ]]; then pass=$((pass + 1)); else fail=$((fail + 1)); echo "FAIL: $1 (want '$2', got '$3')"; fi; }

expect "hostname isolated"  "testbox" "$($C /bin/hostname | tail -1)"
expect "pid 1 inside"       "1"       "$($C /bin/sh -c 'echo $$' | tail -1)"
expect "alpine rootfs"      "yes"     "$($C /bin/sh -c 'test -f /etc/alpine-release && echo yes' | tail -1)"
expect "host fs hidden"     "no"      "$($C /bin/sh -c 'test -d /.oldroot && echo yes || echo no' | tail -1)"

echo "passed: $pass  failed: $fail"
[[ $fail -eq 0 ]]

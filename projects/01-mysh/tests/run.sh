#!/usr/bin/env bash
# Feeds commands to mysh on stdin and compares the output with /bin/sh.
set -u
cd "$(dirname "$0")/.."
SH=./bin/mysh
pass=0; fail=0

check() {
    local cmd="$1"
    local want got
    want=$(printf '%s\n' "$cmd" | /bin/sh 2>&1)
    got=$(printf '%s\n' "$cmd" | "$SH" 2>&1)
    if [[ "$want" == "$got" ]]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        printf 'FAIL: %s\n  want: %q\n  got:  %q\n' "$cmd" "$want" "$got"
    fi
}

tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT

check "echo hello"
check "ls /"
check "echo a b c | wc -w"
check "printf 'b\na\nc\n' | sort | head -2"
check "echo redirected > $tmp/out; cat $tmp/out"
check "echo one > $tmp/app; echo two >> $tmp/app; cat $tmp/app"
check "wc -l < /etc/passwd"
check "cd /tmp; pwd"
check "nonexistent_cmd_xyz 2>/dev/null; echo after"

echo "passed: $pass  failed: $fail"
[[ $fail -eq 0 ]]

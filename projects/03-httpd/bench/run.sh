#!/usr/bin/env bash
# Load-tests httpd with wrk at increasing concurrency. Paste the output into README.md.
set -eu
cd "$(dirname "$0")/.."
PORT=18081
mkdir -p www && head -c 4096 /dev/urandom > www/4k.bin

./bin/httpd -p "$PORT" -d ./www -t "$(nproc)" &
pid=$!
trap 'kill $pid 2>/dev/null' EXIT
sleep 0.5

for c in 10 100 1000; do
    echo "== $c connections =="
    wrk -t4 -c"$c" -d10s "http://localhost:$PORT/4k.bin"
done

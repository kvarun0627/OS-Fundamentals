#!/usr/bin/env bash
# Starts the server and checks a few responses with curl.
set -u
cd "$(dirname "$0")/.."
PORT=18080
mkdir -p www && echo "<h1>hello</h1>" > www/index.html

./bin/httpd -p "$PORT" -d ./www &
pid=$!
trap 'kill $pid 2>/dev/null' EXIT
sleep 0.5

pass=0; fail=0
expect() { # expect <description> <want> <got>
    if [[ "$2" == "$3" ]]; then pass=$((pass + 1)); else fail=$((fail + 1)); echo "FAIL: $1 (want '$2', got '$3')"; fi
}
code() { curl -s -o /dev/null -w '%{http_code}' "$@"; }

expect "GET /"              200 "$(code "http://localhost:$PORT/")"
expect "body"               "<h1>hello</h1>" "$(curl -s "http://localhost:$PORT/index.html")"
expect "404"                404 "$(code "http://localhost:$PORT/nope.html")"
expect "path traversal"     404 "$(code --path-as-is "http://localhost:$PORT/../../etc/passwd")"
expect "405 on POST"        405 "$(code -X POST "http://localhost:$PORT/")"

echo "passed: $pass  failed: $fail"
[[ $fail -eq 0 ]]

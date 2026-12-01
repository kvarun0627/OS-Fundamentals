# httpd: A High-Performance HTTP Server in C

> Week 2 · Days 13–14

An `epoll`-driven HTTP/1.1 static file server with a worker thread pool and zero-copy
`sendfile`.

## Features
- [ ] Non-blocking listening socket + `epoll` event loop
- [ ] HTTP/1.1 request parsing (request line + headers, handles partial reads)
- [ ] Thread pool for request handling (from `labs/day12`)
- [ ] `sendfile(2)` for static files; correct `Content-Type` / `Content-Length`
- [ ] Keep-alive + idle connection timeout
- [ ] 400 / 404 / 405 / 500 responses; path-traversal protection
- [ ] Graceful shutdown on `SIGINT`
- [ ] Stretch: edge-triggered mode, `SO_REUSEPORT` multi-loop, access log

## Build and Test
```bash
make && make test
make bench          # needs wrk
```

## Benchmarks
| Concurrency | Requests/sec | p99 latency |
|---|---|---|
| 10 | | |
| 100 | | |
| 1000 | | |

_Compare against the naive thread-per-connection version from labs/day13, and against nginx if you're feeling brave._

## Design
_Fill in: event loop diagram, connection state machine, how work moves between the loop
and the workers._

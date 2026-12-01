/*
 * httpd: an epoll-based HTTP/1.1 static file server.
 *
 * Architecture to aim for:
 *   - main thread: non-blocking listening socket + epoll event loop (accept, read requests)
 *   - parsed requests are handed to a thread pool (copy yours from labs/day12)
 *   - responses for files use sendfile(2) (zero-copy kernel -> socket)
 *   - keep-alive connections; idle timeout; 400/404/405/500 handling
 *   - path traversal protection (reject "..", resolve with realpath and check prefix)
 *
 * Usage: ./bin/httpd [-p port] [-d docroot] [-t threads]
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    int port = 8080;
    const char *docroot = "./www";
    int threads = 4;

    int opt;
    while ((opt = getopt(argc, argv, "p:d:t:")) != -1) {
        switch (opt) {
        case 'p':
            port = atoi(optarg);
            break;
        case 'd':
            docroot = optarg;
            break;
        case 't':
            threads = atoi(optarg);
            break;
        default:
            fprintf(stderr, "usage: %s [-p port] [-d docroot] [-t threads]\n", argv[0]);
            return 1;
        }
    }

    printf("httpd: port=%d docroot=%s threads=%d\n", port, docroot, threads);
    /* TODO: socket -> setsockopt(SO_REUSEADDR) -> bind -> listen -> epoll loop */
    return 0;
}

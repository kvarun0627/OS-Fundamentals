/*
 * User-space tests for /dev/ringbuf. Load the module first:  make load
 */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "ringbuf_ioctl.h"

#define DEV "/dev/ringbuf"

static int failures;
#define CHECK(c)                                                                                   \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(stderr, "FAIL line %d: %s (errno=%s)\n", __LINE__, #c, strerror(errno));       \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

static void test_roundtrip(void)
{
    int fd = open(DEV, O_RDWR);
    CHECK(fd >= 0);
    if (fd < 0)
        return;
    const char msg[] = "hello kernel";
    char buf[64] = {0};
    CHECK(write(fd, msg, sizeof msg) == (ssize_t)sizeof msg);
    unsigned long count = 0;
    CHECK(ioctl(fd, RINGBUF_IOC_GET_COUNT, &count) == 0 && count == sizeof msg);
    CHECK(read(fd, buf, sizeof buf) == (ssize_t)sizeof msg);
    CHECK(strcmp(buf, msg) == 0);
    close(fd);
}

static void test_nonblocking_empty(void)
{
    int fd = open(DEV, O_RDONLY | O_NONBLOCK);
    CHECK(fd >= 0);
    if (fd < 0)
        return;
    char c;
    CHECK(read(fd, &c, 1) == -1 && errno == EAGAIN);
    close(fd);
}

static void *delayed_writer(void *arg)
{
    (void)arg;
    usleep(200 * 1000);
    int fd = open(DEV, O_WRONLY);
    if (fd >= 0) {
        if (write(fd, "x", 1) != 1)
            perror("write");
        close(fd);
    }
    return NULL;
}

static void test_blocking_read_wakes_up(void)
{
    pthread_t t;
    pthread_create(&t, NULL, delayed_writer, NULL);
    int fd = open(DEV, O_RDONLY);
    CHECK(fd >= 0);
    char c = 0;
    if (fd >= 0) {
        CHECK(read(fd, &c, 1) == 1 && c == 'x'); /* must block, then wake */
        close(fd);
    }
    pthread_join(t, NULL);
}

static void test_wraparound(void)
{
    int fd = open(DEV, O_RDWR);
    CHECK(fd >= 0);
    if (fd < 0)
        return;
    unsigned long size = 0;
    CHECK(ioctl(fd, RINGBUF_IOC_GET_SIZE, &size) == 0 && size > 10);
    char in[64], out[64];
    /* push the head near the end, then write across the boundary */
    for (unsigned long i = 0; i + 50 < size; i += 50) {
        memset(in, 'a', 50);
        CHECK(write(fd, in, 50) == 50);
        CHECK(read(fd, out, 50) == 50);
    }
    for (int i = 0; i < 64; i++)
        in[i] = (char)('A' + i % 26);
    CHECK(write(fd, in, 64) == 64);
    CHECK(read(fd, out, 64) == 64);
    CHECK(memcmp(in, out, 64) == 0);
    close(fd);
}

int main(void)
{
    test_roundtrip();
    test_nonblocking_empty();
    test_blocking_read_wakes_up();
    test_wraparound();
    if (failures) {
        fprintf(stderr, "%d check(s) failed\n", failures);
        return 1;
    }
    puts("all ringbuf tests passed");
    return 0;
}

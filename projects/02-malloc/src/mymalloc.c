/*
 * mymalloc: a drop-in replacement for malloc/free/calloc/realloc.
 * Load into any program with:  LD_PRELOAD=./bin/libmymalloc.so <program>
 *
 * Rules of the road:
 *  - You may NOT call printf/malloc/anything that allocates in here (infinite recursion).
 *    For debug output use write(2, ...) with a stack buffer.
 *  - Every returned pointer must be 16-byte aligned (max_align_t).
 *  - Must be thread-safe (start with one global pthread_mutex; later try per-thread arenas).
 *
 * Suggested milestones:
 *  1. Bump allocator on sbrk(): malloc works, free is a no-op.   (run `ls` with it!)
 *  2. Block header {size, free flag} + implicit free list, first-fit.
 *  3. Splitting large free blocks + coalescing neighbours (boundary tags).
 *  4. Explicit / segregated free lists by size class for O(1)-ish allocation.
 *  5. Large requests (>= 128 KiB) go straight to mmap/munmap.
 *  6. Benchmark vs glibc: throughput + peak RSS (fragmentation).
 */
#include <errno.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#define ALIGNMENT 16
#define ALIGN_UP(n) (((n) + (ALIGNMENT - 1)) & ~(size_t)(ALIGNMENT - 1))

static pthread_mutex_t heap_lock = PTHREAD_MUTEX_INITIALIZER;

void *malloc(size_t size);
void free(void *ptr);
void *calloc(size_t nmemb, size_t size);
void *realloc(void *ptr, size_t size);

void *malloc(size_t size)
{
    if (size == 0)
        return NULL;

    pthread_mutex_lock(&heap_lock);
    /* TODO (milestone 1): grow the heap with sbrk(ALIGN_UP(size)) and return it.
     * Then store a header so free/realloc know the block size. */
    void *p = NULL;
    pthread_mutex_unlock(&heap_lock);

    if (!p)
        errno = ENOMEM;
    return p;
}

void free(void *ptr)
{
    if (!ptr)
        return;
    /* TODO (milestone 2): mark the block free, add it to a free list, coalesce. */
}

void *calloc(size_t nmemb, size_t size)
{
    /* TODO: overflow check on nmemb * size (use __builtin_mul_overflow) */
    size_t total = nmemb * size;
    void *p = malloc(total);
    if (p)
        memset(p, 0, total);
    return p;
}

void *realloc(void *ptr, size_t size)
{
    if (!ptr)
        return malloc(size);
    if (size == 0) {
        free(ptr);
        return NULL;
    }
    /* TODO: read the old size from the header; grow in place if the next block is free;
     * otherwise malloc + memcpy(min(old, new)) + free. */
    return NULL;
}

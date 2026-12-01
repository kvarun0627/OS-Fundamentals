/* Run with:  make test   (LD_PRELOADs bin/libmymalloc.so) */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 10000

static int failures;
#define CHECK(c)                                                                                   \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #c);                                   \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

int main(void)
{
    /* alignment + basic use */
    for (size_t sz = 1; sz < 5000; sz += 37) {
        unsigned char *p = malloc(sz);
        CHECK(p != NULL);
        if (!p)
            break;
        CHECK(((uintptr_t)p % 16) == 0);
        memset(p, 0xAB, sz);
        free(p);
    }

    /* many live allocations with distinct contents */
    static int *ptrs[N];
    for (int i = 0; i < N; i++) {
        ptrs[i] = malloc(sizeof(int) * (size_t)(i % 64 + 1));
        if (ptrs[i])
            ptrs[i][0] = i;
    }
    for (int i = 0; i < N; i++) {
        CHECK(ptrs[i] && ptrs[i][0] == i);
        free(ptrs[i]);
    }

    /* calloc zeroes */
    int *z = calloc(1000, sizeof(int));
    CHECK(z != NULL);
    for (int i = 0; z && i < 1000; i++)
        CHECK(z[i] == 0);
    free(z);

    /* calloc overflow must fail */
    volatile size_t huge = SIZE_MAX; /* volatile: stop gcc flagging the overflow at compile time */
    CHECK(calloc(huge, 2) == NULL);

    /* realloc preserves contents */
    char *s = malloc(8);
    if (s) {
        strcpy(s, "abcdefg");
        s = realloc(s, 100000);
        CHECK(s && strcmp(s, "abcdefg") == 0);
        free(s);
    } else {
        CHECK(s != NULL);
    }

    /* large allocation (mmap path) */
    char *big = malloc(10u << 20);
    CHECK(big != NULL);
    if (big)
        big[(10u << 20) - 1] = 1;
    free(big);

    if (failures) {
        fprintf(stderr, "%d check(s) failed\n", failures);
        return 1;
    }
    puts("all malloc tests passed");
    return 0;
}

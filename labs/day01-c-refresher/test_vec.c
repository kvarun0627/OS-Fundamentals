#include "vec.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;

#define CHECK(cond)                                                                                \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                        \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

static void test_ints(void)
{
    vec_t v;
    CHECK(vec_init(&v, sizeof(int)) == 0);
    for (int i = 0; i < 1000; i++)
        CHECK(vec_push(&v, &i) == 0);
    CHECK(v.len == 1000);
    CHECK(v.cap >= 1000);

    int *p = vec_get(&v, 500);
    CHECK(p != NULL && *p == 500);
    CHECK(vec_get(&v, 1000) == NULL);

    CHECK(vec_remove(&v, 0) == 0);
    p = vec_get(&v, 0);
    CHECK(p != NULL && *p == 1);
    CHECK(v.len == 999);

    int out = -1;
    CHECK(vec_pop(&v, &out) == 0 && out == 999);
    vec_free(&v);
}

struct point {
    double x, y;
    char label[16];
};

static void test_structs(void)
{
    vec_t v;
    CHECK(vec_init(&v, sizeof(struct point)) == 0);
    struct point a = {1.5, 2.5, "a"}, b = {3.0, 4.0, "b"};
    CHECK(vec_push(&v, &a) == 0);
    CHECK(vec_push(&v, &b) == 0);
    struct point *q = vec_get(&v, 1);
    CHECK(q != NULL && q->x == 3.0 && strcmp(q->label, "b") == 0);
    vec_free(&v);
}

static void test_edge_cases(void)
{
    vec_t v;
    CHECK(vec_init(&v, 0) == -1); /* zero-sized elements are invalid */
    CHECK(vec_init(&v, sizeof(char)) == 0);
    CHECK(vec_pop(&v, NULL) == -1); /* empty */
    CHECK(vec_remove(&v, 0) == -1);
    vec_free(&v);
    vec_free(&v); /* double free of the vector must be safe */
}

int main(void)
{
    test_ints();
    test_structs();
    test_edge_cases();
    if (failures) {
        fprintf(stderr, "%d check(s) failed\n", failures);
        return EXIT_FAILURE;
    }
    puts("all vec tests passed");
    return EXIT_SUCCESS;
}

#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;

#define CHECK(cond)                                                                                \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            fprintf(stderr, "FAIL test_list.c:%d: %s\n", __LINE__, #cond);                         \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

/* ===================== Stage 1 ===================== */

static void test_init(void)
{
    list_t l;
    memset(&l, 0xAB, sizeof l); /* fill with garbage: list_init must overwrite all of it */
    list_init(&l);
    CHECK(l.head == NULL);
    CHECK(l.tail == NULL);
    CHECK(l.len == 0);
    list_free(&l);
}

static void test_push(void)
{
    list_t l = {0};
    list_init(&l);
    CHECK(list_push_back(&l, 2) == 0);  /* [2]     */
    CHECK(list_push_back(&l, 3) == 0);  /* [2 3]   */
    CHECK(list_push_front(&l, 1) == 0); /* [1 2 3] */
    CHECK(l.len == 3);

    CHECK(l.head != NULL && l.head->value == 1);
    CHECK(l.tail != NULL && l.tail->value == 3);
    CHECK(l.head != NULL && l.head->prev == NULL);
    CHECK(l.tail != NULL && l.tail->next == NULL);

    /* forward links: 1 -> 2 -> 3 */
    CHECK(l.head != NULL && l.head->next != NULL && l.head->next->value == 2);
    CHECK(l.head != NULL && l.head->next != NULL && l.head->next->next == l.tail);
    /* backward links: 3 -> 2 -> 1 */
    CHECK(l.tail != NULL && l.tail->prev != NULL && l.tail->prev->value == 2);
    CHECK(l.tail != NULL && l.tail->prev != NULL && l.tail->prev->prev == l.head);

    list_free(&l);
    CHECK(l.head == NULL && l.tail == NULL && l.len == 0);
    list_free(&l); /* freeing twice must be safe */
}

static void test_single_node(void)
{
    list_t l = {0};
    list_init(&l);
    CHECK(list_push_front(&l, 42) == 0);
    /* with one node, head and tail are the SAME node */
    CHECK(l.head != NULL && l.head == l.tail);
    CHECK(l.head != NULL && l.head->prev == NULL && l.head->next == NULL);
    list_free(&l);
}

static void test_many(void)
{
    list_t l = {0};
    list_init(&l);
    for (int i = 0; i < 100000; i++) {
        if (list_push_front(&l, i) != 0) {
            CHECK(!"list_push_front failed in a loop");
            break;
        }
    }
    CHECK(l.len == 100000);
    CHECK(l.head != NULL && l.head->value == 99999);
    CHECK(l.tail != NULL && l.tail->value == 0);
    list_free(&l); /* LeakSanitizer reports any node you forgot to free */
}

/* ===================== Stage 2 ===================== */

static void test_pop(void)
{
    list_t l = {0};
    list_init(&l);
    int out = -1;
    CHECK(list_pop_front(&l, &out) == -1); /* empty */
    CHECK(list_pop_back(&l, &out) == -1);

    for (int i = 1; i <= 5; i++)
        list_push_back(&l, i); /* [1 2 3 4 5] */

    CHECK(list_pop_front(&l, &out) == 0 && out == 1); /* [2 3 4 5] */
    CHECK(list_pop_back(&l, &out) == 0 && out == 5);  /* [2 3 4]   */
    CHECK(l.len == 3);
    CHECK(l.head != NULL && l.head->value == 2 && l.head->prev == NULL);
    CHECK(l.tail != NULL && l.tail->value == 4 && l.tail->next == NULL);

    CHECK(list_pop_front(&l, NULL) == 0); /* NULL out: just remove */
    while (list_pop_back(&l, NULL) == 0) {
    }
    CHECK(l.len == 0 && l.head == NULL && l.tail == NULL);
    list_free(&l);
}

static void test_find_remove(void)
{
    list_t l = {0};
    list_init(&l);
    for (int i = 1; i <= 5; i++)
        list_push_back(&l, i); /* [1 2 3 4 5] */

    node_t *n = list_find(&l, 3);
    CHECK(n != NULL && n->value == 3);
    CHECK(list_find(&l, 99) == NULL);

    CHECK(list_remove(&l, n) == 0); /* middle: [1 2 4 5] */
    CHECK(list_find(&l, 3) == NULL);
    CHECK(l.len == 4);

    CHECK(l.head != NULL && list_remove(&l, l.head) == 0); /* head: [2 4 5] */
    CHECK(l.tail != NULL && list_remove(&l, l.tail) == 0); /* tail: [2 4]   */
    CHECK(l.len == 2);
    CHECK(l.head != NULL && l.head->value == 2 && l.head->prev == NULL);
    CHECK(l.tail != NULL && l.tail->value == 4 && l.tail->next == NULL);
    CHECK(l.head != NULL && l.head->next == l.tail);
    CHECK(l.tail != NULL && l.tail->prev == l.head);

    CHECK(list_remove(&l, NULL) == -1);

    CHECK(l.head != NULL && list_remove(&l, l.head) == 0); /* [4] */
    CHECK(l.head != NULL && list_remove(&l, l.head) == 0); /* last node: [] */
    CHECK(l.len == 0 && l.head == NULL && l.tail == NULL);
    list_free(&l);
}

static int sum;
static int calls;

static void add_to_sum(int value)
{
    sum += value;
    calls++;
}

static void test_foreach(void)
{
    list_t l = {0};
    list_init(&l);
    for (int i = 1; i <= 4; i++)
        list_push_back(&l, i);
    sum = 0;
    calls = 0;
    list_foreach(&l, add_to_sum); /* passing a FUNCTION as an argument */
    CHECK(calls == 4);
    CHECK(sum == 10);
    list_free(&l);
}

int main(void)
{
    puts("--- Stage 1: init / push / free ---");
    test_init();
    test_push();
    test_single_node();
    test_many();
    int stage1 = failures;
    printf("Stage 1: %s\n", stage1 ? "FAILED" : "passed");

    puts("--- Stage 2: pop / find / remove / foreach ---");
    test_pop();
    test_find_remove();
    test_foreach();
    printf("Stage 2: %s\n", failures - stage1 ? "FAILED" : "passed");

    if (failures) {
        fprintf(stderr, "%d check(s) failed\n", failures);
        return EXIT_FAILURE;
    }
    puts("all list tests passed");
    return EXIT_SUCCESS;
}

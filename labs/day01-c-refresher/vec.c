#include "vec.h"

#include <stdlib.h>
#include <string.h>

/*
 * Day 1: implement every TODO, then run `make test`.
 * Rules: no memory leaks (ASan/LeakSanitizer will tell you), no UB (UBSan will tell you).
 * Hint: watch out for integer overflow in cap * elem_size before calling realloc.
 */

int vec_init(vec_t *v, size_t elem_size)
{
    if (v == NULL || elem_size == 0) {
        return -1;
    }
    v->data = NULL;
    v->cap = v->len = 0;
    v->elem_size = elem_size;

    return 0;
}

void vec_free(vec_t *v)
{
    if (v == NULL) {
        return;
    }

    free(v->data);
    v->data = NULL;
    v->len = v->cap = 0;
}

int vec_push(vec_t *v, const void *elem)
{
    if (v == NULL || elem == NULL) {
        return -1;
    }

    if (v->len == v->cap) {
        size_t new_cap = v->cap == 0 ? 4 : v->cap * 2;
        void *new_data = realloc(v->data, new_cap * v->elem_size);
        if (new_data == NULL) {
            return -1;
        }
        v->data = new_data;
        v->cap = new_cap;
    }

    void *slot = (char *)v->data + (v->len) * (v->elem_size);
    memcpy(slot, elem, v->elem_size);
    v->len++;
    return 0;
}

int vec_pop(vec_t *v, void *out)
{
    if (v == NULL || v->len == 0) {
        return -1;
    }
    void *slot = (char *)v->data + (v->len - 1) * (v->elem_size);
    memcpy(out, slot, v->elem_size);
    v->len--;
    return 0;
}

void *vec_get(const vec_t *v, size_t i)
{
    if (v == NULL || i >= v->len) {
        return NULL;
    }

    void *slot = (char *)v->data + (i * v->elem_size);
    return slot;
}

int vec_remove(vec_t *v, size_t i)
{
    if (v == NULL || i >= v->len) {
        return -1;
    }

    size_t n_after = (v->len - i - 1);
    void *slot = (char *)v->data + i * (v->elem_size);
    memmove(slot, (char *)slot + v->elem_size, n_after * (v->elem_size));
    v->len--;
    return 0;
}

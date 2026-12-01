#ifndef VEC_H
#define VEC_H

#include <stddef.h>

/*
 * A generic, type-erased growable array (like C++ std::vector<T>).
 * Elements are stored by value in one contiguous block of elem_size * cap bytes.
 */
typedef struct {
    void *data;       /* contiguous storage */
    size_t len;       /* number of elements in use */
    size_t cap;       /* number of elements allocated */
    size_t elem_size; /* size of one element in bytes */
} vec_t;

/* Returns 0 on success, -1 on failure (bad args / out of memory). */
int vec_init(vec_t *v, size_t elem_size);
void vec_free(vec_t *v);

/* Copies *elem into the vector, growing (x2) when full. */
int vec_push(vec_t *v, const void *elem);

/* Copies the last element into *out (if out != NULL) and removes it. -1 if empty. */
int vec_pop(vec_t *v, void *out);

/* Pointer to element i, or NULL if i is out of bounds. */
void *vec_get(const vec_t *v, size_t i);

/* Removes element i, shifting the rest left (memmove). -1 if out of bounds. */
int vec_remove(vec_t *v, size_t i);

#endif

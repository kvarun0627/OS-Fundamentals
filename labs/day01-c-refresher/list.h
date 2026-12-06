#ifndef LIST_H
#define LIST_H

#include <stddef.h>

/*
 * A doubly linked list of ints.
 *
 *   head                                         tail
 *    │                                            │
 *    ▼                                            ▼
 *  ┌──────┐  next   ┌──────┐  next   ┌──────┐
 *  │  1   │ ──────► │  2   │ ──────► │  3   │ ──► NULL
 *  │      │ ◄────── │      │ ◄────── │      │
 *  └──────┘  prev   └──────┘  prev   └──────┘
 *  NULL ◄── prev
 *
 * Each node is a separate malloc'd block somewhere on the heap.
 */
typedef struct node {
    int value;
    struct node *prev; /* previous node, or NULL if this is the head */
    struct node *next; /* next node, or NULL if this is the tail */
} node_t;

typedef struct {
    node_t *head; /* first node, or NULL if empty */
    node_t *tail; /* last node, or NULL if empty */
    size_t len;   /* number of nodes */
} list_t;

/* ---------- Stage 1 ---------- */

/* Make an empty list. */
void list_init(list_t *l);

/* Free every node and reset the list to empty. Safe to call twice. */
void list_free(list_t *l);

/* Add a value at the front / back. Return 0 on success, -1 on error. */
int list_push_front(list_t *l, int value);
int list_push_back(list_t *l, int value);

/* ---------- Stage 2 ---------- */

/* Remove the first / last node. If out != NULL, store its value in *out.
 * Return 0 on success, -1 if the list is empty (or l is NULL). */
int list_pop_front(list_t *l, int *out);
int list_pop_back(list_t *l, int *out);

/* Return the first node whose value == value, or NULL if none. */
node_t *list_find(const list_t *l, int value);

/* Unlink node n from the list and free it, in O(1). n must belong to l.
 * Return 0 on success, -1 if l or n is NULL. */
int list_remove(list_t *l, node_t *n);

/* Call fn(value) once for every node, from head to tail. */
void list_foreach(const list_t *l, void (*fn)(int value));

#endif

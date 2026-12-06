#include "list.h"

#include <stdlib.h>

/*
 * Doubly linked list: implement the TODOs, then run `make test-list`.
 * Draw the boxes and arrows on paper before writing each function!
 */

/* ---------- Stage 1 ---------- */

void list_init(list_t *l)
{
    if(l == NULL)
    {
        return ;
    }

    l->head = NULL;
    l->tail = NULL;
    l->len = 0;
}

void list_free(list_t *l)
{
    if(l == NULL)
    {
        return ;
    }

    node_t* cur = l->head;
    while(cur != NULL)
    {
        node_t* next = cur->next;
        free(cur);
        cur = next;
    }

    list_init(l);
}

int list_push_front(list_t *l, int value)
{

    if(l == NULL)
    {
        return -1;
    }

    node_t *node = malloc(sizeof(node_t));
    if(node == NULL)
    {
        return -1;
    }
    node -> value = value;
    node -> next = NULL;
    node -> prev = NULL;

    if(l->head == NULL)
    {
        l->head = node;
        l->tail = node;
    }
    else
    {
        l->head->prev = node;
        node->next = l->head;
        l->head = node;
    }

    l->len++;
    return 0;
}

int list_push_back(list_t *l, int value)
{
    if(l == NULL)
    {
        return -1;
    }

    node_t *node = malloc(sizeof(node_t));
    if(node == NULL)
    {
        return -1;
    }
    node -> value = value;
    node -> next = NULL;
    node -> prev = NULL;

    if(l->tail == NULL)
    {
        l->head = node;
        l->tail = node;
    }
    else
    {
        l->tail->next = node;
        node->prev = l->tail;
        l->tail = node;
    }
    
    l->len++;
    return 0;
}

/* ---------- Stage 2 ---------- */

int list_pop_front(list_t *l, int *out)
{
    if(l == NULL || l->head == NULL)
    {
        return -1;
    }

    if(out != NULL)
    {
        *out = l->head->value;
    }
    
    list_remove(l,l->head);
    return 0;
}

int list_pop_back(list_t *l, int *out)
{
    if(l == NULL || l->tail == NULL)
    {
        return -1;
    }

    if(out != NULL)
    {
        *out = l->tail->value;
    }
    list_remove(l,l->tail);
    return 0;
}

node_t *list_find(const list_t *l, int value)
{
    if(l == NULL)
    {
        return NULL;
    }

    node_t *cur = l->head;
    while(cur != NULL)
    {
        if(cur -> value == value)
        {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

int list_remove(list_t *l, node_t *n)
{
    if (l == NULL || n == NULL)
    {
        return -1;
    }


    if (n->prev != NULL)
        n->prev->next = n->next;
    else
        l->head = n->next;      // n was head

    if (n->next != NULL)
        n->next->prev = n->prev;
    else
        l->tail = n->prev;      // n was tail


    free(n);
    l->len--;
    return 0;
}

void list_foreach(const list_t *l, void (*fn)(int value))
{
    if(l == NULL || fn == NULL)
    {
        return ;
    }

    node_t *cur = l->head;
    while(cur != NULL)
    {
        fn(cur->value);
        cur = cur->next;
    }
    return ;
}

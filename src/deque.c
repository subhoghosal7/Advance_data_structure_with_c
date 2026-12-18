/** @file deque.c
 * Implementation for 29_deque. See modules/29_deque/README.md for invariants and costs.
 */
#include "deque.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "dlist.h"

struct Deque {
    DList *items;
};

Deque *deque_create(size_t width) {
    Deque *q = malloc(sizeof *q);
    if (!q) {
        return NULL;
    }
    q->items = dlist_create(width);
    if (!q->items) {
        free(q);
        return NULL;
    }
    return q;
}

void deque_destroy(Deque *q) {
    if (q) {
        dlist_destroy(q->items);
    }
    free(q);
}

size_t deque_size(const Deque *q) {
    return q ? dlist_size(q->items) : 0;
}

DsStatus deque_push_front(Deque *q, const void *value) {
    return q ? dlist_push_front(q->items, value) : DS_INVALID;
}

DsStatus deque_push_back(Deque *q, const void *value) {
    return q ? dlist_push_back(q->items, value) : DS_INVALID;
}

DsStatus deque_pop_front(Deque *q, void *value) {
    return q ? dlist_pop_front(q->items, value) : DS_INVALID;
}

DsStatus deque_pop_back(Deque *q, void *value) {
    return q ? dlist_pop_back(q->items, value) : DS_INVALID;
}

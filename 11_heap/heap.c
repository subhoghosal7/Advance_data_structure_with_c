/** @file heap.c
 * Implementation for 11_heap. See README.md for invariants and costs.
 */
#include "heap.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"

struct Heap {
    Array *items;
    size_t width;
    DsCompare compare;
};

Heap *heap_create(size_t width, DsCompare compare) {
    if (!width || !compare) {
        return NULL;
    }
    Heap *h = malloc(sizeof *h);
    if (!h) {
        return NULL;
    }
    *h = (Heap){array_create(sizeof(void *)), width, compare};
    if (!h->items) {
        free(h);
        return NULL;
    }
    return h;
}

size_t heap_size(const Heap *h) {
    return h ? array_size(h->items) : 0;
}

static void *at(const Heap *h, size_t i) {
    void *p = NULL;
    array_get(h->items, i, &p);
    return p;
}

DsStatus heap_push(Heap *h, const void *value) {
    if (!h || !value) {
        return DS_INVALID;
    }
    void *item = malloc(h->width);
    if (!item) {
        return DS_NOMEM;
    }
    memcpy(item, value, h->width);
    size_t i = heap_size(h);
    DsStatus s = array_push(h->items, &item);
    if (s != DS_OK) {
        free(item);
        return s;
    }
    // Move parents down until the new item fits.
    while (i) {
        size_t parent = (i - 1) / 2;
        void *p = at(h, parent);
        if (h->compare(p, item) <= 0) {
            break;
        }
        array_set(h->items, i, &p);
        i = parent;
    }
    array_set(h->items, i, &item);
    return DS_OK;
}

DsStatus heap_peek(const Heap *h, void *out) {
    if (!h || !out) {
        return DS_INVALID;
    }
    if (!heap_size(h)) {
        return DS_EMPTY;
    }
    memcpy(out, at(h, 0), h->width);
    return DS_OK;
}

DsStatus heap_pop(Heap *h, void *out) {
    if (!h) {
        return DS_INVALID;
    }
    if (!heap_size(h)) {
        return DS_EMPTY;
    }
    void *root = at(h, 0), *last = NULL;
    array_pop(h->items, &last);
    if (out) {
        memcpy(out, root, h->width);
    }
    free(root);
    size_t n = heap_size(h), i = 0;
    if (!n) {
        return DS_OK;
    }
    // A parent has a left child exactly when its index is below n/2.
    while (i < n / 2) {
        size_t child = 2 * i + 1;
        if (child + 1 < n && h->compare(at(h, child + 1), at(h, child)) < 0) {
            child++;
        }
        void *p = at(h, child);
        if (h->compare(last, p) <= 0) {
            break;
        }
        array_set(h->items, i, &p);
        i = child;
    }
    array_set(h->items, i, &last);
    return DS_OK;
}

void heap_destroy(Heap *h) {
    if (!h) {
        return;
    }
    void *item;
    while (array_pop(h->items, &item) == DS_OK) {
        free(item);
    }
    array_destroy(h->items);
    free(h);
}

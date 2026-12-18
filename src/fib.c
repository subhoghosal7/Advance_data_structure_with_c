/** @file fib.c
 * Implementation for 15_fib. See modules/15_fib/README.md for invariants and costs.
 */
#include "fib.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <limits.h>

struct FibNode {
    void *key;
    FibNode *prev, *next, *parent, *child;
    size_t degree;
    bool marked;
};

struct Fib {
    FibNode *min;
    size_t width, count;
    DsCompare compare;
};

Fib *fib_create(size_t width, DsCompare compare) {
    if (!width || !compare) {
        return NULL;
    }
    Fib *h = malloc(sizeof *h);
    if (h) {
        *h = (Fib){NULL, width, 0, compare};
    }
    return h;
}

size_t fib_size(const Fib *h) {
    return h ? h->count : 0;
}

// Splice two circular doubly linked lists in constant time.
static FibNode *join(FibNode *a, FibNode *b) {
    if (!a) {
        return b;
    }
    if (!b) {
        return a;
    }
    FibNode *tail = a->prev, *last = b->prev;
    tail->next = b;
    b->prev = tail;
    last->next = a;
    a->prev = last;
    return a;
}

static FibNode *detach(FibNode *x) {
    FibNode *rest = x->next == x ? NULL : x->next;
    x->prev->next = x->next;
    x->next->prev = x->prev;
    x->prev = x->next = x;
    return rest;
}

static void add_root(Fib *h, FibNode *x) {
    x->parent = NULL;
    x->marked = false;
    h->min = join(h->min, x);
    if (h->compare(x->key, h->min->key) < 0) {
        h->min = x;
    }
}

DsStatus fib_insert(Fib *h, const void *key, FibNode **handle) {
    if (!h || !key) {
        return DS_INVALID;
    }
    FibNode *x = malloc(sizeof *x);
    if (!x) {
        return DS_NOMEM;
    }
    *x = (FibNode){.key = malloc(h->width), .prev = x, .next = x};
    if (!x->key) {
        free(x);
        return DS_NOMEM;
    }
    memcpy(x->key, key, h->width);
    add_root(h, x);
    h->count++;
    if (handle) {
        *handle = x;
    }
    return DS_OK;
}

DsStatus fib_meld(Fib *dst, Fib *src) {
    if (!dst || !src || dst == src || dst->width != src->width ||
        dst->compare != src->compare) {
        return DS_INVALID;
    }
    if (!src->min) {
        return DS_OK;
    }
    dst->min = join(dst->min, src->min);
    if (dst->compare(src->min->key, dst->min->key) < 0) {
        dst->min = src->min;
    }
    dst->count += src->count;
    src->count = 0;
    src->min = NULL;
    return DS_OK;
}

DsStatus fib_peek(const Fib *h, void *out) {
    if (!h || !out) {
        return DS_INVALID;
    }
    if (!h->min) {
        return DS_EMPTY;
    }
    memcpy(out, h->min->key, h->width);
    return DS_OK;
}

// Cut on a second child loss. A first loss marks a non-root parent.
static void cut(Fib *h, FibNode *x) {
    while (x->parent) {
        FibNode *p = x->parent;
        p->child = detach(x);
        p->degree--;
        add_root(h, x);
        if (!p->parent) {
            break;
        }
        if (!p->marked) {
            p->marked = true;
            break;
        }
        x = p;
    }
}

DsStatus fib_decrease(Fib *h, FibNode *x, const void *key) {
    if (!h || !h->min || !x || !key) {
        return DS_INVALID;
    }
    if (h->compare(key, x->key) > 0) {
        return DS_RANGE;
    }
    memcpy(x->key, key, h->width);
    if (x->parent && h->compare(x->key, x->parent->key) < 0) {
        cut(h, x);
    }
    if (h->compare(x->key, h->min->key) < 0) {
        h->min = x;
    }
    return DS_OK;
}

static void consolidate(Fib *h) {
    // Fibonacci growth bounds the degree by less than twice the size_t bit width.
    enum { SLOTS = 2 * sizeof(size_t) * CHAR_BIT + 1 };

    FibNode *rank[SLOTS] = {0};
    while (h->min) {
        FibNode *x = h->min;
        h->min = detach(x);
        while (rank[x->degree]) {
            FibNode *y = rank[x->degree];
            rank[x->degree] = NULL;
            if (h->compare(x->key, y->key) > 0) {
                FibNode *tmp = x;
                x = y;
                y = tmp;
            }
            y->parent = x;
            y->marked = false;
            x->child = join(x->child, y);
            x->degree++;
        }
        rank[x->degree] = x;
    }
    for (size_t i = 0; i < SLOTS; i++) {
        if (rank[i]) {
            add_root(h, rank[i]);
        }
    }
}

DsStatus fib_pop(Fib *h, void *out) {
    if (!h) {
        return DS_INVALID;
    }
    if (!h->min) {
        return DS_EMPTY;
    }
    FibNode *x = h->min;
    if (out) {
        memcpy(out, x->key, h->width);
    }
    h->min = detach(x);
    while (x->child) {
        FibNode *c = x->child;
        x->child = detach(c);
        add_root(h, c);
    }
    free(x->key);
    free(x);
    h->count--;
    if (h->min) {
        consolidate(h);
    }
    return DS_OK;
}

DsStatus fib_remove(Fib *h, FibNode *x) {
    if (!h || !h->min || !x) {
        return DS_INVALID;
    }
    cut(h, x);
    h->min = x;
    return fib_pop(h, NULL);
}

void fib_destroy(Fib *h) {
    if (!h) {
        return;
    }
    while (h->min) {
        fib_pop(h, NULL);
    }
    free(h);
}

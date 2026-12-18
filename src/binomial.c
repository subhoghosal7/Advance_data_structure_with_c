/** @file binomial.c
 * Implementation for 20_binomial. See modules/20_binomial/README.md for invariants and
 * costs.
 */
#include "binomial.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <limits.h>

enum { RANKS = sizeof(size_t) * CHAR_BIT };

typedef struct Root {
    void *key;
    size_t degree;
    struct Root *child, *next;
} Root;

struct Binomial {
    Root *roots[RANKS];
    size_t width, count;
    DsCompare compare;
};

Binomial *binomial_create(size_t width, DsCompare compare) {
    if (!width || !compare) {
        return NULL;
    }
    Binomial *h = malloc(sizeof *h);
    if (h) {
        *h = (Binomial){.width = width, .compare = compare};
    }
    return h;
}

// Equal degrees combine like two set bits carrying into the next column.
static void carry(Binomial *h, Root *x) {
    while (h->roots[x->degree]) {
        Root *y = h->roots[x->degree];
        h->roots[x->degree] = NULL;
        if (h->compare(x->key, y->key) > 0) {
            Root *tmp = x;
            x = y;
            y = tmp;
        }
        y->next = x->child;
        x->child = y;
        x->degree++;
    }
    h->roots[x->degree] = x;
}

size_t binomial_size(const Binomial *h) {
    return h ? h->count : 0;
}

DsStatus binomial_push(Binomial *h, const void *key) {
    if (!h || !key) {
        return DS_INVALID;
    }
    Root *x = malloc(sizeof *x);
    if (!x) {
        return DS_NOMEM;
    }
    *x = (Root){.key = malloc(h->width)};
    if (!x->key) {
        free(x);
        return DS_NOMEM;
    }
    memcpy(x->key, key, h->width);
    carry(h, x);
    h->count++;
    return DS_OK;
}

DsStatus binomial_meld(Binomial *dst, Binomial *src) {
    if (!dst || !src || dst == src || dst->width != src->width ||
        dst->compare != src->compare) {
        return DS_INVALID;
    }
    for (size_t i = 0; i < RANKS; i++) {
        if (src->roots[i]) {
            carry(dst, src->roots[i]);
            src->roots[i] = NULL;
        }
    }
    dst->count += src->count;
    src->count = 0;
    return DS_OK;
}

static Root *minimum(const Binomial *h) {
    Root *best = NULL;
    for (size_t i = 0; i < RANKS; i++) {
        if (h->roots[i] && (!best || h->compare(h->roots[i]->key, best->key) < 0)) {
            best = h->roots[i];
        }
    }
    return best;
}

DsStatus binomial_peek(const Binomial *h, void *out) {
    if (!h || !out) {
        return DS_INVALID;
    }
    Root *x = minimum(h);
    if (!x) {
        return DS_EMPTY;
    }
    memcpy(out, x->key, h->width);
    return DS_OK;
}

DsStatus binomial_pop(Binomial *h, void *out) {
    if (!h) {
        return DS_INVALID;
    }
    Root *x = minimum(h);
    if (!x) {
        return DS_EMPTY;
    }
    if (out) {
        memcpy(out, x->key, h->width);
    }
    h->roots[x->degree] = NULL;
    while (x->child) {
        Root *c = x->child;
        x->child = c->next;
        c->next = NULL;
        carry(h, c);
    }
    free(x->key);
    free(x);
    h->count--;
    return DS_OK;
}

void binomial_destroy(Binomial *h) {
    if (!h) {
        return;
    }
    while (h->count) {
        binomial_pop(h, NULL);
    }
    free(h);
}

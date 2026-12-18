/** @file interval.c
 * Implementation for 18_interval. See modules/18_interval/README.md for invariants and
 * costs.
 */
#include "interval.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "rb_internal.h"

struct IntervalTree {
    RBTree *tree;
};

static int endpoint(const void *value) {
    return ((const Interval *)value)->high;
}

static int compare(const void *a, const void *b) {
    const Interval *x = a, *y = b;
    if (x->low != y->low) {
        return (x->low > y->low) - (x->low < y->low);
    }
    return (x->high > y->high) - (x->high < y->high);
}

IntervalTree *interval_create(void) {
    IntervalTree *t = malloc(sizeof *t);
    if (!t) {
        return NULL;
    }
    t->tree = rb_create(sizeof(Interval), compare);
    if (!t->tree) {
        free(t);
        return NULL;
    }
    t->tree->endpoint = endpoint;
    return t;
}

void interval_destroy(IntervalTree *t) {
    if (t) {
        rb_destroy(t->tree);
    }
    free(t);
}

bool interval_valid(const IntervalTree *t) {
    return t && rb_valid(t->tree);
}

DsStatus interval_insert(IntervalTree *t, Interval x) {
    if (!t) {
        return DS_INVALID;
    }
    return x.low > x.high ? DS_RANGE : rb_insert(t->tree, &x);
}

DsStatus interval_remove(IntervalTree *t, Interval x) {
    if (!t) {
        return DS_INVALID;
    }
    return x.low > x.high ? DS_RANGE : rb_remove(t->tree, &x);
}

DsStatus interval_overlap(const IntervalTree *t, Interval q, Interval *out) {
    if (!t || !out) {
        return DS_INVALID;
    }
    if (q.low > q.high) {
        return DS_RANGE;
    }
    Node *n = t->tree->root;
    while (n) {
        Interval x = *(Interval *)n->key;
        if (x.low <= q.high && q.low <= x.high) {
            *out = x;
            return DS_OK;
        }
        // A smaller maximum proves that every interval on the left ends too early.
        n = n->left && n->left->maximum >= q.low ? n->left : n->right;
    }
    return DS_MISSING;
}

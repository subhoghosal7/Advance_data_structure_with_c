/** @file dsu.c
 * Implementation for 12_dsu. See modules/12_dsu/README.md for invariants and costs.
 */
#include "dsu.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"

typedef struct {
    size_t parent, size;
} Set;

struct Dsu {
    Array *sets;
    size_t count;
};

void dsu_destroy(Dsu *d) {
    if (d) {
        array_destroy(d->sets);
    }
    free(d);
}

Dsu *dsu_create(size_t n) {
    Dsu *d = malloc(sizeof *d);
    if (!d) {
        return NULL;
    }
    *d = (Dsu){array_create(sizeof(Set)), n};
    if (array_reserve(d->sets, n) != DS_OK) {
        dsu_destroy(d);
        return NULL;
    }
    for (size_t i = 0; i < n; i++) {
        Set single = {i, 1};
        array_push(d->sets, &single);
    }
    return d;
}

size_t dsu_count(const Dsu *d) {
    return d ? d->count : 0;
}

DsStatus dsu_find(Dsu *d, size_t x, size_t *out) {
    if (!d || !out) {
        return DS_INVALID;
    }
    Set node;
    if (array_get(d->sets, x, &node) != DS_OK) {
        return DS_RANGE;
    }
    // Path halving makes each visited node point to its grandparent.
    while (node.parent != x) {
        Set parent;
        array_get(d->sets, node.parent, &parent);
        node.parent = parent.parent;
        array_set(d->sets, x, &node);
        x = node.parent;
        array_get(d->sets, x, &node);
    }
    *out = x;
    return DS_OK;
}

DsStatus dsu_union(Dsu *d, size_t a, size_t b) {
    if (!d) {
        return DS_INVALID;
    }
    if (dsu_find(d, a, &a) != DS_OK || dsu_find(d, b, &b) != DS_OK) {
        return DS_RANGE;
    }
    if (a == b) {
        return DS_DUPLICATE;
    }
    Set x, y;
    array_get(d->sets, a, &x);
    array_get(d->sets, b, &y);
    if (x.size < y.size) {
        x.parent = b;
        y.size += x.size;
    } else {
        y.parent = a;
        x.size += y.size;
    }
    array_set(d->sets, a, &x);
    array_set(d->sets, b, &y);
    d->count--;
    return DS_OK;
}

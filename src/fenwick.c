/** @file fenwick.c
 * Implementation for 26_fenwick. See modules/26_fenwick/README.md for invariants and costs.
 */
#include "fenwick.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct Fenwick {
    size_t n;
    int64_t *data;
};

Fenwick *fenwick_create(size_t n) {
    if (!n || n > INT32_MAX || n > SIZE_MAX / sizeof(int64_t) / 2) {
        return NULL;
    }
    Fenwick *t = malloc(sizeof *t);
    if (!t) {
        return NULL;
    }
    size_t slots = n + 1;
    *t = (Fenwick){n, malloc(slots * sizeof(int64_t))};
    if (!t->data) {
        free(t);
        return NULL;
    }
    memset(t->data, 0, slots * sizeof(int64_t));
    return t;
}

void fenwick_destroy(Fenwick *t) {
    if (t) {
        free(t->data);
    }
    free(t);
}

// Clearing the lowest set bit skips the block whose sum was just added.
static int64_t prefix(const Fenwick *t, size_t end) {
    int64_t sum = 0;
    while (end) {
        sum += t->data[end];
        end &= end - 1;
    }
    return sum;
}

DsStatus fenwick_sum(const Fenwick *t, size_t begin, size_t end, int64_t *out) {
    if (!t || !out) {
        return DS_INVALID;
    }
    if (begin > end || end > t->n) {
        return DS_RANGE;
    }
    *out = prefix(t, end) - prefix(t, begin);
    return DS_OK;
}

DsStatus fenwick_set(Fenwick *t, size_t index, int32_t value) {
    if (!t) {
        return DS_INVALID;
    }
    if (index >= t->n) {
        return DS_RANGE;
    }
    int64_t delta = value - (prefix(t, index + 1) - prefix(t, index));
    for (size_t i = index + 1; i <= t->n; i += i & (~i + 1)) {
        t->data[i] += delta;
    }
    return DS_OK;
}

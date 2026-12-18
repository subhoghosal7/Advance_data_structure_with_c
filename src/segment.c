/** @file segment.c
 * Implementation for 27_segment. See modules/27_segment/README.md for invariants and costs.
 */
#include "segment.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct Segment {
    size_t n;
    int64_t *data;
};

Segment *segment_create(size_t n) {
    if (!n || n > INT32_MAX || n > SIZE_MAX / sizeof(int64_t) / 2) {
        return NULL;
    }
    Segment *t = malloc(sizeof *t);
    if (!t) {
        return NULL;
    }
    size_t slots = 2 * n;
    *t = (Segment){n, malloc(slots * sizeof(int64_t))};
    if (!t->data) {
        free(t);
        return NULL;
    }
    memset(t->data, 0, slots * sizeof(int64_t));
    return t;
}

void segment_destroy(Segment *t) {
    if (t) {
        free(t->data);
    }
    free(t);
}

DsStatus segment_sum(const Segment *t, size_t begin, size_t end, int64_t *out) {
    if (!t || !out) {
        return DS_INVALID;
    }
    if (begin > end || end > t->n) {
        return DS_RANGE;
    }
    // Peel off boundary nodes before ascending to fully covered parents.
    int64_t sum = 0;
    for (begin += t->n, end += t->n; begin < end; begin /= 2, end /= 2) {
        if (begin % 2) {
            sum += t->data[begin++];
        }
        if (end % 2) {
            sum += t->data[--end];
        }
    }
    *out = sum;
    return DS_OK;
}

DsStatus segment_set(Segment *t, size_t index, int32_t value) {
    if (!t) {
        return DS_INVALID;
    }
    if (index >= t->n) {
        return DS_RANGE;
    }
    size_t i = t->n + index;
    t->data[i] = value;
    while (i > 1) {
        i /= 2;
        t->data[i] = t->data[2 * i] + t->data[2 * i + 1];
    }
    return DS_OK;
}

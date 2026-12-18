/** @file linkedsets.c
 * Implementation for 24_linkedsets. See modules/24_linkedsets/README.md for invariants and
 * costs.
 */
#include "linkedsets.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t head, tail, next, size;
} Member;

struct LinkedSets {
    Member *nodes;
    size_t n;
};

LinkedSets *linkedsets_create(size_t n) {
    if (!n || n > SIZE_MAX / sizeof(Member)) {
        return NULL;
    }
    LinkedSets *s = malloc(sizeof *s);
    if (!s) {
        return NULL;
    }
    *s = (LinkedSets){malloc(n * sizeof(Member)), n};
    if (!s->nodes) {
        free(s);
        return NULL;
    }
    for (size_t i = 0; i < n; i++) {
        s->nodes[i] = (Member){i, i, n, 1};
    }
    return s;
}

void linkedsets_destroy(LinkedSets *s) {
    if (s) {
        free(s->nodes);
    }
    free(s);
}

DsStatus linkedsets_find(const LinkedSets *s, size_t x, size_t *out) {
    if (!s || !out) {
        return DS_INVALID;
    }
    if (x >= s->n) {
        return DS_RANGE;
    }
    *out = s->nodes[x].head;
    return DS_OK;
}

DsStatus linkedsets_union(LinkedSets *s, size_t a, size_t b) {
    if (!s) {
        return DS_INVALID;
    }
    if (a >= s->n || b >= s->n) {
        return DS_RANGE;
    }
    Member *m = s->nodes;
    a = m[a].head;
    b = m[b].head;
    if (a == b) {
        return DS_DUPLICATE;
    }
    if (m[a].size < m[b].size) {
        size_t tmp = a;
        a = b;
        b = tmp;
    }
    for (size_t i = b; i != s->n; i = m[i].next) {
        m[i].head = a;
    }
    m[m[a].tail].next = b;
    m[a].tail = m[b].tail;
    m[a].size += m[b].size;
    return DS_OK;
}

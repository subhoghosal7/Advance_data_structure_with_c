/** @file perfect.c
 * Implementation for 30_perfect. See modules/30_perfect/README.md for invariants and costs.
 */
#include "perfect.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t a, b;
} Parameters;

typedef struct {
    Parameters hash;
    size_t size, first;
    uint32_t *slots;
} Bucket;

struct Perfect {
    Parameters hash;
    size_t n;
    Bucket *buckets;
};

// The prime 65537 exceeds every possible key. Use wide products.
static size_t index_of(Parameters h, uint16_t key, size_t n) {
    return (size_t)(((uint64_t)h.a * key + h.b) % 65537u) % n;
}

static Parameters choose(uint32_t *state) {
    *state = *state * 1664525u + 1013904223u;
    uint32_t a = 1 + (*state >> 16);
    *state = *state * 1664525u + 1013904223u;
    return (Parameters){a, *state % 65537u};
}

void perfect_destroy(Perfect *t) {
    if (!t) {
        return;
    }
    for (size_t i = 0; i < t->n; i++) {
        free(t->buckets[i].slots);
    }
    free(t->buckets);
    free(t);
}

// Rebuild only a colliding secondary table. Each k-key bucket gets k squared slots.
static bool place(Bucket *b, const uint16_t *keys, const size_t *next, size_t n,
                  uint32_t *state) {
    if (!b->size) {
        return true;
    }
    b->size *= b->size;
    b->slots = malloc(b->size * sizeof(uint32_t));
    if (!b->slots) {
        return false;
    }
    for (int trial = 0; trial < 128; trial++) {
        b->hash = choose(state);
        for (size_t j = 0; j < b->size; j++) {
            b->slots[j] = UINT32_MAX;
        }
        size_t i = b->first;
        for (; i != n; i = next[i]) {
            size_t j = index_of(b->hash, keys[i], b->size);
            if (b->slots[j] != UINT32_MAX) {
                break;
            }
            b->slots[j] = keys[i];
        }
        if (i == n) {
            return true;
        }
    }
    return false;
}

Perfect *perfect_create(const uint16_t *keys, size_t n) {
    if (!keys || !n || n > 65536u) {
        return NULL;
    }
    Perfect *t = malloc(sizeof *t);
    if (!t) {
        return NULL;
    }
    *t = (Perfect){.n = n, .buckets = malloc(n * sizeof(Bucket))};
    size_t *next = malloc(n * sizeof(size_t));
    if (!next || !t->buckets) {
        free(next);
        free(t->buckets);
        free(t);
        return NULL;
    }
    uint32_t state = 47;
    for (int trial = 0; trial < 128; trial++) {
        for (size_t i = 0; i < n; i++) {
            t->buckets[i] = (Bucket){.first = n};
        }
        t->hash = choose(&state);
        uint64_t space = 0;
        for (size_t i = 0; i < n; i++) {
            Bucket *b = &t->buckets[index_of(t->hash, keys[i], n)];
            next[i] = b->first;
            b->first = i;
            // Increasing a bucket from k to k+1 adds 2k+1 slots.
            space += 2 * b->size + 1;
            b->size++;
        }
        if (space > 4 * n) {
            continue;
        }
        size_t i = 0;
        while (i < n && place(&t->buckets[i], keys, next, n, &state)) {
            i++;
        }
        if (i == n) {
            free(next);
            return t;
        }
        break;
    }
    free(next);
    perfect_destroy(t);
    return NULL;
}

bool perfect_contains(const Perfect *t, uint16_t key) {
    if (!t) {
        return false;
    }
    const Bucket *b = &t->buckets[index_of(t->hash, key, t->n)];
    return b->size && b->slots[index_of(b->hash, key, b->size)] == key;
}

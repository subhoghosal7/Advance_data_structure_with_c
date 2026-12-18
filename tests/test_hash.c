/** @file test_hash.c
 * Regression tests for 07_hash. See modules/07_hash/README.md for invariants and costs.
 */
#include "hash.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>

static size_t index_of(const void *k) {
    return (unsigned)*(const int *)k;
}

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    Hash *m = hash_create(sizeof(int), sizeof(double), 1, index_of, compare);
    assert(m);
    for (int i = 0; i < 100; i++) {
        double v = i;
        assert(hash_put(m, &i, &v) == DS_OK);
        v += 0.5;
        assert(hash_put(m, &i, &v) == DS_OK);
    }
    assert(hash_size(m) == 100);
    for (int i = 0; i < 100; i += 2) {
        double v;
        assert(hash_get(m, &i, &v) == DS_OK && v == i + 0.5);
        assert(hash_remove(m, &i) == DS_OK);
        assert(hash_get(m, &i, &v) == DS_MISSING);
    }
    assert(hash_size(m) == 50);
    hash_destroy(m);
    return 0;
}

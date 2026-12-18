/** @file test_rbtree.c
 * Regression tests for 13_rbtree. See modules/13_rbtree/README.md for invariants and costs.
 */
#include "rbtree.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static void ordered(const void *key, void *ctx) {
    int *last = ctx;
    assert(*(const int *)key > *last);
    *last = *(const int *)key;
}

int main(void) {
    RBTree *t = rb_create(sizeof(int), compare);
    assert(t);
    bool present[512] = {0};
    size_t count = 0;
    uint32_t seed = 29;
    for (int i = 0; i < 10000; i++) {
        seed = seed * 1664525u + 1013904223u;
        int k = (int)(seed >> 23), x;
        if (seed & 1) {
            assert(rb_insert(t, &k) == (present[k] ? DS_DUPLICATE : DS_OK));
            if (!present[k]) {
                count++;
            }
            present[k] = true;
        } else {
            assert(rb_remove(t, &k) == (present[k] ? DS_OK : DS_MISSING));
            if (present[k]) {
                count--;
            }
            present[k] = false;
        }
        assert(rb_size(t) == count && rb_valid(t));
        assert(rb_find(t, &k, &x) == (present[k] ? DS_OK : DS_MISSING));
        if (present[k]) {
            assert(x == k);
        }
    }
    int last = -1;
    rb_each(t, ordered, &last);
    for (int k = 0; k < 512; k++) {
        assert(rb_remove(t, &k) == (present[k] ? DS_OK : DS_MISSING));
        assert(rb_valid(t));
    }
    assert(!rb_size(t));
    for (int k = 0; k < 1024; k++) {
        assert(rb_insert(t, &k) == DS_OK);
    }
    for (int k = 1023; k >= 0; k--) {
        assert(rb_remove(t, &k) == DS_OK);
        assert(rb_valid(t));
    }
    rb_destroy(t);
    return 0;
}

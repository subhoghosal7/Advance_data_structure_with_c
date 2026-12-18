/** @file test_bst.c
 * Regression tests for 08_bst. See modules/08_bst/README.md for invariants and costs.
 */
#include "bst.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static void sorted(const void *a, void *ctx) {
    int *last = ctx;
    assert(*(const int *)a > *last);
    *last = *(const int *)a;
}

static void count_node(const void *a, void *ctx) {
    (void)a;
    (*(size_t *)ctx)++;
}

int main(void) {
    Tree *t = bst_create(sizeof(int), compare);
    assert(t);
    bool present[256] = {0};
    uint32_t seed = 17;
    for (int i = 0; i < 256; i++) {
        assert(tree_insert(t, &i) == DS_OK);
        present[i] = true;
    }
    assert(tree_height(t) == 256);
    assert(tree_valid(t));
    for (int i = 0; i < 10000; i++) {
        seed = 1664525u * seed + 1013904223u;
        int k = (int)(seed >> 24), x;
        if (seed & 1) {
            assert(tree_insert(t, &k) == (present[k] ? DS_DUPLICATE : DS_OK));
            present[k] = true;
        } else {
            assert(tree_remove(t, &k) == (present[k] ? DS_OK : DS_MISSING));
            present[k] = false;
        }
        assert(tree_find(t, &k, &x) == (present[k] ? DS_OK : DS_MISSING));
        if (present[k]) {
            assert(x == k);
        }
        assert(tree_valid(t));
    }
    int last = -1;
    size_t count = 0;
    assert(tree_inorder(t, sorted, &last) == DS_OK);
    assert(tree_level_order(t, count_node, &count) == DS_OK && count == tree_size(t));
    for (int i = 0; i < 256; i++) {
        assert(tree_remove(t, &i) == (present[i] ? DS_OK : DS_MISSING));
        assert(tree_valid(t));
    }
    assert(tree_size(t) == 0);
    tree_destroy(t);
    return 0;
}

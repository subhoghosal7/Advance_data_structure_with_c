/** @file test_order.c
 * Regression tests for 17_order. See modules/17_order/README.md for invariants and costs.
 */
#include "order.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    RBTree *t = rb_create(sizeof(int), compare);
    assert(t);
    int x;
    size_t rank;
    for (int i = 0; i < 1000; i++) {
        int key = i * 37 % 1000;
        assert(rb_insert(t, &key) == DS_OK);
    }
    for (int i = 0; i < 1000; i += 2) {
        assert(rb_remove(t, &i) == DS_OK);
    }
    assert(rb_valid(t));
    for (size_t k = 1; k <= 500; k++) {
        assert(order_select(t, k, &x) == DS_OK && x == 2 * (int)k - 1);
        assert(order_rank(t, &x, &rank) == DS_OK && rank == k);
    }
    assert(order_select(t, 0, &x) == DS_RANGE && order_select(t, 501, &x) == DS_RANGE);
    x = 2;
    assert(order_rank(t, &x, &rank) == DS_MISSING);
    rb_destroy(t);
    return 0;
}

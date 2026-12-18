/** @file test_fib.c
 * Regression tests for 15_fib. See modules/15_fib/README.md for invariants and costs.
 */
#include "fib.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    Fib *a = fib_create(sizeof(int), compare), *b = fib_create(sizeof(int), compare);
    assert(a && b);
    FibNode *nodes[10000];
    int keys[10000], x;
    for (int i = 0; i < 10000; i++) {
        keys[i] = i;
        assert(fib_insert(i % 2 ? a : b, &i, &nodes[i]) == DS_OK);
    }
    assert(fib_meld(a, b) == DS_OK && !fib_size(b));
    assert(fib_pop(a, &x) == DS_OK && x == 0);
    for (int i = 1; i < 10000; i += 3) {
        keys[i] = -i;
        assert(fib_decrease(a, nodes[i], &keys[i]) == DS_OK);
    }
    for (int i = 2; i < 10000; i += 7) {
        assert(fib_remove(a, nodes[i]) == DS_OK);
        keys[i] = 0;
    }
    qsort(keys, 10000, sizeof(int), compare);
    for (int i = 0; i < 10000; i++) {
        if (keys[i]) {
            assert(fib_peek(a, &x) == DS_OK && x == keys[i]);
            assert(fib_pop(a, &x) == DS_OK && x == keys[i]);
        }
    }
    assert(fib_pop(a, NULL) == DS_EMPTY);
    fib_destroy(a);
    fib_destroy(b);
    return 0;
}

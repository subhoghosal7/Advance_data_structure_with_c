/** @file test_binomial.c
 * Regression tests for 20_binomial. See modules/20_binomial/README.md for invariants and
 * costs.
 */
#include "binomial.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    Binomial *a = binomial_create(sizeof(int), compare),
             *b = binomial_create(sizeof(int), compare);
    assert(a && b);
    int v[10000], x;
    for (int i = 0; i < 10000; i++) {
        v[i] = i * 31 % 907;
        assert(binomial_push(i % 2 ? a : b, &v[i]) == DS_OK);
    }
    assert(binomial_meld(a, b) == DS_OK && !binomial_size(b));
    qsort(v, 10000, sizeof(int), compare);
    for (int i = 0; i < 10000; i++) {
        assert(binomial_peek(a, &x) == DS_OK && x == v[i]);
        assert(binomial_pop(a, &x) == DS_OK && x == v[i]);
    }
    assert(binomial_pop(a, NULL) == DS_EMPTY);
    binomial_destroy(a);
    binomial_destroy(b);
    return 0;
}

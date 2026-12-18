/** @file test_dsu.c
 * Regression tests for 12_dsu. See modules/12_dsu/README.md for invariants and costs.
 */
#include "dsu.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    Dsu *d = dsu_create(10000);
    assert(d);
    for (size_t i = 1; i < 10000; i++) {
        assert(dsu_union(d, i, i - 1) == DS_OK);
    }
    size_t x, y;
    assert(dsu_find(d, 0, &x) == DS_OK);
    for (size_t i = 0; i < 10000; i++) {
        assert(dsu_find(d, i, &y) == DS_OK && x == y);
    }
    assert(dsu_union(d, 1, 3) == DS_DUPLICATE && dsu_count(d) == 1);
    assert(dsu_find(d, 10000, &x) == DS_RANGE);
    dsu_destroy(d);
    return 0;
}

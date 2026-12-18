/** @file test_direct.c
 * Regression tests for 22_direct. See modules/22_direct/README.md for invariants and costs.
 */
#include "direct.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    Direct *d = direct_create(100, sizeof(int));
    assert(d);
    int x;
    for (size_t i = 0; i < 10000; i++) {
        int v = (int)i;
        assert(direct_put(d, i % 100, &v) == DS_OK);
        assert(direct_get(d, i % 100, &x) == DS_OK && x == v);
    }
    assert(direct_remove(d, 0) == DS_OK && direct_get(d, 0, &x) == DS_MISSING);
    assert(direct_get(d, 100, &x) == DS_RANGE);
    direct_destroy(d);
    return 0;
}

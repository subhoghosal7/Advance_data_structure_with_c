/** @file test_perfect.c
 * Regression tests for 30_perfect. See modules/30_perfect/README.md for invariants and
 * costs.
 */
#include "perfect.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    uint16_t keys[10000];
    for (unsigned i = 0; i < 10000; i++) {
        keys[i] = (uint16_t)(6 * i);
    }
    Perfect *t = perfect_create(keys, 10000);
    assert(t);
    for (unsigned i = 0; i < 65536; i++) {
        assert(perfect_contains(t, (uint16_t)i) == (i % 6 == 0 && i < 60000));
    }
    perfect_destroy(t);
    uint16_t duplicates[] = {0, 0};
    assert(!perfect_create(duplicates, 2));
    return 0;
}

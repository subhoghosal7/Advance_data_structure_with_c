/** @file test_linkedsets.c
 * Regression tests for 24_linkedsets. See modules/24_linkedsets/README.md for invariants
 * and costs.
 */
#include "linkedsets.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    LinkedSets *s = linkedsets_create(1024);
    assert(s);
    for (size_t width = 1; width < 1024; width *= 2) {
        for (size_t i = 0; i < 1024; i += width * 2) {
            assert(linkedsets_union(s, i, i + width) == DS_OK);
        }
    }
    size_t x;
    for (size_t i = 0; i < 1024; i++) {
        assert(linkedsets_find(s, i, &x) == DS_OK && x == 0);
    }
    assert(linkedsets_union(s, 5, 6) == DS_DUPLICATE);
    linkedsets_destroy(s);
    return 0;
}

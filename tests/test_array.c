/** @file test_array.c
 * Regression tests for 04_array. See modules/04_array/README.md for invariants and costs.
 */
#include "array.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>

int main(void) {
    Array *a = array_create(sizeof(int));
    assert(a);
    int x;
    assert(array_reserve(a, SIZE_MAX) == DS_NOMEM);
    for (int i = 0; i < 10000; i++) {
        assert(array_push(a, &i) == DS_OK);
        if (i % 2 == 0) {
            assert(array_shift(a, &x) == DS_OK && x == i / 2);
        }
    }
    x = -1;
    assert(array_insert(a, 24, &x) == DS_OK);
    assert(array_remove(a, 24, &x) == DS_OK && x == -1);
    for (int i = 9999; i >= 5000; i--) {
        assert(array_pop(a, &x) == DS_OK && x == i);
    }
    assert(array_pop(a, &x) == DS_EMPTY);
    assert(array_get(a, 0, &x) == DS_RANGE);
    array_destroy(a);
    return 0;
}

/** @file test_segment.c
 * Regression tests for 27_segment. See modules/27_segment/README.md for invariants and
 * costs.
 */
#include "segment.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    Segment *t = segment_create(127);
    assert(t);
    int32_t model[127] = {0};
    int64_t actual;
    for (int i = 0; i < 10000; i++) {
        size_t k = (size_t)i * 31 % 127;
        model[k] = i % 2 ? INT32_MAX : INT32_MIN;
        assert(segment_set(t, k, model[k]) == DS_OK);
        size_t end = k + (size_t)i % (128 - k);
        int64_t expected = 0;
        for (size_t j = k; j < end; j++) {
            expected += model[j];
        }
        assert(segment_sum(t, k, end, &actual) == DS_OK && actual == expected);
    }
    assert(segment_sum(t, 0, 128, &actual) == DS_RANGE);
    segment_destroy(t);
    return 0;
}

/** @file segment.c
 * Runnable example for 27_segment. See modules/27_segment/README.md for invariants and
 * costs.
 */
#include "segment.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

#include <inttypes.h>

int main(void) {
    Segment *t = segment_create(5);
    CHECK(t);
    for (int i = 0; i < 5; i++) {
        CHECK(segment_set(t, (size_t)i, i + 1) == DS_OK);
    }
    int64_t sum;
    CHECK(segment_sum(t, 1, 4, &sum) == DS_OK);
    printf("Sum over [1,4) is %" PRId64 "\n", sum);
    segment_destroy(t);
    return 0;
}

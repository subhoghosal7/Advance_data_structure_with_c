/** @file interval.c
 * Runnable example for 18_interval. See modules/18_interval/README.md for invariants and
 * costs.
 */
#include "interval.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    IntervalTree *t = interval_create();
    CHECK(t);
    Interval result;
    CHECK(interval_insert(t, (Interval){4, 8}) == DS_OK);
    CHECK(interval_insert(t, (Interval){12, 14}) == DS_OK);
    CHECK(interval_overlap(t, (Interval){8, 9}, &result) == DS_OK);
    printf("[8,9] overlaps [%d,%d]\n", result.low, result.high);
    interval_destroy(t);
    return 0;
}

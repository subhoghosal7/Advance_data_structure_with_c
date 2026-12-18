/** @file test_range.c
 * Regression tests for 19_range. See modules/19_range/README.md for invariants and costs.
 */
#include "range.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    Point p[300];
    for (int i = 0; i < 300; i++) {
        p[i] = (Point){i % 13 - 5, i % 17 - 9};
    }
    RangeTree *t = range_create(p, 300);
    assert(t);
    for (int i = 0; i < 10000; i++) {
        int x = i % 25 - 12, y = i / 25 % 25 - 12, w = i / 625;
        size_t count = 0;
        for (int j = 0; j < 300; j++) {
            if (p[j].x >= x && p[j].x <= x + w && p[j].y >= y && p[j].y <= y + w) {
                count++;
            }
        }
        assert(range_query(t, (Point){x, y}, (Point){x + w, y + w}, NULL, NULL) == count);
    }
    range_destroy(t);
    return 0;
}

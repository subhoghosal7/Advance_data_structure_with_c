/** @file test_interval.c
 * Regression tests for 18_interval. See modules/18_interval/README.md for invariants and
 * costs.
 */
#include "interval.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    IntervalTree *t = interval_create();
    assert(t);
    Interval keys[256], out;
    bool active[256] = {0};
    for (int i = 0; i < 256; i++) {
        keys[i] = (Interval){i / 2 - 90, i / 2 - 90 + i % 2 * 4};
    }
    uint32_t seed = 19;
    for (int i = 0; i < 10000; i++) {
        seed = seed * 1664525u + 1013904223u;
        int k = (int)(seed >> 24);
        if (active[k]) {
            assert(interval_remove(t, keys[k]) == DS_OK);
        } else {
            assert(interval_insert(t, keys[k]) == DS_OK);
        }
        active[k] = !active[k];
        assert(interval_valid(t));
        int low = (int)(seed % 180) - 120;
        Interval q = {low, low + 1};
        bool found = false;
        for (int j = 0; j < 256; j++) {
            if (active[j] && keys[j].low <= q.high && keys[j].high >= q.low) {
                found = true;
            }
        }
        assert(interval_overlap(t, q, &out) == (found ? DS_OK : DS_MISSING));
        if (found) {
            assert(out.low <= q.high && out.high >= q.low);
        }
    }
    assert(interval_insert(t, (Interval){4, 3}) == DS_RANGE);
    interval_destroy(t);
    return 0;
}

/** @file test_probe.c
 * Regression tests for 23_probe. See modules/23_probe/README.md for invariants and costs.
 */
#include "probe.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    Probe *p = probe_create(5, sizeof(int));
    assert(p);
    int x = 0;
    for (size_t i = 0; i < 5; i++) {
        assert(probe_put(p, i * 5, &x) == DS_OK);
    }
    assert(probe_put(p, 1, &x) == DS_RANGE);
    assert(probe_remove(p, 0) == DS_OK);
    x = 8;
    assert(probe_put(p, 20, &x) == DS_OK && probe_get(p, 20, &x) == DS_OK && x == 8);
    assert(probe_remove(p, 20) == DS_OK && probe_get(p, 20, &x) == DS_MISSING);
    assert(probe_put(p, 1, &x) == DS_OK);
    probe_destroy(p);
    return 0;
}

/** @file test_veb.c
 * Regression tests for 21_veb. See modules/21_veb/README.md for invariants and costs.
 */
#include "veb.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    for (unsigned bits = 1; bits <= 10; bits++) {
        Veb *t = veb_create(bits);
        assert(t);
        bool present[1024] = {0};
        unsigned n = 1u << bits, seed = 61;
        for (int step = 0; step < 10000; step++) {
            seed = 1664525u * seed + 1013904223u;
            unsigned k = (seed >> 8) % n, x;
            assert(veb_contains(t, k) == present[k]);
            if (present[k]) {
                assert(veb_remove(t, k) == DS_OK);
            } else {
                assert(veb_insert(t, k) == DS_OK);
            }
            present[k] = !present[k];
            unsigned q = (seed >> 18) % n, j = q + 1;
            while (j < n && !present[j]) {
                j++;
            }
            assert(veb_successor(t, q, &x) == (j < n ? DS_OK : DS_MISSING));
            if (j < n) {
                assert(j == x);
            }
            j = q;
            while (j && !present[j - 1]) {
                j--;
            }
            assert(veb_predecessor(t, q, &x) == (j ? DS_OK : DS_MISSING));
            if (j) {
                assert(x == j - 1);
            }
        }
        veb_destroy(t);
    }
    return 0;
}

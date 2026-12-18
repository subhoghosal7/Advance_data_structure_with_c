/** @file fenwick.c
 * Runnable example for 26_fenwick. See modules/26_fenwick/README.md for invariants and
 * costs.
 */
#include "fenwick.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

#include <inttypes.h>

int main(void) {
    Fenwick *t = fenwick_create(5);
    CHECK(t);
    for (int i = 0; i < 5; i++) {
        CHECK(fenwick_set(t, (size_t)i, i + 1) == DS_OK);
    }
    int64_t sum;
    CHECK(fenwick_sum(t, 1, 4, &sum) == DS_OK);
    printf("Sum over [1,4) is %" PRId64 "\n", sum);
    fenwick_destroy(t);
    return 0;
}

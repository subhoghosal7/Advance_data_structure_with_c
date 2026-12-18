/** @file dsu.c
 * Runnable example for 12_dsu. See modules/12_dsu/README.md for invariants and costs.
 */
#include "dsu.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    Dsu *d = dsu_create(5);
    CHECK(d);
    CHECK(dsu_union(d, 0, 1) == DS_OK);
    CHECK(dsu_union(d, 1, 2) == DS_OK);
    printf("Five students after two merges form %zu groups.\n", dsu_count(d));
    dsu_destroy(d);
    return 0;
}

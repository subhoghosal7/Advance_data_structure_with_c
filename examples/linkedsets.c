/** @file linkedsets.c
 * Runnable example for 24_linkedsets. See modules/24_linkedsets/README.md for invariants
 * and costs.
 */
#include "linkedsets.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    LinkedSets *s = linkedsets_create(5);
    CHECK(s);
    size_t x;
    CHECK(linkedsets_union(s, 1, 2) == DS_OK && linkedsets_union(s, 3, 2) == DS_OK);
    CHECK(linkedsets_find(s, 3, &x) == DS_OK);
    printf("Representative of 3 is %zu\n", x);
    linkedsets_destroy(s);
    return 0;
}

/** @file veb.c
 * Runnable example for 21_veb. See modules/21_veb/README.md for invariants and costs.
 */
#include "veb.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    Veb *t = veb_create(4);
    CHECK(t);
    CHECK(veb_insert(t, 3) == DS_OK && veb_insert(t, 12) == DS_OK);
    unsigned a, b;
    CHECK(veb_predecessor(t, 8, &a) == DS_OK && veb_successor(t, 8, &b) == DS_OK);
    printf("Neighbors of 8 are %u and %u\n", a, b);
    veb_destroy(t);
    return 0;
}

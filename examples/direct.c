/** @file direct.c
 * Runnable example for 22_direct. See modules/22_direct/README.md for invariants and costs.
 */
#include "direct.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    Direct *d = direct_create(50, sizeof(double));
    CHECK(d);
    double score = 87.5, result;
    CHECK(direct_put(d, 12, &score) == DS_OK && direct_get(d, 12, &result) == DS_OK);
    printf("Student 12 scored %.1f\n", result);
    direct_destroy(d);
    return 0;
}

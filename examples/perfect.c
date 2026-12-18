/** @file perfect.c
 * Runnable example for 30_perfect. See modules/30_perfect/README.md for invariants and
 * costs.
 */
#include "perfect.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    uint16_t ids[] = {1, 11, 21, 31, 41};
    Perfect *t = perfect_create(ids, 5);
    CHECK(t);
    printf("ID 21 present %s\n", perfect_contains(t, 21) ? "yes" : "no");
    perfect_destroy(t);
    return 0;
}

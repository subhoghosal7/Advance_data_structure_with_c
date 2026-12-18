/** @file binomial.c
 * Runnable example for 20_binomial. See modules/20_binomial/README.md for invariants and
 * costs.
 */
#include "binomial.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    Binomial *a = binomial_create(sizeof(int), compare),
             *b = binomial_create(sizeof(int), compare);
    CHECK(a && b);
    for (int i = 7; i > 0; i--) {
        CHECK(binomial_push(i % 2 ? a : b, &i) == DS_OK);
    }
    CHECK(binomial_meld(a, b) == DS_OK);
    printf("Merged priorities");
    int x;
    while (binomial_pop(a, &x) == DS_OK) {
        printf(" %d", x);
    }
    puts("");
    binomial_destroy(a);
    binomial_destroy(b);
    return 0;
}

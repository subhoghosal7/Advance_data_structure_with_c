/** @file fib.c
 * Runnable example for 15_fib. See modules/15_fib/README.md for invariants and costs.
 */
#include "fib.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    Fib *a = fib_create(sizeof(int), compare), *b = fib_create(sizeof(int), compare);
    CHECK(a && b);
    int x = 7;
    FibNode *job;
    CHECK(fib_insert(a, &x, NULL) == DS_OK);
    x = 14;
    CHECK(fib_insert(b, &x, &job) == DS_OK);
    CHECK(fib_meld(a, b) == DS_OK);
    x = 2;
    CHECK(fib_decrease(a, job, &x) == DS_OK);
    printf("Merged queues after priority change");
    while (fib_pop(a, &x) == DS_OK) {
        printf(" %d", x);
    }
    puts("");
    fib_destroy(a);
    fib_destroy(b);
    return 0;
}

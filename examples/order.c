/** @file order.c
 * Runnable example for 17_order. See modules/17_order/README.md for invariants and costs.
 */
#include "order.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    RBTree *t = rb_create(sizeof(int), compare);
    CHECK(t);
    int keys[] = {6, 3, 7, 1, 4}, x;
    for (int i = 0; i < 5; i++) {
        CHECK(rb_insert(t, &keys[i]) == DS_OK);
    }
    CHECK(order_select(t, 3, &x) == DS_OK);
    printf("Median key %d\n", x);
    rb_destroy(t);
    return 0;
}

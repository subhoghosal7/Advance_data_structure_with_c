/** @file rbtree.c
 * Runnable example for 13_rbtree. See modules/13_rbtree/README.md for invariants and costs.
 */
#include "rbtree.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static void show(const void *key, void *ctx) {
    (void)ctx;
    printf(" %d", *(const int *)key);
}

int main(void) {
    RBTree *t = rb_create(sizeof(int), compare);
    CHECK(t);
    int keys[] = {6, 4, 8, 1, 7, 2, 5, 3, 9};
    for (int i = 0; i < 9; i++) {
        CHECK(rb_insert(t, &keys[i]) == DS_OK);
    }
    CHECK(rb_remove(t, &keys[0]) == DS_OK);
    CHECK(rb_valid(t));
    printf("RBTree after deleting 6");
    rb_each(t, show, NULL);
    puts("");
    rb_destroy(t);
    return 0;
}

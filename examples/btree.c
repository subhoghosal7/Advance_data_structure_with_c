/** @file btree.c
 * Runnable example for 14_btree. See modules/14_btree/README.md for invariants and costs.
 */
#include "btree.h"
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
    BTree *t = bt_create(sizeof(int), compare);
    CHECK(t);
    int keys[] = {6, 4, 8, 1, 7, 2, 5, 3, 9};
    for (int i = 0; i < 9; i++) {
        CHECK(bt_insert(t, &keys[i]) == DS_OK);
    }
    CHECK(bt_remove(t, &keys[0]) == DS_OK);
    CHECK(bt_valid(t));
    printf("BTree after deleting 6");
    bt_each(t, show, NULL);
    puts("");
    bt_destroy(t);
    return 0;
}

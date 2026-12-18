/** @file bst.c
 * Runnable example for 08_bst. See modules/08_bst/README.md for invariants and costs.
 */
#include "bst.h"
#include "check.h"
#include <stdio.h>

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static void print_value(const void *v, void *ctx) {
    (void)ctx;
    printf(" %d", *(const int *)v);
}

int main(void) {

    Tree *t = bst_create(sizeof(int), compare);
    CHECK(t);
    for (int i = 1; i <= 7; i++) {
        CHECK(tree_insert(t, &i) == DS_OK);
    }
    printf("BST height %zu\nLevel order", tree_height(t));
    CHECK(tree_level_order(t, print_value, NULL) == DS_OK);
    printf("\nSorted     ");
    CHECK(tree_inorder(t, print_value, NULL) == DS_OK);
    puts("");
    tree_destroy(t);
    return 0;
}

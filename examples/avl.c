/** @file avl.c
 * Runnable example for 09_avl. See modules/09_avl/README.md for invariants and costs.
 */
#include "avl.h"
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

    Tree *t = avl_create(sizeof(int), compare);
    CHECK(t);
    for (int i = 1; i <= 7; i++) {
        CHECK(tree_insert(t, &i) == DS_OK);
    }
    printf("AVL height %zu\nLevel order", tree_height(t));
    CHECK(tree_level_order(t, print_value, NULL) == DS_OK);
    printf("\nSorted     ");
    CHECK(tree_inorder(t, print_value, NULL) == DS_OK);
    puts("");
    tree_destroy(t);
    return 0;
}

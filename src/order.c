/** @file order.c
 * Implementation for 17_order. See modules/17_order/README.md for invariants and costs.
 */
#include "order.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "rb_internal.h"

DsStatus order_select(const RBTree *t, size_t rank, void *out) {
    if (!t || !out) {
        return DS_INVALID;
    }
    if (!rank || rank > t->count) {
        return DS_RANGE;
    }
    Node *node = t->root;
    while (node) {
        size_t pivot = 1 + rb_nodes(node->left);
        if (rank == pivot) {
            memcpy(out, node->key, t->width);
            return DS_OK;
        }
        if (rank < pivot) {
            node = node->left;
        } else {
            rank -= pivot;
            node = node->right;
        }
    }
    return DS_MISSING;
}

DsStatus order_rank(const RBTree *t, const void *key, size_t *rank) {
    if (!t || !key || !rank) {
        return DS_INVALID;
    }
    size_t skipped = 0;
    for (Node *node = t->root; node;) {
        int cmp = t->compare(key, node->key);
        if (cmp < 0) {
            node = node->left;
        } else {
            skipped += 1 + rb_nodes(node->left);
            if (!cmp) {
                *rank = skipped;
                return DS_OK;
            }
            node = node->right;
        }
    }
    return DS_MISSING;
}

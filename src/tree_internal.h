/** @file tree_internal.h
 * Private balancing interface for 08_bst. See modules/08_bst/README.md for invariants and
 * costs.
 */
#ifndef TREE_INTERNAL_H
#define TREE_INTERNAL_H
#include "bst.h"

typedef struct Node {
    void *value;
    struct Node *left, *right;
    size_t height;
} Node;

typedef Node *(*Balance)(Node *node);
Tree *tree_with_policy(size_t width, DsCompare compare, Balance balance);
size_t node_height(const Node *node);
void refresh(Node *node);
#endif

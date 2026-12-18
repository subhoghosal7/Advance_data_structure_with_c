/** @file avl.c
 * Implementation for 09_avl. See modules/09_avl/README.md for invariants and costs.
 */
#include "avl.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "tree_internal.h"

// Refresh the demoted node first because its height affects the promoted node.
static Node *right_rotate(Node *root) {
    Node *pivot = root->left;
    root->left = pivot->right;
    pivot->right = root;
    refresh(root);
    refresh(pivot);
    return pivot;
}

static Node *left_rotate(Node *root) {
    Node *pivot = root->right;
    root->right = pivot->left;
    pivot->left = root;
    refresh(root);
    refresh(pivot);
    return pivot;
}

static Node *balance(Node *n) {
    size_t left = node_height(n->left), right = node_height(n->right);
    if (left > right + 1) {
        if (node_height(n->left->right) > node_height(n->left->left)) {
            n->left = left_rotate(n->left);
        }
        return right_rotate(n);
    }
    if (right > left + 1) {
        if (node_height(n->right->left) > node_height(n->right->right)) {
            n->right = right_rotate(n->right);
        }
        return left_rotate(n);
    }
    return n;
}

Tree *avl_create(size_t width, DsCompare compare) {
    return tree_with_policy(width, compare, balance);
}

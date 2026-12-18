#ifndef RB_INTERNAL_H
#define RB_INTERNAL_H
#include "rbtree.h"

// Shared only with order statistics and interval queries.
typedef struct Node {
    void *key;
    struct Node *left, *right;
    bool red;
    size_t size;
    int maximum;
    int (*endpoint)(const void *key);
} Node;

struct RBTree {
    Node *root;
    size_t width, count;
    DsCompare compare;
    int (*endpoint)(const void *key);
};

static inline size_t rb_nodes(const Node *n) {
    return n ? n->size : 0;
}
#endif

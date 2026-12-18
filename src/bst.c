/** @file bst.c
 * Implementation for 08_bst. See modules/08_bst/README.md for invariants and costs.
 */
#include "bst.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"
#include "stack.h"
#include "tree_internal.h"

struct Tree {
    Node *root;
    size_t width, count;
    DsCompare compare;
    Balance balance;
};

Tree *tree_with_policy(size_t width, DsCompare compare, Balance balance) {
    if (!width || !compare) {
        return NULL;
    }
    Tree *t = malloc(sizeof *t);
    if (t) {
        *t = (Tree){NULL, width, 0, compare, balance};
    }
    return t;
}

Tree *bst_create(size_t width, DsCompare compare) {
    return tree_with_policy(width, compare, NULL);
}

size_t tree_size(const Tree *t) {
    return t ? t->count : 0;
}

size_t node_height(const Node *n) {
    return n ? n->height : 0;
}

size_t tree_height(const Tree *t) {
    return t ? node_height(t->root) : 0;
}

void refresh(Node *n) {
    size_t l = node_height(n->left), r = node_height(n->right);
    n->height = 1 + (l > r ? l : r);
}

static void repair(Tree *t, Node **link) {
    refresh(*link);
    if (t->balance) {
        *link = t->balance(*link);
    }
}

static DsStatus insert(Tree *t, Node **link, const void *value) {
    Node *n = *link;
    if (!n) {
        n = malloc(sizeof *n);
        if (!n) {
            return DS_NOMEM;
        }
        *n = (Node){.value = malloc(t->width), .height = 1};
        if (!n->value) {
            free(n);
            return DS_NOMEM;
        }
        memcpy(n->value, value, t->width);
        *link = n;
        t->count++;
        return DS_OK;
    }
    int order = t->compare(value, n->value);
    if (!order) {
        return DS_DUPLICATE;
    }
    DsStatus s = insert(t, order < 0 ? &n->left : &n->right, value);
    if (s == DS_OK) {
        repair(t, link);
    }
    return s;
}

DsStatus tree_insert(Tree *t, const void *value) {
    if (!t || !value) {
        return DS_INVALID;
    }
    return insert(t, &t->root, value);
}

static DsStatus erase(Tree *t, Node **link, const void *key) {
    Node *n = *link;
    if (!n) {
        return DS_MISSING;
    }
    int order = t->compare(key, n->value);
    DsStatus s;
    if (order) {
        s = erase(t, order < 0 ? &n->left : &n->right, key);
    } else if (n->left && n->right) {
        // Replace the target by its in-order successor, which has no left child.
        Node *next = n->right;
        while (next->left) {
            next = next->left;
        }
        memcpy(n->value, next->value, t->width);
        s = erase(t, &n->right, n->value);
    } else {
        *link = n->left ? n->left : n->right;
        free(n->value);
        free(n);
        t->count--;
        return DS_OK;
    }
    if (s == DS_OK) {
        repair(t, link);
    }
    return s;
}

DsStatus tree_remove(Tree *t, const void *key) {
    if (!t || !key) {
        return DS_INVALID;
    }
    return erase(t, &t->root, key);
}

DsStatus tree_find(const Tree *t, const void *key, void *out) {
    if (!t || !key || !out) {
        return DS_INVALID;
    }
    Node *n = t->root;
    while (n) {
        int order = t->compare(key, n->value);
        if (!order) {
            memcpy(out, n->value, t->width);
            return DS_OK;
        }
        n = order < 0 ? n->left : n->right;
    }
    return DS_MISSING;
}

DsStatus tree_inorder(const Tree *t, DsVisit visit, void *context) {
    if (!t || !visit) {
        return DS_INVALID;
    }
    Stack *path = stack_create(sizeof(Node *), DS_ARRAY);
    if (!path) {
        return DS_NOMEM;
    }
    Node *n = t->root;
    DsStatus s = DS_OK;
    while (n || stack_size(path)) {
        if (n) {
            s = stack_push(path, &n);
            if (s != DS_OK) {
                break;
            }
            n = n->left;
        } else {
            stack_pop(path, &n);
            visit(n->value, context);
            n = n->right;
        }
    }
    stack_destroy(path);
    return s;
}

DsStatus tree_level_order(const Tree *t, DsVisit visit, void *context) {
    if (!t || !visit) {
        return DS_INVALID;
    }
    Queue *q = queue_create(sizeof(Node *), DS_LIST);
    if (!q) {
        return DS_NOMEM;
    }
    DsStatus s = t->root ? queue_enqueue(q, &t->root) : DS_OK;
    Node *n;
    while (s == DS_OK && queue_dequeue(q, &n) == DS_OK) {
        visit(n->value, context);
        if (n->left) {
            s = queue_enqueue(q, &n->left);
        }
        if (s == DS_OK && n->right) {
            s = queue_enqueue(q, &n->right);
        }
    }
    queue_destroy(q);
    return s;
}

static bool valid(const Tree *t, const Node *n, const void *lo, const void *hi,
                  size_t *count) {
    if (!n) {
        return true;
    }
    (*count)++;
    if ((lo && t->compare(n->value, lo) <= 0) || (hi && t->compare(n->value, hi) >= 0)) {
        return false;
    }
    size_t l = node_height(n->left), r = node_height(n->right);
    if (n->height != 1 + (l > r ? l : r)) {
        return false;
    }
    if (t->balance && (l > r + 1 || r > l + 1)) {
        return false;
    }
    return valid(t, n->left, lo, n->value, count) &&
           valid(t, n->right, n->value, hi, count);
}

bool tree_valid(const Tree *t) {
    size_t count = 0;
    return t && valid(t, t->root, NULL, NULL, &count) && count == t->count;
}

static void clear(Node *n) {
    if (!n) {
        return;
    }
    clear(n->left);
    clear(n->right);
    free(n->value);
    free(n);
}

void tree_destroy(Tree *t) {
    if (t) {
        clear(t->root);
    }
    free(t);
}

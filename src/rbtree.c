/** @file rbtree.c
 * Implementation for 13_rbtree. See modules/13_rbtree/README.md for invariants and costs.
 */
#include "rbtree.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "rb_internal.h"

// Compute both summaries from children in constant time, including after rotations.
static int maximum(const Node *n) {
    int value = n->endpoint ? n->endpoint(n->key) : 0;
    if (n->left && n->left->maximum > value) {
        value = n->left->maximum;
    }
    if (n->right && n->right->maximum > value) {
        value = n->right->maximum;
    }
    return value;
}

static void refresh(Node *n) {
    n->size = 1 + rb_nodes(n->left) + rb_nodes(n->right);
    n->maximum = maximum(n);
}

RBTree *rb_create(size_t width, DsCompare compare) {
    if (!width || !compare) {
        return NULL;
    }
    RBTree *t = malloc(sizeof *t);
    if (t) {
        *t = (RBTree){NULL, width, 0, compare, NULL};
    }
    return t;
}

size_t rb_size(const RBTree *t) {
    return t ? t->count : 0;
}

static Node *lookup(const RBTree *t, const void *key) {
    Node *n = t->root;
    while (n) {
        int c = t->compare(key, n->key);
        if (!c) {
            return n;
        }
        n = c < 0 ? n->left : n->right;
    }
    return NULL;
}

DsStatus rb_find(const RBTree *t, const void *key, void *out) {
    if (!t || !key || !out) {
        return DS_INVALID;
    }
    Node *n = lookup(t, key);
    if (!n) {
        return DS_MISSING;
    }
    memcpy(out, n->key, t->width);
    return DS_OK;
}

static bool red(Node *n) {
    return n && n->red;
}

static Node *left(Node *n) {
    Node *r = n->right;
    n->right = r->left;
    r->left = n;
    r->red = n->red;
    n->red = true;
    refresh(n);
    refresh(r);
    return r;
}

static Node *right(Node *n) {
    Node *l = n->left;
    n->left = l->right;
    l->right = n;
    l->red = n->red;
    n->red = true;
    refresh(n);
    refresh(l);
    return l;
}

static void flip(Node *n) {
    n->red = !n->red;
    n->left->red = !n->left->red;
    n->right->red = !n->right->red;
}

// Lean red links left, remove consecutive red links, then split a four-node.
static Node *fix(Node *n) {
    if (red(n->right) && !red(n->left)) {
        n = left(n);
    }
    if (red(n->left) && red(n->left->left)) {
        n = right(n);
    }
    if (red(n->left) && red(n->right)) {
        flip(n);
    }
    refresh(n);
    return n;
}

static Node *put(Node *n, Node *item, DsCompare compare) {
    if (!n) {
        return item;
    }
    if (compare(item->key, n->key) < 0) {
        n->left = put(n->left, item, compare);
    } else {
        n->right = put(n->right, item, compare);
    }
    return fix(n);
}

DsStatus rb_insert(RBTree *t, const void *key) {
    if (!t || !key) {
        return DS_INVALID;
    }
    if (lookup(t, key)) {
        return DS_DUPLICATE;
    }
    Node *item = malloc(sizeof *item);
    if (!item) {
        return DS_NOMEM;
    }
    *item = (Node){.key = malloc(t->width), .red = true};
    if (!item->key) {
        free(item);
        return DS_NOMEM;
    }
    memcpy(item->key, key, t->width);
    item->endpoint = t->endpoint;
    refresh(item);
    t->root = put(t->root, item, t->compare);
    t->root->red = false;
    t->count++;
    return DS_OK;
}

// Before descending, borrow a red link or merge with a sibling.
static Node *move_left(Node *n) {
    flip(n);
    if (red(n->right->left)) {
        n->right = right(n->right);
        n = left(n);
        flip(n);
    }
    return n;
}

static Node *move_right(Node *n) {
    flip(n);
    if (red(n->left->left)) {
        n = right(n);
        flip(n);
    }
    return n;
}

static void release(Node *n) {
    free(n->key);
    free(n);
}

static Node *erase(Node *n, const void *key, RBTree *t) {
    if (t->compare(key, n->key) < 0) {
        if (!red(n->left) && !red(n->left->left)) {
            n = move_left(n);
        }
        n->left = erase(n->left, key, t);
    } else {
        if (red(n->left)) {
            n = right(n);
        }
        if (!t->compare(key, n->key) && !n->right) {
            release(n);
            return NULL;
        }
        if (!red(n->right) && !red(n->right->left)) {
            n = move_right(n);
        }
        if (!t->compare(key, n->key)) {
            Node *s = n->right;
            while (s->left) {
                s = s->left;
            }
            memcpy(n->key, s->key, t->width);
            key = n->key;
        }
        n->right = erase(n->right, key, t);
    }
    return fix(n);
}

DsStatus rb_remove(RBTree *t, const void *key) {
    if (!t || !key) {
        return DS_INVALID;
    }
    if (!lookup(t, key)) {
        return DS_MISSING;
    }
    if (!red(t->root->left) && !red(t->root->right)) {
        t->root->red = true;
    }
    t->root = erase(t->root, key, t);
    if (t->root) {
        t->root->red = false;
    }
    t->count--;
    return DS_OK;
}

static int check(Node *n, DsCompare compare, const void *lo, const void *hi,
                 size_t *count) {
    if (!n) {
        return 1;
    }
    (*count)++;
    if (n->size != 1 + rb_nodes(n->left) + rb_nodes(n->right) || n->maximum != maximum(n)) {
        return -1;
    }
    if (red(n->right) || (n->red && red(n->left)) || (lo && compare(n->key, lo) <= 0) ||
        (hi && compare(n->key, hi) >= 0)) {
        return -1;
    }
    int l = check(n->left, compare, lo, n->key, count),
        r = check(n->right, compare, n->key, hi, count);
    return l < 0 || l != r ? -1 : l + !n->red;
}

bool rb_valid(const RBTree *t) {
    size_t count = 0;
    return t && !red(t->root) && check(t->root, t->compare, NULL, NULL, &count) > 0 &&
           count == t->count;
}

static void walk(Node *n, DsVisit visit, void *ctx) {
    if (!n) {
        return;
    }
    walk(n->left, visit, ctx);
    visit(n->key, ctx);
    walk(n->right, visit, ctx);
}

void rb_each(const RBTree *t, DsVisit visit, void *ctx) {
    if (t && visit) {
        walk(t->root, visit, ctx);
    }
}

static void clear(Node *n) {
    if (n) {
        clear(n->left);
        clear(n->right);
        release(n);
    }
}

void rb_destroy(RBTree *t) {
    if (t) {
        clear(t->root);
    }
    free(t);
}

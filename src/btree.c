/** @file btree.c
 * Implementation for 14_btree. See modules/14_btree/README.md for invariants and costs.
 */
#include "btree.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Minimum degree two. Each node holds at most three keys and four children.
typedef struct Page {
    size_t n;
    void *key[3];
    struct Page *child[4];
} Page;

struct BTree {
    Page *root;
    size_t width, count;
    DsCompare compare;
};

static Page *page(void) {
    Page *p = malloc(sizeof *p);
    if (p) {
        *p = (Page){0};
    }
    return p;
}

BTree *bt_create(size_t width, DsCompare compare) {
    if (!width || !compare) {
        return NULL;
    }
    BTree *t = malloc(sizeof *t);
    if (t) {
        *t = (BTree){NULL, width, 0, compare};
    }
    return t;
}

size_t bt_size(const BTree *t) {
    return t ? t->count : 0;
}

static size_t position(Page *p, const void *key, DsCompare compare) {
    size_t i = 0;
    while (i < p->n && compare(p->key[i], key) < 0) {
        i++;
    }
    return i;
}

static void *lookup(const BTree *t, const void *key) {
    Page *p = t->root;
    while (p) {
        size_t i = position(p, key, t->compare);
        if (i < p->n && !t->compare(p->key[i], key)) {
            return p->key[i];
        }
        p = p->child[i];
    }
    return NULL;
}

DsStatus bt_find(const BTree *t, const void *key, void *out) {
    if (!t || !key || !out) {
        return DS_INVALID;
    }
    void *item = lookup(t, key);
    if (!item) {
        return DS_MISSING;
    }
    memcpy(out, item, t->width);
    return DS_OK;
}

// Insert one separator and the subtree immediately to its right.
static void open_slot(Page *p, size_t i, void *value, Page *right) {
    for (size_t j = p->n; j > i; j--) {
        p->key[j] = p->key[j - 1];
        p->child[j + 1] = p->child[j];
    }
    p->key[i] = value;
    p->child[i + 1] = right;
    p->n++;
}

static bool split(Page *p, size_t i) {
    Page *a = p->child[i], *b = page();
    if (!b) {
        return false;
    }
    b->n = 1;
    b->key[0] = a->key[2];
    b->child[0] = a->child[2];
    b->child[1] = a->child[3];
    a->n = 1;
    open_slot(p, i, a->key[1], b);
    return true;
}

DsStatus bt_insert(BTree *t, const void *key) {
    if (!t || !key) {
        return DS_INVALID;
    }
    if (lookup(t, key)) {
        return DS_DUPLICATE;
    }
    void *copy = malloc(t->width);
    if (!copy) {
        return DS_NOMEM;
    }
    memcpy(copy, key, t->width);
    if (!t->root || t->root->n == 3) {
        Page *root = page();
        if (!root) {
            free(copy);
            return DS_NOMEM;
        }
        root->child[0] = t->root;
        if (t->root && !split(root, 0)) {
            free(root);
            free(copy);
            return DS_NOMEM;
        }
        t->root = root;
    }
    // Split full children before descent so a leaf always has a free slot.
    Page *p = t->root;
    while (p->child[0]) {
        size_t i = position(p, key, t->compare);
        if (p->child[i]->n == 3) {
            if (!split(p, i)) {
                free(copy);
                return DS_NOMEM;
            }
            if (t->compare(key, p->key[i]) > 0) {
                i++;
            }
        }
        p = p->child[i];
    }
    open_slot(p, position(p, key, t->compare), copy, NULL);
    t->count++;
    return DS_OK;
}

static void close_slot(Page *p, size_t i) {
    for (size_t j = i + 1; j < p->n; j++) {
        p->key[j - 1] = p->key[j];
        p->child[j] = p->child[j + 1];
    }
    p->n--;
}

// An empty child still owns child[0]. Borrow through the parent or join siblings.
static void repair(Page *p, size_t i) {
    Page *x = p->child[i];
    if (x->n) {
        return;
    }
    if (i && p->child[i - 1]->n > 1) {
        Page *left = p->child[i - 1];
        x->child[1] = x->child[0];
        x->child[0] = left->child[left->n];
        x->key[0] = p->key[i - 1];
        x->n = 1;
        p->key[i - 1] = left->key[--left->n];
        return;
    }
    if (i < p->n && p->child[i + 1]->n > 1) {
        Page *right = p->child[i + 1];
        open_slot(x, 0, p->key[i], right->child[0]);
        p->key[i] = right->key[0];
        right->child[0] = right->child[1];
        close_slot(right, 0);
        return;
    }
    size_t j = i ? i - 1 : 0;
    Page *a = p->child[j], *b = p->child[j + 1];
    open_slot(a, a->n, p->key[j], b->child[0]);
    for (size_t k = 0; k < b->n; k++) {
        open_slot(a, a->n, b->key[k], b->child[k + 1]);
    }
    close_slot(p, j);
    free(b);
}

static void erase(Page *p, const void *key, DsCompare compare) {
    size_t i = position(p, key, compare);
    if (!p->child[0]) {
        free(p->key[i]);
        close_slot(p, i);
        return;
    }
    if (i < p->n && !compare(p->key[i], key)) {
        // Exchange with the predecessor so physical deletion happens in a leaf.
        Page *q = p->child[i];
        while (q->child[0]) {
            q = q->child[q->n];
        }
        void *old = p->key[i];
        p->key[i] = q->key[q->n - 1];
        q->key[q->n - 1] = old;
    }
    erase(p->child[i], key, compare);
    repair(p, i);
}

DsStatus bt_remove(BTree *t, const void *key) {
    if (!t || !key) {
        return DS_INVALID;
    }
    if (!lookup(t, key)) {
        return DS_MISSING;
    }
    erase(t->root, key, t->compare);
    t->count--;
    if (!t->root->n) {
        Page *old = t->root;
        t->root = old->child[0];
        free(old);
    }
    return DS_OK;
}

static bool check(Page *p, const BTree *t, const void *lo, const void *hi, size_t depth,
                  size_t *leaf, size_t *count) {
    if (!p || !p->n || p->n > 3) {
        return false;
    }
    *count += p->n;
    for (size_t i = 0; i < p->n; i++) {
        if ((lo && t->compare(lo, p->key[i]) >= 0) ||
            (hi && t->compare(p->key[i], hi) >= 0) ||
            (i && t->compare(p->key[i - 1], p->key[i]) >= 0)) {
            return false;
        }
    }
    if (!p->child[0]) {
        if (!*leaf) {
            *leaf = depth;
        }
        for (size_t i = 1; i <= p->n; i++) {
            if (p->child[i]) {
                return false;
            }
        }
        return *leaf == depth;
    }
    for (size_t i = 0; i <= p->n; i++) {
        if (!check(p->child[i], t, i ? p->key[i - 1] : lo, i == p->n ? hi : p->key[i],
                   depth + 1, leaf, count)) {
            return false;
        }
    }
    return true;
}

bool bt_valid(const BTree *t) {
    if (!t) {
        return false;
    }
    if (!t->root) {
        return !t->count;
    }
    size_t leaf = 0, count = 0;
    return check(t->root, t, NULL, NULL, 1, &leaf, &count) && count == t->count;
}

static void walk(Page *p, DsVisit visit, void *ctx) {
    if (!p) {
        return;
    }
    for (size_t i = 0; i < p->n; i++) {
        walk(p->child[i], visit, ctx);
        visit(p->key[i], ctx);
    }
    walk(p->child[p->n], visit, ctx);
}

void bt_each(const BTree *t, DsVisit visit, void *ctx) {
    if (t && visit) {
        walk(t->root, visit, ctx);
    }
}

static void clear(Page *p) {
    if (!p) {
        return;
    }
    for (size_t i = 0; i < p->n; i++) {
        clear(p->child[i]);
        free(p->key[i]);
    }
    clear(p->child[p->n]);
    free(p);
}

void bt_destroy(BTree *t) {
    if (t) {
        clear(t->root);
    }
    free(t);
}

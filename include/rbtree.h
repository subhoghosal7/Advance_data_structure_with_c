/** @file rbtree.h
 * Public interface for 13_rbtree. See modules/13_rbtree/README.md for invariants and costs.
 */
#ifndef DS_RBTREE_H
#define DS_RBTREE_H
#include "ds.h"
typedef struct RBTree RBTree;
// Ordered set. Equal keys are rejected. The validator also checks structural invariants.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
RBTree *rb_create(size_t width, DsCompare compare);

/** Return the number of stored elements in constant time. */
size_t rb_size(const RBTree *t);

/** Copy the first matching record to out or return DS_MISSING. */
DsStatus rb_find(const RBTree *t, const void *key, void *out);

/** Copy a new key. Return DS_DUPLICATE if an equal key exists. */
DsStatus rb_insert(RBTree *t, const void *key);

/** Remove the first matching record or return DS_MISSING. */
DsStatus rb_remove(RBTree *t, const void *key);

/** Check ordering and structural invariants in linear time. */
bool rb_valid(const RBTree *t);

/** Visit each borrowed value in logical order. Do not mutate during traversal. */
void rb_each(const RBTree *t, DsVisit visit, void *ctx);

/** Release owned memory. Passing NULL is safe. */
void rb_destroy(RBTree *t);
#endif

/** @file btree.h
 * Public interface for 14_btree. See modules/14_btree/README.md for invariants and costs.
 */
#ifndef DS_BTREE_H
#define DS_BTREE_H
#include "ds.h"
typedef struct BTree BTree;
// Ordered set. Equal keys are rejected. The validator also checks structural invariants.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
BTree *bt_create(size_t width, DsCompare compare);

/** Return the number of stored elements in constant time. */
size_t bt_size(const BTree *t);

/** Copy the first matching record to out or return DS_MISSING. */
DsStatus bt_find(const BTree *t, const void *key, void *out);

/** Copy a new key. Return DS_DUPLICATE if an equal key exists. */
DsStatus bt_insert(BTree *t, const void *key);

/** Remove the first matching record or return DS_MISSING. */
DsStatus bt_remove(BTree *t, const void *key);

/** Check ordering and structural invariants in linear time. */
bool bt_valid(const BTree *t);

/** Visit each borrowed value in logical order. Do not mutate during traversal. */
void bt_each(const BTree *t, DsVisit visit, void *ctx);

/** Release owned memory. Passing NULL is safe. */
void bt_destroy(BTree *t);
#endif

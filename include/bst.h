/** @file bst.h
 * Public interface for 08_bst. See modules/08_bst/README.md for invariants and costs.
 */
#ifndef DS_BST_H
#define DS_BST_H
#include "ds.h"
typedef struct Tree Tree;

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
Tree *bst_create(size_t width, DsCompare compare);

/** Release owned memory. Passing NULL is safe. */
void tree_destroy(Tree *t);

/** Return the number of stored elements in constant time. */
size_t tree_size(const Tree *t);

/** Count nodes on the longest root-to-leaf path. The empty tree has height zero. */
size_t tree_height(const Tree *t);

/** Copy a new key. Return DS_DUPLICATE if an equal key exists. */
DsStatus tree_insert(Tree *t, const void *value);

/** Remove the first matching record or return DS_MISSING. */
DsStatus tree_remove(Tree *t, const void *key);

/** Copy the first matching record to out or return DS_MISSING. */
DsStatus tree_find(const Tree *t, const void *key, void *out);

/** Visit keys in increasing order using an explicit stack. */
DsStatus tree_inorder(const Tree *t, DsVisit visit, void *context);

/** Visit each level from left to right using a queue. */
DsStatus tree_level_order(const Tree *t, DsVisit visit, void *context);

/** Check ordering and structural invariants in linear time. */
bool tree_valid(const Tree *t);
#endif

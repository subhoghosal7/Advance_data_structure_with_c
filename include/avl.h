/** @file avl.h
 * Public interface for 09_avl. See modules/09_avl/README.md for invariants and costs.
 */
#ifndef DS_AVL_H
#define DS_AVL_H
#include "bst.h"
#include "ds.h"
// The same tree_* operations maintain the AVL invariant for this constructor.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
Tree *avl_create(size_t width, DsCompare compare);
#endif

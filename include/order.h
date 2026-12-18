/** @file order.h
 * Public interface for 17_order. See modules/17_order/README.md for invariants and costs.
 */
#ifndef DS_ORDER_H
#define DS_ORDER_H
#include "ds.h"
#include "rbtree.h"
// Maintain keys with rb_insert and rb_remove. Positions are one-based.
DsStatus order_select(const RBTree *t, size_t rank, void *out);
DsStatus order_rank(const RBTree *t, const void *key, size_t *rank);
#endif

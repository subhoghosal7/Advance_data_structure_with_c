/** @file deque.h
 * Public interface for 29_deque. See modules/29_deque/README.md for invariants and costs.
 */
#ifndef DS_DEQUE_H
#define DS_DEQUE_H
#include "ds.h"
typedef struct Deque Deque;
// Both ends support constant-time insertion and removal. NULL output discards the value.
Deque *deque_create(size_t width);
void deque_destroy(Deque *q);
size_t deque_size(const Deque *q);
DsStatus deque_push_front(Deque *q, const void *value);
DsStatus deque_push_back(Deque *q, const void *value);
DsStatus deque_pop_front(Deque *q, void *value);
DsStatus deque_pop_back(Deque *q, void *value);
#endif

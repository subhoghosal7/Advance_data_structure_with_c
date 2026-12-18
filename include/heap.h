/** @file heap.h
 * Public interface for 11_heap. See modules/11_heap/README.md for invariants and costs.
 */
#ifndef DS_HEAP_H
#define DS_HEAP_H
#include "ds.h"
typedef struct Heap Heap;
// The comparator determines which item comes first.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
Heap *heap_create(size_t width, DsCompare compare);

/** Return the number of stored elements in constant time. */
size_t heap_size(const Heap *h);

/** Insert a copy and restore priority order along the ancestor path. */
DsStatus heap_push(Heap *h, const void *value);

/** Read the next item without removing it. Return DS_EMPTY on underflow. */
DsStatus heap_peek(const Heap *h, void *out);

/** Extract the highest-priority item and restore heap order. */
DsStatus heap_pop(Heap *h, void *out);

/** Release owned memory. Passing NULL is safe. */
void heap_destroy(Heap *h);
/** Use at least two children per parent. heap_create defaults to two. */
Heap *heap_create_dary(size_t width, DsCompare compare, size_t arity);
#endif

/** @file fib.h
 * Public interface for 15_fib. See modules/15_fib/README.md for invariants and costs.
 */
#ifndef DS_FIB_H
#define DS_FIB_H
#include "ds.h"
typedef struct Fib Fib;
typedef struct FibNode FibNode;
// Handles are borrowed. Pass a live handle only to its current heap.
// Meld transfers all handles to the destination and leaves the source empty.
// Removing the item or destroying its heap invalidates its handle.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
Fib *fib_create(size_t width, DsCompare compare);

/** Return the number of stored elements in constant time. */
size_t fib_size(const Fib *h);

/** Insert a copy and optionally return a borrowed handle for later updates. */
DsStatus fib_insert(Fib *h, const void *key, FibNode **handle);

/** Transfer all source items. Both heaps must use the same width and comparator. */
DsStatus fib_meld(Fib *dst, Fib *src);

/** Read the next item without removing it. Return DS_EMPTY on underflow. */
DsStatus fib_peek(const Fib *h, void *out);

/** Replace a live node’s key with an equal or smaller key, or return DS_RANGE. */
DsStatus fib_decrease(Fib *h, FibNode *x, const void *key);

/** Extract the minimum and consolidate the remaining roots by degree. */
DsStatus fib_pop(Fib *h, void *out);

/** Remove a live node from its owning heap. The handle becomes invalid. */
DsStatus fib_remove(Fib *h, FibNode *x);

/** Release owned memory. Passing NULL is safe. */
void fib_destroy(Fib *h);
#endif

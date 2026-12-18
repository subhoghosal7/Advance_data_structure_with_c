/** @file clist.h
 * Public interface for 03_clist. See modules/03_clist/README.md for invariants and costs.
 */
#ifndef DS_CLIST_H
#define DS_CLIST_H
#include "ds.h"
typedef struct CList CList;
// Values are copied by width. Destroy releases all nodes and the list itself.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
CList *clist_create(size_t width);

/** Release owned memory. Passing NULL is safe. */
void clist_destroy(CList *list);

/** Return the number of stored elements in constant time. */
size_t clist_size(const CList *list);

/** Copy a value before the current head. */
DsStatus clist_push_front(CList *list, const void *value);

/** Copy a value after the current tail. */
DsStatus clist_push_back(CList *list, const void *value);

/** Remove the head. Pass NULL to discard it. Return DS_EMPTY on underflow. */
DsStatus clist_pop_front(CList *list, void *out);

/** Remove the tail. Pass NULL to discard it. Return DS_EMPTY on underflow. */
DsStatus clist_pop_back(CList *list, void *out);

/** Copy the indexed element to out. Indices start at zero. */
DsStatus clist_get(const CList *list, size_t index, void *out);
// Match receives a borrowed element. A null output discards a removed item.

/** Copy the first matching record to out or return DS_MISSING. */
DsStatus clist_find(const CList *list, DsMatch match, const void *context, void *out);

/** Remove the first matching record or return DS_MISSING. */
DsStatus clist_remove(CList *list, DsMatch match, const void *context, void *out);

/** Visit each borrowed value in logical order. Do not mutate during traversal. */
void clist_each(const CList *list, DsVisit visit, void *context);

/** Advance both endpoints by one link without copying any records. */
DsStatus clist_rotate(CList *list);
#endif

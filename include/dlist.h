/** @file dlist.h
 * Public interface for 02_dlist. See modules/02_dlist/README.md for invariants and costs.
 */
#ifndef DS_DLIST_H
#define DS_DLIST_H
#include "ds.h"
typedef struct DList DList;
// Values are copied by width. Destroy releases all nodes and the list itself.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
DList *dlist_create(size_t width);

/** Release owned memory. Passing NULL is safe. */
void dlist_destroy(DList *list);

/** Return the number of stored elements in constant time. */
size_t dlist_size(const DList *list);

/** Copy a value before the current head. */
DsStatus dlist_push_front(DList *list, const void *value);

/** Copy a value after the current tail. */
DsStatus dlist_push_back(DList *list, const void *value);

/** Remove the head. Pass NULL to discard it. Return DS_EMPTY on underflow. */
DsStatus dlist_pop_front(DList *list, void *out);

/** Remove the tail. Pass NULL to discard it. Return DS_EMPTY on underflow. */
DsStatus dlist_pop_back(DList *list, void *out);

/** Copy the indexed element to out. Indices start at zero. */
DsStatus dlist_get(const DList *list, size_t index, void *out);
// Match receives a borrowed element. A null output discards a removed item.

/** Copy the first matching record to out or return DS_MISSING. */
DsStatus dlist_find(const DList *list, DsMatch match, const void *context, void *out);

/** Remove the first matching record or return DS_MISSING. */
DsStatus dlist_remove(DList *list, DsMatch match, const void *context, void *out);

/** Visit each borrowed value in logical order. Do not mutate during traversal. */
void dlist_each(const DList *list, DsVisit visit, void *context);

/** Visit from the tail toward the head by following previous links. */
void dlist_reverse_each(const DList *list, DsVisit visit, void *context);

#endif

/** @file slist.h
 * Public interface for 01_slist. See modules/01_slist/README.md for invariants and costs.
 */
#ifndef DS_SLIST_H
#define DS_SLIST_H
#include "ds.h"
typedef struct SList SList;
// Values are copied by width. Destroy releases all nodes and the list itself.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
SList *slist_create(size_t width);

/** Release owned memory. Passing NULL is safe. */
void slist_destroy(SList *list);

/** Return the number of stored elements in constant time. */
size_t slist_size(const SList *list);

/** Copy a value before the current head. */
DsStatus slist_push_front(SList *list, const void *value);

/** Copy a value after the current tail. */
DsStatus slist_push_back(SList *list, const void *value);

/** Remove the head. Pass NULL to discard it. Return DS_EMPTY on underflow. */
DsStatus slist_pop_front(SList *list, void *out);

/** Remove the tail. Pass NULL to discard it. Return DS_EMPTY on underflow. */
DsStatus slist_pop_back(SList *list, void *out);

/** Copy the indexed element to out. Indices start at zero. */
DsStatus slist_get(const SList *list, size_t index, void *out);
// Match receives a borrowed element. A null output discards a removed item.

/** Copy the first matching record to out or return DS_MISSING. */
DsStatus slist_find(const SList *list, DsMatch match, const void *context, void *out);

/** Remove the first matching record or return DS_MISSING. */
DsStatus slist_remove(SList *list, DsMatch match, const void *context, void *out);

/** Visit each borrowed value in logical order. Do not mutate during traversal. */
void slist_each(const SList *list, DsVisit visit, void *context);

#endif

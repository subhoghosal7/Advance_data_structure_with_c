/** @file direct.h
 * Public interface for 22_direct. See modules/22_direct/README.md for invariants and costs.
 */
#ifndef DS_DIRECT_H
#define DS_DIRECT_H
#include "ds.h"
typedef struct Direct Direct;
// Generic values with integer keys below capacity. NULL slots mark absent keys.
void direct_destroy(Direct *d);
Direct *direct_create(size_t capacity, size_t width);
DsStatus direct_put(Direct *d, size_t k, const void *value);
DsStatus direct_get(const Direct *d, size_t k, void *out);
DsStatus direct_remove(Direct *d, size_t k);
#endif

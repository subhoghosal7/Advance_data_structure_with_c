/** @file array.h
 * Public interface for 04_array. See modules/04_array/README.md for invariants and costs.
 */
#ifndef DS_ARRAY_H
#define DS_ARRAY_H
#include "ds.h"
typedef struct Array Array;

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
Array *array_create(size_t width);

/** Release owned memory. Passing NULL is safe. */
void array_destroy(Array *a);

/** Return the number of stored elements in constant time. */
size_t array_size(const Array *a);

/** Return the number of slots available before the next growth. */
size_t array_capacity(const Array *a);

/** Grow to at least capacity slots without changing the logical size. */
DsStatus array_reserve(Array *a, size_t capacity);

/** Copy the indexed element to out. Indices start at zero. */
DsStatus array_get(const Array *a, size_t index, void *out);

/** Replace an existing element by index. Return DS_RANGE for an invalid index. */
DsStatus array_set(Array *a, size_t index, const void *value);

/** Append a copy, doubling capacity when full. */
DsStatus array_push(Array *a, const void *value);

/** Remove the last item. A NULL destination discards it. */
DsStatus array_pop(Array *a, void *out);

/** Remove the first item by advancing the circular offset. */
DsStatus array_shift(Array *a, void *out);

/** Insert before index. An index equal to the size appends. */
DsStatus array_insert(Array *a, size_t index, const void *value);

/** Remove by index and close the gap. A NULL destination discards the item. */
DsStatus array_remove(Array *a, size_t index, void *out);
#endif

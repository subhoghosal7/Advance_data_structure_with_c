/** @file fenwick.h
 * Public interface for 26_fenwick. See modules/26_fenwick/README.md for invariants and
 * costs.
 */
#ifndef DS_FENWICK_H
#define DS_FENWICK_H
#include "ds.h"
#include <stdint.h>
typedef struct Fenwick Fenwick;
// Zero-initialized sequence. Set uses a zero-based index. Sum uses [begin,end).
// At most INT32_MAX signed 32-bit values keep all sums representable.
Fenwick *fenwick_create(size_t n);
void fenwick_destroy(Fenwick *t);
DsStatus fenwick_sum(const Fenwick *t, size_t begin, size_t end, int64_t *out);
DsStatus fenwick_set(Fenwick *t, size_t index, int32_t value);
#endif

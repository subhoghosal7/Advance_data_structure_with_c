/** @file segment.h
 * Public interface for 27_segment. See modules/27_segment/README.md for invariants and
 * costs.
 */
#ifndef DS_SEGMENT_H
#define DS_SEGMENT_H
#include "ds.h"
#include <stdint.h>
typedef struct Segment Segment;
// Zero-initialized sequence. Set uses a zero-based index. Sum uses [begin,end).
// At most INT32_MAX signed 32-bit values keep all sums representable.
Segment *segment_create(size_t n);
void segment_destroy(Segment *t);
DsStatus segment_sum(const Segment *t, size_t begin, size_t end, int64_t *out);
DsStatus segment_set(Segment *t, size_t index, int32_t value);
#endif

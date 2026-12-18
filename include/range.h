/** @file range.h
 * Public interface for 19_range. See modules/19_range/README.md for invariants and costs.
 */
#ifndef DS_RANGE_H
#define DS_RANGE_H
#include "ds.h"

typedef struct {
    int x, y;
} Point;
typedef struct RangeTree RangeTree;
// Static 2D index. Closed rectangles include duplicate points with multiplicity.
// A NULL visitor counts points without reporting them.
void range_destroy(RangeTree *t);
RangeTree *range_create(const Point *points, size_t n);
size_t range_query(const RangeTree *t, Point low, Point high, DsVisit visit, void *ctx);
#endif

/** @file interval.h
 * Public interface for 18_interval. See modules/18_interval/README.md for invariants and
 * costs.
 */
#ifndef DS_INTERVAL_H
#define DS_INTERVAL_H
#include "ds.h"
typedef struct IntervalTree IntervalTree;

typedef struct {
    int low, high;
} Interval;

// Intervals are closed. Equal endpoints overlap. Reversed endpoints return DS_RANGE.
IntervalTree *interval_create(void);
void interval_destroy(IntervalTree *t);
bool interval_valid(const IntervalTree *t);
DsStatus interval_insert(IntervalTree *t, Interval x);
DsStatus interval_remove(IntervalTree *t, Interval x);
DsStatus interval_overlap(const IntervalTree *t, Interval q, Interval *out);
#endif

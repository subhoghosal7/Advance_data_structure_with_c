/** @file linkedsets.h
 * Public interface for 24_linkedsets. See modules/24_linkedsets/README.md for invariants
 * and costs.
 */
#ifndef DS_LINKEDSETS_H
#define DS_LINKEDSETS_H
#include "ds.h"
typedef struct LinkedSets LinkedSets;
// Each member points directly to its representative. Union relabels the smaller list.
LinkedSets *linkedsets_create(size_t n);
void linkedsets_destroy(LinkedSets *s);
DsStatus linkedsets_find(const LinkedSets *s, size_t x, size_t *out);
DsStatus linkedsets_union(LinkedSets *s, size_t a, size_t b);
#endif

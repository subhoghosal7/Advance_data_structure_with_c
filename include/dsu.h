/** @file dsu.h
 * Public interface for 12_dsu. See modules/12_dsu/README.md for invariants and costs.
 */
#ifndef DS_DSU_H
#define DS_DSU_H
#include "ds.h"
typedef struct Dsu Dsu;
// Elements are indices in [0,n). Union reports DS_DUPLICATE if already connected.

/** Release owned memory. Passing NULL is safe. */
void dsu_destroy(Dsu *d);

/** Create n singleton sets with elements numbered from zero through n minus one. */
Dsu *dsu_create(size_t n);

/** Return the current number of components. */
size_t dsu_count(const Dsu *d);

/** Find a representative with path halving. Return DS_RANGE for an invalid index. */
DsStatus dsu_find(Dsu *d, size_t x, size_t *out);

/** Join by size or return DS_DUPLICATE if the representatives already match. */
DsStatus dsu_union(Dsu *d, size_t a, size_t b);
#endif

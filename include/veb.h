/** @file veb.h
 * Public interface for 21_veb. See modules/21_veb/README.md for invariants and costs.
 */
#ifndef DS_VEB_H
#define DS_VEB_H
#include "ds.h"
typedef struct Veb Veb;
// Keys lie in [0,2^bits). Eager allocation supports 1 through 16 bits.
// Successor and predecessor are strict. Missing answers return DS_MISSING.
void veb_destroy(Veb *t);
Veb *veb_create(unsigned bits);
bool veb_contains(const Veb *t, unsigned x);
DsStatus veb_insert(Veb *t, unsigned x);
DsStatus veb_remove(Veb *t, unsigned x);
DsStatus veb_min(const Veb *t, unsigned *out);
DsStatus veb_max(const Veb *t, unsigned *out);
DsStatus veb_successor(const Veb *t, unsigned x, unsigned *out);
DsStatus veb_predecessor(const Veb *t, unsigned x, unsigned *out);
#endif

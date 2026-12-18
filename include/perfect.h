/** @file perfect.h
 * Public interface for 30_perfect. See modules/30_perfect/README.md for invariants and
 * costs.
 */
#ifndef DS_PERFECT_H
#define DS_PERFECT_H
#include "ds.h"
#include <stdint.h>
typedef struct Perfect Perfect;
// Immutable set of distinct 16-bit keys. Construction returns NULL for invalid
// input, allocation failure or exhaustion of the bounded parameter search.
void perfect_destroy(Perfect *t);
Perfect *perfect_create(const uint16_t *keys, size_t n);
bool perfect_contains(const Perfect *t, uint16_t key);
#endif

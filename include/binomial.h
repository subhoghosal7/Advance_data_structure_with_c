/** @file binomial.h
 * Public interface for 20_binomial. See modules/20_binomial/README.md for invariants and
 * costs.
 */
#ifndef DS_BINOMIAL_H
#define DS_BINOMIAL_H
#include "ds.h"
typedef struct Binomial Binomial;
// Meld consumes the source roots. Both heaps must have matching widths and comparators.
Binomial *binomial_create(size_t width, DsCompare compare);
size_t binomial_size(const Binomial *h);
DsStatus binomial_push(Binomial *h, const void *key);
DsStatus binomial_meld(Binomial *dst, Binomial *src);
DsStatus binomial_peek(const Binomial *h, void *out);
DsStatus binomial_pop(Binomial *h, void *out);
void binomial_destroy(Binomial *h);
#endif

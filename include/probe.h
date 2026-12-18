/** @file probe.h
 * Public interface for 23_probe. See modules/23_probe/README.md for invariants and costs.
 */
#ifndef DS_PROBE_H
#define DS_PROBE_H
#include "ds.h"
typedef struct Probe Probe;
// Fixed capacity, unsigned integer keys and generic values. DS_RANGE signals a full table.
void probe_destroy(Probe *p);
Probe *probe_create(size_t capacity, size_t width);
DsStatus probe_put(Probe *p, size_t key, const void *value);
DsStatus probe_get(const Probe *p, size_t key, void *out);
DsStatus probe_remove(Probe *p, size_t key);
#endif

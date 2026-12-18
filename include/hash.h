/** @file hash.h
 * Public interface for 07_hash. See modules/07_hash/README.md for invariants and costs.
 */
#ifndef DS_HASH_H
#define DS_HASH_H
#include "ds.h"
typedef struct Hash Hash;
typedef size_t (*HashFn)(const void *key);
// Equal keys must hash identically. Bucket count stays fixed.

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
Hash *hash_create(size_t key_width, size_t value_width, size_t buckets, HashFn hash,
                  DsCompare compare);

/** Release owned memory. Passing NULL is safe. */
void hash_destroy(Hash *map);

/** Return the number of stored elements in constant time. */
size_t hash_size(const Hash *map);

/** Copy the key and value, replacing the value if the key already exists. */
DsStatus hash_put(Hash *map, const void *key, const void *value);

/** Copy the value associated with key or return DS_MISSING. */
DsStatus hash_get(const Hash *map, const void *key, void *out);

/** Remove the first matching record or return DS_MISSING. */
DsStatus hash_remove(Hash *map, const void *key);
#endif

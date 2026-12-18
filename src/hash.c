/** @file hash.c
 * Implementation for 07_hash. See modules/07_hash/README.md for invariants and costs.
 */
#include "hash.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"
#include "slist.h"

typedef struct {
    void *key, *value;
} Pair;

struct Hash {
    size_t key_width, value_width, count;
    Array *chains;
    HashFn hash;
    DsCompare compare;
};

typedef struct {
    const void *key;
    DsCompare compare;
} Query;

static bool matches(const void *data, const void *ctx) {
    const Pair *pair = data;
    const Query *q = ctx;
    return q->compare(pair->key, q->key) == 0;
}

static void release(Pair pair) {
    free(pair.key);
    free(pair.value);
}

void hash_destroy(Hash *map) {
    if (!map) {
        return;
    }
    SList *chain;
    while (array_pop(map->chains, &chain) == DS_OK) {
        Pair pair;
        while (slist_pop_front(chain, &pair) == DS_OK) {
            release(pair);
        }
        slist_destroy(chain);
    }
    array_destroy(map->chains);
    free(map);
}

Hash *hash_create(size_t key_width, size_t value_width, size_t buckets, HashFn hash,
                  DsCompare compare) {
    if (!key_width || !value_width || !buckets || !hash || !compare) {
        return NULL;
    }
    Hash *map = malloc(sizeof *map);
    if (!map) {
        return NULL;
    }
    *map = (Hash){key_width, value_width, 0, array_create(sizeof(SList *)), hash, compare};
    if (!map->chains || array_reserve(map->chains, buckets) != DS_OK) {
        hash_destroy(map);
        return NULL;
    }
    for (size_t i = 0; i < buckets; i++) {
        SList *chain = slist_create(sizeof(Pair));
        if (!chain || array_push(map->chains, &chain) != DS_OK) {
            slist_destroy(chain);
            hash_destroy(map);
            return NULL;
        }
    }
    return map;
}

size_t hash_size(const Hash *map) {
    return map ? map->count : 0;
}

static SList *bucket(const Hash *map, const void *key) {
    SList *chain = NULL;
    array_get(map->chains, map->hash(key) % array_size(map->chains), &chain);
    return chain;
}

DsStatus hash_put(Hash *map, const void *key, const void *value) {
    if (!map || !key || !value) {
        return DS_INVALID;
    }
    SList *chain = bucket(map, key);
    Pair pair;
    Query q = {key, map->compare};
    if (slist_find(chain, matches, &q, &pair) == DS_OK) {
        memcpy(pair.value, value, map->value_width);
        return DS_OK;
    }
    // The list copies the pointer pair. The map owns both pointed-to buffers.
    pair.key = malloc(map->key_width);
    pair.value = malloc(map->value_width);
    if (!pair.key || !pair.value) {
        release(pair);
        return DS_NOMEM;
    }
    memcpy(pair.key, key, map->key_width);
    memcpy(pair.value, value, map->value_width);
    DsStatus status = slist_push_front(chain, &pair);
    if (status == DS_OK) {
        map->count++;
    } else {
        release(pair);
    }
    return status;
}

DsStatus hash_get(const Hash *map, const void *key, void *out) {
    if (!map || !key || !out) {
        return DS_INVALID;
    }
    Pair pair;
    Query q = {key, map->compare};
    DsStatus status = slist_find(bucket(map, key), matches, &q, &pair);
    if (status == DS_OK) {
        memcpy(out, pair.value, map->value_width);
    }
    return status;
}

DsStatus hash_remove(Hash *map, const void *key) {
    if (!map || !key) {
        return DS_INVALID;
    }
    Pair pair;
    Query q = {key, map->compare};
    DsStatus status = slist_remove(bucket(map, key), matches, &q, &pair);
    if (status == DS_OK) {
        release(pair);
        map->count--;
    }
    return status;
}

/** @file direct.c
 * Implementation for 22_direct. See modules/22_direct/README.md for invariants and costs.
 */
#include "direct.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"

struct Direct {
    Array *slots;
    size_t width;
};

void direct_destroy(Direct *d) {
    if (!d) {
        return;
    }
    void *value;
    while (array_pop(d->slots, &value) == DS_OK) {
        free(value);
    }
    array_destroy(d->slots);
    free(d);
}

Direct *direct_create(size_t capacity, size_t width) {
    if (!capacity || !width) {
        return NULL;
    }
    Direct *d = malloc(sizeof *d);
    if (!d) {
        return NULL;
    }
    *d = (Direct){array_create(sizeof(void *)), width};
    if (array_reserve(d->slots, capacity) != DS_OK) {
        direct_destroy(d);
        return NULL;
    }
    void *empty = NULL;
    for (size_t i = 0; i < capacity; i++) {
        array_push(d->slots, &empty);
    }
    return d;
}

DsStatus direct_put(Direct *d, size_t k, const void *value) {
    if (!d || !value) {
        return DS_INVALID;
    }
    void *slot;
    if (array_get(d->slots, k, &slot) != DS_OK) {
        return DS_RANGE;
    }
    if (!slot) {
        slot = malloc(d->width);
        if (!slot) {
            return DS_NOMEM;
        }
        array_set(d->slots, k, &slot);
    }
    memcpy(slot, value, d->width);
    return DS_OK;
}

DsStatus direct_get(const Direct *d, size_t k, void *out) {
    if (!d || !out) {
        return DS_INVALID;
    }
    void *slot;
    if (array_get(d->slots, k, &slot) != DS_OK) {
        return DS_RANGE;
    }
    if (!slot) {
        return DS_MISSING;
    }
    memcpy(out, slot, d->width);
    return DS_OK;
}

DsStatus direct_remove(Direct *d, size_t k) {
    if (!d) {
        return DS_INVALID;
    }
    void *slot;
    if (array_get(d->slots, k, &slot) != DS_OK) {
        return DS_RANGE;
    }
    if (!slot) {
        return DS_MISSING;
    }
    free(slot);
    slot = NULL;
    return array_set(d->slots, k, &slot);
}

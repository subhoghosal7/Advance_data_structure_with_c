/** @file probe.c
 * Implementation for 23_probe. See modules/23_probe/README.md for invariants and costs.
 */
#include "probe.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"

typedef struct {
    size_t key;
    void *value;
    bool used;
} Slot;

struct Probe {
    Array *slots;
    size_t width;
};

void probe_destroy(Probe *p) {
    if (!p) {
        return;
    }
    Slot slot;
    while (array_pop(p->slots, &slot) == DS_OK) {
        free(slot.value);
    }
    array_destroy(p->slots);
    free(p);
}

Probe *probe_create(size_t capacity, size_t width) {
    if (!width || !capacity) {
        return NULL;
    }
    Probe *p = malloc(sizeof *p);
    if (!p) {
        return NULL;
    }
    *p = (Probe){array_create(sizeof(Slot)), width};
    if (array_reserve(p->slots, capacity) != DS_OK) {
        probe_destroy(p);
        return NULL;
    }
    Slot empty = {0};
    for (size_t i = 0; i < capacity; i++) {
        array_push(p->slots, &empty);
    }
    return p;
}

// Continue past tombstones so an existing key cannot be inserted twice.
static size_t locate(const Probe *p, size_t key, Slot *found) {
    size_t n = array_size(p->slots), hole = n;
    *found = (Slot){0};
    for (size_t step = 0; step < n; step++) {
        size_t i = (key % n + step) % n;
        Slot slot;
        array_get(p->slots, i, &slot);
        if (slot.value && slot.key == key) {
            *found = slot;
            return i;
        }
        if (!slot.value && hole == n) {
            hole = i;
        }
        if (!slot.used) {
            break;
        }
    }
    return hole;
}

DsStatus probe_put(Probe *p, size_t key, const void *value) {
    if (!p || !value) {
        return DS_INVALID;
    }
    Slot slot;
    size_t index = locate(p, key, &slot);
    if (index == array_size(p->slots)) {
        return DS_RANGE;
    }
    if (!slot.value) {
        slot = (Slot){key, malloc(p->width), true};
        if (!slot.value) {
            return DS_NOMEM;
        }
    }
    memcpy(slot.value, value, p->width);
    return array_set(p->slots, index, &slot);
}

DsStatus probe_get(const Probe *p, size_t key, void *out) {
    if (!p || !out) {
        return DS_INVALID;
    }
    Slot slot;
    locate(p, key, &slot);
    if (!slot.value) {
        return DS_MISSING;
    }
    memcpy(out, slot.value, p->width);
    return DS_OK;
}

DsStatus probe_remove(Probe *p, size_t key) {
    if (!p) {
        return DS_INVALID;
    }
    Slot slot;
    size_t index = locate(p, key, &slot);
    if (!slot.value) {
        return DS_MISSING;
    }
    free(slot.value);
    slot.value = NULL;
    return array_set(p->slots, index, &slot);
}

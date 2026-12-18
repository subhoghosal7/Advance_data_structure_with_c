/** @file array.c
 * Implementation for 04_array. See modules/04_array/README.md for invariants and costs.
 */
#include "array.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct Array {
    unsigned char *data;
    size_t width, count, capacity, start;
};

Array *array_create(size_t width) {
    if (!width) {
        return NULL;
    }
    Array *a = malloc(sizeof *a);
    if (a) {
        *a = (Array){.width = width};
    }
    return a;
}

void array_destroy(Array *a) {
    if (a) {
        free(a->data);
    }
    free(a);
}

size_t array_size(const Array *a) {
    return a ? a->count : 0;
}

size_t array_capacity(const Array *a) {
    return a ? a->capacity : 0;
}

// Avoid overflow in (start + index) % capacity.
static unsigned char *slot(const Array *a, size_t index) {
    size_t right = a->capacity - a->start;
    size_t pos = index < right ? a->start + index : index - right;
    return a->data + pos * a->width;
}

DsStatus array_reserve(Array *a, size_t capacity) {
    if (!a) {
        return DS_INVALID;
    }
    if (capacity <= a->capacity) {
        return DS_OK;
    }
    if (capacity > SIZE_MAX / a->width) {
        return DS_NOMEM;
    }
    unsigned char *data = malloc(capacity * a->width);
    if (!data) {
        return DS_NOMEM;
    }
    // Repack wrapped values in logical order before releasing the old buffer.
    for (size_t i = 0; i < a->count; i++) {
        memcpy(data + i * a->width, slot(a, i), a->width);
    }
    free(a->data);
    a->data = data;
    a->capacity = capacity;
    a->start = 0;
    return DS_OK;
}

DsStatus array_get(const Array *a, size_t index, void *out) {
    if (!a || !out) {
        return DS_INVALID;
    }
    if (index >= a->count) {
        return DS_RANGE;
    }
    memcpy(out, slot(a, index), a->width);
    return DS_OK;
}

DsStatus array_set(Array *a, size_t index, const void *value) {
    if (!a || !value) {
        return DS_INVALID;
    }
    if (index >= a->count) {
        return DS_RANGE;
    }
    memcpy(slot(a, index), value, a->width);
    return DS_OK;
}

DsStatus array_insert(Array *a, size_t index, const void *value) {
    if (!a || !value) {
        return DS_INVALID;
    }
    if (index > a->count) {
        return DS_RANGE;
    }
    if (a->count == a->capacity) {
        if (a->capacity > SIZE_MAX / 2) {
            return DS_NOMEM;
        }
        DsStatus s = array_reserve(a, a->capacity ? 2 * a->capacity : 4);
        if (s != DS_OK) {
            return s;
        }
    }
    for (size_t i = a->count; i > index; i--) {
        memcpy(slot(a, i), slot(a, i - 1), a->width);
    }
    memcpy(slot(a, index), value, a->width);
    a->count++;
    return DS_OK;
}

DsStatus array_push(Array *a, const void *value) {
    return array_insert(a, array_size(a), value);
}

DsStatus array_remove(Array *a, size_t index, void *out) {
    if (!a) {
        return DS_INVALID;
    }
    if (index >= a->count) {
        return DS_RANGE;
    }
    if (out) {
        memcpy(out, slot(a, index), a->width);
    }
    if (index == 0) {
        a->start = (a->start + 1) % a->capacity;
    } else {
        for (size_t i = index; i < a->count - 1; i++) {
            memcpy(slot(a, i), slot(a, i + 1), a->width);
        }
    }
    a->count--;
    return DS_OK;
}

DsStatus array_pop(Array *a, void *out) {
    if (!a) {
        return DS_INVALID;
    }
    return a->count ? array_remove(a, a->count - 1, out) : DS_EMPTY;
}

DsStatus array_shift(Array *a, void *out) {
    if (!a) {
        return DS_INVALID;
    }
    return a->count ? array_remove(a, 0, out) : DS_EMPTY;
}

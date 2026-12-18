/** @file test.c
 * Regression tests for 11_heap. See README.md for invariants and costs.
 */
#include "heap.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    Heap *h = heap_create(sizeof(int), compare);
    assert(h);
    int v[10000], x;
    for (int i = 0; i < 10000; i++) {
        v[i] = i * 343 % 997;
        assert(heap_push(h, &v[i]) == DS_OK);
    }
    qsort(v, 10000, sizeof(int), compare);
    for (int i = 0; i < 10000; i++) {
        assert(heap_peek(h, &x) == DS_OK && x == v[i]);
        assert(heap_pop(h, &x) == DS_OK && x == v[i]);
    }
    assert(heap_pop(h, NULL) == DS_EMPTY);
    heap_destroy(h);
    return 0;
}

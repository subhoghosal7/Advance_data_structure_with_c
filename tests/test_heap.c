/** @file test_heap.c
 * Regression tests for 11_heap. See modules/11_heap/README.md for invariants and costs.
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
    assert(!heap_create_dary(sizeof(int), compare, 1));
    for (size_t d = 2; d <= 10; d++) {
        Heap *multi = heap_create_dary(sizeof(int), compare, d);
        assert(multi);
        for (int j = 499; j >= 0; j--) {
            assert(heap_push(multi, &j) == DS_OK);
        }
        for (int j = 0; j < 500; j++) {
            int result;
            assert(heap_pop(multi, &result) == DS_OK && result == j);
        }
        heap_destroy(multi);
    }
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

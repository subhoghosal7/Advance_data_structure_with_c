/** @file heap.c
 * Runnable example for 11_heap. See modules/11_heap/README.md for invariants and costs.
 */
#include "heap.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    Heap *h = heap_create(sizeof(int), compare);
    CHECK(h);
    int jobs[] = {8, 2, 5, 1}, x;
    for (int i = 0; i < 4; i++) {
        CHECK(heap_push(h, &jobs[i]) == DS_OK);
    }
    printf("Priority order");
    while (heap_pop(h, &x) == DS_OK) {
        printf(" %d", x);
    }
    puts("");
    heap_destroy(h);
    return 0;
}

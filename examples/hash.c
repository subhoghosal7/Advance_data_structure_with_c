/** @file hash.c
 * Runnable example for 07_hash. See modules/07_hash/README.md for invariants and costs.
 */
#include "hash.h"
#include "check.h"
#include <stdio.h>

static size_t index_of(const void *k) {
    return (unsigned)*(const int *)k;
}

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {

    Hash *map = hash_create(sizeof(int), sizeof(double), 3, index_of, compare);
    CHECK(map);
    int ids[] = {11, 14, 17};
    for (int i = 0; i < 3; i++) {
        double grade = 88.5 + i;
        CHECK(hash_put(map, &ids[i], &grade) == DS_OK);
    }
    double result;
    CHECK(hash_get(map, &ids[1], &result) == DS_OK);
    printf("Three IDs share one bucket. Student 14 scored %.1f.\n", result);
    hash_destroy(map);
    return 0;
}

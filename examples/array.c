/** @file array.c
 * Runnable example for 04_array. See modules/04_array/README.md for invariants and costs.
 */
#include "array.h"
#include "check.h"
#include <stdio.h>

int main(void) {

    Array *a = array_create(sizeof(double));
    CHECK(a);
    for (int i = 0; i < 10; i++) {
        double grade = 80 + 0.5 * i;
        CHECK(array_push(a, &grade) == DS_OK);
        printf("grade %.1f   size %zu   capacity %zu\n", grade, array_size(a),
               array_capacity(a));
    }
    array_destroy(a);
    return 0;
}

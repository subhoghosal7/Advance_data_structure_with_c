/** @file deque.c
 * Runnable example for 29_deque. See modules/29_deque/README.md for invariants and costs.
 */
#include "deque.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    Deque *q = deque_create(sizeof(int));
    CHECK(q);
    int a = 1, b = 2;
    CHECK(deque_push_back(q, &a) == DS_OK && deque_push_front(q, &b) == DS_OK);
    printf("Front to back");
    while (deque_pop_front(q, &a) == DS_OK) {
        printf(" %d", a);
    }
    puts("");
    deque_destroy(q);
    return 0;
}

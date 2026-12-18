/** @file test_deque.c
 * Regression tests for 29_deque. See modules/29_deque/README.md for invariants and costs.
 */
#include "deque.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    Deque *q = deque_create(sizeof(int));
    assert(q);
    int x;
    for (int i = 0; i < 10000; i++) {
        assert(deque_push_front(q, &i) == DS_OK && deque_push_back(q, &i) == DS_OK);
    }
    assert(deque_size(q) == 20000);
    for (int i = 9999; i >= 0; i--) {
        assert(deque_pop_back(q, &x) == DS_OK && x == i);
        assert(deque_pop_front(q, &x) == DS_OK && x == i);
    }
    assert(deque_pop_back(q, NULL) == DS_EMPTY);
    deque_destroy(q);
    return 0;
}

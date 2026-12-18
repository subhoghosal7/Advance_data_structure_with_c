/** @file test_queue.c
 * Regression tests for 06_queue. See modules/06_queue/README.md for invariants and costs.
 */
#include "queue.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>

int main(void) {
    for (int b = 0; b < 2; b++) {
        Queue *queue = queue_create(sizeof(int), b ? DS_LIST : DS_ARRAY);
        assert(queue);
        int x;
        assert(queue_front(queue, &x) == DS_EMPTY);
        for (int i = 0; i < 10000; i++) {
            assert(queue_enqueue(queue, &i) == DS_OK);
        }
        for (int i = 0; i < 10000; i++) {
            assert(queue_size(queue) == (size_t)(10000 - i));
            assert(queue_front(queue, &x) == DS_OK && x == i);
            assert(queue_dequeue(queue, &x) == DS_OK && x == i);
        }
        assert(queue_dequeue(queue, &x) == DS_EMPTY);
        queue_destroy(queue);
    }
    return 0;
}

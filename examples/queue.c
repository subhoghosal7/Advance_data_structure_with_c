/** @file queue.c
 * Runnable example for 06_queue. See modules/06_queue/README.md for invariants and costs.
 */
#include "queue.h"
#include "check.h"
#include <stdio.h>

int main(void) {

    for (int i = 0; i < 2; i++) {
        Queue *queue = queue_create(sizeof(char), i ? DS_ARRAY : DS_LIST);
        CHECK(queue);
        for (char c = 'A'; c <= 'D'; c++) {
            CHECK(queue_enqueue(queue, &c) == DS_OK);
        }
        printf("%s queue receives A B C D and returns", i ? "Array" : "List");
        char c;
        while (queue_dequeue(queue, &c) == DS_OK) {
            printf(" %c", c);
        }
        puts("");
        queue_destroy(queue);
    }
    return 0;
}

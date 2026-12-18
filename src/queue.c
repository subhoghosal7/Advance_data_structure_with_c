/** @file queue.c
 * Implementation for 06_queue. See modules/06_queue/README.md for invariants and costs.
 */
#include "queue.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"
#include "slist.h"

// Exactly one backing container is active.
struct Queue {
    SList *list;
    Array *array;
};

Queue *queue_create(size_t width, DsStorage storage) {
    if (!width || (storage != DS_LIST && storage != DS_ARRAY)) {
        return NULL;
    }
    Queue *queue = malloc(sizeof *queue);
    if (!queue) {
        return NULL;
    }
    queue->list = storage == DS_LIST ? slist_create(width) : NULL;
    queue->array = storage == DS_ARRAY ? array_create(width) : NULL;
    if (!queue->list && !queue->array) {
        free(queue);
        return NULL;
    }
    return queue;
}

void queue_destroy(Queue *queue) {
    if (!queue) {
        return;
    }
    slist_destroy(queue->list);
    array_destroy(queue->array);
    free(queue);
}

size_t queue_size(const Queue *queue) {
    if (!queue) {
        return 0;
    }
    return queue->list ? slist_size(queue->list) : array_size(queue->array);
}

DsStatus queue_enqueue(Queue *queue, const void *value) {
    if (!queue) {
        return DS_INVALID;
    }
    return queue->list ? slist_push_back(queue->list, value)
                       : array_push(queue->array, value);
}

DsStatus queue_dequeue(Queue *queue, void *out) {
    if (!queue) {
        return DS_INVALID;
    }
    return queue->list ? slist_pop_front(queue->list, out) : array_shift(queue->array, out);
}

DsStatus queue_front(const Queue *queue, void *out) {
    if (!queue || !out) {
        return DS_INVALID;
    }
    if (!queue_size(queue)) {
        return DS_EMPTY;
    }
    return queue->list ? slist_get(queue->list, 0, out) : array_get(queue->array, 0, out);
}

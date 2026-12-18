/** @file queue.h
 * Public interface for 06_queue. See modules/06_queue/README.md for invariants and costs.
 */
#ifndef DS_QUEUE_H
#define DS_QUEUE_H
#include "ds.h"
typedef struct Queue Queue;

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
Queue *queue_create(size_t width, DsStorage storage);

/** Release owned memory. Passing NULL is safe. */
void queue_destroy(Queue *queue);

/** Return the number of stored elements in constant time. */
size_t queue_size(const Queue *queue);

/** Add a copy at the back of the queue. */
DsStatus queue_enqueue(Queue *queue, const void *value);

/** Remove the oldest item. Return DS_EMPTY on underflow. */
DsStatus queue_dequeue(Queue *queue, void *out);

/** Read the oldest item without removing it. */
DsStatus queue_front(const Queue *queue, void *out);
#endif

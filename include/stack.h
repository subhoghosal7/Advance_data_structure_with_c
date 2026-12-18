/** @file stack.h
 * Public interface for 05_stack. See modules/05_stack/README.md for invariants and costs.
 */
#ifndef DS_STACK_H
#define DS_STACK_H
#include "ds.h"
typedef struct Stack Stack;

/** Allocate an empty container. Return NULL on invalid configuration or allocation failure.
 */
Stack *stack_create(size_t width, DsStorage storage);

/** Release owned memory. Passing NULL is safe. */
void stack_destroy(Stack *stack);

/** Return the number of stored elements in constant time. */
size_t stack_size(const Stack *stack);

/** Copy an item onto the top of the stack. */
DsStatus stack_push(Stack *stack, const void *value);

/** Remove the top item. Return DS_EMPTY on underflow. */
DsStatus stack_pop(Stack *stack, void *out);

/** Read the next item without removing it. Return DS_EMPTY on underflow. */
DsStatus stack_peek(const Stack *stack, void *out);
#endif

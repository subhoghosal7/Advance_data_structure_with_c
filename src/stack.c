/** @file stack.c
 * Implementation for 05_stack. See modules/05_stack/README.md for invariants and costs.
 */
#include "stack.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"
#include "slist.h"

// Exactly one backing container is active.
struct Stack {
    SList *list;
    Array *array;
};

Stack *stack_create(size_t width, DsStorage storage) {
    if (!width || (storage != DS_LIST && storage != DS_ARRAY)) {
        return NULL;
    }
    Stack *stack = malloc(sizeof *stack);
    if (!stack) {
        return NULL;
    }
    stack->list = storage == DS_LIST ? slist_create(width) : NULL;
    stack->array = storage == DS_ARRAY ? array_create(width) : NULL;
    if (!stack->list && !stack->array) {
        free(stack);
        return NULL;
    }
    return stack;
}

void stack_destroy(Stack *stack) {
    if (!stack) {
        return;
    }
    slist_destroy(stack->list);
    array_destroy(stack->array);
    free(stack);
}

size_t stack_size(const Stack *stack) {
    if (!stack) {
        return 0;
    }
    return stack->list ? slist_size(stack->list) : array_size(stack->array);
}

DsStatus stack_push(Stack *stack, const void *value) {
    if (!stack) {
        return DS_INVALID;
    }
    return stack->list ? slist_push_front(stack->list, value)
                       : array_push(stack->array, value);
}

DsStatus stack_pop(Stack *stack, void *out) {
    if (!stack) {
        return DS_INVALID;
    }
    return stack->list ? slist_pop_front(stack->list, out) : array_pop(stack->array, out);
}

DsStatus stack_peek(const Stack *stack, void *out) {
    if (!stack || !out) {
        return DS_INVALID;
    }
    if (!stack_size(stack)) {
        return DS_EMPTY;
    }
    return stack->list ? slist_get(stack->list, 0, out)
                       : array_get(stack->array, array_size(stack->array) - 1, out);
}

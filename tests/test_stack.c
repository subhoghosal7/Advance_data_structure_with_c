/** @file test_stack.c
 * Regression tests for 05_stack. See modules/05_stack/README.md for invariants and costs.
 */
#include "stack.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>

int main(void) {
    for (int b = 0; b < 2; b++) {
        Stack *stack = stack_create(sizeof(int), b ? DS_LIST : DS_ARRAY);
        assert(stack);
        int x;
        assert(stack_peek(stack, &x) == DS_EMPTY);
        for (int i = 0; i < 10000; i++) {
            assert(stack_push(stack, &i) == DS_OK);
        }
        for (int i = 0; i < 10000; i++) {
            assert(stack_size(stack) == (size_t)(10000 - i));
            assert(stack_peek(stack, &x) == DS_OK && x == 9999 - i);
            assert(stack_pop(stack, &x) == DS_OK && x == 9999 - i);
        }
        assert(stack_pop(stack, &x) == DS_EMPTY);
        stack_destroy(stack);
    }
    return 0;
}

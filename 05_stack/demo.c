/** @file demo.c
 * Runnable example for 05_stack. See README.md for invariants and costs.
 */
#include "check.h"
#include "stack.h"
#include <stdio.h>

int main(void) {

    for (int i = 0; i < 2; i++) {
        Stack *stack = stack_create(sizeof(char), i ? DS_ARRAY : DS_LIST);
        CHECK(stack);
        for (char c = 'A'; c <= 'D'; c++) {
            CHECK(stack_push(stack, &c) == DS_OK);
        }
        printf("%s stack receives A B C D and returns", i ? "Array" : "List");
        char c;
        while (stack_pop(stack, &c) == DS_OK) {
            printf(" %c", c);
        }
        puts("");
        stack_destroy(stack);
    }
    return 0;
}

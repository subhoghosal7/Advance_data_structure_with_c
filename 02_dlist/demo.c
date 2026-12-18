/** @file demo.c
 * Runnable example for 02_dlist. See README.md for invariants and costs.
 */
#include "check.h"
#include "dlist.h"
#include <stdio.h>

int main(void) {

    typedef struct {
        int id;
        char name[20];
    } Student;

    Student roster[] = {{1, "Asha"}, {2, "Ravi"}, {3, "Mira"}}, next;
    DList *list = dlist_create(sizeof(Student));
    CHECK(list);
    for (int i = 0; i < 3; i++) {
        CHECK(dlist_push_back(list, &roster[i]) == DS_OK);
    }

    puts("Reading from the tail");
    while (dlist_pop_back(list, &next) == DS_OK) {
        printf("%d  %s\n", next.id, next.name);
    }
    dlist_destroy(list);
    return 0;
}

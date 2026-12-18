/** @file slist.c
 * Runnable example for 01_slist. See modules/01_slist/README.md for invariants and costs.
 */
#include "slist.h"
#include "check.h"
#include <stdio.h>

int main(void) {

    typedef struct {
        int id;
        char name[20];
    } Student;

    Student roster[] = {{1, "Asha"}, {2, "Ravi"}, {3, "Mira"}}, next;
    SList *list = slist_create(sizeof(Student));
    CHECK(list);
    for (int i = 0; i < 3; i++) {
        CHECK(slist_push_back(list, &roster[i]) == DS_OK);
    }

    puts("Reading from the head");
    while (slist_pop_front(list, &next) == DS_OK) {
        printf("%d  %s\n", next.id, next.name);
    }
    slist_destroy(list);
    return 0;
}

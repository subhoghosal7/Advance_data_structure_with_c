/** @file clist.c
 * Runnable example for 03_clist. See modules/03_clist/README.md for invariants and costs.
 */
#include "clist.h"
#include "check.h"
#include <stdio.h>

int main(void) {

    typedef struct {
        int id;
        char name[20];
    } Student;

    Student roster[] = {{1, "Asha"}, {2, "Ravi"}, {3, "Mira"}}, next;
    CList *list = clist_create(sizeof(Student));
    CHECK(list);
    for (int i = 0; i < 3; i++) {
        CHECK(clist_push_back(list, &roster[i]) == DS_OK);
    }
    CHECK(clist_rotate(list) == DS_OK);
    puts("After one round-robin rotation");
    while (clist_pop_front(list, &next) == DS_OK) {
        printf("%d  %s\n", next.id, next.name);
    }
    clist_destroy(list);
    return 0;
}

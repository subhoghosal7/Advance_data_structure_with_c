/** @file demo.c
 * Student scheduling exercise with explicit checks for assignment and undo.
 */
#include "avl.h"
#include "check.h"
#include "clist.h"
#include "hash.h"
#include "queue.h"
#include "stack.h"

// A roster maps IDs to records. Every other container only copies IDs.
typedef struct {
    int id;
    char name[20];
} Student;

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static size_t hash_id(const void *id) {
    return (unsigned)*(const int *)id;
}

static void print_student(const void *key, void *context) {
    Student s;
    CHECK(hash_get(context, key, &s) == DS_OK);
    printf("%d  %s\n", s.id, s.name);
}

int main(void) {
    Student roster[] = {{17, "Mira"}, {11, "Asha"}, {14, "Ravi"}};
    Hash *names = hash_create(sizeof(int), sizeof(Student), 3, hash_id, compare);
    Queue *waiting = queue_create(sizeof(int), DS_ARRAY);
    CList *stations = clist_create(sizeof(char));
    Stack *history = stack_create(sizeof(int), DS_LIST);
    Tree *completed = avl_create(sizeof(int), compare);
    CHECK(names && waiting && stations && history && completed);
    char a = 'A', b = 'B';
    CHECK(clist_push_back(stations, &a) == DS_OK);
    CHECK(clist_push_back(stations, &b) == DS_OK);
    for (size_t i = 0; i < sizeof roster / sizeof roster[0]; i++) {
        CHECK(hash_put(names, &roster[i].id, &roster[i]) == DS_OK);
        CHECK(queue_enqueue(waiting, &roster[i].id) == DS_OK);
    }
    puts("Arrival order");
    int id;
    while (queue_dequeue(waiting, &id) == DS_OK) {
        char station;
        CHECK(clist_get(stations, 0, &station) == DS_OK);
        printf("Station %c  ", station);
        print_student(&id, names);
        CHECK(clist_rotate(stations) == DS_OK);
        CHECK(tree_insert(completed, &id) == DS_OK);
        CHECK(stack_push(history, &id) == DS_OK);
    }
    // Undo one completion and requeue that student for a second attempt.
    CHECK(stack_pop(history, &id) == DS_OK && id == 14);
    CHECK(tree_remove(completed, &id) == DS_OK);
    CHECK(queue_enqueue(waiting, &id) == DS_OK);
    printf("Requeued student %d\n", id);
    CHECK(tree_valid(completed) && tree_size(completed) == 2 && queue_size(waiting) == 1);
    puts("Completed students by ID");
    CHECK(tree_inorder(completed, print_student, names) == DS_OK);
    tree_destroy(completed);
    stack_destroy(history);
    clist_destroy(stations);
    queue_destroy(waiting);
    hash_destroy(names);
    return 0;
}

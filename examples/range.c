/** @file range.c
 * Runnable example for 19_range. See modules/19_range/README.md for invariants and costs.
 */
#include "range.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

static void show(const void *item, void *ctx) {
    (void)ctx;
    const Point *p = item;
    printf(" (%d,%d)", p->x, p->y);
}

int main(void) {
    Point points[] = {{1, 2}, {2, 6}, {3, 3}, {5, 4}};
    RangeTree *t = range_create(points, 4);
    CHECK(t);
    printf("Points in [1,4] x [2,5]");
    size_t n = range_query(t, (Point){1, 2}, (Point){4, 5}, show, NULL);
    CHECK(n == 2);
    puts("");
    range_destroy(t);
    return 0;
}

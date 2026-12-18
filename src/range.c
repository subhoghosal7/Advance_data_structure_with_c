/** @file range.c
 * Implementation for 19_range. See modules/19_range/README.md for invariants and costs.
 */
#include "range.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct RangeTree {
    int min_x, max_x;
    Point *by_y;
    size_t n;
    RangeTree *left, *right;
};

void range_destroy(RangeTree *t) {
    if (!t) {
        return;
    }
    range_destroy(t->left);
    range_destroy(t->right);
    free(t->by_y);
    free(t);
}

static int by_x(const void *a, const void *b) {
    int x = ((const Point *)a)->x, y = ((const Point *)b)->x;
    return (x > y) - (x < y);
}

static RangeTree *build(Point *points, size_t n) {
    RangeTree *t = malloc(sizeof *t);
    if (!t) {
        return NULL;
    }
    *t =
        (RangeTree){points[0].x, points[n - 1].x, malloc(n * sizeof(Point)), n, NULL, NULL};
    if (!t->by_y) {
        free(t);
        return NULL;
    }
    if (n == 1) {
        t->by_y[0] = points[0];
        return t;
    }
    size_t mid = n / 2;
    t->left = build(points, mid);
    t->right = build(points + mid, n - mid);
    if (!t->left || !t->right) {
        range_destroy(t);
        return NULL;
    }
    // Merge y-sorted child catalogs once, keeping each level linear.
    size_t i = 0, j = 0;
    for (size_t k = 0; k < n; k++) {
        if (j == n - mid || (i < mid && t->left->by_y[i].y <= t->right->by_y[j].y)) {
            t->by_y[k] = t->left->by_y[i++];
        } else {
            t->by_y[k] = t->right->by_y[j++];
        }
    }
    return t;
}

RangeTree *range_create(const Point *points, size_t n) {
    if (!points || !n || n > SIZE_MAX / sizeof(Point)) {
        return NULL;
    }
    Point *copy = malloc(n * sizeof(Point));
    if (!copy) {
        return NULL;
    }
    memcpy(copy, points, n * sizeof(Point));
    qsort(copy, n, sizeof(Point), by_x);
    RangeTree *t = build(copy, n);
    free(copy);
    return t;
}

static size_t bound(const RangeTree *t, int y, bool upper) {
    size_t lo = 0, hi = t->n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        int value = t->by_y[m].y;
        if (value < y || (upper && value == y)) {
            lo = m + 1;
        } else {
            hi = m;
        }
    }
    return lo;
}

size_t range_query(const RangeTree *t, Point low, Point high, DsVisit visit, void *ctx) {
    if (!t || low.y > high.y || low.x > high.x || t->max_x < low.x || t->min_x > high.x) {
        return 0;
    }
    if (t->min_x >= low.x && t->max_x <= high.x) {
        size_t first = bound(t, low.y, false), last = bound(t, high.y, true);
        if (visit) {
            for (size_t i = first; i < last; i++) {
                visit(&t->by_y[i], ctx);
            }
        }
        return last - first;
    }
    return range_query(t->left, low, high, visit, ctx) +
           range_query(t->right, low, high, visit, ctx);
}

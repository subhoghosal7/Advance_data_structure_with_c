/** @file test_graph.c
 * Regression tests for 16_graph. See modules/16_graph/README.md for invariants and costs.
 */
#include "graph.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

static void record(const void *v, void *ctx) {
    size_t *order = ctx;
    *order = *order * 10 + 1 + *(const size_t *)v;
}

static void add(const void *v, void *ctx) {
    int *sum = ctx;
    *sum += ((const Edge *)v)->weight;
}

int main(void) {
    for (int d = 0; d < 2; d++) {
        Graph *g = graph_create(6, d);
        assert(g);
        assert(graph_add(g, 0, 1, 8) == DS_OK);
        assert(graph_add(g, 0, 2, 2) == DS_OK);
        assert(graph_add(g, 1, 3, 3) == DS_OK);
        assert(graph_add(g, 3, 2, 1) == DS_OK);
        assert(graph_add(g, 4, 5, -2) == DS_OK);
        assert(graph_add(g, 0, 0, -100) == DS_OK);
        assert(graph_add(g, 0, 1, 5) == DS_OK);
        assert(graph_add(g, 6, 0, 0) == DS_RANGE);
        size_t order = 0;
        assert(graph_bfs(g, 0, record, &order) == DS_OK && order == 1234);
        order = 0;
        assert(graph_dfs(g, 0, record, &order) == DS_OK && order == 1243);
        int total = 0;
        assert(graph_kruskal(g, add, &total) == (d ? DS_INVALID : DS_OK));
        assert(total == (d ? 0 : 4));
        graph_destroy(g);
    }
    return 0;
}

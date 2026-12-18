/** @file graph.c
 * Runnable example for 16_graph. See modules/16_graph/README.md for invariants and costs.
 */
#include "graph.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

static void show(const void *v, void *ctx) {
    (void)ctx;
    printf(" %zu", *(const size_t *)v);
}

static void link_edge(const void *v, void *ctx) {
    const Edge *e = v;
    int *total = ctx;
    *total += e->weight;
    printf("%zu -- %zu costs %d\n", e->from, e->to, e->weight);
}

int main(void) {
    Graph *g = graph_create(4, false);
    CHECK(g);
    CHECK(graph_add(g, 0, 1, 2) == DS_OK);
    CHECK(graph_add(g, 0, 2, 6) == DS_OK);
    CHECK(graph_add(g, 1, 3, 1) == DS_OK);
    CHECK(graph_add(g, 3, 2, 3) == DS_OK);
    printf("BFS");
    CHECK(graph_bfs(g, 0, show, NULL) == DS_OK);
    printf("\nDFS");
    CHECK(graph_dfs(g, 0, show, NULL) == DS_OK);
    puts("\nMinimum spanning tree");
    int total = 0;
    CHECK(graph_kruskal(g, link_edge, &total) == DS_OK);
    printf("Total cost %d\n", total);
    graph_destroy(g);
    return 0;
}

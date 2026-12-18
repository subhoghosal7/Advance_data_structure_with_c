#include <graph.h>
#include <stdio.h>

static void count_edge(const void *value, void *context) {
    const Edge *edge = value;
    int *cost = context;
    *cost += edge->weight;
}

int main(void) {
    Graph *paths = graph_create(3, false);
    int cost = 0;
    if (!paths || graph_add(paths, 0, 1, 5) != DS_OK ||
        graph_add(paths, 1, 2, 2) != DS_OK || graph_add(paths, 0, 2, 9) != DS_OK ||
        graph_kruskal(paths, count_edge, &cost) != DS_OK) {
        graph_destroy(paths);
        return 1;
    }
    graph_destroy(paths);
    printf("Minimum campus path cost %d\n", cost);
    return cost != 7;
}

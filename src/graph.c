/** @file graph.c
 * Implementation for 16_graph. See modules/16_graph/README.md for invariants and costs.
 */
#include "graph.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"
#include "dsu.h"
#include "heap.h"
#include "queue.h"
#include "stack.h"

struct Graph {
    size_t n;
    Array **adj;
    Array *edges;
    bool directed;
};

void graph_destroy(Graph *g) {
    if (!g) {
        return;
    }
    for (size_t i = 0; i < g->n; i++) {
        array_destroy(g->adj[i]);
    }
    free(g->adj);
    array_destroy(g->edges);
    free(g);
}

Graph *graph_create(size_t n, bool directed) {
    if (!n || n > SIZE_MAX / sizeof(Array *)) {
        return NULL;
    }
    Graph *g = malloc(sizeof *g);
    if (!g) {
        return NULL;
    }
    *g = (Graph){0, malloc(n * sizeof(Array *)), array_create(sizeof(Edge)), directed};
    if (!g->adj || !g->edges) {
        graph_destroy(g);
        return NULL;
    }
    while (g->n < n) {
        Array *neighbors = array_create(sizeof(size_t));
        if (!neighbors) {
            graph_destroy(g);
            return NULL;
        }
        g->adj[g->n++] = neighbors;
    }
    return g;
}

DsStatus graph_add(Graph *g, size_t from, size_t to, int weight) {
    if (!g) {
        return DS_INVALID;
    }
    if (from >= g->n || to >= g->n) {
        return DS_RANGE;
    }
    Edge edge = {from, to, weight};
    DsStatus status = array_push(g->edges, &edge);
    if (status != DS_OK) {
        return status;
    }
    // Roll back partial writes if either adjacency list cannot grow.
    status = array_push(g->adj[from], &to);
    if (status == DS_OK && !g->directed && from != to) {
        status = array_push(g->adj[to], &from);
        if (status != DS_OK) {
            array_pop(g->adj[from], NULL);
        }
    }
    if (status != DS_OK) {
        array_pop(g->edges, NULL);
    }
    return status;
}

static DsStatus traverse(const Graph *g, size_t start, DsVisit visit, void *ctx,
                         bool depth) {
    if (!g || !visit) {
        return DS_INVALID;
    }
    if (start >= g->n) {
        return DS_RANGE;
    }
    unsigned char *seen = malloc(g->n);
    if (!seen) {
        return DS_NOMEM;
    }
    memset(seen, 0, g->n);
    Stack *stack = depth ? stack_create(sizeof(size_t), DS_ARRAY) : NULL;
    Queue *queue = depth ? NULL : queue_create(sizeof(size_t), DS_LIST);
    DsStatus status = DS_NOMEM;
    if (stack || queue) {
        status = depth ? stack_push(stack, &start) : queue_enqueue(queue, &start);
    }
    size_t v;
    while (status == DS_OK &&
           (depth ? stack_pop(stack, &v) : queue_dequeue(queue, &v)) == DS_OK) {
        if (seen[v]) {
            continue;
        }
        seen[v] = 1;
        visit(&v, ctx);
        Array *neighbors = g->adj[v];
        size_t degree = array_size(neighbors);
        // Reverse push order lets DFS descend through the first inserted neighbor.
        for (size_t i = 0; i < degree; i++) {
            size_t w;
            array_get(neighbors, depth ? degree - 1 - i : i, &w);
            if (seen[w]) {
                continue;
            }
            status = depth ? stack_push(stack, &w) : queue_enqueue(queue, &w);
            if (status != DS_OK) {
                break;
            }
        }
    }
    stack_destroy(stack);
    queue_destroy(queue);
    free(seen);
    return status;
}

DsStatus graph_bfs(const Graph *g, size_t start, DsVisit visit, void *ctx) {
    return traverse(g, start, visit, ctx, false);
}

DsStatus graph_dfs(const Graph *g, size_t start, DsVisit visit, void *ctx) {
    return traverse(g, start, visit, ctx, true);
}

static int by_weight(const void *a, const void *b) {
    const Edge *x = a, *y = b;
    return (x->weight > y->weight) - (x->weight < y->weight);
}

DsStatus graph_kruskal(const Graph *g, DsVisit visit, void *ctx) {
    if (!g || g->directed || !visit) {
        return DS_INVALID;
    }
    Heap *edges = heap_create(sizeof(Edge), by_weight);
    Dsu *groups = dsu_create(g->n);
    DsStatus status = edges && groups ? DS_OK : DS_NOMEM;
    Edge edge;
    for (size_t i = 0; status == DS_OK && i < array_size(g->edges); i++) {
        array_get(g->edges, i, &edge);
        status = heap_push(edges, &edge);
    }
    // A successful union connects two previously separate components.
    while (status == DS_OK && dsu_count(groups) > 1 && heap_pop(edges, &edge) == DS_OK) {
        if (dsu_union(groups, edge.from, edge.to) == DS_OK) {
            visit(&edge, ctx);
        }
    }
    heap_destroy(edges);
    dsu_destroy(groups);
    return status;
}

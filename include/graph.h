/** @file graph.h
 * Public interface for 16_graph. See modules/16_graph/README.md for invariants and costs.
 */
#ifndef DS_GRAPH_H
#define DS_GRAPH_H
#include "ds.h"
typedef struct Graph Graph;

typedef struct {
    size_t from, to;
    int weight;
} Edge;

// Traversal callbacks receive a size_t vertex. Kruskal emits Edge records.
// Undirected edges may be parallel. Vertex IDs start at zero.

/** Release owned memory. Passing NULL is safe. */
void graph_destroy(Graph *g);

/** Create a directed or undirected graph with positive n and vertices in [0,n). */
Graph *graph_create(size_t n, bool directed);

/** Insert an edge. Return DS_RANGE if either vertex is out of bounds. */
DsStatus graph_add(Graph *g, size_t from, size_t to, int weight);

/** Visit vertices reachable from start in breadth-first order. */
DsStatus graph_bfs(const Graph *g, size_t start, DsVisit visit, void *ctx);

/** Visit vertices reachable from start in depth-first order. */
DsStatus graph_dfs(const Graph *g, size_t start, DsVisit visit, void *ctx);

/** Emit a minimum spanning forest. Directed graphs return DS_INVALID. */
DsStatus graph_kruskal(const Graph *g, DsVisit visit, void *ctx);
#endif

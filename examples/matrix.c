/** @file matrix.c
 * Runnable example for 25_matrix. See modules/25_matrix/README.md for invariants and costs.
 */
#include "matrix.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

static void show(const void *v, void *ctx) {
    (void)ctx;
    printf(" %zu", *(const size_t *)v);
}

int main(void) {
    Matrix *m = matrix_create(3, true);
    CHECK(m);
    CHECK(matrix_put(m, 0, 2, 0) == DS_OK && matrix_put(m, 2, 1, 5) == DS_OK);
    Graph *g = matrix_graph(m);
    CHECK(g);
    printf("BFS from matrix");
    CHECK(graph_bfs(g, 0, show, NULL) == DS_OK);
    puts("");
    graph_destroy(g);
    matrix_destroy(m);
    return 0;
}

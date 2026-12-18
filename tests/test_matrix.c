/** @file test_matrix.c
 * Regression tests for 25_matrix. See modules/25_matrix/README.md for invariants and costs.
 */
#include "matrix.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

static void count(const void *v, void *ctx) {
    (void)v;
    (*(int *)ctx)++;
}

int main(void) {
    assert(!matrix_create(SIZE_MAX, false));
    for (int d = 0; d < 2; d++) {
        Matrix *m = matrix_create(4, d);
        assert(m);
        int x;
        assert(matrix_put(m, 1, 2, 0) == DS_OK && matrix_get(m, 1, 2, &x) == DS_OK &&
               x == 0);
        assert(matrix_get(m, 2, 1, &x) == (d ? DS_MISSING : DS_OK));
        Graph *g = matrix_graph(m);
        assert(g);
        matrix_destroy(m);
        x = 0;
        assert(graph_bfs(g, 2, count, &x) == DS_OK && x == (d ? 1 : 2));
        graph_destroy(g);
    }
    return 0;
}

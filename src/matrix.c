/** @file matrix.c
 * Implementation for 25_matrix. See modules/25_matrix/README.md for invariants and costs.
 */
#include "matrix.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    bool present;
    int weight;
} Cell;

struct Matrix {
    size_t n;
    bool directed;
    Cell *cells;
};

Matrix *matrix_create(size_t n, bool directed) {
    if (!n || n > SIZE_MAX / n / sizeof(Cell)) {
        return NULL;
    }
    Matrix *m = malloc(sizeof *m);
    if (!m) {
        return NULL;
    }
    *m = (Matrix){n, directed, malloc(n * n * sizeof(Cell))};
    if (!m->cells) {
        free(m);
        return NULL;
    }
    memset(m->cells, 0, n * n * sizeof(Cell));
    return m;
}

void matrix_destroy(Matrix *m) {
    if (m) {
        free(m->cells);
    }
    free(m);
}

DsStatus matrix_put(Matrix *m, size_t a, size_t b, int weight) {
    if (!m) {
        return DS_INVALID;
    }
    if (a >= m->n || b >= m->n) {
        return DS_RANGE;
    }
    m->cells[a * m->n + b] = (Cell){true, weight};
    if (!m->directed) {
        m->cells[b * m->n + a] = (Cell){true, weight};
    }
    return DS_OK;
}

DsStatus matrix_get(const Matrix *m, size_t a, size_t b, int *out) {
    if (!m || !out) {
        return DS_INVALID;
    }
    if (a >= m->n || b >= m->n) {
        return DS_RANGE;
    }
    Cell cell = m->cells[a * m->n + b];
    if (!cell.present) {
        return DS_MISSING;
    }
    *out = cell.weight;
    return DS_OK;
}

Graph *matrix_graph(const Matrix *m) {
    if (!m) {
        return NULL;
    }
    Graph *g = graph_create(m->n, m->directed);
    if (!g) {
        return NULL;
    }
    for (size_t i = 0; i < m->n; i++) {
        for (size_t j = m->directed ? 0 : i; j < m->n; j++) {
            Cell c = m->cells[i * m->n + j];
            if (c.present && graph_add(g, i, j, c.weight) != DS_OK) {
                graph_destroy(g);
                return NULL;
            }
        }
    }
    return g;
}

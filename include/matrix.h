/** @file matrix.h
 * Public interface for 25_matrix. See modules/25_matrix/README.md for invariants and costs.
 */
#ifndef DS_MATRIX_H
#define DS_MATRIX_H
#include "ds.h"
#include "graph.h"
typedef struct Matrix Matrix;
// A simple weighted graph. Writing an existing edge updates its weight.
// matrix_graph returns a separate adjacency-list graph owned by the caller.
Matrix *matrix_create(size_t n, bool directed);
void matrix_destroy(Matrix *m);
DsStatus matrix_put(Matrix *m, size_t a, size_t b, int weight);
DsStatus matrix_get(const Matrix *m, size_t a, size_t b, int *out);
Graph *matrix_graph(const Matrix *m);
#endif

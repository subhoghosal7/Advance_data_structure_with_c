# 25 · Adjacency matrix

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Presence is stored independently of weight so an edge of weight zero is valid. Convert to an independent adjacency-list graph to run BFS, DFS and Kruskal. Repeated writes replace the weight.

**Direct dependencies** · [graph](../16_graph/README.md)

[Public API](../../include/matrix.h) · [Implementation](../../src/matrix.c) · [Tests](../../tests/test_matrix.c) · [Example](../../examples/matrix.c)

Link the installed target `CLRS::matrix`. The Make build writes `build/libmatrix.a` under the repository root.

## Build and run

Run these commands in this folder with the repository intact. GNU Make builds prerequisites automatically. Use `./setup.sh` once for pinned lint tools if you have not run the root setup.

```sh
./build.sh
./test.sh
./run.sh
./lint.sh
```

The test command includes [Valgrind leak checks](../../docs/debugging.md). Use `make unit` for functional checks only.

The equivalent targets are `make build`, `make test`, `make run` and `make lint`. The run and test scripts also build any missing prerequisites.

## Expected output

```text
BFS from matrix 0 2 1
```

## Cost and exercise

Edge access O(1). Construction, storage and conversion O(V²).

Reverse a directed edge and rerun BFS from the same start. Check that the converted graph survives after destroying the matrix.

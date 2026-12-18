# 16 · Weighted graph

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Vertices are indices from zero. Adjacency arrays drive BFS and DFS. Kruskal extracts edges from a heap and uses disjoint sets to reject cycles. It emits a forest on disconnected undirected input.

**Direct dependencies** · [array](../04_array/README.md), [queue](../06_queue/README.md), [stack](../05_stack/README.md), [heap](../11_heap/README.md), [dsu](../12_dsu/README.md)

[Public API](../../include/graph.h) · [Implementation](../../src/graph.c) · [Tests](../../tests/test_graph.c) · [Example](../../examples/graph.c)

Link the installed target `CLRS::graph`. The Make build writes `build/libgraph.a` under the repository root.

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
BFS 0 1 2 3
DFS 0 1 3 2
Minimum spanning tree
1 -- 3 costs 1
0 -- 1 costs 2
3 -- 2 costs 3
Total cost 6
```

## Cost and exercise

Traversal O(V + E) time and O(V + E) auxiliary space with duplicate pending vertices. Kruskal O(V + E log(E + 1)) time.

Add a disconnected pair and compare traversal from vertex zero with the forest. Try a negative-weight edge.

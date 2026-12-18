# 13 · Red-black tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

A left-leaning red-black tree represents a balanced multiway tree with colored links. The root is black, red links lean left and every root-to-null path has the same black height.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/rbtree.h) · [Implementation](../../src/rbtree.c) · [Tests](../../tests/test_rbtree.c) · [Example](../../examples/rbtree.c)

Link the installed target `CLRS::rbtree`. The Make build writes `build/librbtree.a` under the repository root.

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
RBTree after deleting 6 1 2 3 4 5 7 8 9
```

## Cost and exercise

Search and updates O(log n). Validation O(n).

Call rb_valid after each insertion and removal. Compare a color flip with an AVL rotation.

# 14 · B-tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

This in-memory B-tree has minimum degree two. Nodes hold one to three keys. Full children split before descent. Deletion borrows or merges on return. All leaves share a depth.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/btree.h) · [Implementation](../../src/btree.c) · [Tests](../../tests/test_btree.c) · [Example](../../examples/btree.c)

Link the installed target `CLRS::btree`. The Make build writes `build/libbtree.a` under the repository root.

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
BTree after deleting 6 1 2 3 4 5 7 8 9
```

## Cost and exercise

Search, insertion and deletion O(log n) with fixed degree. Validation O(n).

Insert 1 through 10 and locate the first root split. Remove them in reverse order and check bt_valid.

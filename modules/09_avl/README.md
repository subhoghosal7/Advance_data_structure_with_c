# 09 · AVL tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

The constructor supplies a balancing function to the BST. Use tree_insert, tree_find and tree_remove. The child heights differ by at most one after each update.

**Direct dependencies** · [bst](../08_bst/README.md)

[Public API](../../include/avl.h) · [Implementation](../../src/avl.c) · [Tests](../../tests/test_avl.c) · [Example](../../examples/avl.c)

Link the installed target `CLRS::avl`. The Make build writes `build/libavl.a` under the repository root.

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
AVL height 3
Level order 4 2 6 1 3 5 7
Sorted      1 2 3 4 5 6 7
```

## Cost and exercise

Search and updates O(log n). A rotation takes O(1).

Insert 3, 1, 2 and trace the double rotation. Compare the result with 1, 2, 3.

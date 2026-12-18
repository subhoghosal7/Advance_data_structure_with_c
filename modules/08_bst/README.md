# 08 · Binary search tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Every left key precedes its parent and every right key follows it. In-order traversal uses a stack. Level order uses a queue.

**Direct dependencies** · [stack](../05_stack/README.md), [queue](../06_queue/README.md)

[Public API](../../include/bst.h) · [Implementation](../../src/bst.c) · [Tests](../../tests/test_bst.c) · [Example](../../examples/bst.c)

Link the installed target `CLRS::bst`. The Make build writes `build/libbst.a` under the repository root.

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
BST height 7
Level order 1 2 3 4 5 6 7
Sorted      1 2 3 4 5 6 7
```

## Cost and exercise

Updates and search O(h) for height h. Traversals O(n).

Insert the median first, then each half recursively. Compare height with sorted insertion.

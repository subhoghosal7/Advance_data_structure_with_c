# 17 · Order-statistic tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Use rb_create, rb_insert and rb_remove. Every rotation recomputes subtree sizes. The left subtree size plus one gives the rank within a subtree. order_rank and order_select use one-based ranks.

**Direct dependencies** · [rbtree](../13_rbtree/README.md)

[Public API](../../include/order.h) · [Implementation](../../src/order.c) · [Tests](../../tests/test_order.c) · [Example](../../examples/order.c)

Link the installed target `CLRS::order`. The Make build writes `build/liborder.a` under the repository root.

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
Median key 4
```

## Cost and exercise

Rank and select O(log n). Storage O(n).

Delete the median from five keys. Verify both middle ranks among the remaining four.

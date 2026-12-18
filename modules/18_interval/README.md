# 18 · Interval tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Store closed integer intervals ordered first by low endpoint and then by high endpoint. The largest high endpoint in a subtree lets interval_overlap discard an entire branch. The function returns one match.

**Direct dependencies** · [rbtree](../13_rbtree/README.md)

[Public API](../../include/interval.h) · [Implementation](../../src/interval.c) · [Tests](../../tests/test_interval.c) · [Example](../../examples/interval.c)

Link the installed target `CLRS::interval`. The Make build writes `build/libinterval.a` under the repository root.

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
[8,9] overlaps [4,8]
```

## Cost and exercise

Insert, delete and find one overlap O(log n). Storage O(n).

Insert [2,5] and query [5,7]. Delete the first interval and repeat. Check interval_valid after each step.

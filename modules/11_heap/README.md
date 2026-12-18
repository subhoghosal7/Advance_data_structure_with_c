# 11 · Binary heap

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Parents precede children under the comparator. The array stores pointers to owned records. Sift up on insertion and down after removal.

**Direct dependencies** · [array](../04_array/README.md)

[Public API](../../include/heap.h) · [Implementation](../../src/heap.c) · [Tests](../../tests/test_heap.c) · [Example](../../examples/heap.c)

Link the installed target `CLRS::heap`. The Make build writes `build/libheap.a` under the repository root.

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
Priority order 1 2 5 8
```

## Cost and exercise

Peek O(1). Push amortized O(log n), pop O(log n).

Reverse the comparator to build a max-priority queue. Include tied priorities.

## More than two children

Use `heap_create_dary(sizeof(int), compare, 4)` for a four-way heap. For arity d ≥ 2 the parent of non-root index i is floor((i − 1) / d). Insertion traverses O(log_d n) levels and extraction compares up to d children per level. The original heap_create constructor still selects two children.

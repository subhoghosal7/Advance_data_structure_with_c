# 29 · Double-ended queue

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

A restricted interface delegates to the doubly linked list. Either endpoint supports insertion or removal of generic records.

**Direct dependencies** · [dlist](../02_dlist/README.md)

[Public API](../../include/deque.h) · [Implementation](../../src/deque.c) · [Tests](../../tests/test_deque.c) · [Example](../../examples/deque.c)

Link the installed target `CLRS::deque`. The Make build writes `build/libdeque.a` under the repository root.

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
Front to back 2 1
```

## Cost and exercise

All four endpoint operations O(1). Space O(n).

Simulate both a stack and a queue by changing only the removal end.

# 06 · Queue

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

First in, first out. The list appends at its tail. The array advances its front offset on dequeue.

**Direct dependencies** · [slist](../01_slist/README.md), [array](../04_array/README.md)

[Public API](../../include/queue.h) · [Implementation](../../src/queue.c) · [Tests](../../tests/test_queue.c) · [Example](../../examples/queue.c)

Link the installed target `CLRS::queue`. The Make build writes `build/libqueue.a` under the repository root.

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
List queue receives A B C D and returns A B C D
Array queue receives A B C D and returns A B C D
```

## Cost and exercise

Enqueue amortized O(1), dequeue O(1).

Interleave enqueues and dequeues until the array wraps around.

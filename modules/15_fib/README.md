# 15 · Fibonacci heap

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Circular root and child lists keep node handles stable. A second child loss triggers a cascading cut. Only use live handles with the owning heap. After a meld the destination owns all transferred handles.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/fib.h) · [Implementation](../../src/fib.c) · [Tests](../../tests/test_fib.c) · [Example](../../examples/fib.c)

Link the installed target `CLRS::fib`. The Make build writes `build/libfib.a` under the repository root.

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
Merged queues after priority change 2 7
```

## Cost and exercise

Insert, peek and meld O(1). Decrease amortized O(1). Extract and removal amortized O(log n).

Meld two heaps with the same comparator, then lower a transferred key in the destination. Never reuse an extracted handle.

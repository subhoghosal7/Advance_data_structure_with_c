# 26 · Fenwick tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

A binary indexed tree keeps sums over blocks defined by the lowest set bit. Point assignments compute a delta. Use zero-based positions and half-open ranges. Inputs are signed 32-bit values, with 64-bit sums.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/fenwick.h) · [Implementation](../../src/fenwick.c) · [Tests](../../tests/test_fenwick.c) · [Example](../../examples/fenwick.c)

Link the installed target `CLRS::fenwick`. The Make build writes `build/libfenwick.a` under the repository root.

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
Sum over [1,4) is 9
```

## Cost and exercise

Point assignment and range sum O(log n). Space O(n).

Compute the sum of [1,4) twice, before and after a negative assignment.

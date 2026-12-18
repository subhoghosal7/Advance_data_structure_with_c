# 20 · Binomial heap

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

One tree per degree represents the binary expansion of the item count. Equal degrees combine by linking the lower priority root beneath the higher priority root. Meld empties the source.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/binomial.h) · [Implementation](../../src/binomial.c) · [Tests](../../tests/test_binomial.c) · [Example](../../examples/binomial.c)

Link the installed target `CLRS::binomial`. The Make build writes `build/libbinomial.a` under the repository root.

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
Merged priorities 1 2 3 4 5 6 7
```

## Cost and exercise

Push, meld and pop O(log n) or better. The implementation scans a fixed machine-word table to identify the minimum.

Meld two four-item heaps. Predict the final root degree. Compare with the Fibonacci heap.

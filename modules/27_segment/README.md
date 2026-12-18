# 27 · Segment tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

The bottom-up array stores n leaves after n internal slots. Peel off boundary nodes and combine whole blocks. This project uses the same half-open API and numeric limits as the Fenwick tree.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/segment.h) · [Implementation](../../src/segment.c) · [Tests](../../tests/test_segment.c) · [Example](../../examples/segment.c)

Link the installed target `CLRS::segment`. The Make build writes `build/libsegment.a` under the repository root.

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

Use an odd number of leaves. Compare each query with project 26 and a direct loop.

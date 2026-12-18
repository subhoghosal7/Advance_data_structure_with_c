# 19 · 2D range tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

A static index sorts points by x. Every subtree stores a second catalog sorted by y. Covered x spans use binary searches on y. The input is copied and must be nonempty. The bounds are inclusive. A null visitor counts matches.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/range.h) · [Implementation](../../src/range.c) · [Tests](../../tests/test_range.c) · [Example](../../examples/range.c)

Link the installed target `CLRS::range`. The Make build writes `build/librange.a` under the repository root.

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
Points in [1,4] x [2,5] (1,2) (3,3)
```

## Cost and exercise

Build O(n log n) with a comparison sort of that cost. Storage O(n log n). Report k matches in O(log² n + k).

Insert duplicate points in the input, rebuild the index and compare a zero-area query with a direct scan.

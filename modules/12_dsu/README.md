# 12 · Disjoint sets

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Each root points to itself. Union by size attaches the smaller set to the larger. Path halving shortens future searches.

**Direct dependencies** · [array](../04_array/README.md)

[Public API](../../include/dsu.h) · [Implementation](../../src/dsu.c) · [Tests](../../tests/test_dsu.c) · [Example](../../examples/dsu.c)

Link the installed target `CLRS::dsu`. The Make build writes `build/libdsu.a` under the repository root.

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
Five students after two merges form 3 groups.
```

## Cost and exercise

Construction O(n). Find and union amortized O(α(n)), where α is the inverse Ackermann function.

Union two members of the same set. Check DS_DUPLICATE and confirm the component count stays unchanged.

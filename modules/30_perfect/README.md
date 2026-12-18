# 30 · Static perfect hashing

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Build an immutable set from distinct 16-bit keys. Select a first-level hash with at most 4n total secondary slots. Each bucket of k keys uses k² slots. A deterministic, bounded parameter search returns NULL on failure. There is no cryptographic use.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/perfect.h) · [Implementation](../../src/perfect.c) · [Tests](../../tests/test_perfect.c) · [Example](../../examples/perfect.c)

Link the installed target `CLRS::perfect`. The Make build writes `build/libperfect.a` under the repository root.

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
ID 21 present yes
```

## Cost and exercise

Worst-case membership O(1) after successful construction. Storage O(n).

Compare queries with the linear-probing table. Try duplicate input and check that construction fails.

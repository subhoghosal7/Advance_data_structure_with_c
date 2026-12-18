# 21 · van Emde Boas tree

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

This integer set stores a minimum outside its clusters. The summary tracks nonempty clusters. Choose 1 to 16 bits for a universe of U keys. Predecessor and successor are strict.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/veb.h) · [Implementation](../../src/veb.c) · [Tests](../../tests/test_veb.c) · [Example](../../examples/veb.c)

Link the installed target `CLRS::veb`. The Make build writes `build/libveb.a` under the repository root.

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
Neighbors of 8 are 3 and 12
```

## Cost and exercise

Eager build and storage O(U). Min and max O(1). Updates and neighbor searches O(log log U).

Remove the smallest key from a cluster. Check the new minimum and the predecessor at the next cluster boundary.

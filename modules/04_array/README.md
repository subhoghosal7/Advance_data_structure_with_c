# 04 · Dynamic array

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

The front offset maps logical positions to physical slots. Growth copies wrapped data in order and resets the offset.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/array.h) · [Implementation](../../src/array.c) · [Tests](../../tests/test_array.c) · [Example](../../examples/array.c)

Link the installed target `CLRS::array`. The Make build writes `build/libarray.a` under the repository root.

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
grade 80.0   size 1   capacity 4
grade 80.5   size 2   capacity 4
grade 81.0   size 3   capacity 4
grade 81.5   size 4   capacity 4
grade 82.0   size 5   capacity 8
grade 82.5   size 6   capacity 8
grade 83.0   size 7   capacity 8
grade 83.5   size 8   capacity 8
grade 84.0   size 9   capacity 16
grade 84.5   size 10   capacity 16
```

## Cost and exercise

Indexing and shift O(1). Append amortized O(1). Middle edits O(n).

Fill four slots, shift twice, then push three more elements to trigger growth.

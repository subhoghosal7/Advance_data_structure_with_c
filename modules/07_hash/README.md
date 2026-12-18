# 07 · Hash table

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

A fixed number of buckets stores separate chains. Equal keys must hash identically. A second put for a key replaces its value.

**Direct dependencies** · [array](../04_array/README.md), [slist](../01_slist/README.md)

[Public API](../../include/hash.h) · [Implementation](../../src/hash.c) · [Tests](../../tests/test_hash.c) · [Example](../../examples/hash.c)

Link the installed target `CLRS::hash`. The Make build writes `build/libhash.a` under the repository root.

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
Three IDs share one bucket. Student 14 scored 89.5.
```

## Cost and exercise

Expected O(1 + n/b) with b buckets under uniform hashing. Worst O(n).

Set the bucket count to one. Update a key and verify that the count stays unchanged.

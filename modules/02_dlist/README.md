# 02 · Doubly linked list

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

The next and previous links must agree. Deleting a middle node connects its two neighbors in both directions.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/dlist.h) · [Implementation](../../src/dlist.c) · [Tests](../../tests/test_dlist.c) · [Example](../../examples/dlist.c)

Link the installed target `CLRS::dlist`. The Make build writes `build/libdlist.a` under the repository root.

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
Reading from the tail
3  Mira
2  Ravi
1  Asha
```

## Cost and exercise

All four end operations O(1). Search O(n).

Remove the middle student and compare forward and reverse visits.

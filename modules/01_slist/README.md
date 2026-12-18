# 01 · Singly linked list

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Each node owns a copy of a value and points to its successor. The last node has no successor. Removing the sole node must clear both endpoints.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/slist.h) · [Implementation](../../src/slist.c) · [Tests](../../tests/test_slist.c) · [Example](../../examples/slist.c)

Link the installed target `CLRS::slist`. The Make build writes `build/libslist.a` under the repository root.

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
Reading from the head
1  Asha
2  Ravi
3  Mira
```

## Cost and exercise

Push at either end and pop front O(1). Search and pop back O(n).

Change the insertion end and verify that the three IDs appear in reverse order.

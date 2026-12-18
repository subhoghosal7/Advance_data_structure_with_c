# 05 · Stack

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Last in, first out. The list uses its head while the array uses its last slot. Select DS_LIST or DS_ARRAY when creating the stack.

**Direct dependencies** · [slist](../01_slist/README.md), [array](../04_array/README.md)

[Public API](../../include/stack.h) · [Implementation](../../src/stack.c) · [Tests](../../tests/test_stack.c) · [Example](../../examples/stack.c)

Link the installed target `CLRS::stack`. The Make build writes `build/libstack.a` under the repository root.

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
List stack receives A B C D and returns D C B A
Array stack receives A B C D and returns D C B A
```

## Cost and exercise

List operations O(1). Array push amortized O(1), pop O(1).

Implement bracket matching and test an unmatched closing bracket on each backend.

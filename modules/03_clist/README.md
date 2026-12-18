# 03 · Circular linked list

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

The tail links to the head, even for a singleton. Stop after the recorded size to avoid looping forever.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/clist.h) · [Implementation](../../src/clist.c) · [Tests](../../tests/test_clist.c) · [Example](../../examples/clist.c)

Link the installed target `CLRS::clist`. The Make build writes `build/libclist.a` under the repository root.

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
After one round-robin rotation
2  Ravi
3  Mira
1  Asha
```

## Cost and exercise

Rotation and append O(1). Pop back O(n).

Rotate four times with three students. Which student is now first?

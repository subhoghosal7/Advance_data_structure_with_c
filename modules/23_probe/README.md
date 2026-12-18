# 23 · Open addressing

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Integer keys start at key modulo capacity. Linear probing continues past deleted slots. A tombstone remembers that a probe may need to continue. Capacity is fixed.

**Direct dependencies** · [array](../04_array/README.md)

[Public API](../../include/probe.h) · [Implementation](../../src/probe.c) · [Tests](../../tests/test_probe.c) · [Example](../../examples/probe.c)

Link the installed target `CLRS::probe`. The Make build writes `build/libprobe.a` under the repository root.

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
Key 4 survives deletion of key 1 and holds 9
```

## Cost and exercise

Expected constant time under suitable key distribution and low occupancy. Worst O(capacity).

Fill the table with colliding keys, delete one and update another. Verify no duplicate appears.

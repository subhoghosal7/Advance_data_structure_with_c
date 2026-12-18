# 24 · Linked-list disjoint sets

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Lists use array indices as links, with n marking the end. Union relabels members of the smaller list. This representation trades faster lookups for slower individual unions.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/linkedsets.h) · [Implementation](../../src/linkedsets.c) · [Tests](../../tests/test_linkedsets.c) · [Example](../../examples/linkedsets.c)

Link the installed target `CLRS::linkedsets`. The Make build writes `build/liblinkedsets.a` under the repository root.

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
Representative of 3 is 1
```

## Cost and exercise

Find O(1). Union O(min(a,b)) for sizes a and b. At most O(n log n) total relabeling.

Compare merge sequences with the forest in project 12. Track how often one student changes representative.

# 28 · Prefix trie

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

Each edge is a lowercase ASCII letter. A terminal flag separates a word from a prefix. Subtree counts support prefix queries. Words have at most 255 characters and the empty word is allowed.

**Direct dependencies** · [Shared C types](../../include/ds.h)

[Public API](../../include/trie.h) · [Implementation](../../src/trie.c) · [Tests](../../tests/test_trie.c) · [Example](../../examples/trie.c)

Link the installed target `CLRS::trie`. The Make build writes `build/libtrie.a` under the repository root.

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
Words beginning with ca 2
```

## Cost and exercise

Insert, remove and prefix count O(L) for word length L with a fixed alphabet. Each node reserves 26 child links.

Insert a, an and ant. Delete an and verify that a and ant remain.

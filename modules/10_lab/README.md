# 10 · Student scheduler

[Project overview](../../README.md) · [Ownership and errors](../../docs/guide.md) · [Development](../../CONTRIBUTING.md)

The queue tracks arrivals, a circular list assigns stations, the hash map stores records, the stack remembers completions and an AVL tree prints sorted IDs.

**Direct dependencies** · [queue](../06_queue/README.md), [clist](../03_clist/README.md), [hash](../07_hash/README.md), [stack](../05_stack/README.md), [avl](../09_avl/README.md)

[Scheduler and embedded checks](../../examples/lab.c) · The Make build writes `build/lab` under the repository root.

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
Arrival order
Station A  17  Mira
Station B  11  Asha
Station A  14  Ravi
Requeued student 14
Completed students by ID
11  Asha
17  Mira
```

## Cost and exercise

With b buckets each completion takes O(log n + n/b + 1) expected time. Printing all results also performs a lookup per record.

Add a station and a student. Update the embedded checks for undo and remaining students.

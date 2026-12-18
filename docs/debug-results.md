# Debug verification for v1.4.0

GCC 14.2 built the 29 tests, 29 examples and scheduler with debug symbols on Debian x86-64. GDB 16.3 connected through Valgrind 3.24.0 using vgdb because native process tracing was unavailable. Every program reached main and returned zero. Memcheck reported zero errors and zero bytes in use at exit for every program. Standalone Memcheck also passed all 59 programs.

The table records the combined run. Allocated bytes are cumulative, not peak memory. Counts can vary between platforms. Reproduce the checks with [the debugging guide](debugging.md).

| Program | Allocations | Frees | Bytes allocated |
|---|---:|---:|---:|
| demo-array | 5 | 5 | 4,360 |
| demo-avl | 35 | 35 | 4,692 |
| demo-binomial | 17 | 17 | 5,420 |
| demo-bst | 35 | 35 | 4,692 |
| demo-btree | 15 | 15 | 4,420 |
| demo-clist | 8 | 8 | 4,248 |
| demo-deque | 7 | 7 | 4,192 |
| demo-direct | 5 | 5 | 4,560 |
| demo-dlist | 8 | 8 | 4,272 |
| demo-dsu | 4 | 4 | 4,232 |
| demo-fenwick | 3 | 3 | 4,160 |
| demo-fib | 7 | 7 | 4,280 |
| demo-graph | 40 | 40 | 5,168 |
| demo-hash | 19 | 19 | 4,436 |
| demo-heap | 8 | 8 | 4,216 |
| demo-interval | 7 | 7 | 4,272 |
| demo-linkedsets | 3 | 3 | 4,272 |
| demo-matrix | 21 | 21 | 4,691 |
| demo-order | 12 | 12 | 4,436 |
| demo-perfect | 7 | 7 | 4,356 |
| demo-probe | 6 | 6 | 4,232 |
| demo-queue | 14 | 14 | 4,272 |
| demo-range | 16 | 16 | 4,504 |
| demo-rbtree | 20 | 20 | 4,676 |
| demo-segment | 3 | 3 | 4,192 |
| demo-slist | 8 | 8 | 4,248 |
| demo-stack | 14 | 14 | 4,272 |
| demo-trie | 9 | 9 | 5,888 |
| demo-veb | 28 | 28 | 4,880 |
| lab | 45 | 45 | 4,966 |
| test-array | 13 | 13 | 65,560 |
| test-avl | 5,563 | 5,563 | 98,688 |
| test-binomial | 20,003 | 20,003 | 401,072 |
| test-bst | 5,563 | 5,563 | 98,688 |
| test-btree | 5,454 | 5,454 | 127,924 |
| test-clist | 6,740 | 6,740 | 67,444 |
| test-deque | 40,002 | 40,002 | 560,040 |
| test-direct | 103 | 103 | 1,256 |
| test-dlist | 7,800 | 7,800 | 109,236 |
| test-dsu | 3 | 3 | 160,056 |
| test-fenwick | 2 | 2 | 1,040 |
| test-fib | 20,003 | 20,003 | 640,064 |
| test-graph | 82 | 82 | 2,664 |
| test-hash | 404 | 404 | 4,528 |
| test-heap | 14,606 | 14,606 | 434,272 |
| test-interval | 10,124 | 10,124 | 323,952 |
| test-linkedsets | 2 | 2 | 32,784 |
| test-matrix | 35 | 35 | 1,296 |
| test-order | 2,001 | 2,001 | 60,040 |
| test-perfect | 3,125 | 3,125 | 557,664 |
| test-probe | 9 | 9 | 200 |
| test-queue | 20,017 | 20,017 | 331,160 |
| test-range | 1,200 | 1,200 | 51,064 |
| test-rbtree | 7,371 | 7,371 | 221,140 |
| test-segment | 2 | 2 | 2,048 |
| test-slist | 7,800 | 7,800 | 78,044 |
| test-stack | 20,017 | 20,017 | 331,160 |
| test-trie | 4 | 4 | 896 |
| test-veb | 3,534 | 3,534 | 105,328 |

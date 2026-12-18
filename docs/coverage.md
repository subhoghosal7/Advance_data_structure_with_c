# Coverage by topic

Use this guide with *Introduction to Algorithms* by Cormen, Leiserson, Rivest and Stein. Chapter numbers vary by edition. See the [fourth edition contents](https://mitpress.ublish.com/book/introduction-to-algorithms-4). The earlier advanced sequence also motivates the Fibonacci heap and van Emde Boas labs.

| Subject | Projects | What students can run |
|---|---|---|
| Heaps and priority queues | 11, 20, 15 | Binary and d-ary heap operations, binomial carries, Fibonacci meld, decrease-key and removal |
| Elementary structures and dynamic tables | 01–06, 29 | Linked variants, resizable circular storage, LIFO, FIFO and double-ended operations |
| Dictionaries | 07, 22, 23, 30 | Chaining, direct access, linear probing with tombstones and static two-level perfect hashing |
| Ordered trees | 08, 09, 13 | BST traversal and deletion, AVL rotations and left-leaning red-black balancing |
| Augmentation | 17, 18 | One-based rank and selection, search for an overlapping closed interval |
| Multiway and integer search | 14, 21 | In-memory degree-two B-tree, bounded van Emde Boas set |
| Disjoint sets | 12, 24 | Weighted list union, union by size and path halving |
| Graph representations | 16, 25 | Adjacency lists and matrices, BFS, DFS and Kruskal |
| Additional range and string indexes | 19, 26–28 | 2D orthogonal range reporting, Fenwick and segment sums, lowercase prefix queries |
| Integration | 10 | Scheduling, lookup, round-robin assignment and undo |

## Scope

The repository covers the principal data-structure families in this study sequence. It does not implement every textbook exercise, algorithm or variant. Examples outside this release include persistent search trees, secondary-storage B-tree I/O, randomized treaps and advanced priority-queue variants from exercises. Projects such as the orthogonal range tree and Fenwick tree extend the core curriculum.

- The binomial heap supports insertion, minimum, extraction and meld. For stable handles and decrease-key, use the Fibonacci heap.
- The interval tree reports one overlap. The 2D range tree reports all points in a rectangle and must be rebuilt after data changes.
- The van Emde Boas set eagerly allocates a universe of up to 65,536 keys. The perfect-hash exercise uses distinct 16-bit integers and bounded construction attempts.
- The order-statistic tree uses the red-black implementation. The interval tree uses a separate constructor so it can maintain endpoint metadata safely.
- Costs assume fixed-width records and constant-time comparison. Sanitizers and tests check representative behavior, not a formal proof of correctness.

# Release history

## 1.5.0

- Run Valgrind by default in the root and module test commands and in CTest.
- Add a test that injects a deliberate leak into a temporary demo and verifies the failure.
- Keep functional-only checks available through `make unit`.

## 1.4.0

- Added isolated debug builds and GDB, Memcheck and combined vgdb checks for every module.
- Added per-program diagnostics, a debugging lab and a GitHub Actions job for debugger logs.

## 1.3.1

- Avoid duplicate main definitions when a pre-1.3 build directory remains after an upgrade.
- Recompile once when adopting the shared layout and isolate generated dependencies in build/deps/.
- Restrict each executable to one source entry point and its required archives.

## 1.3.0

- Consolidated implementations, headers, tests and examples into shared directories.
- Moved numbered lessons and their launchers under modules/ while preserving Make targets and installed library names.
- Updated the CMake builds, lint rules and documentation links.

## 1.2.0

- Added 14 teaching packages covering augmentation, search, hashing, priority queues and alternate representations.
- Extended the binary heap to support configurable arity.
- Added a Git history, topic map and 30 independently runnable folders.


## 1.1.0

- Added binary heap, disjoint sets, left-leaning red-black tree, degree-two B-tree, Fibonacci heap and weighted graph libraries.
- Added BFS, DFS and Kruskal examples and tests.
- Added local scripts and documentation for each project, pinned developer tools, strict linting, CMake exports, CTest and CPack.
- Preserved the original nine library APIs and scheduler.

## 1.0.0

- Introduced the three lists, array, stack, queue, hash table, BST, AVL and student scheduler.

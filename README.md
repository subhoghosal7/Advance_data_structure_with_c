# Advance_data_structure_with_c

**29 reusable C17 libraries · 30 teaching projects · MIT license**

[Student guide](docs/guide.md) · [Development workflow](CONTRIBUTING.md) · [Release notes](CHANGELOG.md) · [License](LICENSE)

Start with a singly linked list. Reuse it in a queue, walk a binary search tree with that queue, then visit a graph with the same code. The graph project combines five earlier libraries to explore traversal and minimum spanning forests.

These original teaching examples are inspired by *Introduction to Algorithms* by Cormen, Leiserson, Rivest and Stein. The collection also includes AVL trees and other supplementary exercises.

[CLRS coverage and implementation limits](docs/coverage.md) · [Git workflow](docs/git.md)

## Quick start on Ubuntu 24.04

Install the compiler, GNU Make, archive tools and optional development prerequisites.

```sh
sudo apt update
sudo apt install -y build-essential git unzip python3 python3-venv
```

After downloading the source ZIP, extract it into a fresh directory and enter the project.

```sh
unzip ~/Downloads/Advance_data_structure_with_c.zip
cd Advance_data_structure_with_c
git status
```

From the extracted project root, start with the first list. This path needs only a C17 compiler, GNU Make, Bash and binutils.

```sh
cd 01_slist
./build.sh
./test.sh
./run.sh
cd ..
```

For the full development workflow, run the following in the repository root. Setup downloads pinned CMake and clang-format packages into a local Python environment. It leaves the system compiler unchanged.

```sh
./setup.sh
source .venv/bin/activate
./build.sh -j4
./lint.sh
./test.sh
./run.sh
```

The scripts work without activation after setup. Plain builds, tests and demos work offline. Use `deactivate` when finished if you activated the environment.

## Learning sequence

Every numbered folder includes its own README, Makefile and five executable scripts. Keep the folders together. Running one project builds its dependency chain through the shared Makefile. The first three lists use separate node layouts so you can compare the pointer operations.

| Project | Run from the root | Direct dependencies |
|---|---|---|
| [01 · Singly linked list](01_slist/README.md) | `make slist` | Shared types |
| [02 · Doubly linked list](02_dlist/README.md) | `make dlist` | Shared types |
| [03 · Circular linked list](03_clist/README.md) | `make clist` | Shared types |
| [04 · Dynamic array](04_array/README.md) | `make array` | Shared types |
| [05 · Stack](05_stack/README.md) | `make stack` | slist array |
| [06 · Queue](06_queue/README.md) | `make queue` | slist array |
| [07 · Hash table](07_hash/README.md) | `make hash` | array slist |
| [08 · Binary search tree](08_bst/README.md) | `make bst` | stack queue |
| [09 · AVL tree](09_avl/README.md) | `make avl` | bst |
| [10 · Student scheduler](10_lab/README.md) | `make lab` | queue clist hash stack avl |
| [11 · Binary and d-ary heap](11_heap/README.md) | `make heap` | array |
| [12 · Disjoint sets](12_dsu/README.md) | `make dsu` | array |
| [13 · Red-black tree](13_rbtree/README.md) | `make rbtree` | Shared types |
| [14 · B-tree](14_btree/README.md) | `make btree` | Shared types |
| [15 · Fibonacci heap](15_fib/README.md) | `make fib` | Shared types |
| [16 · Weighted graph](16_graph/README.md) | `make graph` | array queue stack heap dsu |
| [17 · Order-statistic tree](17_order/README.md) | `make order` | rbtree |
| [18 · Interval tree](18_interval/README.md) | `make interval` | rbtree |
| [19 · 2D range tree](19_range/README.md) | `make range` | Shared types |
| [20 · Binomial heap](20_binomial/README.md) | `make binomial` | Shared types |
| [21 · van Emde Boas tree](21_veb/README.md) | `make veb` | Shared types |
| [22 · Direct-address table](22_direct/README.md) | `make direct` | array |
| [23 · Open addressing](23_probe/README.md) | `make probe` | array |
| [24 · Linked-list disjoint sets](24_linkedsets/README.md) | `make linkedsets` | Shared types |
| [25 · Adjacency matrix](25_matrix/README.md) | `make matrix` | graph |
| [26 · Fenwick tree](26_fenwick/README.md) | `make fenwick` | Shared types |
| [27 · Segment tree](27_segment/README.md) | `make segment` | Shared types |
| [28 · Prefix trie](28_trie/README.md) | `make trie` | Shared types |
| [29 · Double-ended queue](29_deque/README.md) | `make deque` | dlist |
| [30 · Static perfect hashing](30_perfect/README.md) | `make perfect` | Shared types |

## Development commands

| Command | Result |
|---|---|
| `make env` | Create or refresh the local tools from [requirements-dev.txt](requirements-dev.txt) |
| `make check` | Check formatting, compile with extra warnings, run tests, demos and the lab |
| `make format` | Rewrite C source and headers using [.clang-format](.clang-format) |
| `make sanitize` | Run AddressSanitizer and UndefinedBehaviorSanitizer on Linux |
| `make allocations` | Check direct malloc/free counts with GNU ld wrapping |
| `scripts/verify-modules.sh` | Exercise the build, lint, test and run scripts in each numbered folder |
| `scripts/verify-install.sh` | Build with CMake, run CTest, install locally and verify a separate consumer |
| `make package` | Generate a platform-specific archive under `build/package/` using CPack |
| `make clean` | Remove build outputs, including the local installation, while keeping the environment |

Keep assertions enabled in Make builds. Clean before changing compiler or flags. Allocation counts cannot detect every memory error. The GitHub workflow runs GCC and Clang checks on Ubuntu.

## Install and reuse

Run `scripts/verify-install.sh` to install headers, static libraries and a versioned CMake configuration under `build/local`. No administrator privileges are necessary. See the [external example](examples/consumer/CMakeLists.txt) for a separate application. Point its CMake invocation at the install prefix with `-DCMAKE_PREFIX_PATH=/absolute/path/to/build/local`.

```cmake
find_package(CLRS 1.1 CONFIG REQUIRED COMPONENTS graph)
target_link_libraries(campus PRIVATE CLRS::graph)
```

The graph target pulls in the array, stack, queue, heap and disjoint-set targets plus the singly linked list. The Make build uses short archive names. The installed CMake archives use a `libclrs_` prefix to avoid collisions.

## Use a library in your own program

Create `first.c` in the repository root.

```c
#include "slist.h"
#include <stdio.h>

int main(void) {
    SList *items = slist_create(sizeof(int));
    if (!items) return 1;

    int value = 42;
    DsStatus status = slist_push_back(items, &value);
    if (status == DS_OK) {
        value = 0;
        status = slist_pop_front(items, &value);
        if (status == DS_OK) printf("%d\n", value);
    }
    slist_destroy(items);
    return status != DS_OK;
}
```

```sh
make build/libslist.a
cc -std=c17 -Iinclude -I01_slist first.c build/libslist.a -o build/first
./build/first
```

## Git history

The included repository starts on `main`. Compare `v1.1.0` and `v1.2.0` with `git diff --stat v1.1.0 v1.2.0`. Use `git log --oneline --decorate` to inspect the changes. There is no configured remote.

## Boundaries

Generic containers copy fixed-width values shallowly. Keep pointed-to data alive. Graph vertices and disjoint-set members use integer indices. The hash table has a fixed bucket count. Deeply skewed BSTs can exhaust the C call stack. The B-tree is in memory. Read the [student guide](docs/guide.md) and each package README before extending the examples.

## License

[MIT](LICENSE) · An independent educational project with no affiliation to the textbook authors or publisher.

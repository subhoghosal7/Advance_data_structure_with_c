# Contributing to Advance_data_structure_with_c

## One small iteration

1. Choose one observable behavior. Write a short user story and a concrete acceptance example in an issue. Identify the earliest library that can supply the operation.
2. Add a failing test to that library. Include the empty case, a normal case and a boundary. For a new data structure, state its invariant before coding.
3. Implement only that behavior. Reuse public operations from previous packages. Add direct dependencies to CMakeLists.txt and the corresponding archive order to the root Makefile. Avoid cycles. AVL uses the private BST balancing interface. Order statistics and interval search use the private red-black augmentation interface.
4. Run the local scripts, update the folder README and record the expected output. Check the package that depends on the change. For instance, after changing array growth run the queue and graph suites.
5. Run the full checks below. Open a focused pull request with test evidence, complexity and any ownership changes. After review, record the outcome in the changelog and decide on the next increment.

## File placement

For a library named xyz use `src/xyz.c`, `include/xyz.h`, `tests/test_xyz.c` and `examples/xyz.c`. Keep private headers under `src/`. Put the README and local launchers under `modules/NN_xyz/`. Register the target in both root build systems and update the learning sequence.

## C conventions

Use ISO C17. Public functions use a module prefix and lower snake case, such as `queue_enqueue`. Types use PascalCase, status constants use the DS_ prefix, and private functions are static. Retain the shared tree_ API for BST and AVL operations. Use descriptive identifiers for ownership and links. Short loop indices are acceptable in local loops.

Document return codes, pointer lifetimes, cleanup and non-obvious invariants. Validate input before mutation and release temporary allocations on every error path. Do not compare integers using subtraction when overflow is possible. Keep implementation structures out of public headers. Format with the pinned clang-format version.

## Local verification

```sh
./setup.sh
make format
make check
make sanitize
make allocations
scripts/verify-modules.sh
scripts/verify-install.sh
make package
```

Run the memory checks on Linux with GNU binutils. Build from a clean directory when switching compilers. The GitHub Actions workflow repeats the compiler checks on push and pull request.

## Releases

Use semantic versioning. Change the version in CMakeLists.txt, update CHANGELOG.md and verify the installed consumer. Distribute a clean source ZIP without build outputs or the local environment. A CPack binary archive is specific to the build platform.

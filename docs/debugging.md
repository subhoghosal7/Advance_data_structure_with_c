# Debugging and memory checks

The debug build uses GCC or Clang with C17, warnings as errors, no optimization, full debug symbols and frame pointers. Debug files live under `build/debug/`. This keeps Memcheck separate from AddressSanitizer. Compilation needs neither debugger. The standard test command requires Valgrind. GDB remains optional.

## Install on Ubuntu 24.04

```sh
sudo apt update
sudo apt install -y build-essential gdb valgrind libc6-dbg
```

Use matching libc debug symbols for the installed system libraries. The checks also use Bash, GNU Make, coreutils and xargs.

## Run from the repository root

| Command | Purpose |
|---|---|
| `make test` | Run functional tests and memory checks. Any leak fails the suite. |
| `make -j4 debug` | Build debug binaries only |
| `make gdb` | Launch each program in GDB, break at main, save a backtrace and verify a zero exit |
| `make valgrind` | Run each program under Memcheck with full leak checks and origin tracking |
| `make vgdb` | Connect GDB to the Valgrind server and check both results in a single run |
| `make vgdb MODULE=hash` | Check just the hash test and example |
| `make -C modules/03_clist valgrind` | Check the circular list from its lesson directory |
| `make vgdb MODULE=lab` | Check the scheduler with its embedded assertions |

A complete run includes 29 tests, 29 demos and the scheduler. Debug checks compile missing dependencies automatically. For a full check after switching compilers, run `make clean` first. A direct GDB run needs permission to trace child processes. When direct tracing is unavailable, use `make vgdb` if the Valgrind remote protocol is available.

## Interpret results

Look in `build/debug/logs/gdb/`, `build/debug/logs/valgrind/` or `build/debug/logs/vgdb/`. Each program has a separate log. The GDB log includes the source location and backtrace at main. Signals or nonzero exits fail the check. The Memcheck log shows allocation counts, bytes left at exit and a final error summary. All leak kinds, including still-reachable memory, count as errors. Treat a clean run as evidence for the tested paths only.

```sh
make vgdb MODULE=slist
cat build/debug/logs/vgdb/test-slist.gdb
cat build/debug/logs/vgdb/test-slist.memcheck
```

The default is two concurrent programs with a 180-second timeout per debugger command. For serial, slower checks use `DEBUG_JOBS=1 DEBUG_TIMEOUT=600 make vgdb`. Stop other runs of the same mode before reusing those log files.

## Inspect a list in GDB

```sh
make debug MODULE=slist
gdb -q build/debug/test-slist
```

At the GDB prompt, try the following commands.

```gdb
break unlink_node
run
print list->count
print node
print prev
bt
next
continue
quit
```

The predecessor is NULL for a head removal. The node being removed must exist. Inspect its fields before it is freed. For the hash table, break at `release` in `build/debug/test-hash` to see the map reclaim the key and value buffers stored in each chain.

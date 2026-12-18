#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
export PATH="$PWD/.venv/bin:$PATH"
prefix="$PWD/build/local"
cmake -S . -B build/cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build/cmake --parallel 4
ctest --test-dir build/cmake --output-on-failure
cmake --install build/cmake --prefix "$prefix"
cmake -S examples/consumer -B build/consumer -DCMAKE_PREFIX_PATH="$prefix"
cmake --build build/consumer
./build/consumer/campus

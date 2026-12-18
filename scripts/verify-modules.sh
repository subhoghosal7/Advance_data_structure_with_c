#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
for dir in modules/[0-9][0-9]_*; do
    for task in build lint test run; do
        "$dir/$task.sh" --silent
    done
    echo "Verified $dir"
done

#!/usr/bin/env bash
# Simulate dependency files left by the numbered source layout in a temporary copy.
set -euo pipefail
cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cp -R Makefile src include tests examples "$work/"
cd "$work"
mkdir -p build 01_slist 10_lab
for pair in 'demo-slist 01_slist/demo.c' 'test-slist 01_slist/test.c' 'lab 10_lab/demo.c'; do
    read -r target old_source <<< "$pair"
    printf '#error legacy entry point must never compile\n' > "$old_source"
    printf 'build/%s: %s\n' "$target" "$old_source" > "build/$target.d"
done
# The old implementation may have been removed during a Git checkout.
printf 'build/slist.o: 01_slist/slist.c\n' > build/slist.d
make -s slist lab
# Even an unexpected extra C prerequisite must never enter the link command.
printf 'build/demo-slist: 01_slist/demo.c\n' >> build/deps/demo-slist.d
touch 01_slist/demo.c
make -s -B build/demo-slist
./build/demo-slist
make -q build/demo-slist

#!/usr/bin/env bash
# Prove that a leaking demo fails the standard test command, even when it exits zero.
set -euo pipefail
cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cp -R Makefile test.sh scripts src include tests examples "$work/"
cd "$work"
cat > examples/slist.c <<'FIXTURE'
#include <stdlib.h>

int main(void) {
    unsigned char *p = malloc(13);
    if (!p) {
        return 1;
    }
    *(volatile unsigned char *)p = 42;
    return 0; /* Intentionally omit free in this temporary copy. */
}
FIXTURE
if ./test.sh -s MODULE=slist >check.log 2>&1; then
    echo "Unexpected success for a leaking demo" >&2
    exit 1
fi
if ! grep -q 'definitely lost: 13 bytes in 1 blocks' build/debug/logs/valgrind/demo-slist.memcheck; then
    cat check.log >&2
    exit 1
fi
echo "PASS standard test command rejected a deliberate 13-byte leak"

#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
for cmd in gcc make ar python3; do
    command -v "$cmd" >/dev/null || { echo "Missing $cmd. See README.md for build dependencies." >&2; exit 1; }
done
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements-dev.txt
echo 'Run source .venv/bin/activate to use the pinned tools.'

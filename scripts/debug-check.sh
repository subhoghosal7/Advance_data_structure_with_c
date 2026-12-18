#!/usr/bin/env bash
# Run each binary separately so failures retain their own diagnostics.
set -euo pipefail
cd "$(dirname "$0")/.."
mode=${1:?Expected gdb, valgrind or vgdb}
shift
export LC_ALL=C DEBUGINFOD_URLS=
logs="build/debug/logs/$mode"
case "$mode" in
    gdb) tools=(gdb timeout) ;;
    valgrind) tools=(valgrind timeout) ;;
    vgdb) tools=(gdb valgrind vgdb timeout) ;;
    *) echo "Unknown debug mode $mode" >&2; exit 2 ;;
esac
for tool in "${tools[@]}"; do
    command -v "$tool" >/dev/null || { echo "Missing $tool. See docs/debugging.md" >&2; exit 2; }
done
mkdir -p "$logs"
if [[ ${1:-} != --single ]]; then
    (( $# > 0 )) || { echo "No programs selected" >&2; exit 2; }
    printf '%s\0' "$@" | xargs -0 -P "${DEBUG_JOBS:-2}" -n 1 ./scripts/debug-check.sh "$mode" --single
    echo "PASS $mode ($# programs)"
    exit 0
fi
program=$2
log="$logs/${program##*/}"
limit=${DEBUG_TIMEOUT:-180}
pid=
finish() {
    if [[ -n "$pid" ]]; then
        kill -KILL "$pid" 2>/dev/null || true
        wait "$pid" 2>/dev/null || true
    fi
}
trap finish EXIT
fail() {
    echo "FAIL $mode $program. See $log.*" >&2
    tail -n 24 "$log".* >&2 || true
    exit 1
}
memcheck=(valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all
    --errors-for-leak-kinds=all --track-origins=yes --error-exitcode=97
    --log-file="$log.memcheck")
debugger=(timeout "$limit" gdb -nx -q -batch -iex 'set auto-load off')
case "$mode" in
    gdb)
        "${debugger[@]}" -ex "set \$remote_session = 0" -x scripts/debug.gdb \
            "$program" >"$log.gdb" 2>&1 || fail
        ;;
    valgrind)
        timeout "$limit" "${memcheck[@]}" "$program" >"$log.output" 2>&1 || fail
        ;;
    vgdb)
        # GDB communicates through Valgrind's remote protocol.
        : >"$log.memcheck"
        "${memcheck[@]}" --vgdb=yes --vgdb-error=0 "$program" >"$log.output" 2>&1 &
        pid=$!
        for ((i=0; i<500; i++)); do
            if [[ -f "$log.memcheck" ]] && grep -q "vgdb --pid=$pid" "$log.memcheck"; then
                break
            fi
            kill -0 "$pid" 2>/dev/null || fail
            sleep 0.02
        done
        "${debugger[@]}" -ex "set \$remote_session = 1" \
            -ex "target remote | vgdb --max-invoke-ms=0 --pid=$pid" \
            -x scripts/debug.gdb "$program" >"$log.gdb" 2>&1 || fail
        wait "$pid" || fail
        pid=
        ;;
esac
if [[ "$mode" != valgrind ]]; then
    grep -q 'GDB exit status 0' "$log.gdb" || fail
fi
if [[ "$mode" != gdb ]]; then
    grep -q 'ERROR SUMMARY: 0 errors' "$log.memcheck" || fail
    grep -q 'in use at exit: 0 bytes in 0 blocks' "$log.memcheck" || fail
fi
echo "PASS $mode $program"

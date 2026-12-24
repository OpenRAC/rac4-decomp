#!/usr/bin/env bash
# Build all C objects, then regenerate both version reports from those objects.
#   bash tools/build_all.sh                         (Windows Git Bash)
#   bash tools/docker/run.sh bash tools/build_all.sh (Linux/macOS)
set -euo pipefail
cd "$(dirname "$0")/.."

fail() { printf 'build_all: %s\n' "$*" >&2; exit 1; }

# The component builders replace their output directories. Refuse links to
# another worktree so a full build cannot overwrite that worktree's objects.
for path in build build/obj build/libgcc build/libm; do
    [ ! -L "$path" ] || fail "refusing linked output $path; use a worktree with its own build directory"
done

mkdir -p build/tmp
if [ -z "${TMPDIR:-}" ]; then
    export TMPDIR="$(cygpath -w "$PWD/build/tmp" 2>/dev/null || printf '%s' "$PWD/build/tmp")"
fi
# Isolated compiler profiles otherwise accumulate one WSL scratch directory
# per source file; the project helper verifies each path before removing it.
export RAC4_CC_CLEAN_TEMP=${RAC4_CC_CLEAN_TEMP:-1}

# Do not let the full build fall back to one compiler job in the container.
if [ -z "${JOBS:-}" ]; then
    detected=$(getconf _NPROCESSORS_ONLN 2>/dev/null || printf '1')
    case "$detected" in ''|*[!0-9]*) detected=1 ;; esac
    [ "$detected" -ge 1 ] || detected=1
    [ "$detected" -le 8 ] || detected=8
    JOBS=$detected
fi
case "$JOBS" in ''|*[!0-9]*) fail 'JOBS must be a positive integer' ;; esac
[ "$JOBS" -ge 1 ] || fail 'JOBS must be a positive integer'
export JOBS
printf 'build_all: JOBS=%s\n' "$JOBS"

if [ -n "${PYTHON:-}" ]; then
    py=("$PYTHON")
elif [[ "$(uname -s)" =~ ^(MINGW|MSYS|CYGWIN) ]] && [ -x venv/Scripts/python.exe ]; then
    py=(venv/Scripts/python.exe)
elif [ -x venv/bin/python ]; then
    py=(venv/bin/python)
elif command -v python3 >/dev/null 2>&1; then
    py=(python3)
elif command -v python >/dev/null 2>&1; then
    py=(python)
else
    fail 'Python not found'
fi

libm_headers=${LIBM_INC:-private/newlib/newlib/libc/include}
[ -f "$libm_headers/errno.h" ] && [ -f private/include/stddef.h ] ||
    fail 'newlib headers missing; run bash tools/get_newlib.sh once before the full build'

# The isolated compilers are private build inputs, not outputs. Verify all
# pinned files now so one missing profile does not waste a long game build.
"${py[@]}" - <<'PY'
import hashlib
import os
import sys
from pathlib import Path

sys.path.insert(0, 'tools')
import ee29_01
import ee296
import ee32_040921

profiles = (
    ('@ee29-01', 'EE29_01_ROOT', 'build/isolated/ee-gcc2.9-991111-01', ee29_01.FILES),
    ('@ee296', 'EE296_ROOT', 'build/isolated/ee-gcc2.96', ee296.FILES),
    ('@ee32-040921', 'EE32_040921_ROOT', 'build/isolated/ee-gcc3.2-040921', ee32_040921.FILES),
)
for label, variable, default, files in profiles:
    root = Path(os.environ.get(variable, default))
    for relative, expected in files.items():
        path = root / relative
        if not path.is_file() or hashlib.sha256(path.read_bytes()).hexdigest() != expected:
            sys.exit(f'build_all: {label} missing or unverified profile file: {path} (docs/build/toolchain.md)')
print('build_all: isolated compiler profiles verified')
PY

# Check both private retail dumps before starting the long compilation.
"${py[@]}" tools/levels.py --version us check
"${py[@]}" tools/levels.py --version pal check

echo 'build_all: compiling game C'
bash tools/build.sh
echo 'build_all: compiling libgcc'
bash tools/build_libgcc.sh
echo 'build_all: compiling libm'
bash tools/build_libm.sh

echo 'build_all: auditing and refreshing both reports'
"${py[@]}" tools/audit_matches.py
"${py[@]}" tools/match_map.py --version us --write --check
"${py[@]}" tools/match_map.py --version pal --write --check
"${py[@]}" tools/progress.py --version us --write --check
"${py[@]}" tools/progress.py --version pal --write --check
echo "build_all: checking the loader's calls and data addresses on both discs"
"${py[@]}" tools/audit_loader_relocs.py
printf 'build_all: game, libgcc, libm, and both progress reports complete\n'

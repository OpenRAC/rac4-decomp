#!/usr/bin/env bash
# Compile every src/**/*.c with the matching compiler into build/obj/.
#   bash tools/docker/run.sh bash tools/build.sh      (Linux/macOS)
#   JOBS=32 bash tools/build.sh                       (files compiled at a time; default 1)
#   OBJ_CACHE=DIR bash tools/build.sh                 (reuse the objects of unchanged files)
# Compiler: SN GCC 2.95.3 v1.36 from the ProDG 3.01 mirror, -O2 -G8 -fopt-stack
# (SN-only flag: 8-byte register save slots, as retail; found by the UYA decomp).
set -euo pipefail
cd "$(dirname "$0")/.."
export WINEDEBUG=-all
rm -rf build/obj && mkdir -p build/obj
# OBJ_CACHE keeps every object in a folder named after all that tools/cc.sh compiles with apart
# from the C files: tools/, include/ (a file's names/ headers go into its own key), src/'s other files, .crow/, requirements.txt and
# OBJ_CACHE_SALT (what lies outside the repository, as the toolchain's commits). An object is
# taken back when its file, path and that folder are unchanged; anything else is compiled again.
# Each object is written whole (a temporary name renamed into place: builds at once share the
# folder) and one taken back gets the time of now: delete what has not been used for a while to
# empty it (CI: .crow/scripts/lib.sh, kept).
if [ -n "${OBJ_CACHE:-}" ]; then
    inputs=$({
        printf '%s\n' "${OBJ_CACHE_SALT:-}"
        git ls-files -z -- tools include .crow requirements.txt \
            | grep -zvE '^include/(names/|bytematch_names\.h$)' | xargs -0 sha256sum
        git ls-files -z -- src | grep -zv '\.c$' | xargs -0 -r sha256sum
    } | sha256sum | cut -c1-24)
    export OBJ_DIR=$OBJ_CACHE/$inputs
    mkdir -p "$OBJ_DIR" && touch "$OBJ_DIR"
    echo "object cache: $OBJ_DIR"
fi
one() {
    f=$1
    o=build/obj/$(echo "${f#src/}" | tr '/' '_' | sed 's/\.c$/.o/')
    if [ -n "${OBJ_DIR:-}" ]; then
        # with the headers of include/names/ that it includes: a new name recompiles only their users
        names=$(sed -n 's|^#include "\(names/.*\.h\)"|include/\1|p' "$f")
        # shellcheck disable=SC2086
        key=$({ printf '%s\n' "$f"; cat "$f" $names; } | sha256sum | cut -c1-40)
        if cp "$OBJ_DIR/$key.o" "$o" 2> /dev/null; then
            touch "$OBJ_DIR/$key.o"
            echo "$f" >> build/obj/.from-cache
            return 0
        fi
    fi
    # a file may add flags with a first-lines comment:  /* cflags: -mno-split-addresses */
    extra=$(head -3 "$f" | sed -n 's#^/\* cflags: \(.*\) \*/#\1#p')
    bash tools/cc.sh "$f" "$o" $extra || return
    # Kept for the next build if the folder is still there; a run may prune it meanwhile.
    if [ -n "${OBJ_DIR:-}" ]; then
        { cp "$o" "$OBJ_DIR/$key.o.$$" && mv -f "$OBJ_DIR/$key.o.$$" "$OBJ_DIR/$key.o"; } 2> /dev/null || true
    fi
}
export -f one
files=$(find src -name '*.c' -not -path 'src/libgcc/*' -not -path 'src/libm/*' | sort)
echo "$files" | xargs -P "${JOBS:-1}" -I{} bash -c 'one "$1"' _ {}
echo "compiled $(echo "$files" | wc -l | tr -d ' ') files into build/obj/"
if [ -n "${OBJ_DIR:-}" ]; then
    echo "$(wc -l < build/obj/.from-cache 2> /dev/null || echo 0) of them from the object cache"
    rm -f build/obj/.from-cache
fi

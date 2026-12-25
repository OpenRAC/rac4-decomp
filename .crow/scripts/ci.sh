#!/usr/bin/env bash
# The jobs of Crow CI (.crow/*.yaml), one per workflow:
#
#   .crow/scripts/ci.sh checks     tool tests, build scripts parse, tools compile
#   .crow/scripts/ci.sh progress   the repository's rules, and the committed progress reports are current and valid
#   .crow/scripts/ci.sh publish    progress, then the reports go to the progress branch
#   .crow/scripts/ci.sh build      the game built from the agent's discs (none: it fails)
#
# A pull request is checked as it will land: merged into its target. checks, progress and
# publish take their tools from pixi (lib.sh); build has them in its image.
set -euo pipefail

job=${1:?usage: ci.sh checks|progress|publish|build}

# --- this repository ---

ci_name=rac4-decomp
base_branch=main

# shellcheck source=.crow/scripts/lib.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib.sh"

# The versions (docs/build/levels.md). us is the primary.
versions=(us pal)
# Each version's disc image on the agent, its SHA-256, and its name in baserom/.
declare -A discs=(
    [us]="rac4-ntsc.iso dda48512e9b7609f69a49146ab239c4ebda7f13cf3d06397f19f6f3ce155a42b"
    [pal]="rac4-pal.iso 4173e108f618cbf52740546dd061b0008d57ac9475d837216064aef7e6ddaebe"
)
declare -A baserom=([us]=SCUS_974.65.iso [pal]=SCES_532.85.iso)

# --- checks ---

job_checks() {
    say "Tool tests"
    python3 -m unittest discover -b -q -s tools -p 'test_*.py'
    python3 -m unittest discover -b -q -s tests -p 'test_*.py'
    say "Build scripts parse"
    bash -n tools/build_all.sh tools/build.sh tools/build_libgcc.sh tools/build_libm.sh
    echo "ok"
    say "Tools compile"
    python3 - << 'PY'
import py_compile
from pathlib import Path
files = sorted({*Path("tools").glob("*.py"), *Path("tests").glob("*.py")})
for f in files:
    py_compile.compile(str(f), doraise=True)
print(f"{len(files)} files compile")
PY
}

# --- progress ---

# The reports as the progress branch holds them: progress/'s layout.
stage_reports() {
    rm -rf "$reports"
    mkdir -p "$reports/pal"
    cp progress/report.json "$reports/"
    cp progress/pal/report.json "$reports/pal/"
    python3 .crow/scripts/reports.py index "$reports" SCUS_974.65 \
        SCUS_974.65=report.json SCES_532.85=pal/report.json
}

# The committed reports (progress/, tools/progress.py). They count from src/, nonmatching/ and
# the committed tables, so no disc is needed. Each fails when src/ changed without making the
# maps and the reports again.
job_progress() {
    local version
    say "Repository rules"
    python3 tools/check_repository.py
    say "The committed reports are current"
    for version in "${versions[@]}"; do
        quiet "progress-$version" python3 tools/progress.py --version "$version" --check
        echo "$version: current"
    done
    stage_reports
    check_reports
}

# --- build ---

# The build step's Debian packages and Python requirements (lib.sh, setup_debian).
debian_packages=(ca-certificates curl git make patch xz-utils gcc g++ python3 python3-venv python3-dev wine)
debian_requirements=requirements.txt

# SN ProDG's mirrors (docs/build/toolchain.md), at fixed commits.
sn_301_url=https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01
sn_301_commit=d74f6fe08d24e7cf0df48cb570d85ad04db167c5
sn_24_url=https://github.com/AngheloAlf/sce_ps2_sdk_24
sn_24_commit=5c8bdf31f6bdd82ba4456413594198b5bd469f43
# The isolated compilers' public archives (docs/build/toolchain.md). The tools check every file
# they use by SHA-256 too.
compilers_url=https://github.com/decompme/compilers/releases/download/compilers
declare -A compiler_sha256=(
    [ee-gcc2.9-991111-01.tar.xz]=ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8
    [ee-gcc2.9-991111-01-dtls13010.tar.gz]=3ab52a7ea962100f2a7df3e04d3e7a758aad669eb365251682e769b755d9d586
    [ee-gcc2.96.tar.xz]=0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a
    [ee-gcc3.2-040921.tar.xz]=8c60ca7482523190e999524a7e4de2379dcf7ffee543c1b5663bfdf6a80ebf0f
)

# A mirror at its commit, kept in the cache, linked into toolchain/NAME.
sn_mirror() {
    local name=$1 url=$2 commit=$3 dir=$cache/mirrors/$1-$3
    lock_cache
    if [ ! -d "$dir" ]; then
        rm -rf "$dir.part"
        git init -q "$dir.part"
        retry git -C "$dir.part" fetch -q --depth=1 "$url" "$commit"
        git -C "$dir.part" checkout -q FETCH_HEAD
        rm -rf "$dir.part/.git"
        mv "$dir.part" "$dir"
    fi
    unlock_cache
    mkdir -p toolchain
    ln -sfn "$dir" "toolchain/$name"
    echo "toolchain/$name: ${commit::10}"
}

# The isolated compiler profiles in build/isolated/, each with the private loader and libc.
isolated_profiles() {
    local archive dir=$cache/compilers profile
    mkdir -p "$dir"
    lock_cache
    for archive in "${!compiler_sha256[@]}"; do
        [ -f "$dir/$archive" ] && [ "$(sha256sum "$dir/$archive" | cut -d' ' -f1)" = "${compiler_sha256[$archive]}" ] \
            || fetch "$compilers_url/$archive" "$dir/$archive" "${compiler_sha256[$archive]}"
    done
    unlock_cache
    rm -rf build/isolated "$out/runtime"
    mkdir -p "$out/runtime"
    tar -xzf "$dir/ee-gcc2.9-991111-01-dtls13010.tar.gz" -C "$out/runtime"
    for profile in ee-gcc2.9-991111-01 ee-gcc2.96 ee-gcc3.2-040921; do
        mkdir -p "build/isolated/$profile/runtime"
        tar -xJf "$dir/$profile.tar.xz" -C "build/isolated/$profile"
        cp "$out/runtime/lib/ld-2.3.6.so" "build/isolated/$profile/runtime/ld-2.3.6.so"
        cp "$out/runtime/lib/libc-2.3.6.so" "build/isolated/$profile/runtime/libc.so.6"
    done
    echo "build/isolated: ee-gcc 2.9-ee-991111-01, 2.96 and 3.2-ee-040921"
}

# The newlib headers and libm sources tools/get_newlib.sh checks out, kept on the agent (lib.sh,
# kept) for each version of that script: its partial clone fetches them one file at a time, over
# three minutes, and they are 5 MB.
newlib_headers() {
    local dir
    dir=$(kept newlib)/$(sha256sum tools/get_newlib.sh | cut -c1-16)
    if [ ! -e "$dir/.done" ]; then
        quiet newlib bash tools/get_newlib.sh
        lock_cache
        if [ ! -e "$dir/.done" ]; then
            rm -rf "$dir"
            mkdir -p "$dir"
            cp -a private/newlib/newlib private/include "$dir/"
            find "$dir" -type f -exec touch {} +
            touch "$dir/.done"
        fi
        unlock_cache
        echo "newlib headers fetched and kept"
        return
    fi
    rm -rf private/newlib private/include
    mkdir -p private/newlib
    cp -a "$dir/newlib" private/newlib/
    cp -a "$dir/include" private/
    find "$dir" -type f -exec touch {} +      # used: kept
    echo "newlib headers: from the cache"
}

# COUNT Wine prefixes, each with a server that stays, and a `wine` in front of PATH that takes one of
# them by chance: a server has one thread, and a single one holds up every compiler of the run.
wine_servers() {
    local count=$1 real i dir=$out/wine-servers
    real=$(command -v wine)
    rm -rf "$dir"
    mkdir -p "$dir/bin"
    wineserver -w
    for ((i = 0; i < count; i++)); do
        cp -a "$WINEPREFIX" "$dir/$i"
        WINEPREFIX=$dir/$i wineserver -p
    done
    # A server under load now and then drops a client ("wine client error"), which has nothing to do
    # with the C: that run is made again with another server, three times at most.
    { printf '#!/bin/bash\ndir=%q count=%d real=%q\n' "$dir" "$count" "$real"; cat <<'EOF'
errors=$(mktemp) || exit 1
trap 'rm -f "$errors"' EXIT
for try in 1 2 3; do
    WINEPREFIX=$dir/$((RANDOM % count)) "$real" "$@" 2> "$errors"
    code=$?
    cat "$errors" >&2
    if [ "$code" = 0 ] || ! grep -q '^wine client error' "$errors"; then
        break
    fi
done
exit "$code"
EOF
    } > "$dir/bin/wine"
    chmod +x "$dir/bin/wine"
    export PATH=$dir/bin:$PATH
}

# Both discs' programs built as tools/build_all.sh builds them: the game C, libgcc and libm, the
# byte audit, then both maps and reports made again. Everything must equal what is committed.
# Nothing from a disc leaves the agent.
job_build() {
    local version image found=0
    for version in "${versions[@]}"; do
        # shellcheck disable=SC2086 # the table's two words
        if ! image=$(find_disc ${discs[$version]} 2> "$out/disc.txt"); then
            say "$version: no disc"
            cat "$out/disc.txt"
            continue
        fi
        mkdir -p baserom
        ln -sfn "$image" "baserom/${baserom[$version]}"
        found=$((found + 1))
    done
    if [ "$found" != "${#versions[@]}" ]; then
        echo "tools/build_all.sh needs both discs: nothing was built (.crow/README.md, Discs)" >&2
        exit 1
    fi
    say "Programs from the discs"
    for version in "${versions[@]}"; do
        quiet "dump-$version" python3 tools/levels.py --version "$version" dump
        echo "$version: dumped"
    done
    # tools/setup_asm.sh reads the loader from baserom/.
    cp baserom/us/SCUS_974.65 baserom/SCUS_974.65
    say "Tools"
    bootstrap_download_tools
    # setup_debian's environment has requirements.txt: the scripts use it as their venv.
    [ -e venv ] || ln -s "$VIRTUAL_ENV" venv
    sn_mirror sn-prodg-3.01 "$sn_301_url" "$sn_301_commit"
    sn_mirror sn-prodg-24 "$sn_24_url" "$sn_24_commit"
    isolated_profiles
    newlib_headers
    quiet asm bash tools/setup_asm.sh
    echo "asm/ made"
    wine_servers 16
    say "Game, libraries and both reports (tools/build_all.sh)"
    # Every processor: build_all.sh stops at eight when JOBS is unset. The game C's objects are
    # kept on the agent (lib.sh, kept) and the unchanged ones taken back (tools/build.sh, OBJ_CACHE).
    JOBS=${JOBS:-$(nproc)} OBJ_CACHE=$(kept objects) bash tools/build_all.sh
    say "The maps and the reports equal the committed ones"
    if ! git diff --quiet -- config progress; then
        git diff --stat -- config progress >&2
        echo "these differ from what is committed: run tools/build_all.sh and commit (docs/build/toolchain.md)" >&2
        exit 1
    fi
    echo "equal"
}

# --- the job ---

case $job in
    publish)
        [ -n "$forgejo_repo_token" ] || { echo "publish needs the forgejo_repo_token secret (.crow/README.md)" >&2; exit 1; }
        setup_pixi
        ;;
    checks | progress) setup_pixi ;;
    build) setup_debian "$debian_requirements" "${debian_packages[@]}" ;;
    *)
        echo "unknown job: $job" >&2
        exit 2
        ;;
esac
merge_target
"job_$job"

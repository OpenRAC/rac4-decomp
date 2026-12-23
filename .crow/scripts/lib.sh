#!/usr/bin/env bash
# What the Crow scripts share: the checkout, the cache folder, the log and pixi's tools. Sourced
# by ci.sh after it sets ci_name, never run. The same file in every decomp repository; taken from
# OpenRAC's .crow/scripts/lib.sh, cut to what they need.

# The token that publish pushes with (.crow/README.md, Progress branch): kept in this shell only,
# never in the environment of the programs the job runs.
forgejo_repo_token=${FORGEJO_REPO_TOKEN:-}
unset FORGEJO_REPO_TOKEN

# The clone step may run as another user than the job, and git refuses such a checkout.
# For this process only: nothing goes into the agent user's git config.
export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=safe.directory GIT_CONFIG_VALUE_0='*'
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
out=$root/.crow-out
mkdir -p "$out"
touch "$out/env.sh"
# shellcheck source=/dev/null
. "$out/env.sh"
cd "$root" || exit 1

# Downloads kept between runs on the agent's own disk (.crow/README.md, Caches): a folder the
# owner mounts into the containers at /ci-cache, or /var/cache/openrac-ci on a local agent, else
# the agent user's own cache folder. Without one they stay in the workspace and go with it.
host_dirs=(/ci-cache /var/cache/openrac-ci)
if [ ! -e /.dockerenv ] && [ ! -e /run/.containerenv ]; then
    # The user's real home: Crow's local backend sets HOME to a folder that goes with the run.
    user_home=$(getent passwd "$(id -u)" | cut -d: -f6 || true)
    if [ -d "$user_home" ]; then
        host_dirs+=("$user_home/.cache/openrac-ci")
        mkdir -p "${host_dirs[-1]}" 2> /dev/null || true
    fi
    unset user_home
fi
host_cache=false
for dir in "${host_dirs[@]}"; do
    if [ -d "$dir" ] && [ -w "$dir" ]; then
        cache=$dir/${ci_name:?}
        host_cache=true
        break
    fi
done
[ "$host_cache" = true ] || cache=$root/.crow-cache
mkdir -p "$cache"
# Disc images for the build job: a discs folder beside each of those (.crow/README.md, Discs).
disc_dirs=()
for dir in "${host_dirs[@]}"; do disc_dirs+=("$dir/discs"); done
unset dir host_dirs

# pixi, which installs every tool the checks need at the versions pixi.lock pins.
pixi_version=0.86.0
pixi_sha256=2cc953162d7e5d2023d2063743c7c7a1a1f3230d603e25203943246309803479

# --- the log ---

# A line that stands out in the log: the time, then what starts.
say() { printf '\n== %s  %s\n' "$(date -u +%H:%M:%S)" "$*"; }

# The step's last line says how it ended. A failure names the command and line, and shows the
# free disk and memory, the usual causes on an agent.
step_started=$(date +%s) failed_command='' failed_at=''
step_ended() {
    local status=$1 took
    took=$(( $(date +%s) - step_started ))
    release_locks
    if [ "$status" = 0 ]; then
        printf '\n== %s  done in %dm %ds\n' "$(date -u +%H:%M:%S)" $((took / 60)) $((took % 60))
        return
    fi
    printf '\n== %s  FAILED (exit %s) after %dm %ds' "$(date -u +%H:%M:%S)" "$status" $((took / 60)) $((took % 60))
    if [ -z "$failed_command" ]; then printf '\n'; return; fi
    printf ': %s (%s)\n' "$failed_command" "$failed_at"
    df -h "$root" "$cache" 2> /dev/null | awk 'NR == 1 || !seen[$0]++' || true
    free -m 2> /dev/null | head -2 || true
}
set -o errtrace
trap 'failed_command=$BASH_COMMAND failed_at="${BASH_SOURCE[0]##*/}:$LINENO"' ERR
trap 'step_ended $?' EXIT

# A noisy command, its output kept in .crow-out/NAME.log. On a failure the log's last 100 lines
# are shown, so the error is in the step's log without the rest.
quiet() {
    local name=$1 status=0
    shift
    "$@" > "$out/$name.log" 2>&1 || status=$?
    if [ "$status" != 0 ]; then
        echo "--- $* failed (exit $status); the last 100 lines of .crow-out/$name.log: ---" >&2
        tail -n 100 "$out/$name.log" >&2
        echo "--- end of $name.log ---" >&2
        return "$status"
    fi
}

# A network command, tried three times, 10 and 30 seconds apart.
retry() {
    local wait
    for wait in 10 30; do
        "$@" && return 0
        echo "failed, again in ${wait}s: $*" >&2
        sleep "$wait"
    done
    "$@" && return 0
    echo "failed three times: $*" >&2
    return 1
}

# --- locks ---

# Runs of one agent may share the cache at the same time: one at a time fills it.
held_locks=()
lock() {
    exec {fd}> "$cache/.$1.lock"
    flock "$fd"
    held_locks+=("$fd")
}
lock_cache() { lock cache; }

unlock() {
    local last=$(( ${#held_locks[@]} - 1 )) fd
    [ "$last" -ge 0 ] || return 0
    fd=${held_locks[$last]}
    exec {fd}>&-
    unset "held_locks[$last]"
}

release_locks() {
    while [ ${#held_locks[@]} -gt 0 ]; do unlock; done
}
unlock_cache() { unlock; }

# A variable for this step and the next ones (.crow-out/env.sh).
remember() {
    printf 'export %s=%q\n' "$1" "$2" >> "$out/env.sh"
    export "$1=$2"
}

# A download, retried, then checked against its SHA-256 before anything reads it.
fetch() {
    local url=$1 file=$2 sha256=$3 got
    curl -sSfL --retry 5 --retry-delay 5 --connect-timeout 20 -o "$file" "$url"
    got=$(sha256sum "$file" | cut -d' ' -f1)
    [ "$got" = "$sha256" ] || { echo "$url: the SHA-256 is $got, not $sha256" >&2; exit 1; }
}

# Debian packages an image lacks, installed in the job's throwaway container only (root and
# apt-get there). Anywhere else the job stops and names them.
container_packages() {
    if [ "$(id -u)" = 0 ] && command -v apt-get > /dev/null \
        && { [ -e /.dockerenv ] || [ -e /run/.containerenv ]; }; then
        quiet apt-update env DEBIAN_FRONTEND=noninteractive apt-get update -q
        quiet apt-install env DEBIAN_FRONTEND=noninteractive apt-get install -y -q --no-install-recommends "$@"
    else
        echo "missing on this machine: $*" >&2
        exit 1
    fi
}

# --- build work kept between runs ---

# The folder where a build keeps what the next run can reuse (.crow/README.md, Caches):
# $cache/kept/NAME, made if missing, printed. The build tool that uses it reuses an entry only
# when everything that makes the entry is the same (the entry's key), writes each entry whole (a
# temporary name renamed into place: runs at once share the folder) and gives an entry it reuses
# the time of now; here go the entries no run has used for kept_days days. A pull request keeps
# its own in the workspace, so that its code writes nothing the next runs read.
kept_days=3
kept() {
    local dir=$cache/kept/$1
    [ "$event" != pull_request ] || dir=$root/.crow-cache/kept/$1
    mkdir -p "$dir"
    find "$dir" -mindepth 1 -type f -mtime +"$kept_days" -delete 2> /dev/null || true
    find "$dir" -mindepth 1 -type d -empty -delete 2> /dev/null || true
    printf '%s\n' "$dir"
}

# --- the 32-bit build system ---

# rac1 to rac4 build with 32-bit programs (SN ProDG under Wine, 32-bit Linux compilers), and pixi
# has nothing 32-bit. So their build step runs in i386/debian (build.yaml) and gets its packages
# here, from snapshot.debian.org at one date: every run and agent gets the same ones, as the old
# build images did. The .deb files and the Python environment stay in the cache.
# Not older than build.yaml's image: apt fails if the image's libc6 is newer than the snapshot's.
debian_snapshot=20261221T000000Z

# Debian's PACKAGES and pip's REQUIREMENTS file, for the build step only.
setup_debian() {
    local requirements=$1 debs=$cache/debian-$debian_snapshot venv key
    shift
    say "tools from Debian bookworm ($debian_snapshot)"
    if [ "$(dpkg --print-architecture 2> /dev/null)" != i386 ] || [ "$(id -u)" != 0 ]; then
        echo "the build step needs build.yaml's i386/debian image, as root" >&2
        exit 1
    fi
    # Plain http: apt checks every file against Debian's signed lists, and the image has no
    # certificates yet.
    rm -f /etc/apt/sources.list.d/* /etc/apt/apt.conf.d/docker-clean
    {
        echo "deb http://snapshot.debian.org/archive/debian/$debian_snapshot bookworm main"
        echo "deb http://snapshot.debian.org/archive/debian/$debian_snapshot bookworm-updates main"
        echo "deb http://snapshot.debian.org/archive/debian-security/$debian_snapshot bookworm-security main"
    } > /etc/apt/sources.list
    mkdir -p "$debs/archives/partial" "$debs/lists/partial"
    local apt=(env DEBIAN_FRONTEND=noninteractive apt-get -q -o Acquire::Retries=3
        -o Acquire::Check-Valid-Until=false -o Dir::Cache::archives="$debs/archives"
        -o Dir::State::lists="$debs/lists")
    lock debian
    quiet apt-update "${apt[@]}" update
    quiet apt-install "${apt[@]}" install -y --no-install-recommends "$@"
    unlock
    echo "Debian packages: $*"

    # pip's packages in a virtual environment, one per requirements file and snapshot.
    key=$({ echo "$debian_snapshot"; cat "$requirements"; } | sha256sum | cut -c1-16)
    venv=$cache/venv-$key
    lock_cache
    if [ ! -e "$venv/.done" ]; then
        rm -rf "$venv"
        python3 -m venv "$venv"
        quiet pip "$venv/bin/pip" install --no-cache-dir -r "$requirements"
        touch "$venv/.done"
    fi
    # Environments of older requirements beyond the newest three.
    # shellcheck disable=SC2012
    ls -dt "$cache"/venv-*/ 2> /dev/null | tail -n +4 | while IFS= read -r old; do rm -rf "$old"; done
    unlock_cache
    export VIRTUAL_ENV=$venv PATH=$venv/bin:$PATH
    echo "Python packages: $requirements (venv-$key)"

    # A fresh Wine prefix in the workspace, for the SN tools.
    if command -v wineboot > /dev/null; then
        export WINEDEBUG=-all WINEPREFIX=$out/wine
        rm -rf "$WINEPREFIX"
        quiet wineboot sh -c 'wineboot -i && wineserver -w'
        echo "Wine prefix made"
    fi
}

# curl and certificates to fetch pixi and the build's tools with. A plain Ubuntu image has
# neither.
bootstrap_download_tools() {
    command -v curl > /dev/null || container_packages curl ca-certificates
}

# Every tool of the checks, from pixi.toml at the versions pixi.lock pins. pixi keeps them in the
# cache folder, one environment per pixi.lock, so the next run starts at once; the three newest
# stay. Nothing is installed on the machine itself.
setup_pixi() {
    local dir=$cache/pixi-$pixi_version envs key log=$out/pixi-install.log
    say "tools from pixi.lock"
    [ "$(uname -sm)" = "Linux x86_64" ] || { echo "pixi.toml has no environment for $(uname -sm)" >&2; exit 1; }
    bootstrap_download_tools
    export PIXI_NO_TELEMETRY=1 PIXI_HOME=$cache/pixi-home PIXI_CACHE_DIR=$cache/rattler
    key=$(sha256sum pixi.lock | cut -c1-16)
    envs=$cache/pixi-envs/$key
    lock_cache
    if [ ! -x "$dir/pixi" ]; then
        mkdir -p "$dir"
        fetch "https://github.com/prefix-dev/pixi/releases/download/v$pixi_version/pixi-x86_64-unknown-linux-musl.tar.gz" \
            "$dir/pixi.tar.gz" "$pixi_sha256"
        tar -xzf "$dir/pixi.tar.gz" -C "$dir"
        rm "$dir/pixi.tar.gz"
    fi
    mkdir -p "$PIXI_HOME" "$envs"
    printf 'detached-environments = "%s"\n' "$envs" > "$PIXI_HOME/config.toml"
    if ! "$dir/pixi" install --locked --quiet 2> "$log"; then
        cat "$log" >&2
        if grep -q "not up-to-date" "$log"; then
            echo "pixi.lock does not match pixi.toml: run \`pixi lock\` and commit pixi.lock." >&2
            exit 1
        fi
        # Only a download is worth trying again.
        if ! grep -qiE "download|request|connect|timed out|network" "$log" \
            || ! retry "$dir/pixi" install --locked --quiet; then
            echo "pixi could not install pixi.lock's packages (above)." >&2
            exit 1
        fi
    fi
    touch "$envs"
    # Environments of other pixi.locks beyond the three newest, unused for a week.
    # shellcheck disable=SC2012
    ls -dt "$cache"/pixi-envs/*/ 2> /dev/null | tail -n +4 | while IFS= read -r old; do
        [ -z "$(find "$old" -maxdepth 0 -mtime +7)" ] || rm -rf "$old"
    done
    unlock_cache
    "$dir/pixi" shell-hook --locked --no-completions --shell bash > "$out/pixi-env.sh"
    {
        printf 'export PIXI_NO_TELEMETRY=1 PIXI_HOME=%q PIXI_CACHE_DIR=%q\n' "$PIXI_HOME" "$PIXI_CACHE_DIR"
        printf '. %q\n' "$out/pixi-env.sh"
    } >> "$out/env.sh"
    # shellcheck source=/dev/null
    . "$out/pixi-env.sh"
    # pip's downloads go to the cache folder, never the agent user's home.
    remember PIP_CACHE_DIR "$cache/pip"
    python3 --version
}

# --- the forge ---

# git with the bot's token when the job has it (publish). The OpenRAC repositories are visible only
# to signed-in users, so after the clone even a fetch needs it. The token reaches git only through
# its environment: never its command line, the remote's address, .git or the log.
git_forge() {
    if [ -n "$forgejo_repo_token" ]; then
        GIT_CONFIG_COUNT=2 GIT_CONFIG_KEY_1=http.extraHeader \
            GIT_CONFIG_VALUE_1="Authorization: token $forgejo_repo_token" git "$@"
    else
        git "$@"
    fi
}

# --- pull requests and the merge queue ---

event=${CI_PIPELINE_EVENT:-manual}

# A pull request: the clone step merged it into its target branch (progress.yaml), as only that
# step can read the repository. A push to the merge queue's branch (queue/<base>) is already merged.
merge_target() {
    [ "$event" = pull_request ] || return 0
    local target=${CI_COMMIT_TARGET_BRANCH:?no target branch}
    if ! git merge-base --is-ancestor "origin/$target" HEAD 2> /dev/null; then
        echo "the clone step did not merge $target: its merge_pull_request setting is off" >&2
        exit 1
    fi
    if git rev-parse -q --verify HEAD^2 > /dev/null; then
        say "Checking $(git rev-parse --short=10 HEAD^2) merged into $target" \
            "($target at $(git rev-parse --short=10 HEAD^1))"
    else
        say "Checking $(git rev-parse --short=10 HEAD), which already holds $target"
    fi
}

# --- progress reports ---

# objdiff's command-line tool, which validates the reports.
objdiff_version=3.8.1
objdiff_sha256=c8290281e82114bcc1a06ff73061110d3902a177822e750337de2537188e358f
# Where publish puts the reports, for ByteMatch.
progress_branch=progress
# The reports as the progress branch holds them, with reports.json (.crow/scripts/reports.py).
# ci.sh's stage_reports fills it.
reports=$out/reports

# Every staged report passes objdiff, and the log shows the change since the published ones.
check_reports() {
    local objdiff=$cache/objdiff-$objdiff_version/objdiff-cli report
    say "objdiff reads every report"
    lock_cache
    if [ ! -x "$objdiff" ]; then
        mkdir -p "$(dirname "$objdiff")"
        fetch "https://github.com/encounter/objdiff/releases/download/v$objdiff_version/objdiff-cli-linux-x86_64" \
            "$objdiff.part" "$objdiff_sha256"
        chmod +x "$objdiff.part"
        mv "$objdiff.part" "$objdiff"
    fi
    unlock_cache
    while IFS= read -r report; do
        quiet objdiff "$objdiff" report changes "$reports/$report" "$reports/$report" -o "$out/objdiff.json"
        echo "$report: valid"
    done < <(python3 .crow/scripts/reports.py paths "$reports")

    # The reports to compare with: a pull request's target branch, staged the same way, else the
    # last published ones. A missing branch compares with itself.
    rm -rf "$out/published"
    mkdir -p "$out/published"
    if [ "$event" = pull_request ]; then
        git worktree add -q --detach "$out/target" "origin/$CI_COMMIT_TARGET_BRANCH"
        (cd "$out/target" && reports=$out/published && stage_reports) > /dev/null 2>&1 \
            || echo "the target branch's reports could not be staged: no comparison"
        git worktree remove --force "$out/target"
    elif git_forge fetch -q --no-tags --depth=1 origin "+refs/heads/$progress_branch:refs/remotes/origin/$progress_branch" 2> /dev/null; then
        git_forge archive "origin/$progress_branch" | tar -x -C "$out/published"
    fi
    if [ "$event" = pull_request ]; then
        say "Progress (change against $CI_COMMIT_TARGET_BRANCH)"
    else
        say "Progress (change since the published reports)"
    fi
    python3 .crow/scripts/reports.py summary "$reports" "$out/published"
    # The merge queue's tick posts these lines as a comment on the pull request.
    [ "$event" != pull_request ] || python3 .crow/scripts/reports.py comment "$reports" "$out/published"
}

# The staged reports on the progress branch, one commit per change, as Lombyte does. Only from
# the base branch's newest commit; a later push publishes its own. git reads and pushes with the
# bot's token (git_forge).
publish_reports() {
    local sha dir=$out/publish
    sha=$(git rev-parse HEAD)
    git_forge fetch -q --no-tags --depth=1 origin "+refs/heads/$base_branch:refs/remotes/origin/$base_branch"
    if [ "$(git rev-parse "origin/$base_branch")" != "$sha" ]; then
        say "$base_branch moved on: its own run publishes"
        return 0
    fi
    say "Publish to the $progress_branch branch"
    rm -rf "$dir"
    git init -q "$dir"
    git -C "$dir" remote add origin "$(git remote get-url origin)"
    # ls-remote: 0 the branch is there, 2 it is not; anything else is an error.
    local found=0
    git_forge ls-remote --exit-code origin "refs/heads/$progress_branch" > /dev/null || found=$?
    if [ "$found" = 0 ]; then
        git_forge -C "$dir" fetch -q --no-tags --depth=1 origin "$progress_branch"
        git -C "$dir" checkout -q -b "$progress_branch" FETCH_HEAD
        git -C "$dir" rm -q -r --ignore-unmatch .
    elif [ "$found" = 2 ]; then
        git -C "$dir" checkout -q --orphan "$progress_branch"
    else
        echo "cannot read the $progress_branch branch" >&2
        exit 1
    fi
    cp -a "$reports/." "$dir/"
    {
        printf '# %s progress\n\n' "$ci_name"
        printf 'Made by the `publish` workflow (`.crow/`) on every push to `%s`. Do not edit.\n' "$base_branch"
        printf '`reports.json` lists each version'"'"'s objdiff report (default: %s).\n' \
            "$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["default"])' "$reports/reports.json")"
    } > "$dir/README.md"
    git -C "$dir" add -A
    if git -C "$dir" diff --cached --quiet; then
        echo "already current"
        return 0
    fi
    # The author of the published commit (the merge queue's: who clicked merge) makes it too.
    local name email
    name=$(git log -1 --format=%an "$sha")
    email=$(git log -1 --format=%ae "$sha")
    git -C "$dir" -c user.name="$name" -c user.email="$email" commit -q -m "progress @ ${sha::7}"
    git_forge -C "$dir" push -q origin "HEAD:refs/heads/$progress_branch"
    echo "published progress @ ${sha::7}"
}

# publish: the progress job, then its reports go to the progress branch. Only for a push to the
# base branch.
job_publish() {
    [ "$event" = push ] && [ "${CI_COMMIT_BRANCH:-}" = "$base_branch" ] \
        || { echo "publish runs only for a push to $base_branch" >&2; exit 1; }
    job_progress
    publish_reports
}

# --- discs ---

# The agent's image NAME (SHA-256 SHA256), checked; prints its path, or why there is none on
# stderr (exit 1). .crow/README.md, Discs.
find_disc() {
    python3 .crow/scripts/discs.py find "$1" "$2" --stamps "$cache/disc-checks" "${disc_dirs[@]}"
}

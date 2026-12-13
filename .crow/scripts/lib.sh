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

# --- pull requests and the merge queue ---

event=${CI_PIPELINE_EVENT:-manual}

# A pull request: its head merged into the target branch. A conflict fails the check. A push to
# the merge queue's branch (queue/<base>) is already merged.
merge_target() {
    [ "$event" = pull_request ] || return 0
    local head target=${CI_COMMIT_TARGET_BRANCH:?no target branch} depth
    local ref="+refs/heads/$target:refs/remotes/origin/$target"
    head=$(git rev-parse HEAD)
    git fetch -q --no-tags origin "$ref"
    # The clone is shallow: deepen both sides until they meet.
    for depth in 50 200 1000; do
        git merge-base HEAD "origin/$target" > /dev/null 2>&1 && break
        git fetch -q --no-tags --deepen="$depth" origin "$head" "$ref"
    done
    git merge-base HEAD "origin/$target" > /dev/null 2>&1 \
        || git fetch -q --no-tags --unshallow origin "$head" "$ref"
    git checkout -q --detach "origin/$target"
    if ! git -c user.name="Crow CI" -c user.email=ci@openrac.dev \
        merge -q --no-ff --no-edit -m "Merge pull request into $target" "$head" > "$out/merge.log" 2>&1; then
        cat "$out/merge.log" >&2
        echo "the pull request does not merge cleanly into $target: merge $target into it" >&2
        exit 1
    fi
    say "Checking ${head::10} merged into $target ($target at $(git rev-parse --short=10 HEAD^1))"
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

    # The reports last published, to compare with. A missing branch compares with itself.
    rm -rf "$out/published"
    mkdir -p "$out/published"
    if git fetch -q --no-tags --depth=1 origin "+refs/heads/$progress_branch:refs/remotes/origin/$progress_branch" 2> /dev/null; then
        git archive "origin/$progress_branch" | tar -x -C "$out/published"
    fi
    say "Progress (change since the published reports)"
    python3 .crow/scripts/reports.py summary "$reports" "$out/published"
}

# The staged reports on the progress branch, one commit per change, as Lombyte does. Only from
# the base branch's newest commit; a later push publishes its own. The token reaches git only
# for the push: never its command line, the remote's address, .git or the log.
publish_reports() {
    local sha dir=$out/publish auth
    sha=$(git rev-parse HEAD)
    git fetch -q --no-tags --depth=1 origin "+refs/heads/$base_branch:refs/remotes/origin/$base_branch"
    if [ "$(git rev-parse "origin/$base_branch")" != "$sha" ]; then
        say "$base_branch moved on: its own run publishes"
        return 0
    fi
    say "Publish to the $progress_branch branch"
    rm -rf "$dir"
    git init -q "$dir"
    git -C "$dir" remote add origin "$(git remote get-url origin)"
    if git -C "$dir" fetch -q --no-tags --depth=1 origin "$progress_branch" 2> /dev/null; then
        git -C "$dir" checkout -q -b "$progress_branch" FETCH_HEAD
        git -C "$dir" rm -q -r --ignore-unmatch .
    else
        git -C "$dir" checkout -q --orphan "$progress_branch"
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
    git -C "$dir" -c user.name="Crow CI" -c user.email=ci@openrac.dev \
        commit -q -m "progress @ ${sha::7}"
    auth="Authorization: token $forgejo_repo_token"
    GIT_CONFIG_COUNT=2 GIT_CONFIG_KEY_1=http.extraHeader GIT_CONFIG_VALUE_1=$auth \
        git -C "$dir" push -q origin "HEAD:refs/heads/$progress_branch"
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

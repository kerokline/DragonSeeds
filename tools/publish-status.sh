#!/usr/bin/env bash
# Publish the matching progress to the wiki's Status page.
#
#   tools/publish-status.sh
#
# The post-merge hook runs this script after you pull main. You can also run
# it by hand. It does these steps:
#
#   1. It runs `make` and `make VERSION=jp`. If a build does not print OK,
#      it stops: only matching builds are published.
#   2. It runs tools/progress.py for each disc and writes
#      _data/progress.yml (US) and _data/progress_jp.yml (JP) in your wiki
#      worktree (git worktree add ../DragonSeeds-wiki wiki).
#   3. If the counts changed, it commits the files to `wiki` with a
#      sign-off and pushes them. If the counts did not change, it does
#      nothing.
#
# Settings:
#   DS_STATUS_NO_PUSH=1                           commit, but do not push
#   DS_STATUS_ANY_BRANCH=1                        run on a branch other than main (for tests)
#   git config dragonseeds.publishStatus false    turn off the hook
set -u

say() { printf 'publish-status: %s\n' "$*"; }

# A hook runs with GIT_DIR and related variables set for this worktree.
# They would point the git commands for the wiki worktree at the wrong place.
unset GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE GIT_PREFIX

root=$(git rev-parse --show-toplevel) || exit 1
cd "$root" || exit 1

branch=$(git branch --show-current)
if [ "$branch" != main ] && [ "${DS_STATUS_ANY_BRANCH:-}" != 1 ]; then
    say "skipped: the status comes from main, and this is $branch."
    exit 0
fi

# --- 1. Matching builds -------------------------------------------------------
# The builds run one after the other, never at the same time (HANDOFF traps).
build() {
    say "running make VERSION=$1 (the status is published only if the build matches)"
    log=$(mktemp)
    case $(uname -s) in
    Linux) make VERSION="$1" >"$log" 2>&1 ;;
    MINGW* | MSYS* | CYGWIN*) wsl.exe --cd "$(cygpath -w "$root")" make VERSION="$1" >"$log" 2>&1 ;;
    *)
        say "stopped: run this script in WSL, Linux or Git Bash on Windows."
        exit 1
        ;;
    esac
    status=$?
    if [ $status -ne 0 ]; then
        tail -n 5 "$log" | sed 's/^/    /'
        say "stopped: make VERSION=$1 failed (exit $status). The wiki is not changed. Full log: $log"
        exit 1
    fi
    rm -f "$log"
}
build us
build jp

# --- 2. The progress data ----------------------------------------------------
wiki=$(git worktree list --porcelain | awk '
    /^worktree / { path = substr($0, 10) }
    /^branch refs\/heads\/wiki$/ { print path }')
if [ -z "$wiki" ]; then
    say "stopped: no worktree has the wiki branch. Make one:"
    say "    git worktree add ../DragonSeeds-wiki wiki"
    exit 1
fi

if python3 -c '' >/dev/null 2>&1; then
    python=python3
else
    python=python
fi

# One data file for each disc: _data/progress.yml (US), _data/progress_jp.yml.
data_us=$wiki/_data/progress.yml
data_jp=$wiki/_data/progress_jp.yml
new_us=$(mktemp)
new_jp=$(mktemp)
"$python" tools/progress.py --version us --format yaml >"$new_us" &&
    "$python" tools/progress.py --version jp --format yaml >"$new_jp" || {
    say "stopped: tools/progress.py failed."
    exit 1
}

# Get the newest wiki first, so that the push is a fast-forward.
if ! git -C "$wiki" fetch --quiet origin wiki ||
    ! git -C "$wiki" merge --quiet --ff-only origin/wiki; then
    say "stopped: could not fast-forward $wiki to origin/wiki. Resolve it by hand."
    exit 1
fi

# Compare the counts only. The date and the commit change on every run.
counts() { sed -n '/^images:/,$p' "$1" 2>/dev/null; }
if [ -f "$data_us" ] && [ "$(counts "$new_us")" = "$(counts "$data_us")" ] &&
    [ -f "$data_jp" ] && [ "$(counts "$new_jp")" = "$(counts "$data_jp")" ]; then
    say "the counts did not change. The wiki is not changed."
    rm -f "$new_us" "$new_jp"
    exit 0
fi

# --- 3. Commit and push ------------------------------------------------------
mkdir -p "$(dirname "$data_us")"
mv -f "$new_us" "$data_us"
mv -f "$new_jp" "$data_jp"
summary=$({ "$python" tools/progress.py --version us; "$python" tools/progress.py --version jp; } | sed 's/^/  /')
commit=$(git rev-parse --short=12 HEAD)
git -C "$wiki" add _data/progress.yml _data/progress_jp.yml
git -C "$wiki" commit --quiet -s -F - -- _data/progress.yml _data/progress_jp.yml <<EOF || exit 1
Wiki: matching progress at $commit

Written by tools/publish-status.sh on main:
$summary
EOF
say "committed to wiki:"
printf '%s\n' "$summary"

if [ "${DS_STATUS_NO_PUSH:-}" = 1 ]; then
    say "not pushed (DS_STATUS_NO_PUSH=1). Push it with: git -C $wiki push origin wiki"
    exit 0
fi
git -C "$wiki" push --quiet origin wiki && say "pushed. The site rebuilds in about a minute."

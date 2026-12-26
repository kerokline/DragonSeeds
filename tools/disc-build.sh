#!/usr/bin/env bash
# Build both discs, and fail unless all 8 images of each disc print OK.
#
#   tools/disc-build.sh [--clean] [us] [jp]
#
# Run it in WSL or Linux, after tools/setup.sh. With no version it builds us
# and then jp. The disc workflow (.github/workflows/disc-build.yml) runs this
# same script (docs/disc-runner.md).
#
#   --clean     run `make clean` for each disc first. This removes build/<disc>/
#               and asm/<disc>/.
#   DS_DISCS    the folder that holds the .cue and .bin files. Default: inputs/discs.
#   DS_TOOLS    the folder of the pinned tools, as in tools/setup.sh.
#   DS_TIMEOUT  the time limit of each make, for timeout(1). Default: 30m.
#
# The output of make can hold lines of asm, which is game data. A workflow log
# of a public repo is public. So this script prints only the results of the
# SHA-1 checks and the error lines of make itself. The full output stays in
# build/disc-build-<disc>.log, which git ignores.
#
# Exit code: 0 if all images match, 1 if not, 2 for a wrong setup.
set -u
cd "$(dirname "$0")/.." || exit 2

say() { printf 'disc-build: %s\n' "$*"; }
setup_error() {
    say "$*" >&2
    exit 2
}

clean=0
versions=()
for arg in "$@"; do
    case $arg in
    --clean) clean=1 ;;
    us | jp) versions+=("$arg") ;;
    *) setup_error "unknown argument: $arg (use --clean, us or jp)" ;;
    esac
done
[ ${#versions[@]} -gt 0 ] || versions=(us jp)

discs=${DS_DISCS:-inputs/discs}
tools=${DS_TOOLS:-$HOME/.local/share/dragonseeds/tools}
limit=${DS_TIMEOUT:-30m}
# A parallel make, or make -k, can run without end (docs/HANDOFF.md, Traps).
unset MAKEFLAGS MFLAGS GNUMAKEFLAGS

[ "$(uname -s)" = Linux ] || setup_error "run this script in WSL or Linux."
[ -x "$tools/venv/bin/python" ] ||
    setup_error "the pinned tools are not in DS_TOOLS. Run: sh tools/setup.sh"

# build VERSION EXE CUE: return 0 only if make passes and each image is OK.
build() {
    local version=$1 exe=$2 cue=$3 log=build/disc-build-$1.log status image ok=0 images
    images=("$exe" JOB/CM.X JOB/DM.X JOB/O1.X JOB/SM.X JOB/TM.X JOB/VM.X JOB/VS.X)

    # Do not print the folder: it can hold a personal path.
    [ -f "$discs/$cue" ] || setup_error "DS_DISCS has no file \"$cue\"."
    if [ $clean = 1 ]; then
        make VERSION="$version" clean >/dev/null || setup_error "make clean failed for $version."
    fi
    mkdir -p build

    say "$version: make VERSION=$version (time limit $limit)"
    LC_ALL=C timeout --kill-after=30s "$limit" \
        make VERSION="$version" TOOLS="$tools" DISC="$discs/$cue" >"$log" 2>&1 </dev/null
    status=$?

    grep -E "^build/$version/[A-Za-z0-9_./]+: (OK|FAILED|FAILED open or read)\$" "$log"
    grep -E '^make(\[[0-9]+\])?: \*\*\* \[[^]]*\] Error [0-9]+$' "$log"
    for image in "${images[@]}"; do
        if grep -qxF "build/$version/$image: OK" "$log"; then
            ok=$((ok + 1))
        else
            say "$version: no OK for $image"
        fi
    done

    if [ $status -eq 124 ] || [ $status -eq 137 ]; then
        say "$version: make was stopped at the time limit."
    elif [ $status -ne 0 ]; then
        say "$version: make failed (exit $status)."
    fi
    say "$version: $ok of ${#images[@]} images OK. Full output: $log"
    [ $status -eq 0 ] && [ $ok -eq ${#images[@]} ] && return 0
    # In a workflow, show the failure on the page of the run too.
    if [ "${GITHUB_ACTIONS:-}" = true ]; then
        image=$(sed -nE "s#^build/$version/([A-Za-z0-9_./]+): FAILED.*#\\1#p" "$log" | head -n 1)
        echo "::error title=Disc build ($version)::$ok of ${#images[@]} images OK. First image that does not match: ${image:-none. Read the full output on the runner}"
    fi
    return 1
}

# One disc after the other, never at the same time. A failure of one disc does
# not stop the other one.
failed=0
for version in "${versions[@]}"; do
    case $version in
    us) build us SLUS_007.34 'Dragon Seeds (USA).cue' || failed=1 ;;
    jp) build jp SLPS_015.14 'Dragon Seeds - Saishuu Shinka Keitai (Japan).cue' || failed=1 ;;
    esac
done
if [ $failed -ne 0 ]; then
    say "FAILED: not all images match."
    exit 1
fi
say "all images match."

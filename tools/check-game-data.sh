#!/usr/bin/env bash
# Reject game data before it reaches git (CLAUDE.md, hard rule 1).
#
#   tools/check-game-data.sh            check every tracked file (CI)
#   tools/check-game-data.sh --staged   check what is staged (pre-commit hook)
#
# In --staged mode the staged blob is read, not the working-tree file, so a
# file that was fixed after `git add` is still caught.
#
# What it rejects:
#   - disc image, CD sector, audio, video and texture file types
#   - PS-X executables (by header) and raw CD sectors (by sync pattern)
#   - anything under asm/ or assets/: splat writes both from the retail exe
#   - splat disassembly anywhere: its `/* <offset> <vram> <word> */` comment
#     on each line carries the retail instruction word
#   - .s/.inc files with more than 32 `.word`/`.half`/`.byte` lines: a
#     dumped data table
#   - files over 1 MiB, outside docs/images/
set -u

mode=tracked
[ "${1:-}" = "--staged" ] && mode=staged

if [ "$mode" = staged ]; then
    list() { git diff --cached --name-only --diff-filter=ACMR -z; }
    blob() { git cat-file blob ":$1"; }
else
    list() { git ls-files -z; }
    blob() { cat -- "$1"; }
fi

fail=0
n=0
bad() { echo "game data: $1"; fail=1; }

while IFS= read -r -d '' f; do
    n=$((n + 1))
    lower=$(printf '%s' "$f" | tr '[:upper:]' '[:lower:]')
    case "$lower" in
        *.bin|*.cue|*.iso|*.img|*.chd|*.ccd|*.sub|*.mds|*.mdf|*.pbp|*.ecm|\
        *.str|*.xa|*.vb|*.vh|*.vab|*.seq|*.sep|*.tim|*.tmd|*.mcd|*.mcr)
            bad "disc file type: $f"; continue ;;
    esac
    case "$f" in
        asm/*|*/asm/*|assets/*|*/assets/*)
            bad "splat output (asm/ and assets/ are generated): $f"; continue ;;
    esac
    if [ "$mode" = tracked ] && [ ! -f "$f" ]; then continue; fi

    if [ "$(blob "$f" | head -c 8)" = "PS-X EXE" ]; then
        bad "PS-X executable: $f"; continue
    fi
    if blob "$f" | head -c 12 | cmp -s - <(printf '\x00\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\x00'); then
        bad "raw CD sectors: $f"; continue
    fi
    size=$(blob "$f" | wc -c)
    if [ "$size" -gt 1048576 ]; then
        case "$f" in docs/images/*) ;; *) bad "file over 1 MiB: $f ($size bytes)"; continue ;; esac
    fi
    if blob "$f" | grep -qE '/\* [0-9A-Fa-f]+ [0-9A-Fa-f]{8} [0-9A-Fa-f]{8} \*/'; then
        bad "splat disassembly (retail instruction words): $f"; continue
    fi
    case "$lower" in
        *.s|*.inc)
            words=$(blob "$f" | grep -cE '^[[:space:]]*\.(word|half|short|byte)[[:space:]]')
            if [ "$words" -gt 32 ]; then
                bad "data table in assembly ($words data lines): $f"
            fi ;;
    esac
done < <(list)

if [ "$fail" -ne 0 ]; then
    echo "Game data must never be committed (CLAUDE.md rule 1, CONTRIBUTING.md)."
    echo "Generated asm and assets come from your own exe at build time."
    exit 1
fi
echo "ok: $n files checked ($mode)"

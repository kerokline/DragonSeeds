#!/usr/bin/env bash
# Reject game data before it reaches git (CLAUDE.md, hard rule 1).
# tools/check_game_data.py has the rules and the options.
#
# If there is no Python, the check fails. It must never pass without a run.
here=$(dirname "$0")
for python in python3 python; do
    # On Windows, python3 can be a link to the store that does not run.
    if "$python" -c 'import sys; sys.exit(sys.version_info < (3, 8))' >/dev/null 2>&1; then
        exec "$python" "$here/check_game_data.py" "$@"
    fi
done
echo "check-game-data: the check did not run. Install Python 3.8 or later." >&2
exit 2

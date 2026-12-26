#!/usr/bin/env bash
# Refuse each job that is not the disc build of main. The self-hosted runner
# runs this script before each job (docs/disc-runner.md).
#
# The owner copies it out of the repo, to a file that only root can write, and
# puts its path in ACTIONS_RUNNER_HOOK_JOB_STARTED in the .env file of the runner.
#
# Why it is necessary: a pull request from a fork can bring its own workflow file
# with `on: pull_request` and `runs-on: self-hosted`. The triggers of our own
# workflow do not stop that.
#
# Why it kills the runner: the runner treats this script as a step of the job.
# After an exit code of 1, a step with `if: always()` still runs. So a refused job
# must lose the process that runs its steps. The runner then stays off until
# the owner starts it again.
#
# GitHub sets the GITHUB_* values, and a workflow cannot change them.
set -u

repo=kerokline/DragonSeeds
workflow=$repo/.github/workflows/disc-build.yml@refs/heads/main

if [ "${GITHUB_REPOSITORY:-}" = "$repo" ] &&
    [ "${GITHUB_REF:-}" = refs/heads/main ] &&
    [ "${GITHUB_WORKFLOW_REF:-}" = "$workflow" ]; then
    case ${GITHUB_EVENT_NAME:-} in
    push | workflow_dispatch)
        echo "runner-guard: accepted (${GITHUB_EVENT_NAME})."
        exit 0
        ;;
    esac
fi

echo "runner-guard: REFUSED. This runner runs only the disc build of main. It stops now." >&2

# Find the runner processes above this one, and kill the nearest one first: that is
# Runner.Worker, which runs the steps.
pid=$PPID
found=
while [ "${pid:-0}" -gt 1 ]; do
    name=$(cat "/proc/$pid/comm" 2>/dev/null) || break
    parent=$(sed -n 's/^PPid:[[:space:]]*//p' "/proc/$pid/status" 2>/dev/null)
    case $name in
    Runner.*) found="$found $pid" ;;
    esac
    pid=$parent
done
# shellcheck disable=SC2086  # one word for each process id
kill -KILL ${found:-$PPID}
exit 1

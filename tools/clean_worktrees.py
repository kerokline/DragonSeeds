#!/usr/bin/env python3
"""Removes the worktrees in .claude/worktrees/ whose pull request is merged.

    python3 tools/clean_worktrees.py            list each worktree, and change nothing
    python3 tools/clean_worktrees.py --remove   remove the worktrees that are ready

A worktree is ready only if all of these are true:

- GitHub has a merged pull request of its branch, that pull request holds its last commit, and no pull
  request of the branch is open.
- It has no changed file and no new file.
- Git ignores nothing in it but build output (GENERATED). A copy of a file of the main checkout is permitted.
- It is not locked, and it is not the worktree where you run this.
- Its last commit or checkout is at least --hours old. A session can continue in it after the merge.

The files that git ignores, such as build/, are deleted with the worktree, and you cannot get them back.
The branch stays. It needs git and the GitHub CLI, gh.
"""
import argparse
import filecmp
import json
import os
import subprocess
import sys
import time

GENERATED = {"build", "asm", "assets", "expected", "__pycache__", ".pytest_cache", ".ruff_cache", ".sentry-native"}
FOLDER = os.path.join(".claude", "worktrees")
LIMIT = 1000


def run(*command, cwd=None):
    done = subprocess.run(command, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if done.returncode:
        raise RuntimeError(f"{' '.join(command[:4])}: {done.stderr.decode(errors='replace').strip()}")
    return done.stdout.decode("utf-8", "surrogateescape")


def real(path):
    return os.path.normcase(os.path.realpath(path))


def inside(path, folder):
    return real(path).startswith(os.path.join(real(folder), ""))


def worktrees():
    """The worktrees of the repo, as dictionaries. The first one is the main checkout."""
    found = []
    for block in run("git", "worktree", "list", "--porcelain").strip().split("\n\n"):
        found.append(dict((line + " ").split(" ", 1) for line in block.splitlines()))
    return [{key: value.strip() for key, value in tree.items()} for tree in found]


def ignored_files(path, main):
    """The files that git ignores and that a build did not make."""
    out = run("git", "--no-optional-locks", "status", "--porcelain", "-z", "--ignored=matching", cwd=path)
    for entry in out.split("\0"):
        name = entry[3:].rstrip("/")
        if not entry.startswith("!! ") or set(name.split("/")) & GENERATED:
            continue
        here, there = os.path.join(path, name), os.path.join(main, name)
        if not (os.path.isfile(here) and os.path.isfile(there) and filecmp.cmp(here, there, False)):
            yield name


def has_commit(head, pull):
    """Whether the pull request holds the commit HEAD: its last commit is HEAD, or it comes after HEAD."""
    if head == pull["headRefOid"]:
        return True
    return subprocess.run(["git", "merge-base", "--is-ancestor", head, pull["headRefOid"]],
                          stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL).returncode == 0


def reason_to_keep(tree, main, pulls, hours):
    """Why this worktree must stay, or None."""
    path = tree["worktree"]
    if "locked" in tree:
        return "it is locked"
    if "prunable" in tree or not os.path.isdir(path):
        return "its folder is not there. Run: git worktree prune"
    if real(os.getcwd()) == real(path) or inside(os.getcwd(), path):
        return "you are in it"
    if "branch" not in tree:
        return "it has no branch"
    branch = tree["branch"][len("refs/heads/"):]
    own = [pull for pull in pulls if pull["headRefName"] == branch]
    if any(pull["state"] == "OPEN" for pull in own):
        return "its pull request is open"
    merged = [pull for pull in own if pull["state"] == "MERGED"]
    if not merged:
        return "it has no merged pull request"
    if not any(has_commit(tree["HEAD"], pull) for pull in merged):
        return "it has commits that are not in the merged pull request"
    log = run("git", "rev-parse", "--path-format=absolute", "--git-path", "logs/HEAD", cwd=path).strip()
    age = (time.time() - os.path.getmtime(log)) / 3600
    if age < hours:
        return f"its last commit or checkout is {age:.1f} hours old. The minimum is {hours:g}"
    if run("git", "--no-optional-locks", "status", "--porcelain", cwd=path).strip():
        return "it has changed files or new files"
    other = list(ignored_files(path, main))
    if other:
        return f"git ignores files in it that a build did not make: {ascii(other[:3])}"
    return None


def remove(path):
    # A move fails if a program uses the folder. A delete would stop only after it removed some of the files.
    moved = path.rstrip("/\\") + ".removing"
    run("git", "worktree", "move", path, moved)
    # No --force: git looks for changed files again.
    run("git", "-c", "core.longpaths=true", "worktree", "remove", moved)


def main():
    parser = argparse.ArgumentParser(description="Remove the worktrees whose pull request is merged.")
    parser.add_argument("--remove", action="store_true", help="remove the worktrees that are ready")
    parser.add_argument("--hours", type=float, default=24, help="the minimum age of the last commit or checkout (24)")
    args = parser.parse_args()
    trees = worktrees()
    main_checkout = trees[0]["worktree"]
    trees = [tree for tree in trees[1:] if inside(tree["worktree"], os.path.join(main_checkout, FOLDER))]
    if not trees:
        print("There are no worktrees in .claude/worktrees/.")
        return 0
    pulls = json.loads(run("gh", "pr", "list", "--state", "all", "--limit", str(LIMIT),
                           "--json", "headRefName,headRefOid,state", cwd=main_checkout))
    bad = ready = 0
    for tree in trees:
        name = os.path.basename(tree["worktree"])
        try:
            reason = reason_to_keep(tree, main_checkout, pulls, args.hours)
            if reason:
                print(f"keep    {name}: {reason}.")
                continue
            ready += 1
            if args.remove:
                remove(tree["worktree"])
            print(f"{'removed' if args.remove else 'ready  '} {name}")
        except (RuntimeError, OSError) as error:
            bad += 1
            print(f"FAIL    {name}: {ascii(str(error))}")
    if ready and not args.remove:
        print("To remove the worktrees that are ready, use --remove. This also deletes their build folders.")
    return 1 if bad else 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (RuntimeError, OSError) as problem:
        sys.exit(f"clean_worktrees: {problem}")

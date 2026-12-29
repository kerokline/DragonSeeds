#!/usr/bin/env python3
"""The tests of clean_worktrees.py. They need git. They make a repo of their own, with invented pull requests.

    python3 tools/clean_worktrees_test.py
"""
import contextlib
import io
import json
import os
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clean_worktrees  # noqa: E402

RUN = clean_worktrees.run
OLD = 100 * 3600


def git(*options, cwd):
    return subprocess.run(["git", "-c", "user.name=a", "-c", "user.email=a@example.com", "-c", "core.hooksPath=none",
                           *options], cwd=cwd, check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE).stdout.decode().strip()


def write(*path):
    os.makedirs(os.path.dirname(os.path.join(*path)), exist_ok=True)
    with open(os.path.join(*path), "w") as f:
        f.write("text\n")


class CleanWorktrees(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.addCleanup(os.chdir, os.getcwd())
        self.top, self.pulls = os.path.join(folder.name, "repo"), []
        os.makedirs(self.top)
        git("init", "-q", "-b", "main", cwd=self.top)
        with open(os.path.join(self.top, ".gitignore"), "w") as f:
            f.write("build/\nNOTES.md\n.claude/\n")
        git("add", ".", cwd=self.top)
        git("commit", "-q", "-m", "first", cwd=self.top)
        os.chdir(self.top)

    def tree(self, name, state="MERGED", age=OLD):
        path = os.path.join(self.top, ".claude", "worktrees", name)
        git("worktree", "add", "-q", "-b", name, path, cwd=self.top)
        git("commit", "-q", "--allow-empty", "-m", name, cwd=path)
        write(path, "build", "a.bmp")
        if state:
            self.pull(name, state)
        self.make_old(name, age)
        return path

    def pull(self, name, state):
        self.pulls.append({"headRefName": name, "headRefOid": git("rev-parse", name, cwd=self.top), "state": state})

    def make_old(self, name, age=OLD):
        log = os.path.join(self.top, ".git", "worktrees", name, "logs", "HEAD")
        then = os.path.getmtime(log) - age
        os.utime(log, (then, then))

    def clean(self, *options, code=0):
        def run(*command, cwd=None):
            return json.dumps(self.pulls) if command[0] == "gh" else RUN(*command, cwd=cwd)
        with mock.patch.object(clean_worktrees, "run", run), mock.patch.object(sys, "argv", ["clean", *options]), \
                contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertEqual(clean_worktrees.main(), code, out.getvalue())
        return out.getvalue()

    def kept(self, path, reason):
        self.assertIn(reason, self.clean("--remove"))
        self.assertTrue(os.path.isfile(os.path.join(path, "build", "a.bmp")))

    def test_remove(self):
        path = self.tree("ready")
        self.assertIn("ready   ready", self.clean())
        self.assertTrue(os.path.isdir(path))
        self.assertIn("removed ready", self.clean("--remove"))
        self.assertEqual(os.listdir(os.path.dirname(path)), [])
        self.assertEqual(len(clean_worktrees.worktrees()), 1)
        git("rev-parse", "--verify", "ready", cwd=self.top)     # the branch stays

    def test_pull_requests(self):
        self.kept(self.tree("none", None), "no merged pull request")
        self.kept(self.tree("closed", "CLOSED"), "no merged pull request")
        path = self.tree("again")
        self.pull("again", "OPEN")
        self.kept(path, "its pull request is open")

    def test_later_commit(self):
        path = self.tree("later")
        git("commit", "-q", "--allow-empty", "-m", "more", cwd=path)
        self.make_old("later")
        self.kept(path, "commits that are not in the merged")

    def test_earlier_commit(self):
        path = self.tree("earlier")
        git("reset", "-q", "--hard", "HEAD~1", cwd=path)
        self.make_old("earlier")
        self.assertIn("removed earlier", self.clean("--remove"))

    def test_files(self):
        path = self.tree("new")
        write(path, "new.c")
        self.kept(path, "changed files or new files")
        path = self.tree("changed")
        write(path, ".gitignore")
        self.kept(path, "changed files or new files")
        path = self.tree("notes")
        write(path, "NOTES.md")
        self.kept(path, "a build did not make: ['NOTES.md']")
        write(self.top, "NOTES.md")     # now it is a copy
        self.assertIn("removed notes", self.clean("--remove"))

    def test_in_use(self):
        path = self.tree("young", age=0)
        self.kept(path, "The minimum is 24")
        path = self.tree("locked")
        git("worktree", "lock", path, cwd=self.top)
        self.kept(path, "it is locked")
        path = self.tree("here")
        os.chdir(os.path.join(path, "build"))
        self.kept(path, "you are in it")
        os.chdir(self.top)

    def test_other_place(self):
        path = os.path.join(os.path.dirname(self.top), "wiki")
        git("worktree", "add", "-q", "-b", "wiki", path, cwd=self.top)
        self.pull("wiki", "MERGED")
        self.assertIn("no worktrees", self.clean("--remove", "--hours", "0"))
        self.assertTrue(os.path.isdir(path))

    @unittest.skipUnless(os.name == "nt", "only Windows holds the folder of a program")
    def test_program(self):
        path = self.tree("busy")
        with subprocess.Popen([sys.executable, "-c", "input()"], cwd=os.path.join(path, "build"), stdin=subprocess.PIPE) as program:
            self.assertIn("FAIL    busy", self.clean("--remove", code=1))
            program.communicate(b"\n")
        self.assertTrue(os.path.isfile(os.path.join(path, "build", "a.bmp")))
        self.assertIn("removed busy", self.clean("--remove"))


if __name__ == "__main__":
    unittest.main()

#!/usr/bin/env python3
"""The tests of check_game_data.py. They need git and no disc: all data here is invented.

    python3 tools/check_game_data_test.py
"""
import base64
import os
import random
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_game_data import KNOWN_TABLES, check  # noqa: E402

SCRIPT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "check_game_data.py")
NOISE = random.Random(1).randbytes(4096)
PNG = b"\x89PNG\r\n\x1a\n" + NOISE


def rows(count, make):
    return "\n".join(make(NOISE[i * 16:i * 16 + 16]) for i in range(count)).encode()


class Rules(unittest.TestCase):
    def bad(self, path, data=b"text\n"):
        self.assertIsNotNone(check(path, data), path)

    def good(self, path, data=b"text\n"):
        self.assertIsNone(check(path, data), path)

    def test_names(self):
        for path in ("JOB/SM.X", "job/vs.x", "DT/D0.DAT", "a/SLUS_007.34", "slps_015.14", "SLUS_007.34.txt",
                     "x/lab.emu", "lab.nat", "save.mcr", "ram.dump", "Track 1.BIN", "asm/us/a.c", "x/Assets/y.txt"):
            self.bad(path)
        for path in ("config/slus_007.34.yaml", "config/symbol_addrs.us.txt", "src/main/data.c", "docs/asm.md"):
            self.good(path)

    def test_binary(self):
        self.bad("notes.txt", NOISE)
        self.bad("notes", b"\0" * 64)
        self.bad("notes.md", b"text with one \0 byte")
        self.bad("notes.md", b"PS-X EXE and text")
        self.good("notes.md", "Text: \u7adc, \u00e9.\r\n\tTab.\n".encode())
        self.good("empty.txt", b"")

    def test_images(self):
        self.good("docs/images/a.png", PNG)
        self.bad("docs/images/a.png", NOISE)
        self.bad("docs/images/a.dat", PNG)
        self.bad("docs/a.png", PNG)
        self.bad("docs/images/a.png", PNG + b"\0" * (4 << 20))

    def test_generated(self):
        self.bad("a.json", b'{ "format": "x", "image_sha1": "0", "objects": {} }')
        self.bad("a.txt", b'\n{ "image_sha1": "0", "objects": {} }')
        self.bad("a.h", b"/* Values of a.c.\n   This is game data. Never commit it. */\n")
        self.bad("a.txt", b"/* 1234 80012345 " + b"27BDFFE8 */ addiu\n")
        self.good("tool.py", b'keys = ("image_sha1", "objects")\n')

    def test_dumps(self):
        shapes = {
            "xxd": lambda b: "00000010: " + " ".join(b[i:i + 2].hex() for i in range(0, 16, 2)) + "  ........",
            "bytes": lambda b: b.hex(" "),
            "one run": lambda b: (b + b).hex(),
            "C": lambda b: "    " + ", ".join(f"0x{x:02X}" for x in b) + ",",
            "decimal": lambda b: ", ".join(map(str, b)),
            "table": lambda b: "| " + " | ".join(f"{x:02x}" for x in b) + " |",
        }
        for name, make in shapes.items():
            with self.subTest(name):
                self.bad("a.md", rows(40, make))
                self.good("a.md", rows(4, make))
        self.bad("a.txt", base64.encodebytes(NOISE))
        self.bad("a.txt", b"Call 1 " + NOISE[:65].hex().encode() + b" - and more text\n")
        self.good("a.txt", b"sha512 " + NOISE[:64].hex().encode() + b" a.txt\n")
        self.bad("a.s", b"    .word 0x1\n" * 33)
        self.bad("a.txt", b"a line of text\n" * 20000)

    def test_text_with_numbers(self):
        self.good("a.md", rows(40, lambda b: "| CM | " + " | ".join(map(str, b)) + " |"))
        self.good("a.txt", rows(40, lambda b: "gName = 0x800AB123; // size:0x10"))
        self.good("requirements.txt", rows(40, lambda b: "    --hash=sha256:" + (b + b).hex() + " \\"))
        self.good("SHA256SUMS.txt", rows(40, lambda b: (b + b).hex() + "  a-file-with-a-long-name.txt"))

    def test_known_table_has_a_limit(self):
        path, limit = next(iter(KNOWN_TABLES.items()))
        line = b"1, 2, 3, 4, 5, 6, 7, 8,\n"
        self.good(path, line * limit)
        self.bad(path, line * (limit + 1))

    def test_submodule(self):
        self.bad("lib", None)


class Repository(unittest.TestCase):
    def setUp(self):
        self.folder = tempfile.TemporaryDirectory()
        self.addCleanup(self.folder.cleanup)
        # A hook sets GIT_DIR and others for its own repository.
        self.env = {k: v for k, v in os.environ.items() if not k.startswith("GIT_")}
        self.env.update(GIT_CONFIG_GLOBAL=os.devnull, GIT_CONFIG_NOSYSTEM="1",
                        GIT_CEILING_DIRECTORIES=os.path.dirname(os.path.realpath(self.folder.name)))

    def git(self, *args):
        subprocess.run(("git", "-c", "user.name=t", "-c", "user.email=t@example.com") + args,
                       cwd=self.folder.name, env=self.env, check=True, capture_output=True)

    def write(self, path, data):
        place = os.path.join(self.folder.name, path)
        os.makedirs(os.path.dirname(place), exist_ok=True)
        with open(place, "wb") as file:
            file.write(data)

    def commit(self, path, data):
        self.write(path, data)
        self.git("add", "-f", path)
        self.git("commit", "-m", path)

    def expect(self, code, *args):
        result = subprocess.run((sys.executable, SCRIPT) + args, cwd=self.folder.name, env=self.env,
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, code, result.stdout + result.stderr)
        self.assertEqual("ok:" in result.stdout, code == 0)
        return result.stdout

    def test_no_repository(self):
        for args in ((), ("--staged",), ("--history", "HEAD")):
            self.expect(2, *args)

    def test_no_files_and_bad_revision(self):
        self.git("init")
        self.expect(2)
        self.commit("a.txt", b"text\n")
        self.expect(2, "--history", "no-such-branch")

    def test_staged_blob_and_not_the_file(self):
        self.git("init")
        self.commit("a.txt", b"text\n")
        self.expect(0, "--staged")
        self.write("a.txt", NOISE)
        self.git("add", "a.txt")
        self.write("a.txt", b"text\n")
        self.expect(1, "--staged")
        self.expect(1)

    def test_history_keeps_a_removed_file(self):
        self.git("init")
        self.commit("a b/\u00e9.txt", NOISE)
        self.git("rm", "-r", "a b")
        self.git("commit", "-m", "remove")
        self.commit("b.txt", b"text\n")
        self.expect(0)
        self.assertIn("binary file", self.expect(1, "--history", "HEAD"))

    def test_history_of_a_side_branch_and_a_second_name(self):
        self.git("init")
        self.commit("a.txt", b"text\n")
        self.git("checkout", "-b", "side")
        self.commit("asm/a.txt", b"text\n")  # the same blob, with a bad place
        self.git("rm", "asm/a.txt")
        self.git("commit", "-m", "remove")
        self.git("checkout", "-")
        self.commit("b.txt", b"text\n")
        self.expect(0, "--history", "HEAD")
        self.git("merge", "side")
        self.assertIn("splat output", self.expect(1, "--history", "HEAD"))

    def test_shallow_clone(self):
        self.git("init")
        self.commit("a.txt", b"text\n")
        self.commit("b.txt", b"text\n")
        self.git("rev-parse", "HEAD")
        with open(os.path.join(self.folder.name, ".git", "shallow"), "wb") as file:
            file.write(subprocess.run(("git", "rev-parse", "HEAD"), cwd=self.folder.name, env=self.env,
                                      check=True, capture_output=True).stdout)
        self.expect(2, "--history", "HEAD")


if __name__ == "__main__":
    unittest.main()

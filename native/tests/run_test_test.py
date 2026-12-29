#!/usr/bin/env python3
"""The tests of run_test.py. They need no disc.

    python3 native/tests/run_test_test.py
"""
import os
import subprocess
import sys
import tempfile
import unittest

SCRIPT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "run_test.py")
TEST = """import os, sys
out = sys.argv[sys.argv.index("--out") + 1]
os.makedirs(os.path.join(out, "home"))
open(os.path.join(out, "home", "a.bmp"), "w").close()
assert sys.argv[1] == '"a b" -E'
sys.exit(int(sys.argv[2]))
"""


class RunTest(unittest.TestCase):
    def run_test(self, code, out="out", keep=None, name="build"):
        """Run a test that ends with CODE. Return the exit code and whether its folder is there."""
        with tempfile.TemporaryDirectory() as top:
            here = os.path.join(top, name)
            os.makedirs(here)
            test = os.path.join(top, "test.py")
            with open(test, "w") as f:
                f.write(TEST)
            env = {k: v for k, v in os.environ.items() if k != "DS_KEEP_TEST_OUTPUT"}
            if keep is not None:
                env["DS_KEEP_TEST_OUTPUT"] = keep
            done = subprocess.run([sys.executable, SCRIPT, test, '"a b" -E', str(code), "--out", out], cwd=here,
                                  env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            self.assertTrue(os.path.isdir(here))
            return done.returncode, os.path.isdir(os.path.join(here, out))

    def test_delete(self):
        self.assertEqual(self.run_test(0), (0, False))
        self.assertEqual(self.run_test(77), (77, False))
        self.assertEqual(self.run_test(0, keep="0"), (0, False))
        self.assertEqual(self.run_test(0, name="種 build"), (0, False))

    def test_keep(self):
        self.assertEqual(self.run_test(1), (1, True))
        self.assertEqual(self.run_test(0, keep="1"), (0, True))

    def test_other_folder(self):
        # The test does not start, so the code is that of run_test.py.
        for out in (".", "..", "../other", "../build-2"):
            self.assertEqual(self.run_test(0, out)[0], 1, out)
        self.assertFalse(self.run_test(0, "../other")[1])


if __name__ == "__main__":
    unittest.main()

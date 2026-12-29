#!/usr/bin/env python3
"""Runs one test for CTest, and deletes the output folder of the test if the test passes.

    python3 native/tests/run_test.py TEST.py [OPTION...] --out FOLDER

The records and the pictures of one full run of the tests need tens of gigabytes. A test that fails keeps
its folder, because the folder shows the error. To keep each folder, set DS_KEEP_TEST_OUTPUT=1. The folder
must be in the folder where this program starts: CTest starts it in the build folder.
"""
import os
import shutil
import subprocess
import sys

SKIPPED = 77


def output_folder(options):
    """The folder after --out. Stop if a delete of it could remove more than the output of a test."""
    if options.count("--out") != 1 or options[-1] == "--out":
        raise SystemExit("run_test: give one --out FOLDER.")
    folder, here = os.path.realpath(options[options.index("--out") + 1]), os.path.realpath(os.getcwd())
    if not os.path.normcase(folder).startswith(os.path.normcase(os.path.join(here, ""))):
        raise SystemExit(f"run_test: the output folder {ascii(folder)} is not in {ascii(here)}.")
    return folder


def main():
    folder = output_folder(sys.argv[1:])
    code = subprocess.run([sys.executable, *sys.argv[1:]]).returncode
    if code in (0, SKIPPED) and os.environ.get("DS_KEEP_TEST_OUTPUT", "0") in ("", "0") and os.path.isdir(folder):
        try:
            shutil.rmtree(folder)
        except OSError as error:
            # The test passed. A file that another program holds does not change that.
            print(f"run_test: the output folder stays: {ascii(str(error))}")
    return code


if __name__ == "__main__":
    sys.exit(main())

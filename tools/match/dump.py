#!/usr/bin/env python3
"""Write the RTL dumps of cc1 for a C file.

    python3 tools/match/dump.py FILE.c [--version us|jp] [--image NAME]
                                [--cc1-flags="..."] [--as-file src/...]

The file is compiled the way `make` compiles it, with -dl -dg -dS -dc -ds
-dL added. The dumps go to build/match/<version>/<name>/:
<name>.c.cse, .loop, .combine, .sched, .lreg and .greg. The tool prints
their paths. pri.py reads the .lreg and .greg dumps.
"""
import argparse
import glob
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import common as c  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('file')
    c.add_common_args(ap)
    args = ap.parse_args()
    obj, _ = c.build(args.file, args, dumps=True)
    for path in sorted(glob.glob(obj[:-2] + '.c.*')):
        print(os.path.relpath(path, c.ROOT))


if __name__ == '__main__':
    c.main_guard(main)

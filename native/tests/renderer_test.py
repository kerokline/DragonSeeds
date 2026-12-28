#!/usr/bin/env python3
"""The test of the border of the renderer (native/platform/renderer.h, docs/frame-rate.md).

    python3 native/tests/renderer_test.py --nm llvm-nm OBJECT...

OBJECT is each object file of the renderer. The renderer must share nothing with the game but the two records. So
each name that these files use must be one that they define, or a function of the C library or of the compiler. And each
name that they define must have the prefix of the renderer. It needs no disc.
"""
import argparse
import re
import subprocess
import sys

# The prefix of the renderer, and its functions for the other parts of the program.
OWN = re.compile(r"(render_\w+|Renderer_Draw|Renderer_SetRunner|Renderer_SetDrawer|Renderer_SetCapture)$")
# picture_jobs.c has it: the renderer stops the program there.
STOP = "Renderer_Stop"
# The C library, and the helpers that the compiler calls.
LIBRARY = set("""atan ceil fabs floor lrint sin sqrt memcpy memmove memset calloc free realloc fopen fclose fwrite
                 fprintf stderr fputs fflush""".split())
COMPILER = re.compile(r"(__.*|\.refptr\..*|_GLOBAL_OFFSET_TABLE_|_fltused|_tls_index|\.weak\..*)$")


def main():
    parser = argparse.ArgumentParser(description="Test that the renderer uses no object of the game.")
    parser.add_argument("--nm", required=True, help="the program nm of the compiler")
    parser.add_argument("objects", nargs="+")
    args = parser.parse_args()
    text = subprocess.run([args.nm, "-g", *args.objects], stdout=subprocess.PIPE, check=True).stdout.decode()
    defined, used = set(), set()
    for line in text.splitlines():
        m = re.match(r"(?:[0-9a-fA-F]+)?\s+([A-Za-z])\s+(\S+)$", line)
        if m:
            (used if m.group(1) in "Uw" else defined).add(m.group(2))
    wrong_names = sorted(n for n in defined if not OWN.match(n) and not COMPILER.match(n))
    foreign = sorted(n for n in used - defined - LIBRARY - {STOP} if not COMPILER.match(n))
    if len(defined) < 100 or "Renderer_Draw" not in defined:
        print(f"FAIL the test read only {len(defined)} names of the renderer")
        return 1
    print(f"{len(defined)} names of the renderer, {len(used - defined)} of the C library and the compiler")
    if wrong_names:
        print("FAIL these names have no prefix of the renderer:", *wrong_names)
    if foreign:
        print("FAIL the renderer uses these names of the program:", *foreign)
    return 1 if wrong_names or foreign else 0


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Make a first draft of the C of a function with m2c.

    python3 tools/match/m2c.py NAME [--image NAME] [--version us|jp]
                               [-- M2C_ARGS...]

The tool finds the asm file of the function in asm/<version>/ (by its
`glabel`), and the rodata files of its image. It copies them to
build/match/<version>/m2c/ without the splat macros that m2c does not
read, and runs the pinned m2c (tools/setup.sh) with the target
mipsel-gcc-c. Arguments after `--` go to m2c, for example
`-- --context ctx.c`. The draft goes to stdout. It is a start, not a
match: compile it with try.py.

A function in a `c` segment has no asm. Use the asm of a split of the
original config for it (docs/matching.md, "Traps").
"""
import argparse
import glob
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
import common as c  # noqa: E402

DROP = re.compile(r'^\s*(nonmatching|enddlabel|\.include)\b')


def clean(src, dst, mode='w'):
    with open(src, encoding='utf-8') as fi, open(dst, mode, encoding='utf-8') as fo:
        fo.writelines(line for line in fi if not DROP.match(line))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('name')
    ap.add_argument('--image')
    ap.add_argument('--version', default='us', choices=['us', 'jp'])
    argv = sys.argv[1:]
    k = argv.index('--') if '--' in argv else len(argv)
    args, extra = ap.parse_args(argv[:k]), argv[k + 1:]
    im = c.Image(args.version, args.image) if args.image else c.locate(args.name, args.version)[0]
    asm_dir = os.path.join(c.ROOT, im.asm)
    pattern = re.compile(r'(?m)^glabel %s\s*$' % re.escape(args.name))
    files = [f for f in glob.glob(os.path.join(asm_dir, '**', '*.s'), recursive=True)
             if pattern.search(open(f, encoding='utf-8').read())]
    if not files:
        c.die('no `glabel %s` in %s (a function in a c segment has no asm)' % (args.name, im.asm))
    out = c.scratch(args.version, 'm2c')
    text = os.path.join(out, 'text.s')
    rodata = os.path.join(out, 'rodata.s')
    clean(files[0], text)
    # The exe asm folder holds the overlay folders too: skip them for the exe.
    ro = [f for f in glob.glob(os.path.join(asm_dir, '**', '*.rodata.s'), recursive=True)
          if im.name != 'exe' or not os.path.relpath(f, asm_dir).startswith('job' + os.sep)]
    with open(rodata, 'w', encoding='utf-8') as fo:
        fo.write('.section .rodata\n')
    for f in sorted(ro):
        clean(f, rodata, 'a')
    mk = c.Make(args.version)
    cmd = [mk.get('PYTHON'), os.path.join(mk.get('TOOLS'), 'm2c', 'm2c.py'),
           '--target', 'mipsel-gcc-c'] + extra + ['-f', args.name, text, rodata]
    sys.exit(subprocess.run(cmd, cwd=c.ROOT).returncode)


if __name__ == '__main__':
    c.main_guard(main)

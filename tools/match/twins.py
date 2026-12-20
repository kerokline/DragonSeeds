#!/usr/bin/env python3
"""Find functions with the same code: a matched sibling, a copy, or the
twin of a function on the other disc.

    python3 tools/match/twins.py NAME... [--version us|jp] [--other]
                                 [--image NAME] [--top N] [--min R]
    python3 tools/match/twins.py --c FILE.c [--func NAME] [--version us|jp]
                                 [common options of try.py]

A NAME is a function name or `func_XXXXXXXX`, with an optional image
(`sm:func_800CCD78`). The tool compares the opcodes of the function with
the opcodes of each function in the exe and the seven overlays (from the
ELFs that `make` linked, and the retail words), with difflib. It prints
the best ones: the ratio (1.000 is the same opcodes), the image, the name,
the address and the size in instructions. `C` marks a function that is in
a C file already.

  --other    search the other disc, not this one (for a twin)
  --c FILE   compile FILE.c for --version and search that disc for each
             function of the object. With --version jp the JP compiler is
             used, so this finds the JP twin of a US match.
  --top N    print N results (default 6)
  --min R    print only ratios of R or more (default 0.5)
"""
import argparse
import difflib
import glob
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import common as c  # noqa: E402


def all_funcs(version):
    """[(image, name, address, opcodes)] of all functions of a disc."""
    out = []
    for im in c.images(version):
        for name, (addr, size) in im.funcs().items():
            out.append((im.name, name, addr, [c.opkey(w) for w in im.words(addr, size)]))
    return out


def in_c(version):
    """Names of the functions in the built C objects of a disc."""
    names = set()
    nm = c.Make(version).tool('nm')
    objs = glob.glob(os.path.join(c.ROOT, 'build', version, 'src', '**', '*.o'), recursive=True)
    for i in range(0, len(objs), 200):
        for line in c.run([nm, '--defined-only'] + objs[i:i + 200]).stdout.split('\n'):
            p = line.split()
            if len(p) == 3 and p[1] in 'Tt':
                names.add(p[2])
    return names


def rank(ops, pool, matched, args, skip=None):
    res = []
    n = len(ops)
    for im, name, addr, b in pool:
        if (im, name) == skip or not b or abs(len(b) - n) > n * args.size:
            continue
        sm = difflib.SequenceMatcher(None, ops, b, autojunk=False)
        if sm.real_quick_ratio() < args.min or sm.quick_ratio() < args.min:
            continue
        r = sm.ratio()
        if r >= args.min:
            res.append((r, im, name, addr, len(b)))
    res.sort(reverse=True)
    for r, im, name, addr, size in res[:args.top]:
        print('  %.3f %-3s %-32s 0x%08X %5d %s' % (r, im, name, addr, size, 'C' if name in matched else ''))
    if not res:
        print('  (none at %.2f or more)' % args.min)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('names', nargs='*')
    ap.add_argument('--other', action='store_true')
    ap.add_argument('--c', dest='cfile')
    ap.add_argument('--func')
    ap.add_argument('--top', type=int, default=6)
    ap.add_argument('--min', type=float, default=0.5)
    ap.add_argument('--size', type=float, default=0.3, help='largest size difference, as a fraction')
    c.add_common_args(ap)
    args = ap.parse_args()
    if args.cfile:
        args.file = args.cfile
        obj, _ = c.build(args.cfile, args)
        of = c.obj_funcs(obj, args.version)
        pool, matched = all_funcs(args.version), in_c(args.version)
        for name in [args.func] if args.func else of:
            print('%s (%s object, %d instructions):' % (name, args.version, len(of[name])))
            rank([c.opkey(w) for w, _, _ in of[name]], pool, matched, args)
        return
    if not args.names:
        ap.error('give NAME... or --c FILE.c')
    other = {'us': 'jp', 'jp': 'us'}[args.version] if args.other else args.version
    pool, matched = all_funcs(other), in_c(other)
    for spec in args.names:
        image, name = spec.split(':', 1) if ':' in spec else (args.image, spec)
        im, addr, size = c.locate(name, args.version, c.Image(args.version, image) if image else None)
        print('%s %s 0x%08X (%s, %d instructions):' % (im.name, name, addr, args.version, size // 4))
        rank([c.opkey(w) for w in im.words(addr, size)], pool, matched, args,
             skip=None if args.other else (im.name, name))


if __name__ == '__main__':
    c.main_guard(main)

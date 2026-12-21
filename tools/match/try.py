#!/usr/bin/env python3
"""Compile a C file the way `make` does, and compare it with the retail code.

    python3 tools/match/try.py FILE.c [--func NAME] [--addr ADDR] [-q]
                               [--aligned] [--range LO:HI] [--all]
                               [--block LO:HI] [--loose]
                               [--version us|jp] [--image NAME]
                               [--cc1-flags="..."] [--as-file src/...]

Run it in WSL or Linux from the repo root, after `make`. Each function of
the object is compared with the retail function of the same name, or of
the address in its `func_XXXXXXXX` name. Relocated fields are masked, so
only `make` proves a match.

Each row: a mark (`*` differs, `-` only in ours, `+` only in retail), the
retail index and address, the retail instruction and ours.

  -q           print only the count
  --func NAME  compare only this function
  --addr ADDR  the retail address of --func, when the ELF has no such name
  --aligned    align the two with difflib on opcodes and registers, so an
               insert or a delete is counted once and not as a shift
  --range A:B  count only rows at retail index A to B-1 (0 is the first
               instruction); 0x8... values are addresses
  --all        print all rows, not only the rows that differ
  --block A:B  compare one part of a large function: align only retail
               index A to B-1 with all of our code, and drop our rows
               before and after the part (aligned; values as in --range)
  --loose      mask the register fields (not a base $sp), so the count
               shows the shape only: opcodes, constants, frame offsets

A file outside src/ (a draft) gets the settings of the src file with the
same name in its image. --as-file names another one.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import common as c  # noqa: E402


def parse_range(text, addr):
    lo, hi = text.split(':')
    v = [int(x, 0) for x in (lo, hi)]
    return [(x - addr) // 4 if x >= 0x80000000 else x for x in v]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('file')
    ap.add_argument('--func')
    ap.add_argument('--addr')
    ap.add_argument('-q', action='store_true')
    ap.add_argument('--aligned', action='store_true')
    ap.add_argument('--range')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--block')
    ap.add_argument('--loose', action='store_true')
    c.add_common_args(ap)
    args = ap.parse_args()

    obj, image = c.build(args.file, args)
    of = c.obj_funcs(obj, args.version)
    total = 0
    for name, im, addr, size in c.target_funcs(of, args, image):
        ours = of[name]
        retail = im.words(addr, size)
        lo = hi = None
        if args.block:
            lo, hi = parse_range(args.block, addr)
            rows = c.compare_block(ours, retail, lo, hi, args.loose)
        else:
            rows = c.compare(ours, retail, args.aligned, args.loose)
        if args.range:
            lo, hi = parse_range(args.range, addr)
        n = c.count(rows, lo, hi)
        total += n
        if args.q:
            continue
        rtext = c.disasm(retail, addr, args.version)
        for mark, j, i in rows:
            if mark == ' ' and not args.all:
                continue
            r = '%4d %08X %-36s' % (j, addr + 4 * j, rtext[j][:36]) if j is not None else ' ' * 50
            o = ''
            if i is not None:
                o = ours[i][1] + ('  [%s]' % ours[i][2][1] if ours[i][2] else '')
            print('%s %s | %s' % (mark, r, o))
        print('%s %s %s 0x%08X: retail %d ours %d differences %d%s' % (
            args.version, im.name, name, addr, len(retail), len(ours), n,
            ' in %d:%d' % (lo, hi) if args.range or args.block else ''))
    if args.q:
        print(total)


if __name__ == '__main__':
    c.main_guard(main)

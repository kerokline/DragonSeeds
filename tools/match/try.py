#!/usr/bin/env python3
"""Compile a C file the way `make` does, and compare it with the retail code.

    python3 tools/match/try.py FILE.c [--func NAME] [--addr ADDR] [-q]
                               [--aligned] [--range LO:HI] [--all]
                               [--block LO:HI] [--loose]
                               [--counts] [--window A:B[=C:D]]
                               [--blocks A,B,...|FILE] [--show KIND]
                               [--spill LO:HI]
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
  --loose      mask the register fields (not a base $sp) and the branch
               offsets, so the count shows the shape only: opcodes,
               constants, frame offsets. With --aligned, the count is the
               loose count of --counts

The options below use an exact edit distance, not difflib. They print four
counts. Each count is the smallest number of rows that differ, where a row
is a changed word, a word only in ours or a word only in retail. Relocated
fields and branch offsets are masked in all four:

  loose    the register fields are masked too (not a base $sp), so the
           count shows the shape only
  map      our registers are renamed first, with one map for the window.
           The map is one-to-one and agrees with the most register fields
           of the rows that are the same in the loose alignment. A saved
           register (s0-s8) becomes a saved register, a temporary (v, a, t)
           a temporary. Our words that save and restore the saved registers
           are not renamed. A swap of two registers thus counts 0. If the
           map does not help, the count is the strict count.
  nospill  the offset of a load or store with base $sp is masked, the
           registers are not
  strict   nothing else is masked

  --counts     also print the four counts of the full function
  --window A:B=C:D
               compare retail index A to B-1 with our index C to D-1 only
               (A and B as in --range). Without =C:D, the tool finds our
               part as --blocks does
  --blocks A,B,...
               compare a large function block by block. A, B, ... are the
               first index or address of each block, or a file with one on
               each line (a name can follow it, and # starts a comment).
               The tool aligns the two functions once on the loose words,
               and finds our index for each edge. Then it moves our edge to
               the nearest index that no branch and no `j` crosses, if none
               crosses the retail edge. It prints one line for each block,
               and the sum
  --show KIND  the count that selects the rows of --window: loose, map,
               nospill or strict (the default). --loose is --show loose
  --spill LO:HI
               nospill masks only the frame offsets LO to HI-1 (the default
               is all frame offsets)

With -q, --counts, --window and --blocks print only the four counts (the
sum), in the order above. A wrong branch target does not count.

The tool prints a warning if the object needs a symbol that the last link
of the image does not have: `make` can fail, also when the count is 0.

A file outside src/ (a draft) gets the settings of the src file with the
same name in its image. --as-file names another one.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import align  # noqa: E402
import common as c  # noqa: E402


def parse_range(text, addr):
    lo, hi = text.split(':')
    v = [int(x, 0) for x in (lo, hi)]
    return [(x - addr) // 4 if x >= 0x80000000 else x for x in v]


def print_rows(rows, ours, rtext, addr, all_rows):
    for mark, j, i in rows:
        if mark == ' ' and not all_rows:
            continue
        r = '%4d %08X %-36s' % (j, addr + 4 * j, rtext[j][:36]) if j is not None else ' ' * 50
        o = ''
        if i is not None:
            o = ours[i][1] + ('  [%s]' % ours[i][2][1] if ours[i][2] else '')
        print('%s %s | %s' % (mark, r, o))


def read_int(text):
    try:
        return int(text, 0)
    except ValueError:
        c.die('%s is not a number' % text)


def read_pair(text, option):
    v = text.split(':')
    if len(v) != 2:
        c.die('%s needs two numbers with a colon between them, not %s' % (option, text))
    return [read_int(x) for x in v]


def retail_index(v, addr, size):
    """The retail index of an index or an address."""
    i, rest = divmod(v - addr, 4) if v >= 0x80000000 else (v, 0)
    if rest or not 0 <= i <= size:
        c.die('0x%X is not an instruction of the function' % v)
    return i


def read_edges(text, addr, size):
    """[(retail index, name)] of the blocks, from the text or the file of
    --blocks. The start and the end of the function are always edges."""
    items = [[x] for x in text.split(',')]
    if os.path.exists(text):
        with open(text, encoding='utf-8') as f:
            items = [x for x in (line.split('#')[0].split(None, 1) for line in f) if x]
    edges = {0: '', size: ''}
    for x in items:
        edges[retail_index(read_int(x[0]), addr, size)] = x[1].strip() if len(x) > 1 else ''
    return sorted(edges.items())


HEAD = '%6s %6s %6s %6s' % ('loose', 'map', 'nospil', 'strict')


def four(counts):
    return '%6d %6d %6d %6d' % tuple(counts)


def print_blocks(args, ours, retail, addr, area):
    """Print one line for each block. Return the sum of the counts."""
    edges = read_edges(args.blocks, addr, len(retail))
    found = align.our_edges(ours, retail, addr, [e for e, _ in edges])
    saves = align.save_rows([o[0] for o in ours])
    total, notes = [0] * 4, []
    if not args.q:
        print('%-10s %-8s %-13s %-13s %s' % ('block', 'address', 'retail', 'ours', HEAD))
    for k in range(len(edges) - 1):
        (a, name), b = edges[k], edges[k + 1][0]
        x, y = found[k][0], found[k + 1][0]
        w = align.Window(ours, retail, a, b, x, y, area, saves)
        total = [p + q for p, q in zip(total, w.counts)]
        if abs(found[k][1]) > 8:
            notes.append('our edge of block %s moved by %d rows, to %d: read both sides' % (
                name or k + 1, found[k][1], x))
        if not args.q:
            print('%-10s %08X %-13s %-13s %s' % (
                (name or str(k + 1))[:10], addr + 4 * a, '%d:%d' % (a, b), '%d:%d' % (x, y),
                four(w.counts)))
    if not args.q:
        print('%-10s %-8s %-13d %-13d %s' % ('sum', '', len(retail), len(ours), four(total)))
        for n in notes:
            print('note: ' + n)
    return total


def print_window(args, ours, retail, addr, area):
    """Print the rows and the counts of --window, or the counts of the full
    function. Return the counts."""
    a, b, x, y = 0, len(retail), 0, len(ours)
    if args.window:
        left, _, right = args.window.partition('=')
        a, b = [retail_index(v, addr, len(retail)) for v in read_pair(left, '--window')]
        if right:
            x, y = read_pair(right, '--window')
        else:
            x, y = [p for p, _ in align.our_edges(ours, retail, addr, [a, b])]
        if a >= b or not 0 <= x <= y <= len(ours):
            c.die('--window %s is not a part of the function (retail has %d rows, ours %d)' % (
                args.window, len(retail), len(ours)))
    w = align.Window(ours, retail, a, b, x, y, area)
    if args.q:
        return w.counts
    if args.window:
        kind = args.show or ('loose' if args.loose else 'strict')
        print_rows(w.rows(kind), ours, c.disasm(retail, addr, args.version), addr, args.all)
    print('%s retail %d:%d ours %d:%d' % ('window' if args.window else 'function', a, b, x, y) +
          ''.join(' %s %d' % v for v in zip(align.KINDS, w.counts)))
    if w.moved():
        print('register map, ours>retail: ' + w.moved())
    return w.counts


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
    ap.add_argument('--counts', action='store_true')
    ap.add_argument('--window')
    ap.add_argument('--blocks')
    ap.add_argument('--show', choices=align.KINDS)
    ap.add_argument('--spill')
    c.add_common_args(ap)
    args = ap.parse_args()
    exact = [o for o in ('counts', 'window', 'blocks') if getattr(args, o)]
    if len(exact) > 1 or exact and (args.range or args.block):
        c.die('use only one of --counts, --window, --blocks, --range and --block')
    if args.show and not args.window:
        c.die('--show needs --window')
    if args.spill and not exact:
        c.die('--spill needs --counts, --window or --blocks')
    area = read_pair(args.spill, '--spill') if args.spill else None

    obj, image = c.build(args.file, args)
    c.warn_link(obj, image)
    of = c.obj_funcs(obj, args.version)
    total, sums = 0, [0] * 4
    funcs = c.target_funcs(of, args, image)
    if len(funcs) > 1 and (args.window or args.blocks):
        c.die('the file has %d functions: give --func' % len(funcs))
    for name, im, addr, size in funcs:
        ours = of[name]
        retail = im.words(addr, size)
        if args.window or args.blocks:
            show = print_window if args.window else print_blocks
            if not args.q:
                print('%s %s %s 0x%08X' % (args.version, im.name, name, addr))
            sums = show(args, ours, retail, addr, area)
            continue
        if args.counts and args.q:
            sums = [p + q for p, q in zip(sums, print_window(args, ours, retail, addr, area))]
            continue
        lo = hi = None
        if args.block:
            lo, hi = parse_range(args.block, addr)
            rows = c.compare_block(ours, retail, lo, hi, args.loose)
        elif args.aligned and args.loose:       # the same rows as --counts
            rows = align.rows_of(ours, retail, c.loosekey)
        else:
            rows = c.compare(ours, retail, args.aligned, args.loose)
        if args.range:
            lo, hi = parse_range(args.range, addr)
        n = c.count(rows, lo, hi)
        total += n
        if args.q:
            continue
        print_rows(rows, ours, c.disasm(retail, addr, args.version), addr, args.all)
        print('%s %s %s 0x%08X: retail %d ours %d differences %d%s' % (
            args.version, im.name, name, addr, len(retail), len(ours), n,
            ' in %d:%d' % (lo, hi) if args.range or args.block else ''))
        if args.counts:
            print_window(args, ours, retail, addr, area)
    if args.q:
        print(' '.join(str(n) for n in sums) if exact else total)


if __name__ == '__main__':
    c.main_guard(main)

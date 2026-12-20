#!/usr/bin/env python3
"""Try each order of some lines of a C file, and keep the best.

    python3 tools/match/perm.py FILE.c BLOCK... [--same | --move]
                                [--func NAME] [--aligned] [--top N]
                                [--limit N] [common options of try.py]

BLOCK is START:COUNT, the COUNT lines from line START (1 is the first
line). By default the tool tries each order of each block, and all
combinations of the blocks. With --same it applies one order to all
blocks (they must have the same COUNT). With --move it moves only one
line of each block to each other place.

Each variant is compiled and compared as try.py does. The tool stops at
the first variant with 0 differences. It prints the best variants (the
count and the order of each block, 0-based) and writes the best one to
build/match/<version>/var-<pid>/best.c. The original file does not change.
"""
import argparse
import itertools
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import common as c  # noqa: E402


def orders(n, move):
    if not move:
        return list(itertools.permutations(range(n)))
    seen = []
    for i in range(n):
        for j in range(n):
            p = list(range(n))
            p.insert(j, p.pop(i))
            if tuple(p) not in seen:
                seen.append(tuple(p))
    return seen


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('file')
    ap.add_argument('blocks', nargs='+')
    ap.add_argument('--same', action='store_true')
    ap.add_argument('--move', action='store_true')
    ap.add_argument('--func')
    ap.add_argument('--addr')
    ap.add_argument('--aligned', action='store_true')
    ap.add_argument('--top', type=int, default=5)
    ap.add_argument('--limit', type=int, default=5000, help='most variants to try')
    c.add_common_args(ap)
    args = ap.parse_args()
    blocks = [tuple(int(x) for x in b.split(':')) for b in args.blocks]
    lines = open(args.file, encoding='utf-8').read().split('\n')
    for s, n in blocks:
        if s < 1 or s - 1 + n > len(lines):
            c.die('block %d:%d is outside the file' % (s, n))
    if args.same:
        if len({n for _, n in blocks}) != 1:
            c.die('--same needs blocks of one size')
        combos = [(p,) * len(blocks) for p in orders(blocks[0][1], args.move)]
    else:
        combos = itertools.product(*[orders(n, args.move) for _, n in blocks])
    c.pin(args)
    out = c.variant_dir(args)
    path = os.path.join(out, os.path.basename(args.file))
    results = []
    for k, combo in enumerate(combos):
        if k >= args.limit:
            print('stopped after %d variants (--limit)' % k)
            break
        new = list(lines)
        for (s, n), p in zip(blocks, combo):
            block = lines[s - 1:s - 1 + n]
            new[s - 1:s - 1 + n] = [block[i] for i in p]
        open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(new))
        d = c.score(path, args, outdir=out)
        results.append((d, combo, new))
        if d == 0:
            break
    results.sort(key=lambda r: (r[0] is None, r[0] or 0))
    if results[0][0] is None:
        c.die('no variant compiles')
    print('variants %d' % len(results))
    for d, combo, _ in results[:args.top]:
        print('%5s  %s' % ('error' if d is None else d, ' '.join(','.join(map(str, p)) for p in combo)))
    best = os.path.join(out, 'best.c')
    open(best, 'w', encoding='utf-8', newline='\n').write('\n'.join(results[0][2]))
    print('best: %s' % os.path.relpath(best, c.ROOT))


if __name__ == '__main__':
    c.main_guard(main)

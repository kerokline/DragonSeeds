#!/usr/bin/env python3
"""List the register-allocation priority of each pseudo of a C file.

    python3 tools/match/pri.py FILE.c [--func NAME] [--saved] [--uids LO:HI]
                               [--version us|jp] [--image NAME]
                               [--cc1-flags="..."] [--as-file src/...]

The tool compiles the file with the RTL dumps (dump.py), and reads the
.lreg and .greg dumps. For each pseudo it prints the references, the life
(insns it is live across), the priority, the hard register it got, and
`call` if it lives across a call. The priority is the one that global
allocation uses: floor_log2(refs) * refs / life. A higher priority gets a
register first (docs/matching.md, round 4).

  --func NAME   only this function of the file (default: all)
  --saved       only pseudos that got a saved register (s0-s8)
  --uids A:B    only pseudos first set in insn uid A to B, in uid order,
                with the source of the set
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import common as c  # noqa: E402


def by_function(text):
    """{function: text} of a dump."""
    parts = re.split(r'(?m)^;; Function (\S+)\n', text)
    return dict(zip(parts[1::2], parts[2::2]))


def balanced(s, i):
    """The parenthesized expression that starts at s[i]."""
    depth = 0
    for j in range(i, len(s)):
        depth += {'(': 1, ')': -1}.get(s[j], 0)
        if depth == 0:
            return s[i:j + 1]
    return s[i:]


def first_sets(lreg):
    """{pseudo: (uid, source)} of the first set of each pseudo."""
    sets = {}
    for m in re.finditer(r'\(insn(?:/\w+)* (\d+) [^(]*\(set \(reg(?:/\w+)*:\w+ (\d+)\)\s*', lreg):
        r = int(m.group(2))
        if r >= 64 and r not in sets:
            src = balanced(lreg, m.end()) if lreg[m.end()] == '(' else lreg[m.end():].split(')')[0]
            sets[r] = (int(m.group(1)), ' '.join(src.split()))
    return sets


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('file')
    ap.add_argument('--func')
    ap.add_argument('--saved', action='store_true')
    ap.add_argument('--uids')
    c.add_common_args(ap)
    args = ap.parse_args()
    obj, _ = c.build(args.file, args, dumps=True)
    base = obj[:-2] + '.c'
    lregs = by_function(open(base + '.lreg').read())
    gregs = by_function(open(base + '.greg').read())
    names = [args.func] if args.func else list(lregs)
    lo, hi = (int(x) for x in args.uids.split(':')) if args.uids else (None, None)
    for name in names:
        if name not in lregs:
            c.die('no function %s in the dump (it has %s)' % (name, ', '.join(lregs)))
        info = {}
        for m in re.finditer(r'(?m)^Register (\d+) used (\d+) times across (\d+) insns(.*)$', lregs[name]):
            info[int(m.group(1))] = (int(m.group(2)), int(m.group(3)), m.group(4))
        disp = {}
        d = gregs[name].split(';; Register dispositions:')[1].split('\n\n')[0]
        for r, h in re.findall(r'(\d+) in (\d+)', d):
            disp[int(r)] = int(h)
        sets = first_sets(lregs[name])
        rows = []
        for r, (refs, life, rest) in info.items():
            hard = c.GPR[disp[r]] if r in disp and disp[r] < 32 else '--'
            if args.saved and not re.fullmatch(r's[0-8]', hard):
                continue
            uid, src = sets.get(r, (None, ''))
            if lo is not None and (uid is None or not lo <= uid <= hi):
                continue
            pri = (refs.bit_length() - 1) * refs / life if refs and life else 0.0
            rows.append((uid if lo is not None else -pri, r, hard, refs, life, pri,
                         'call' if 'crosses' in rest else '', uid, src))
        rows.sort()
        print(';; %s' % name)
        for _, r, hard, refs, life, pri, call, uid, src in rows:
            line = '%5d %-4s refs %3d life %4d pri %8.4f %-4s' % (r, hard, refs, life, pri, call)
            if lo is not None:
                line += ' uid %-5d %s' % (uid, src[:70])
            print(line)


if __name__ == '__main__':
    c.main_guard(main)

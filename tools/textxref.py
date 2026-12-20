#!/usr/bin/env python3
"""List the functions that use each glyph-code text table of a US overlay.

For each text run that glyphtext.py finds, print the functions whose code
forms an address inside the run, or inside a pointer table in .data that
points into the run. The output holds addresses only, so it is not game
data and a doc can cite it.

The scan is a simple one: it pairs `lui` with a later `addiu`, load or
store on the same register inside one function. It can miss an address
that the code computes in another way.

Usage:
    textxref.py sm          (reads build/us and config/job/sm.us.yaml)
    textxref.py sm --by-func
"""
import argparse
import bisect
import re
import struct
import sys

import glyphtext

BASE = glyphtext.US_BASE


def functions(map_path):
    out = set()
    for line in open(map_path):
        m = re.match(r'\s+0x([0-9a-f]{8})\s+(func_[0-9A-F]{8})\s*$', line)
        if m:
            out.add(int(m.group(1), 16))
    return sorted(out)


def data_start(yaml_path):
    for line in open(yaml_path):
        m = re.match(r'\s*- \[(0x[0-9A-Fa-f]+), data\b', line)
        if m:
            return int(m.group(1), 16)
    sys.exit('no data segment in ' + yaml_path)


def code_refs(data, funcs, text_end):
    """Yield (function, address) for each lui pair in the text."""
    for n, start in enumerate(funcs):
        end = funcs[n + 1] if n + 1 < len(funcs) else BASE + text_end
        hi = {}
        for pc in range(start, min(end, BASE + text_end), 4):
            w, = struct.unpack_from('<I', data, pc - BASE)
            op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
            imm = w & 0xFFFF
            simm = imm - 0x10000 if imm & 0x8000 else imm
            if op == 0x0F:                       # lui
                hi[rt] = imm << 16
            elif op == 0x09:                     # addiu
                if rs in hi:
                    yield start, (hi[rs] + simm) & 0xFFFFFFFF
                    if rt != rs:
                        hi.pop(rt, None)
                    else:
                        del hi[rs]
                else:
                    hi.pop(rt, None)
            elif op == 0x0D and rs in hi:        # ori
                yield start, hi[rs] | imm
                hi.pop(rt, None)
            elif op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B):
                if rs in hi:                     # load or store
                    yield start, (hi[rs] + simm) & 0xFFFFFFFF
                if op < 0x28:
                    hi.pop(rt, None)
            elif op == 0 and (w & 0x3F) == 0x21:  # addu rd, rs, rt
                rd = (w >> 11) & 31
                if rd in hi and rd in (rs, rt):
                    pass                         # lui; addu r,r,idx; load
                else:
                    hi.pop(rd, None)
            elif op == 0:
                hi.pop((w >> 11) & 31, None)
            elif op == 0x03:                     # jal: temporaries die
                pass


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('overlay', help='cm, dm, o1, sm, tm, vm or vs')
    ap.add_argument('--by-func', action='store_true')
    ap.add_argument('--min', type=int, default=4)
    a = ap.parse_args()
    ov = a.overlay.lower()
    data = open('build/us/baserom/JOB/%s.X' % ov.upper(), 'rb').read()
    funcs = functions('build/us/job_%s.map' % ov)
    dstart = data_start('config/job/%s.us.yaml' % ov)
    text_end = dstart
    runs = [(BASE + off, len(ws) * 2) for off, ws in glyphtext.runs(data, a.min)]
    starts = [r[0] for r in runs]

    def run_of(addr):
        i = bisect.bisect_right(starts, addr) - 1
        if i >= 0 and addr < runs[i][0] + runs[i][1]:
            return i
        return None

    # Pointer tables: groups of .data words that point into a run.
    ptr = {}
    for off in range(dstart & ~3, len(data) - 3, 4):
        v, = struct.unpack_from('<I', data, off)
        if run_of(v) is not None and run_of(BASE + off) is None:
            ptr[BASE + off] = run_of(v)
    tables = []                                  # (start, end, set of runs)
    for addr in sorted(ptr):
        if tables and addr - tables[-1][1] <= 8:
            tables[-1][1] = addr + 4
            tables[-1][2].add(ptr[addr])
        else:
            tables.append([addr, addr + 4, {ptr[addr]}])
    tstarts = [t[0] for t in tables]

    direct = {i: set() for i in range(len(runs))}
    via = {i: set() for i in range(len(runs))}
    for f, addr in code_refs(data, funcs, text_end):
        i = run_of(addr)
        if i is not None:
            direct[i].add(f)
            continue
        j = bisect.bisect_right(tstarts, addr) - 1
        if j >= 0 and addr < tables[j][1]:
            for i in tables[j][2]:
                via[i].add((f, tables[j][0]))

    if a.by_func:
        byf = {}
        for i in direct:
            for f in direct[i]:
                byf.setdefault(f, set()).add(runs[i][0])
            for f, _ in via[i]:
                byf.setdefault(f, set()).add(runs[i][0])
        for f in sorted(byf):
            print('%08X  %s' % (f, ' '.join('%08X' % r for r in sorted(byf[f]))))
        return
    for i, (addr, size) in enumerate(runs):
        d = ' '.join('%08X' % f for f in sorted(direct[i]))
        v = ' '.join(sorted({'%08X(tbl %08X)' % x for x in via[i]}))
        print('%08X %5d  direct: %s  ptr: %s' % (addr, size // 2, d or '-', v or '-'))


if __name__ == '__main__':
    main()

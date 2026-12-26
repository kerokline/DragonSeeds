#!/usr/bin/env python3
"""Helpers to port a US match to JP (docs/matching.md, "Porting to JP").

    python3 tools/match/jpport.py seg CONFIG START END NAME
    python3 tools/match/jpport.py rodata CONFIG START END NAME
    python3 tools/match/jpport.py syms FILE.c --addr JPADDR [--func NAME]
                                  [--image NAME] [--write]
                                  [--exe-map PATH] [--map PATH]

seg     Adds the subsegment `[START, c, NAME]` to the splat config CONFIG,
        inside the `asm` subsegment that holds START. It adds `[END, asm]`
        after it if END is before the next subsegment.
rodata  Adds `[START, .rodata, NAME]` inside the `rodata` subsegment that
        holds START, and `[END, rodata, <base>_rodata_END]` after it.
syms    Compiles FILE.c with the JP compiler, compares it with the JP
        retail code at JPADDR (aligned), and finds the JP address of each
        symbol from the relocations. It checks each name against the JP
        region maps of the exe and of the overlay, and prints:
          ok          the name is mapped to this address
          MISMATCH    the name is mapped to another address
          ADDR-TAKEN  another name is mapped to this address: decide by
                      hand (a `_jp` alias, or a rename)
          CONFLICT    the relocations give more than one address
          add         the name is not mapped
          UNPROVEN    the name is not mapped, and the body does not match.
                      The rows can align at the wrong place, so the
                      address can be wrong: check it by hand
        The exit status is 0 only when the body matches. With --write it adds the `add` lines (and the function's own name)
        to the map of the exe or of the overlay, from the address. A name
        goes in one file only, once. If the body does not match, --write
        writes nothing and stops with an error.

START and END are file offsets, or JP addresses (0x8...). Write to a COPY
of a config or a map to test: --exe-map and --map give the map paths.
Build both discs after a port. Only `make` proves the match.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import common as c  # noqa: E402

SUB = re.compile(r'^(\s*)- (?:\[0x([0-9A-Fa-f]+),\s*(\.?\w+)(?:,\s*([\w/.]+))?\]'
                 r'|\{\s*start:\s*0x([0-9A-Fa-f]+),\s*type:\s*(\.?\w+))')


def subsegments(lines):
    """[(line index, indent, offset, type, name)] of the subsegment lines."""
    out = []
    for i, line in enumerate(lines):
        m = SUB.match(line)
        if m:
            off = m.group(2) or m.group(5)
            out.append((i, m.group(1), int(off, 16), m.group(3) or m.group(6), m.group(4)))
    return out


def offset(text, value):
    v = int(value, 16)
    if v < 0x80000000:
        return v
    m = re.search(r'type:\s*code\s+start:\s*(0x[0-9A-Fa-f]+)\s+vram:\s*(0x[0-9A-Fa-f]+)', text)
    return v - int(m.group(2), 16) + int(m.group(1), 16)


def insert(path, start, end, kind, name, after_name):
    raw = open(path, encoding='utf-8', newline='').read()
    nl = '\r\n' if '\r\n' in raw else '\n'
    lines = raw.split(nl)
    start, end = offset(raw, start), offset(raw, end)
    subs = subsegments(lines)
    # The .text and the .rodata of one C file have the same name.
    others = ('.rodata', '.data', '.bss', '.sdata', '.sbss') if kind == 'c' else \
        ('c', '.data', '.bss', '.sdata', '.sbss')
    if any(s[4] == name and s[3] not in others for s in subs):
        c.die('%s already has a `%s` subsegment %s' % (
            path, 'c' if kind == 'c' else '.rodata', name))
    want = 'asm' if kind == 'c' else 'rodata'
    k = max((k for k, s in enumerate(subs) if s[2] <= start), default=None)
    if k is None:
        c.die('no subsegment holds 0x%X' % start)
    i, indent, off, typ, _ = subs[k]
    if typ != want:
        c.die('0x%X is in a `%s` subsegment (line %d), not `%s`' % (start, typ, i + 1, want))
    nxt = subs[k + 1][2] if k + 1 < len(subs) else None
    if not start < end or (nxt is not None and end > nxt):
        c.die('0x%X-0x%X does not fit before the next subsegment (0x%X)' % (start, end, nxt))
    new = [lines[i]] if off < start else []
    new.append('%s- [0x%X, %s, %s]' % (indent, start, '.rodata' if kind == 'rodata' else 'c', name))
    if nxt is None or end < nxt:
        new.append('%s- [0x%X, %s]' % (indent, end, after_name(subs[k], end)))
    lines[i:i + 1] = new
    open(path, 'w', encoding='utf-8', newline='').write(nl.join(lines))
    print('\n'.join(new))


def read_map(path):
    """[(name, address)] of a region map."""
    out = []
    if os.path.exists(path):
        for line in open(path, encoding='utf-8'):
            m = re.match(r'\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)', line)
            if m:
                out.append((m.group(1), int(m.group(2), 16)))
    return out


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def symbol_addresses(ours, retail, addr, rows):
    """{name: set of addresses} from the relocations of rows that align."""
    pairs = {i: j for mark, j, i in rows if i is not None and j is not None and mark == ' '}
    syms, hi = {}, {}
    for i, (w, _, rel) in enumerate(ours):
        if rel is None or rel[1].startswith('.') or i not in pairs:
            continue
        typ, name = rel[0], re.split(r'[+-]', rel[1])[0]
        r = retail[pairs[i]]
        if typ == 'R_MIPS_26':
            v = (((r & 0x3FFFFFF) << 2) | ((addr + 4 * pairs[i]) & 0xF0000000)) - ((w & 0x3FFFFFF) << 2)
        elif typ == 'R_MIPS_HI16':
            hi[name] = (w, r)
            continue
        elif typ == 'R_MIPS_LO16' and name in hi:
            ho, hr = hi[name]
            v = (((hr & 0xFFFF) << 16) + s16(r & 0xFFFF)) - (((ho & 0xFFFF) << 16) + s16(w & 0xFFFF))
        else:
            continue
        syms.setdefault(name, set()).add(v & 0xFFFFFFFF)
    return syms


def cmd_syms(args):
    args.version = 'jp'
    if not args.image:
        args.image = c.image_of(args.file, 'jp').name if c.image_of(args.file, 'jp') else None
    if not args.image:
        c.die('give --image')
    im = c.Image('jp', args.image)
    obj, _ = c.build(args.file, args)
    of = c.obj_funcs(obj, 'jp')
    name = args.func or next(iter(of))
    ours = of[name]
    addr = int(args.addr, 16)
    size = next((s for a, s in im.funcs().values() if a == addr), 4 * len(ours))
    retail = im.words(addr, size)
    rows = c.compare(ours, retail, aligned=True)
    bad = c.count(rows)
    print('%s 0x%08X: retail %d ours %d differences %d' % (name, addr, len(retail), len(ours), bad))
    if bad:
        print('note: the body does not match. Each address below can be wrong.')
    syms = symbol_addresses(ours, retail, addr, rows)
    syms.setdefault(name, set()).add(addr)
    exe_map = args.exe_map or 'config/symbol_addrs.jp.txt'
    ovl_map = args.map or ('config/job/%s.symbol_addrs.jp.txt' % args.image if args.image != 'exe' else exe_map)
    maps = {exe_map: read_map(os.path.join(c.ROOT, exe_map))}
    maps[ovl_map] = read_map(os.path.join(c.ROOT, ovl_map))
    byname, byaddr = {}, {}
    for path, entries in maps.items():
        for n, a in entries:
            byname.setdefault(n, []).append(a)
            byaddr.setdefault(a, []).append(n)
    add = {exe_map: [], ovl_map: []}
    for n in sorted(syms):
        v = sorted(syms[n])
        if len(v) > 1:
            print('CONFLICT   %-24s %s' % (n, ' '.join('0x%08X' % x for x in v)))
            continue
        a = v[0]
        if n in byname:
            ok = a in byname[n]
            print('%-10s %-24s 0x%08X%s' % ('ok' if ok else 'MISMATCH', n, a, '' if ok else
                  ' (the map has %s)' % ' '.join('0x%08X' % x for x in byname[n])))
            continue
        if a in byaddr:
            print('ADDR-TAKEN %-24s 0x%08X by %s' % (n, a, ' '.join(byaddr[a])))
            continue
        path = exe_map if args.image == 'exe' or a < im.vram else ovl_map
        if bad:
            print('UNPROVEN   %-24s 0x%08X' % (n, a))
            continue
        print('add        %-24s 0x%08X -> %s' % (n, a, path))
        add[path].append('%s = 0x%08X;' % (n, a))
    if bad:
        sys.exit('error: the body does not match, so --write wrote nothing' if args.write else 1)
    if args.write:
        for path, new in add.items():
            if new:
                full = os.path.join(c.ROOT, path)
                text = open(full, encoding='utf-8', newline='').read()
                nl = '\r\n' if '\r\n' in text else '\n'
                if text and not text.endswith(nl):
                    text += nl
                open(full, 'w', encoding='utf-8', newline='').write(text + nl.join(new) + nl)
                print('wrote %d lines to %s' % (len(new), path))


def rodata_name(sub, end):
    base = re.sub(r'_[0-9A-Fa-f]+$', '', sub[4] or 'rodata')
    return 'rodata, %s_%X' % (base, end)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    for kind in ('seg', 'rodata'):
        p = sub.add_parser(kind)
        for a in ('config', 'start', 'end', 'name'):
            p.add_argument(a)
    p = sub.add_parser('syms')
    p.add_argument('file')
    p.add_argument('--addr', required=True)
    p.add_argument('--func')
    p.add_argument('--write', action='store_true')
    p.add_argument('--exe-map')
    p.add_argument('--map')
    c.add_common_args(p)
    args = ap.parse_args()
    if args.cmd == 'seg':
        insert(args.config, args.start, args.end, 'c', args.name, lambda s, e: 'asm')
    elif args.cmd == 'rodata':
        insert(args.config, args.start, args.end, 'rodata', args.name, rodata_name)
    else:
        cmd_syms(args)


if __name__ == '__main__':
    c.main_guard(main)

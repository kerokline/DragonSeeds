#!/usr/bin/env python3
"""Find the PsyQ library objects of the boot exe, and check their names.

    python3 tools/psyq.py --sig DIR objects  [--version us|jp]
    python3 tools/psyq.py --sig DIR symbols  [--version us|jp]
    python3 tools/psyq.py --sig DIR segments [--version us|jp]
    python3 tools/psyq.py --sig DIR check
    python3 tools/psyq.py calls  [--version us|jp]
    python3 tools/psyq.py counts [--version us|jp]

DIR is a clone of https://github.com/lab313ru/psx_psyq_signatures, commit
e9e46e7e133ef275a79bfce650924f98edb086bc. The repository states no license,
so keep the clone out of this repo. The US disc uses its folder 430 (PsyQ
4.3), and the JP disc uses 420 (PsyQ 4.2).

  objects   lists each object: address, size, library and object, functions.
            A `-` is a function that the signature gives no name.
  symbols   prints the lines for config/symbol_addrs.<version>.txt.
  segments  prints the subsegment lines for the splat config of the exe.
  check     compares the symbol files and the splat configs of both discs
            with the signatures. The exit code is 1 if they are different.
  calls     lists the library functions that the game code calls, from the
            relocations of the linked objects. Build the disc first.
  counts    prints the number of objects and functions for each library.
            Build the disc first.

A signature is the bytes of one object, with the relocated fields masked. An
object is found where all other bytes are the same. More than one object can
fit at one place, because the fields that differ are masked. The table TIES
selects one: by a function that the object calls, or by the order of the
objects in the library. The output has names, addresses and sizes only.
"""
import argparse
import collections
import glob
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progress  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
CONFIG = {'us': 'config/slus_007.34.yaml', 'jp': 'config/slps_015.14.yaml'}
SDK_VERSION = {'us': '430', 'jp': '420'}
VRAM, START = 0x80010000, 0x800     # of the exe, on both discs

# Objects with the same signature. The value is the public function that the
# object must call, or None: then the evidence is in docs/sdk.md.
TIES = {
    'LIBSPU:S_I': '_SpuInit', 'LIBSPU:S_IH': '_SpuInit',
    'LIBSND:UT_ROFF': 'SpuSetReverb', 'LIBSND:UT_RON': 'SpuSetReverb',
    'LIBSND:SSINIT_C': 'SpuInit', 'LIBSND:SSINIT_H': 'SpuInitHot',
    'LIBSND:SSQUIT': 'SpuQuit', 'LIBSND:SSNOFF': 'SpuSetNoiseVoice',
    'LIBSN:_OP_VNEW': 'malloc', 'LIBSN:_OP_VDEL': 'free',
    'LIBGS:GS_106': 'SetGeomScreen',
    'LIBSPU:S_W': '_spu_Fw', 'LIBSPU:S_R': '_spu_Fr',
    'LIBGS:GS_111': 'DrawOTag', 'LIBGS:GS_112': 'DrawOTagIO',
    'LIBGTE:DVF3_00': 'RotAverageNclipColorCol3',
    'LIBGTE:DVF3_01': 'RotAverageNclipColorDpq3',
    'LIBGTE:DVG3_00': 'RotAverageNclipColorCol3',
    'LIBGTE:DVG3_01': 'RotAverageNclipColorDpq3_1',
    'LIBGTE:DVGT3_00': 'RotAverageNclipColorCol3',
    'LIBGTE:DVGT3_01': 'RotAverageNclipColorDpq3_1',
    'LIBMATH:NESF2': None, 'LIBGS:GS_124': None, 'LIBGS:GS_131': None,
    'LIBGS:OBJT2': None, 'LIBAPI:C112': None, 'LIBC2:MEMMOVE': None,
}
# These objects are the same too. They are at their places in this order.
IN_ORDER = ['LIBSND:DE_15', 'LIBSND:DE_17', 'LIBSND:DE_18', 'LIBSND:DE_19']
# Sizes that splat does not find without help. RCpolyF3 to RCpolyGT4 go on
# into a second entry point 8 bytes after the first.
SIZES = {'RCpolyF3': 0x320, 'RCpolyFT3': 0x37C, 'RCpolyG3': 0x3AC, 'RCpolyGT3': 0x40C,
         'RCpolyF4': 0x428, 'RCpolyFT4': 0x490, 'RCpolyG4': 0x4DC, 'RCpolyGT4': 0x56C,
         'GPU_cw': 0xC, 'StopCARD2': 0xC}
ENTRIES = {name + 'A' for name in SIZES if name.startswith('RCpoly')}

Obj = collections.namedtuple('Obj', 'addr size name labels')   # labels: {address: name}


def exe_bytes(version):
    path = os.path.join(ROOT, 'build', version, 'baserom', progress.EXE[version])
    with open(path, 'rb') as f:
        return f.read()


def find_objects(version, sig):
    """The objects of the library range, in address order."""
    lo, hi = progress.SDK[version]
    exe = exe_bytes(version)
    blob = exe[lo - VRAM + START:hi - VRAM + START]
    files = sorted(glob.glob(os.path.join(sig, SDK_VERSION[version], '*.json')))
    if not files:
        sys.exit('error: no signatures in %s' % os.path.join(sig, SDK_VERSION[version]))
    hits = collections.defaultdict(list)    # (address, size): objects
    fixed = {}
    for path in files:
        with open(path, encoding='utf-8') as f:
            objs = json.load(f)
        lib = os.path.basename(path).split('.')[0]
        for o in objs if isinstance(objs, list) else [objs]:
            sig_bytes = o.get('sig', '').split()
            if not sig_bytes:
                continue
            rx = b''.join(b'.' if x == '??' else re.escape(bytes([int(x, 16)])) for x in sig_bytes)
            labels = {x['offset']: x['name'] for x in o.get('labels', ())
                      if not re.fullmatch(r'(loc|text)_[0-9A-F]+', x['name'])}
            for m in re.finditer(b'(?=' + rx + b')', blob, re.S):
                if m.start() % 4 == 0:
                    a = lo + m.start()
                    key = a, len(sig_bytes)
                    fixed[key] = max(fixed.get(key, 0), sum(x != '??' for x in sig_bytes))
                    hits[key].append(Obj(a, key[1], '%s:%s' % (lib, o['name'].rsplit('.', 1)[0]),
                                         {a + k: n for k, n in labels.items()}))
    # The object with the most known bytes goes first. Small objects that fit
    # inside it by chance go out.
    places = []
    for key in sorted(hits, key=lambda k: (-fixed[k], k)):
        if all(key[0] + key[1] <= a or a + n <= key[0] for a, n in places):
            places.append(key)
    places.sort()
    at = lo
    for a, n in places:
        if a != at:
            sys.exit('error: %s: no object at 0x%08X' % (version, at))
        at = a + n
    if at != hi:
        sys.exit('error: %s: no object at 0x%08X' % (version, at))

    def calls(key):
        """The public names that the code at KEY can call."""
        for (w,) in struct.iter_unpack('<I', exe[key[0] - VRAM + START:sum(key) - VRAM + START]):
            if w >> 26 == 3:
                yield from public[0x80000000 | (w & 0x3FFFFFF) << 2]

    public = collections.defaultdict(set)
    for key in places:
        for o in hits[key]:
            for a, n in o.labels.items():
                public[a].add(n)
    out, order = [], list(IN_ORDER)
    for key in places:
        found = hits[key]
        if len(found) > 1:
            called = set(calls(key))
            pick = [o for o in found if o.name in TIES
                    and (TIES[o.name] is None or TIES[o.name] in called)]
            if not pick and order and order[0] in [o.name for o in found]:
                pick = [o for o in found if o.name == order[0]]
                order.pop(0)
            if len(pick) != 1:
                sys.exit('error: %s 0x%08X: cannot select one of %s' % (
                    version, key[0], ', '.join(o.name for o in found)))
            found = pick
        out.append(found[0])
    names = collections.Counter(n for o in out for n in o.labels.values())
    twice = [n for n, k in names.items() if k > 1]
    if twice:
        sys.exit('error: %s: a name is at two addresses: %s' % (version, twice))
    return out


def segment(name):
    """The splat name of an object: psyq/libgpu/sys."""
    lib, obj = name.lower().split(':')
    return 'psyq/%s/%s' % (lib, obj)


def symbol_lines(objs):
    for o in objs:
        if o.labels:
            yield '// %s %s' % tuple(o.name.split(':'))
        for a, n in sorted(o.labels.items()):
            # An entry point in a function is a label. splat finds its kind.
            attr = '' if n in ENTRIES else ' // type:func' + (
                ' size:0x%X' % SIZES[n] if n in SIZES else '')
            yield '%s = 0x%08X;%s' % (n, a, attr)


def segment_lines(objs):
    for o in objs:
        yield '      - [0x%X, asm, %s]' % (o.addr - VRAM + START, segment(o.name))


def library_functions(version):
    """{address: (name, size)} of the library functions in the linked ELF."""
    lo, hi = progress.SDK[version]
    image = progress.IMAGES[version][0]
    funcs = progress.elf_functions(os.path.join(ROOT, image['elf']))
    return {a: (n, s) for n, (a, s) in funcs.items() if s and lo <= a < hi}


def config_objects(version):
    """[(address, segment name)] of the library in the splat config."""
    out = []
    with open(os.path.join(ROOT, CONFIG[version]), encoding='utf-8') as f:
        for line in f:
            m = re.match(r'\s*- \[(0x[0-9A-Fa-f]+), asm, (psyq/\S+?)\]', line)
            if m:
                out.append((int(m.group(1), 16) - START + VRAM, m.group(2)))
    return out


def check(sig):
    bad = 0
    for version in ('us', 'jp'):
        objs = find_objects(version, sig)
        lo, hi = progress.SDK[version]
        with open(os.path.join(ROOT, 'config', 'symbol_addrs.%s.txt' % version), encoding='utf-8') as f:
            have = {int(a, 16): n for n, a in re.findall(r'(?m)^(\w+)\s*=\s*(0x[0-9A-Fa-f]{8});', f.read())}
        want = {a: n for o in objs for a, n in o.labels.items()}
        for a in sorted(set(have) | set(want)):
            if lo <= a < hi and have.get(a) != want.get(a) and not (
                    a not in want and re.match(r'(func|D)_[0-9A-F]{8}', have[a])):
                print('%s 0x%08X: symbol file %s, signature %s' % (version, a, have.get(a), want.get(a)))
                bad += 1
        for x in sorted(set(config_objects(version)) ^ {(o.addr, segment(o.name)) for o in objs}):
            print('%s 0x%08X: %s is not in both the config and the signatures' % ((version,) + x))
            bad += 1
        print('%s: %d objects, %d names' % (version, len(objs), len(want)))
    if bad:
        sys.exit('error: %d differences' % bad)
    print('ok: the symbol files and the configs agree with the signatures')


# --- The game code ------------------------------------------------------------

R_MIPS_26 = 4


def relocations(path):
    """[(type, symbol name)] of the relocations of one object."""
    with open(path, 'rb') as f:
        data = f.read()
    shoff, = struct.unpack_from('<I', data, 0x20)
    size, num = struct.unpack_from('<HH', data, 0x2E)
    secs = [struct.unpack_from('<10I', data, shoff + i * size) for i in range(num)]
    out = []
    for sec in secs:
        if sec[1] != 9:     # SHT_REL
            continue
        syms = secs[sec[6]]
        text = secs[syms[6]][4]
        for off in range(sec[4], sec[4] + sec[5], 8):
            info, = struct.unpack_from('<I', data, off + 4)
            name, = struct.unpack_from('<I', data, syms[4] + (info >> 8) * 16)
            start = text + name
            out.append((info & 0xFF, data[start:data.index(b'\0', start)].decode()))
    return out


def surface(version):
    """{address: {image: number of calls}} of the library functions."""
    lo, hi = progress.SDK[version]
    image = progress.IMAGES[version]
    names = {n: a for n, (a, _) in progress.elf_functions(os.path.join(ROOT, image[0]['elf'])).items()
             if lo <= a < hi}
    uses = collections.defaultdict(collections.Counter)
    for im in image:
        script = os.path.join(ROOT, im['elf'][:-4] + '.ld')
        with open(script, encoding='utf-8') as f:
            objs = sorted(set(re.findall(r'(build/%s/[^ )]*\.o)' % version, f.read())))
        jal = 0
        for o in objs:
            # The data object of the exe has the data of the library too. Only
            # the library reads the function addresses in it (docs/sdk.md).
            if '/psyq/' in o or '/data/' in o:
                continue
            for kind, name in relocations(os.path.join(ROOT, o)):
                if name in names and kind == R_MIPS_26:
                    uses[names[name]][im['name']] += 1
                    jal += 1
                elif name in names:
                    sys.exit('error: %s takes the address of %s' % (o, name))
        # The linked image must have the same number of `jal` to the library.
        with open(os.path.join(ROOT, 'build', version, im['name']), 'rb') as f:
            data = f.read()
        base, start = (VRAM, START) if im['sdk'] else (None, 0)
        found = 0
        for n, (a, s) in progress.elf_functions(os.path.join(ROOT, im['elf'])).items():
            if not s or lo <= a < hi:
                continue
            if base is None:
                base = overlay_base(version, im['name'])
            for (w,) in struct.iter_unpack('<I', data[a - base + start:a - base + start + s]):
                found += w >> 26 == 3 and lo <= (0x80000000 | (w & 0x3FFFFFF) << 2) < hi
        if found != jal:
            sys.exit('error: %s: %d calls in the image, %d in the objects' % (im['name'], found, jal))
    return uses


def overlay_base(version, name):
    path = 'config/job/%s.%s.yaml' % (name[4:-2].lower(), version)
    with open(os.path.join(ROOT, path), encoding='utf-8') as f:
        return int(re.search(r'(?m)^\s+vram:\s*(0x[0-9A-Fa-f]+)', f.read()).group(1), 16)


def object_of(objs, addr):
    return [n for a, n in objs if a <= addr][-1].split('/')[1:]


def print_calls(version):
    uses, objs = surface(version), config_objects(version)
    names = {a: n for n, (a, _) in progress.elf_functions(
        os.path.join(ROOT, progress.IMAGES[version][0]['elf'])).items()}
    cols = [im['name'] for im in progress.IMAGES[version]]
    short = [c[4:-2] if c.startswith('JOB/') else 'exe' for c in cols]
    print('| Library | Function | Address | Calls | %s |' % ' | '.join(short))
    print('|---' * (4 + len(cols)) + '|')
    rows = []
    for a, by in uses.items():
        rows.append((object_of(objs, a)[0].upper(), a, sum(by.values()), by))
    for lib, a, calls, by in sorted(rows, key=lambda r: r[:2]):
        print('| %s | `%s` | `0x%08X` | %d | %s |' % (
            lib, names[a], a, calls, ' | '.join(str(by[c] or '') for c in cols)))
    n = collections.Counter(r[0] for r in rows)
    print('\n%d functions, %d calls: %s' % (len(rows), sum(r[2] for r in rows),
                                           ', '.join('%s %d' % x for x in sorted(n.items()))))


def print_counts(version):
    objs, funcs = config_objects(version), library_functions(version)
    n_obj = collections.Counter(n.split('/')[1] for _, n in objs)
    first = {}
    for a, n in objs:
        first.setdefault(n.split('/')[1], a)
    named, unnamed = collections.Counter(), collections.Counter()
    for a, (n, _) in funcs.items():
        lib = object_of(objs, a)[0]
        (unnamed if re.match(r'(func|D)_[0-9A-F]{8}', n) else named)[lib] += 1
    print('| Library | First address | Objects | Functions | Named | No name |')
    print('|---|---|---|---|---|---|')
    for lib in sorted(n_obj, key=first.get):
        print('| %s | `0x%08X` | %d | %d | %d | %d |' % (
            lib.upper(), first[lib], n_obj[lib], named[lib] + unnamed[lib], named[lib], unnamed[lib]))
    print('| All | | %d | %d | %d | %d |' % (
        len(objs), len(funcs), sum(named.values()), sum(unnamed.values())))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('command', choices=['objects', 'symbols', 'segments', 'check', 'calls', 'counts'])
    ap.add_argument('--sig', metavar='DIR')
    ap.add_argument('--version', default='us', choices=['us', 'jp'])
    args = ap.parse_args()
    if args.command == 'calls':
        return print_calls(args.version)
    if args.command == 'counts':
        return print_counts(args.version)
    if not args.sig:
        ap.error('%s needs --sig DIR' % args.command)
    if args.command == 'check':
        return check(args.sig)
    objs = find_objects(args.version, args.sig)
    if args.command == 'symbols':
        print('\n'.join(symbol_lines(objs)))
    elif args.command == 'segments':
        print('\n'.join(segment_lines(objs)))
    else:
        for o in objs:
            print('0x%08X 0x%04X %-18s %s' % (
                o.addr, o.size, o.name, ' '.join(n for _, n in sorted(o.labels.items())) or '-'))


if __name__ == '__main__':
    main()

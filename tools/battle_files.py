#!/usr/bin/env python3
"""Catalog the models, motions, effects and pictures of the battle files.

    python tools/battle_files.py DISC [--out build/battle/us.json] [--unpack DIR]

DISC is a .cue or an .iso (tools/disc.py). The tool reads each file of CD/ and
DT/, unpacks each entry of each archive, and says what the entry is. The
formats are in docs/battle-files.md.

It is strict. It reads each block with the rules of the game code. It stops if
a rule points out of the block, if two parts overlap, or if a byte is left that
no rule explains.

The catalog has names, sizes, hashes and structure. With --unpack, the tool
also writes each different block to DIR. Those blocks are game data: use an
ignored folder (build/).
"""
import argparse
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import json
import os
import struct
import sys

from disc import Disc, sha1

ANIMS = ['idle', 'advance', 'retreat', 'attack', 'special', 'reflect', 'wait',
         'hit', 'fall', 'win', 'hit2', 'attack2']

# The parts of the effects block that code reads: the offset and the functions
# of JOB/VS.X. docs/battle-files.md has the table.
EFFECT_USES = {
    0xA: 'Fx_InitHitBurst',
    0xAE: 'Fx_InitShotPartsMedium, Fx_InitWaitParts',
    0x442: 'ChargeMeshMedium',
    0x84C: 'StrikeSparks', 0x864: 'StrikeSparks', 0x87C: 'StrikeSparks', 0x894: 'StrikeSparks',
    0x8AC: 'ChargeRings',
    0x8DC: 'FireShotCore',
    0x980: 'StormShotArcs', 0x998: 'StormShotArcs', 0x9B0: 'StormShotArcs',
    0x9C8: 'StormShotArcs', 0x9E0: 'StormShotArcs',
    0x9F8: 'ReflectBurst', 0xE02: 'ReflectBurstStorm',
    0x120C: 'ChargeGlow', 0x1416: 'ChargeRays', 0x142E: 'ChargeMeshLarge',
    0x1850: 'FireShotParts', 0x1868: 'FireShotParts',
    0x1880: 'AquaShotParts', 0x1898: 'AquaShotParts',
    0x18B0: 'StormShotParts', 0x18C8: 'StormShotParts',
    0x1A40: 'StrikeTrailSmall', 0x1A58: 'StrikeTrailLarge',
    0x1F06: 'ShotFire10', 0x3A52: 'ShotFire10', 0x2CAC: 'ShotFireLarge',
    0x4F62: 'ShotAqua10', 0x67DE: 'ShotAqua10', 0x5D08: 'ShotAquaLarge',
    0x7CEE: 'ShotStormLarge', 0x8A94: 'ShotStorm10', 0x9FA4: 'ShotStorm10',
}


class Bad(Exception):
    pass


def need(ok, *what):
    if not ok:
        raise Bad(' '.join(str(x) for x in what))


def unpack(b, o):
    """One LZSS block, as Lzss_DecodeAll (80016E48.c): the packed size, then
    the stream."""
    need(o + 4 <= len(b), 'the packed size is out of the file')
    n = struct.unpack_from('<I', b, o)[0]
    need(0 < n <= len(b) - o - 4, 'the packed size is not correct:', n)
    ring = bytearray(4096)
    pos, out, flags = 0xFEE, bytearray(), 0
    o += 4
    end = o + n
    while o < end:
        flags >>= 1
        if not flags & 0x100:
            flags = b[o] | 0xFF00
            o += 1
            if o >= end:
                break
        if flags & 1:
            run = b[o:o + 1]
            o += 1
            out += run
            ring[pos] = run[0]
            pos = (pos + 1) & 0xFFF
        else:
            if o + 1 >= end:
                break
            i, j = b[o], b[o + 1]
            o += 2
            i |= (j & 0xF0) << 4
            for k in range((j & 0xF) + 3):
                c = ring[(i + k) & 0xFFF]
                out.append(c)
                ring[pos] = c
                pos = (pos + 1) & 0xFFF
    return bytes(out)


def entries(b):
    """The offsets of an archive: a count, then the offsets."""
    need(len(b) >= 8, 'too small for an archive')
    n = struct.unpack_from('<I', b)[0]
    need(0 < n < 1000 and 4 + 4 * n <= len(b), 'not an archive')
    offs = struct.unpack_from('<%dI' % n, b, 4)
    need(offs[0] >= 4 + 4 * n and list(offs) == sorted(offs) and offs[-1] < len(b),
         'not an archive')
    return offs


def is_archive(b):
    # The count 16 is also the first word of a TIM, so read the offsets too.
    try:
        return bool(entries(b))
    except Bad:
        return False


class Cover:
    """Which bytes of a block the rules explain."""

    def __init__(self, u):
        self.u = u
        self.used = bytearray(len(u))
        self.ranges = set()

    def word(self, i):
        return struct.unpack_from('<i', self.u, i * 4)[0]

    def mark(self, o, size, what):
        need(0 <= o and o + size <= len(self.u), what, 'is out of the block')
        # Two animations can use the same track, but two tracks never overlap.
        if (o, size) in self.ranges:
            return
        need(not any(self.used[o:o + size]), what, 'overlaps a different one')
        self.ranges.add((o, size))
        self.used[o:o + size] = b'\1' * size

    def table(self, o, n, what):
        self.mark(o, n * 4, what)
        return struct.unpack_from('<%di' % n, self.u, o)

    def left(self):
        return self.used.count(0)


def motion(u, special):
    c = Cover(u)
    w = c.word
    frames = [w(2 * a + 1) for a in range(12)]
    chains = w(0x25) + 1
    t = 2 * chains
    joints, njoints, extra = w(t + 0x26), w(t + 0x27), w(t + 0x4C)
    need(0 <= chains < 32 and 0 <= njoints < 256 and 0 <= extra < 32,
         'a count is not correct:', chains, njoints, extra)
    c.mark(0, (t + 0x4D + 12 * extra) * 4, 'the header')
    c.mark(joints, 2 + 12 * njoints, 'the joint list')
    parts = struct.unpack_from('<h', u, joints)[0]
    root = c.table(w(0x24), 12, 'the root table')
    links = [c.table(w(0x26 + 2 * j), 12, 'a chain table') for j in range(chains)]
    for a, n in enumerate(frames):
        c.mark(w(2 * a), parts * n * 6, 'a rotation track')
        c.mark(w(0x18 + a), n * 6, 'a body track')
        c.mark(root[a], n * 12, 'a root track')
        for link in links:
            c.mark(link[a], n * 6, 'a chain track')
        c.mark(w(t + 0x28 + a), n * 4, 'a ground track')
        c.mark(w(t + 0x34 + a), n * 6, 'a shot track')
        c.mark(w(t + 0x40 + a), n * 6, 'a hit track')
        for i in range(extra):
            c.mark(w(t + 0x4D + 12 * i + a), n * 6, 'an extra track')
    out = {'format': 'motion', 'frames': dict(zip(ANIMS, frames)), 'rotations': parts,
           'joints': njoints, 'chains': chains, 'extra_points': extra}
    if special:
        # Model_PoseAndDraw reads four more tracks of animation 8 for the forms M and MM of species J.
        c.mark(0x251E2, 4 * 6 * frames[8], 'the special tracks')
        out['special_tracks'] = 4
    # The extra-point count is there again after the tracks.
    if c.left() >= 4:
        o = c.used.rfind(0) - 3
        need(o >= 0 and not any(c.used[o:o + 4]) and
             struct.unpack_from('<I', u, o)[0] == extra, 'bytes are left')
        c.mark(o, 4, 'the count')
    need(c.left() == 0, c.left(), 'bytes are left')
    return out


def old_motion(u):
    """The motion format of the O* files: 10 animations, no extra points."""
    c = Cover(u)
    w = c.word
    frames = [w(2 * a + 1) for a in range(10)]
    i, tables = 20, []
    while True:
        tables.append(w(i))
        i += 2
        if w(i - 1) == -1:
            break
        need(len(tables) < 32, 'the chain list has no end')
    joints, njoints = w(i), w(i + 1)
    i += 2
    c.mark(0, (i + 30) * 4, 'the header')
    c.mark(joints, 2 + 12 * njoints, 'the joint list')
    parts = struct.unpack_from('<h', u, joints)[0]
    for k, t in enumerate(tables):
        for a, o in enumerate(c.table(t, 10, 'a chain table')):
            c.mark(o, frames[a] * (6 if k else 12), 'a chain track')
    for a, n in enumerate(frames):
        c.mark(w(2 * a), parts * n * 6, 'a rotation track')
        for k in (0, 10, 20):
            c.mark(w(i + k + a), n * 6, 'a point track')
    # In OJA the three points have one offset, so two tracks have no offset.
    lost = 12 * frames[0] if w(i) == w(i + 10) == w(i + 20) else 0
    need(c.left() == lost, c.left(), 'bytes are left')
    return {'format': 'motion-old', 'frames': frames, 'rotations': parts,
            'joints': njoints, 'chains': len(tables) - 1,
            'different_animations': len({w(2 * a) for a in range(10)}),
            'bytes_with_no_offset': lost}


def effects(u):
    need(len(u) % 2 == 0 and not any(u[:10]), 'the start is not zero')
    h = struct.unpack('<%dh' % (len(u) // 2), u)
    parts, i = [], 5
    while i < len(h):
        s, n = i, h[i]
        need(n > 0 and i + 2 < len(h), 'a part has no correct count at', hex(i * 2))
        if h[i + 1] == 0 and all(0 <= x < 256 for k in range(n)
                                 for x in h[i + 4 + k * 10:i + 12 + k * 10]):
            i += 2 + 10 * n
            part = {'kind': 'pictures', 'pictures': n}
        else:
            i += 1 + 3 * n
            need(i < len(h), 'a mesh is out of the block')
            tris = h[i]
            i += 1 + 20 * tris
            need(tris >= 0 and i + 1 < len(h) and h[i] == 0, 'a mesh is not correct')
            quads = h[i + 1]
            i += 2 + 26 * quads
            need(quads >= 0 and i < len(h) and h[i] == 0, 'a mesh is not correct')
            i += 1
            part = {'kind': 'mesh', 'vertices': n, 'triangles': tris, 'quads': quads}
        part = dict({'offset': '0x%X' % (s * 2), 'size': (i - s) * 2}, **part)
        part['used_by'] = EFFECT_USES.get(s * 2)
        parts.append(part)
    need(i == len(h), 'the last part does not end at the end')
    need(set(EFFECT_USES) <= {int(p['offset'], 16) for p in parts}, 'a used part is not there')
    return {'format': 'effects', 'parts': parts}


def tim(u):
    flags = struct.unpack_from('<I', u, 4)[0]
    need(flags & ~0xB == 0 and flags & 7 <= 3, 'the TIM flags are not correct')
    o, out = 8, {'format': 'tim', 'bits': (4, 8, 16, 24)[flags & 7]}
    for key in (['palette'] if flags & 8 else []) + ['picture']:
        need(o + 12 <= len(u), 'a TIM part is out of the block')
        size, x, y, w, h = struct.unpack_from('<I4H', u, o)
        need(size == 12 + 2 * w * h and o + size <= len(u), 'a TIM size is not correct')
        out[key] = {'vram': [x, y], 'words': w, 'rows': h}
        o += size
    out['bytes_after'] = len(u) - o
    return out


def tmd(u):
    flags, n = struct.unpack_from('<2I', u, 4)
    need(flags == 0 and 0 < n < 256 and 12 + 28 * n <= len(u), 'the TMD header is not correct')
    out = {'format': 'tmd', 'objects': n, 'vertices': 0, 'normals': 0, 'primitives': 0}
    for k in range(n):
        v, nv, m, nm, p, np, _ = struct.unpack_from('<7I', u, 12 + 28 * k)
        need(12 + v + 8 * nv <= len(u) and 12 + m + 8 * nm <= len(u) and 12 + p <= len(u),
             'a TMD object is out of the block')
        out['vertices'] += nv
        out['normals'] += nm
        out['primitives'] += np
    return out


def magic(u):
    return struct.unpack_from('<I', u)[0] if len(u) >= 12 else None


def block(u, role, path):
    if role == 'motion':
        old = path.split('/')[-1].startswith('O')
        return old_motion(u) if old else motion(u, path in ('CD/DJ/M.DAT', 'CD/DJ/MM.DAT'))
    if role == 'effects':
        return effects(u) if any(u) else {'format': 'empty'}
    m = magic(u)
    need(m in (0x10, 0x41), 'the block is not a TIM or a TMD')
    return tim(u) if m == 0x10 else tmd(u)


def read_file(job):
    path, data = job
    blocks = []

    def add(name, u, role):
        try:
            info = block(u, role, path)
        except (Bad, struct.error, IndexError) as e:
            raise SystemExit('%s, %s: %s' % (path, name, e))
        blocks.append((name, dict({'size': len(u), 'sha1': sha1(u)}, **info), u))

    def archive(b, prefix, roles):
        for i, o in enumerate(entries(b)):
            role = roles[i] if i < len(roles) else 'picture'
            add('%s%s' % (prefix, role if i < len(roles) else 'picture%d' % (i - len(roles))),
                unpack(b, o), role)

    try:
        if not is_archive(data) and magic(data) in (0x10, 0x41):
            add('file', data, 'file')
        elif path in ('CD/WP.DAT', 'CD/RF.DAT'):
            # The offsets of an inner archive are from its own start. Its end
            # is not in the file, so the inner archive has the rest of it.
            weapon = path == 'CD/WP.DAT'
            for i, o in enumerate(entries(data)):
                archive(data[o:], '%s%d/' % ('weapon' if weapon else 'reflector', i),
                        ['model-part1', 'model-part0'] if weapon else ['model'])
        elif path.startswith('CD/D') and path.count('/') == 2:
            archive(data, '', ['model', 'motion', 'effects'])
        else:
            archive(data, '', [])
    except Bad as e:
        return path, len(data), str(e), []
    return path, len(data), None, blocks


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('disc')
    ap.add_argument('--out', help='write the catalog to this JSON file')
    ap.add_argument('--unpack', metavar='DIR', help='write each different block to DIR')
    args = ap.parse_args()
    d = Disc(args.disc)
    jobs = [(f, d.file(f)) for f in sorted(d.files) if f.startswith(('CD/', 'DT/'))]
    files, first, other = {}, {}, {}
    count, different = Counter(), Counter()
    with ProcessPoolExecutor(max_workers=min(6, os.cpu_count() or 1)) as pool:
        for path, size, why, blocks in pool.map(read_file, jobs, chunksize=4):
            if why:
                other[path] = {'size': size, 'why': why}
                continue
            files[path] = {'size': size, 'blocks': {}}
            for name, info, u in blocks:
                here = '%s %s' % (path, name)
                count[info['format']] += 1
                if info['sha1'] in first:
                    files[path]['blocks'][name] = {'same_as': first[info['sha1']]}
                    continue
                first[info['sha1']] = here
                different[info['format']] += 1
                files[path]['blocks'][name] = info
                if args.unpack:
                    ext = {'tim': 'tim', 'tmd': 'tmd'}.get(info['format'], 'bin')
                    dest = os.path.join(args.unpack, *path.split('/'), *name.split('/')) + '.' + ext
                    os.makedirs(os.path.dirname(dest), exist_ok=True)
                    with open(dest, 'wb') as fh:
                        fh.write(u)
    summary = {k: {'blocks': count[k], 'different': different[k]} for k in sorted(count)}
    for k, v in summary.items():
        print('%-11s %5d blocks, %5d different' % (k, v['blocks'], v['different']))
    for path, v in other.items():
        print('not cataloged: %s (%d bytes): %s' % (path, v['size'], v['why']))
    if args.out:
        os.makedirs(os.path.dirname(args.out) or '.', exist_ok=True)
        with open(args.out, 'w', encoding='utf-8', newline='\n') as fh:
            json.dump({'summary': summary, 'files': files, 'not_cataloged': other}, fh, indent=1)
            fh.write('\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())

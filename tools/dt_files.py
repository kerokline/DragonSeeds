#!/usr/bin/env python3
"""Read the picture archives of DT/, and compare those of the two discs.

    python tools/dt_files.py ls DISC
    python tools/dt_files.py compare US_DISC JP_DISC
    python tools/dt_files.py unpack DISC --out build/dt/us [--file DT/D0.DAT]
    python tools/dt_files.py font DISC --out build/dt/font-us
    python3 tools/dt_files.py prove DISC [--cc cc]

DISC is a .cue or an .iso (tools/disc.py). The LZSS decoder and the reader of
the archive are those of battle_files.py. The formats and the results are in
docs/dt-files.md.

ls       each entry: its size, its kind and its SHA-1. It stops at an entry that
         is not a TIM or a TMD, and at a byte that is in no entry.
compare  the entries that are different, and how they are different.
unpack   each entry as a .tim or a .tmd file, and each TIM as .png files, one
         for each row of the palette.
font     the glyphs of the font in DT/D0.DAT as .png sheets with their codes.
prove    unpack each entry of CD/ and DT/ again with the matched C of the game
         (src/main/80016AE0.c and 80016E48.c), and compare the bytes.

ls and compare print sizes, kinds and hashes. The other files are game data:
write them to an ignored folder (build/).
"""
import argparse
import os
import struct
import subprocess
import sys
import tempfile
import zlib

import battle_files as bf
from disc import Disc, sha1

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


class Entry:
    """One entry of an archive, or a file that is not an archive."""

    def __init__(self, path, index, offset, packed, data):
        self.path, self.index, self.offset, self.packed, self.data = path, index, offset, packed, data
        self.info = bf.block(data, 'file', path)
        self.sha1 = sha1(data)

    @property
    def name(self):
        return self.path if self.index is None else '%s %d' % (self.path, self.index)

    def kind(self):
        i = self.info
        if i['format'] == 'tmd':
            return 'TMD, %d objects' % i['objects']
        p = i['picture']
        out = 'TIM, %d x %d, %d bits' % (p['words'] * 16 // i['bits'], p['rows'], i['bits'])
        if 'palette' in i:
            out += ', palette %d x %d' % (i['palette']['words'], i['palette']['rows'])
        return out


def read(path, b):
    """The entries of one file. It stops if a byte of the file is in no entry."""
    if not bf.is_archive(b):
        return [Entry(path, None, 0, len(b), b)]
    offs = bf.entries(b)
    # One more offset follows the list: the end of the file.
    bf.need(struct.unpack_from('<I', b, 4 + 4 * len(offs))[0] == len(b), path, 'the end offset is not correct')
    ends = list(offs[1:]) + [len(b)]
    out, at = [], 8 + 4 * len(offs)
    for i, (o, end) in enumerate(zip(offs, ends)):
        bf.need(o == at or not any(b[at:o]) and o - at < 4, path, i, 'bytes are in no entry')
        packed = struct.unpack_from('<I', b, o)[0]
        at = o + 4 + packed
        bf.need(at <= end, path, i, 'goes into the next entry')
        out.append(Entry(path, i, o, packed, bf.unpack(b, o)))
    bf.need(not any(b[at:]) and len(b) - at < 4, path, 'bytes are in no entry at the end')
    return out


def dt_files(disc, only=None):
    names = [f for f in sorted(disc.files) if f.startswith('DT/') and only in (None, f)]
    if not names:
        raise SystemExit('%s: no such file on the disc' % (only or 'DT/'))
    return {f: read(f, disc.file(f)) for f in names}


# ------------------------------------------------------------------ pictures

def picture(entry):
    """(palette rows, width, height, rows) of a TIM. A row has palette indexes,
    or the 16-bit colours if the TIM has 16 bits. A palette is [] if the TIM
    has none."""
    u, info = entry.data, entry.info
    o, rows = 8, []
    if 'palette' in info:
        p = info['palette']
        words = struct.unpack_from('<%dH' % (p['words'] * p['rows']), u, o + 12)
        rows = [words[i:i + p['words']] for i in range(0, len(words), p['words'])]
        o += 12 + 2 * len(words)
    p = info['picture']
    raw = u[o + 12:o + 12 + 2 * p['words'] * p['rows']]
    if info['bits'] == 4:
        px = [n for b in raw for n in (b & 15, b >> 4)]
    elif info['bits'] == 8:
        px = list(raw)
    elif info['bits'] == 16:
        px = list(struct.unpack('<%dH' % (len(raw) // 2), raw))
    else:
        raise bf.Bad('%s: %d bits is not ready' % (entry.name, info['bits']))
    w = p['words'] * 16 // info['bits']
    return rows, w, p['rows'], [px[y * w:y * w + w] for y in range(p['rows'])]


def rgb(c):
    return bytes(v * 255 // 31 for v in (c & 31, c >> 5 & 31, c >> 10 & 31))


def png(path, w, h, rows, colour=2):
    """Write 8-bit PNG rows. colour 2 is RGB, 0 is grey."""
    def chunk(tag, data):
        return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', zlib.crc32(tag + data))
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>2I5B', w, h, 8, colour, 0, 0, 0))
                + chunk(b'IDAT', zlib.compress(b''.join(b'\0' + r for r in rows))) + chunk(b'IEND', b''))


def write_pictures(entry, stem):
    palettes, w, h, rows = picture(entry)
    n = 1 << entry.info['bits']
    if n > 256:
        return png(stem + '.png', w, h, [b''.join(map(rgb, r)) for r in rows])
    # A palette row of 256 words can hold 16 palettes of 16 colours.
    lists = [p[i:i + n] for p in palettes for i in range(0, len(p), n)] or \
            [[c * 0x7FFF // (n - 1) for c in range(n)]]
    for k, colours in enumerate(lists):
        colours = [rgb(c) for c in colours] + [b'\xff\0\xff'] * (n - len(colours))
        png('%s-p%d.png' % (stem, k), w, h, [b''.join(colours[c] for c in r) for r in rows])


# ---------------------------------------------------------------------- font

def glyphs(entries):
    """{code: rows of brightness} of the font (Text_LoadFont US 0x8001B710,
    Text_SetGlyphSprite US 0x8001B5A4). Each picture has two pages of glyphs
    in the same bits: palette 0 shows one, palette 1 shows the other."""
    clut = picture(entries[0])[0]
    colours = [c for row in clut for c in row][:32]
    out = {}
    for page in range(6):
        _p, _w, _h, rows = picture(entries[page // 2])
        table = [(c & 31) * 255 // 31 for c in colours[page % 2 * 16:page % 2 * 16 + 16]]
        narrow = page == 5
        w, per = (8, 32) if narrow else (16, 16)
        for low in range(256):
            x, y = low % per * w, low // per * 16
            # The picture has 255 rows, so the last glyphs have 15 rows.
            if y < len(rows):
                out[page * 256 + low] = [bytes(table[c] for c in r[x:x + w]) for r in rows[y:y + 16]]
    return out


def font_sheets(entries, out, scale=4):
    """One sheet for each 64 codes: 8 rows of 8 glyphs."""
    g = glyphs(entries)
    os.makedirs(out, exist_ok=True)
    cell = 20 * scale
    for first in range(0, 0x600, 64):
        rows = [bytearray(b'\x30' * (8 * cell)) for _ in range(8 * cell)]
        for k in range(64):
            if first + k not in g:
                continue
            x, y = k % 8 * cell, k // 8 * cell
            for j, r in enumerate(g[first + k]):
                line = b''.join(bytes([c]) * scale for c in r)
                for s in range(scale):
                    rows[y + 2 * scale + j * scale + s][x + 2 * scale:x + 2 * scale + len(line)] = line
        png(os.path.join(out, 'font-%03X.png' % first), 8 * cell, 8 * cell, map(bytes, rows), 0)


# ------------------------------------------------------------------ commands

def cmd_ls(args):
    total = 0
    for path, entries in dt_files(Disc(args.disc)).items():
        print('%s: %s' % (path, 'no archive' if entries[0].index is None else '%d entries' % len(entries)))
        for e in entries:
            print('  %4s %8d %8d  %-42s %s' % ('-' if e.index is None else e.index, e.packed, len(e.data),
                                               e.kind(), e.sha1))
        total += len(entries)
    print('%d entries. Each byte of each file is in the table, in an entry, or is a zero before a 4-byte limit.' % total)


def difference(a, b):
    """What is different in two entries at the same place."""
    if a.info['format'] != 'tim' or b.info['format'] != 'tim':
        return 'the bytes'
    (pa, wa, ha, ra), (pb, wb, hb, rb) = picture(a), picture(b)
    out = [] if pa == pb else ['the palette']
    if (a.info['bits'], wa, ha) != (b.info['bits'], wb, hb):
        out.append('the size of the picture')
    elif ra != rb:
        spots = [(x, y) for y in range(ha) for x in range(wa) if ra[y][x] != rb[y][x]]
        xs, ys = [x for x, _ in spots], [y for _, y in spots]
        out.append('%.1f%% of the pixels, in x %d-%d, y %d-%d'
                   % (100 * len(spots) / (wa * ha), min(xs), max(xs), min(ys), max(ys)))
    places = [[e.info[k]['vram'] for k in ('palette', 'picture') if k in e.info] for e in (a, b)]
    if places[0] != places[1]:
        out.append('the place in VRAM')
    return ', '.join(out) or 'the bytes after the picture'


def cmd_compare(args):
    us, jp = dt_files(Disc(args.us)), dt_files(Disc(args.jp))
    if set(us) != set(jp):
        print('only on one disc: %s' % ', '.join(sorted(set(us) ^ set(jp))))
    for path in sorted(set(us) & set(jp)):
        a, b = us[path], jp[path]
        if [e.sha1 for e in a] == [e.sha1 for e in b]:
            continue
        same = sum(x.sha1 == y.sha1 for x, y in zip(a, b))
        print('%s: US %d entries, JP %d entries, %d equal at the same place' % (path, len(a), len(b), same))
        where_a, where_b = {e.sha1: e.index for e in a}, {e.sha1: e.index for e in b}
        for i in range(max(len(a), len(b))):
            x, y = (s[i] if i < len(s) else None for s in (a, b))
            if x and y and x.sha1 == y.sha1:
                continue
            for tag, e, other in (('US', x, where_b), ('JP', y, where_a)):
                if e:
                    moved = '  (= entry %s of the other disc)' % other[e.sha1] if e.sha1 in other else ''
                    print('  %3d %s %7d  %-42s %s%s' % (i, tag, len(e.data), e.kind(), e.sha1, moved))
            if x and y:
                print('      different: %s' % difference(x, y))


def cmd_unpack(args):
    count = 0
    for path, entries in dt_files(Disc(args.disc), args.file).items():
        folder = os.path.join(args.out, path.split('/')[-1])
        os.makedirs(folder, exist_ok=True)
        for e in entries:
            stem = os.path.join(folder, 'file' if e.index is None else '%03d' % e.index)
            with open('%s.%s' % (stem, e.info['format']), 'wb') as f:
                f.write(e.data)
            if e.info['format'] == 'tim':
                write_pictures(e, stem)
            count += 1
    print('%d entries in %s. They are game data: do not commit them.' % (count, args.out))


def cmd_font(args):
    font_sheets(dt_files(Disc(args.disc), 'DT/D0.DAT')['DT/D0.DAT'], args.out)
    print('The sheets are in %s. Each has 64 codes, 8 in a row. They are game data: do not commit them.' % args.out)


HARNESS = r'''
#include "common.h"
#include "exe.h"
#include <stdio.h>
#include <stdlib.h>
s32 gLzssRemaining; u32 gLzssFlags; u8 *gLzssSrc, *gLzssDest, *gLzssStop;
LzssWork gLzssWork; u8 gLzssClearPending; u16 gLzssClearPos;
u8 Lzss_Decode(s32 *, u8 *, u8 *);
/* Input: the blocks, each with its own size word. Output: a size, then the bytes. */
int main(void) {
    static s32 in[0x100000]; static u8 out[0x800000];
    while (fread(in, 4, 1, stdin) == 1) {
        u32 n;
        if (in[0] < 0 || fread(in + 1, 1, in[0], stdin) != (size_t)in[0]) return 2;
        Lzss_Decode(in, out, 0);
        n = gLzssDest - out;
        fwrite(&n, 4, 1, stdout);
        fwrite(out, 1, n, stdout);
    }
    return 0;
}
'''


def cmd_prove(args):
    d = Disc(args.disc)
    blocks = []                                 # (name, packed block, our result)
    for path in sorted(f for f in d.files if f.startswith(('CD/', 'DT/'))):
        b = d.file(path)
        if not bf.is_archive(b):
            continue
        outer = bf.entries(b)
        if path in ('CD/WP.DAT', 'CD/RF.DAT'):  # archives in an archive (docs/battle-files.md)
            places = [('%d/%d' % (i, j), o + p) for i, o in enumerate(outer) for j, p in enumerate(bf.entries(b[o:]))]
        else:
            places = [(str(i), o) for i, o in enumerate(outer)]
        for name, o in places:
            n = struct.unpack_from('<I', b, o)[0]
            blocks.append(('%s %s' % (path, name), b[o:o + 4 + n], bf.unpack(b, o)))
    with tempfile.TemporaryDirectory() as tmp:
        source, program = os.path.join(tmp, 'harness.c'), os.path.join(tmp, 'harness.exe')
        with open(source, 'w') as f:
            f.write(HARNESS)
        main = os.path.join(ROOT, 'src', 'main')
        subprocess.run([args.cc, '-std=gnu99', '-O1', '-w', '-I', os.path.join(ROOT, 'include'), source,
                        os.path.join(main, '80016AE0.c'), os.path.join(main, '80016E48.c'), '-o', program], check=True)
        got = subprocess.run([program], input=b''.join(p for _n, p, _u in blocks),
                             stdout=subprocess.PIPE, check=True).stdout
    at, bad = 0, 0
    for name, _p, u in blocks:
        n = struct.unpack_from('<I', got, at)[0]
        if got[at + 4:at + 4 + n] != u:
            print('FAILED: %s' % name)
            bad += 1
        at += 4 + n
    bf.need(at == len(got), 'the program gave more bytes')
    print('%d blocks, %d bytes: %d are different from the matched C.' % (len(blocks), sum(len(u) for *_, u in blocks), bad))
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='command', required=True)
    for name, fn, words in (('ls', cmd_ls, 'list each entry'), ('compare', cmd_compare, 'compare two discs'),
                            ('unpack', cmd_unpack, 'write each entry to a folder'),
                            ('font', cmd_font, 'write the glyphs of the font'),
                            ('prove', cmd_prove, 'compare the decoder with the C of the game')):
        s = sub.add_parser(name, help=words)
        s.set_defaults(fn=fn)
        for a in (('us', 'jp') if name == 'compare' else ('disc',)):
            s.add_argument(a)
        if name in ('unpack', 'font'):
            s.add_argument('--out', required=True, help='an ignored folder, for example build/dt')
        if name == 'unpack':
            s.add_argument('--file', help='unpack this file only, for example DT/D0.DAT')
        if name == 'prove':
            s.add_argument('--cc', default='cc', help='the C compiler of this machine')
    args = ap.parse_args()
    try:
        return args.fn(args) or 0
    except bf.Bad as e:
        raise SystemExit(str(e))


if __name__ == '__main__':
    sys.exit(main())

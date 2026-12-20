#!/usr/bin/env python3
"""Find and decode the glyph-code text tables of a US overlay.

The US game text is not in ASCII strings. It is in tables of 16-bit glyph
codes in the .data of each JOB/*.X overlay (docs/discs.md). This tool finds
the runs of glyph codes and prints each run with its address.

The output is game text, so it is game data. Write it to build/ or to a
scratch folder only. Never commit it, and never paste it into a doc.

Usage:
    glyphtext.py build/us/baserom/JOB/SM.X [--base 0x8009D718] [--min 4]
    glyphtext.py --all build/us/baserom/JOB --out build/us/text
"""
import argparse
import os
import struct
import sys

US_BASE = 0x8009D718  # docs/overlays.md, US overlay base
PAD = 0x0000          # fills a fixed-width record
SKIP = 0x0FA0         # the draw routines draw nothing: a space

# US codes. Letters and digits are measured from the tables: the run of 26
# codes from 0x5C0 and from 0x5E0 in the name-entry grid, and counter
# strings that end in 0x5B6-0x5BF. Punctuation is from context (docs/text.md).
GLYPHS = {}
for i in range(26):
    GLYPHS[0x5C0 + i] = chr(ord('A') + i)
    GLYPHS[0x5E0 + i] = chr(ord('a') + i)
for i in range(10):
    GLYPHS[0x5B6 + i] = chr(ord('0') + i)
PUNCT = {
    0x5AD: ':', 0x5AE: "'", 0x5AF: ',', 0x5B0: '.', 0x5B1: '!', 0x5B2: '?',
    0x5B4: '"', 0x5DF: '-', 0x5FE: '%', 0x5FF: ' ',
}
GLYPHS.update(PUNCT)


def is_glyph(w):
    return 0x500 <= w < 0x600


def decode(words):
    out = []
    pad = 0
    for w in words:
        if w == PAD:
            pad += 1
            continue
        if pad:
            out.append('|')
            pad = 0
        if w == SKIP:
            out.append(' ')
        elif w in GLYPHS:
            out.append(GLYPHS[w])
        else:
            out.append('<%03X>' % w)
    return ''.join(out)


def runs(data, min_len):
    n = len(data) // 2
    w = struct.unpack('<%dH' % n, data[:n * 2])
    i = 0
    while i < n:
        if not is_glyph(w[i]):
            i += 1
            continue
        j = i
        last = i
        while j < n and (is_glyph(w[j]) or w[j] in (PAD, SKIP)):
            if is_glyph(w[j]):
                last = j
            j += 1
        if last + 1 - i >= min_len:
            yield i * 2, w[i:last + 1]
        i = j


def dump(path, base, min_len, out):
    with open(path, 'rb') as f:
        data = f.read()
    for off, words in runs(data, min_len):
        out.write('%08X %5d  %s\n' % (base + off, len(words), decode(words)))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('path', help='an overlay file, or with --all the JOB folder')
    ap.add_argument('--base', type=lambda s: int(s, 0), default=US_BASE)
    ap.add_argument('--min', type=int, default=4, help='shortest run, in codes')
    ap.add_argument('--all', action='store_true', help='decode each *.X file')
    ap.add_argument('--out', help='with --all, the folder for the .txt files')
    a = ap.parse_args()
    if not a.all:
        dump(a.path, a.base, a.min, sys.stdout)
        return
    if not a.out:
        ap.error('--all needs --out')
    os.makedirs(a.out, exist_ok=True)
    for name in sorted(os.listdir(a.path)):
        if name.upper().endswith('.X'):
            dst = os.path.join(a.out, name[:-2] + '.txt')
            with open(dst, 'w', encoding='utf-8') as f:
                dump(os.path.join(a.path, name), a.base, a.min, f)
            print('wrote', dst)


if __name__ == '__main__':
    main()

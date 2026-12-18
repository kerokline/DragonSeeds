#!/usr/bin/env python
"""Read a PlayStation disc dump: list its files, or compare two dumps.

    python tools/disc.py ls      "inputs/discs/Dragon Seeds (USA).cue"
    python tools/disc.py compare "inputs/discs/Dragon Seeds (USA).cue" "inputs/discs/<JP name>.cue"
    python tools/disc.py extract "inputs/discs/Dragon Seeds (USA).cue" SYSTEM.CNF --out build/x

Reads the first data track of a .cue (MODE2/2352 raw sectors, the Redump
layout) or a cooked 2048-byte .iso. It never writes to a dump. A .chd must be
converted first (`chdman extractcd -i game.chd -o game.cue`).

The output is about the dump, so it is game data's shape, not game data:
names, sizes and hashes are fine in docs/discs.md; file contents are not
(CLAUDE.md, hard rule 1).
"""
import argparse
import hashlib
import os
import re
import struct
import sys

RAW = 2352
USER = 2048
MODE2_FORM1_OFF = 24
MODE1_OFF = 16
SYNC = b"\x00" + b"\xff" * 10 + b"\x00"


class Disc:
    """The ISO9660 file system of one data track."""

    def __init__(self, path):
        self.path = path
        self.tracks = []
        image = path
        if path.lower().endswith(".cue"):
            image, self.tracks = parse_cue(path)
        elif path.lower().endswith(".chd"):
            raise SystemExit("%s: convert it first: chdman extractcd -i %s -o NAME.cue"
                             % (path, os.path.basename(path)))
        with open(image, "rb") as fh:
            self.data = fh.read()
        self.layout = self._probe()
        self.files = {}
        pvd = self.read(16)
        if pvd[1:6] != b"CD001":
            raise SystemExit("%s: no ISO9660 volume descriptor at LBA 16" % path)
        self.volume_id = pvd[40:72].decode("ascii", "replace").strip()
        root = pvd[156:190]
        self._walk(struct.unpack_from("<I", root, 2)[0],
                   struct.unpack_from("<I", root, 10)[0], "")

    def _probe(self):
        off = 16 * RAW
        if self.data[off:off + 12] == SYNC:
            mode = self.data[off + 15]
            return ("MODE2/2352", MODE2_FORM1_OFF) if mode == 2 else ("MODE1/2352", MODE1_OFF)
        return ("cooked/2048", None)

    def read(self, lba, count=1):
        name, off = self.layout
        out = bytearray()
        for n in range(lba, lba + count):
            if off is None:
                chunk = self.data[n * USER:(n + 1) * USER]
            else:
                base = n * RAW + off
                chunk = self.data[base:base + USER]
            if len(chunk) != USER:
                raise SystemExit("%s: sector %d is past the end of the image" % (self.path, n))
            out += chunk
        return bytes(out)

    def read_extent(self, lba, size):
        return self.read(lba, (size + USER - 1) // USER)[:size]

    def _walk(self, lba, size, prefix):
        raw = self.read_extent(lba, size)
        pos = 0
        while pos < len(raw):
            length = raw[pos]
            if length == 0:
                pos = (pos // USER + 1) * USER  # records do not cross sectors
                continue
            rec = raw[pos:pos + length]
            pos += length
            ext = struct.unpack_from("<I", rec, 2)[0]
            sz = struct.unpack_from("<I", rec, 10)[0]
            flags = rec[25]
            name = rec[33:33 + rec[32]]
            if name in (b"\x00", b"\x01"):
                continue
            name = name.decode("ascii", "replace").split(";")[0]
            full = prefix + name
            if flags & 2:
                self._walk(ext, sz, full + "/")
            else:
                self.files[full] = (ext, sz)

    def file(self, name):
        key = self._key(name)
        ext, sz = self.files[key]
        return self.read_extent(ext, sz)

    def _key(self, name):
        want = name.upper().lstrip("/\\").replace("\\", "/").split(";")[0]
        for k in self.files:
            if k.upper() == want:
                return k
        raise SystemExit("%s: no file %s on the disc" % (self.path, name))

    def boot(self):
        """The boot executable named by SYSTEM.CNF, or None."""
        if not any(k.upper() == "SYSTEM.CNF" for k in self.files):
            return None
        cnf = self.file("SYSTEM.CNF").decode("ascii", "replace")
        m = re.search(r"BOOT\s*=\s*cdrom:\\?([^;\s]+)", cnf, re.I)
        return m.group(1).replace("\\", "/") if m else None


def parse_cue(cue):
    base = os.path.dirname(os.path.abspath(cue))
    text = open(cue, "r", errors="replace").read()
    tracks, image, current = [], None, None
    for line in text.splitlines():
        m = re.match(r'\s*FILE\s+"([^"]+)"', line, re.I)
        if m:
            current = os.path.join(base, m.group(1))
            continue
        m = re.match(r"\s*TRACK\s+(\d+)\s+(\S+)", line, re.I)
        if m:
            tracks.append((int(m.group(1)), m.group(2).upper(), os.path.basename(current or "")))
            if image is None and m.group(2).upper() != "AUDIO":
                image = current
    if image is None:
        raise SystemExit("%s: no data track" % cue)
    return image, tracks


def exe_header(data):
    """Fields of a PS-X EXE header, or None."""
    if data[:8] != b"PS-X EXE":
        return None
    pc0, gp0, t_addr, t_size = struct.unpack_from("<IIII", data, 0x10)
    return {"entry": pc0, "gp": gp0, "load": t_addr, "text_size": t_size,
            "region": data[0x4C:0x80].split(b"\x00")[0].decode("ascii", "replace")}


def sha1(data):
    return hashlib.sha1(data).hexdigest()


def block_overlap(a, b, block=USER):
    """Share of b's 2 KB blocks that also appear somewhere in a."""
    sa = {sha1(a[i:i + block]) for i in range(0, len(a), block)}
    blocks = [sha1(b[i:i + block]) for i in range(0, len(b), block)]
    return sum(h in sa for h in blocks) / len(blocks) if blocks else 1.0


def word_match(a, b):
    """Share of aligned 32-bit words equal at the same offset."""
    n = min(len(a), len(b)) // 4
    if n == 0:
        return 0.0
    wa = struct.unpack_from("<%dI" % n, a)
    wb = struct.unpack_from("<%dI" % n, b)
    return sum(x == y for x, y in zip(wa, wb)) / max(len(a), len(b)) * 4


def cmd_ls(args):
    d = Disc(args.disc)
    print("# %s  volume=%s  layout=%s" % (os.path.basename(args.disc), d.volume_id, d.layout[0]))
    for t in d.tracks:
        print("# track %02d %-10s %s" % t)
    print("# boot: %s" % d.boot())
    for name in sorted(d.files):
        lba, size = d.files[name]
        digest = sha1(d.file(name)) if args.hash else ""
        print("%8d %10d  %-40s %s" % (lba, size, name, digest))


def cmd_extract(args):
    d = Disc(args.disc)
    os.makedirs(args.out, exist_ok=True)
    for name in args.files:
        dest = os.path.join(args.out, d._key(name).replace("/", os.sep))
        os.makedirs(os.path.dirname(dest) or ".", exist_ok=True)
        with open(dest, "wb") as fh:
            fh.write(d.file(name))
        print(dest)


def cmd_compare(args):
    a, b = Disc(args.a), Disc(args.b)
    print("# A %s  volume=%s  tracks=%d  boot=%s" % (os.path.basename(args.a), a.volume_id, len(a.tracks), a.boot()))
    print("# B %s  volume=%s  tracks=%d  boot=%s" % (os.path.basename(args.b), b.volume_id, len(b.tracks), b.boot()))

    # Region builds rename the boot executable; pair the two by role.
    pairs = {}
    ba, bb = a.boot(), b.boot()
    if ba and bb:
        pairs[a._key(ba)] = b._key(bb)
    upper_b = {k.upper(): k for k in b.files}
    for k in a.files:
        if k not in pairs and k.upper() in upper_b:
            pairs[k] = upper_b[k.upper()]

    counts = {"same": 0, "differs": 0, "only A": 0, "only B": 0}
    bytes_same = bytes_total = 0
    rows = []
    for k in sorted(a.files):
        if k not in pairs:
            counts["only A"] += 1
            rows.append(("only A", k, a.files[k][1], None, None, None))
            continue
        da, db = a.file(k), b.file(pairs[k])
        bytes_total += max(len(da), len(db))
        if da == db:
            counts["same"] += 1
            bytes_same += len(da)
            if args.all:
                rows.append(("same", k, len(da), len(db), 1.0, 1.0))
            continue
        counts["differs"] += 1
        rows.append(("differs", k if pairs[k] == k else "%s ~ %s" % (k, pairs[k]),
                     len(da), len(db), word_match(da, db), block_overlap(da, db)))
    paired_b = set(pairs.values())
    for k in sorted(b.files):
        if k not in paired_b:
            counts["only B"] += 1
            rows.append(("only B", k, None, b.files[k][1], None, None))

    print()
    print("%-8s %-44s %10s %10s %7s %7s" % ("status", "file", "A bytes", "B bytes", "words", "blocks"))
    for st, name, sa, sb, wm, bo in rows:
        fmt = lambda v: "" if v is None else str(v)
        pct = lambda v: "" if v is None else "%6.1f%%" % (v * 100)
        print("%-8s %-44s %10s %10s %7s %7s" % (st, name, fmt(sa), fmt(sb), pct(wm), pct(bo)))
    print()
    print("# files: %s" % ", ".join("%s %d" % kv for kv in counts.items()))
    if bytes_total:
        print("# paired bytes identical: %.1f%%" % (100.0 * bytes_same / bytes_total))
    if ba and bb:
        ha, hb = exe_header(a.file(ba)), exe_header(b.file(bb))
        for tag, h in (("A", ha), ("B", hb)):
            if h:
                print("# %s exe: entry=0x%08X load=0x%08X text=0x%X gp=0x%08X  %s"
                      % (tag, h["entry"], h["load"], h["text_size"], h["gp"], h["region"]))
    print("# words = aligned 32-bit words equal at the same offset; "
          "blocks = share of B's 2 KB blocks found anywhere in A")


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("ls", help="list the files of a disc")
    s.add_argument("disc")
    s.add_argument("--hash", action="store_true", help="add each file's SHA-1")
    s.set_defaults(fn=cmd_ls)
    s = sub.add_parser("compare", help="compare the files of two discs")
    s.add_argument("a")
    s.add_argument("b")
    s.add_argument("--all", action="store_true", help="list identical files too")
    s.set_defaults(fn=cmd_compare)
    s = sub.add_parser("extract", help="copy files off a disc")
    s.add_argument("disc")
    s.add_argument("files", nargs="+")
    s.add_argument("--out", required=True)
    s.set_defaults(fn=cmd_extract)
    args = p.parse_args()
    args.fn(args)


if __name__ == "__main__":
    sys.exit(main())

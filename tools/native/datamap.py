#!/usr/bin/env python3
"""Measure the data that is still assembly, and all BSS: the data map.

    python3 tools/native/datamap.py [--version us|jp]
    python3 tools/native/datamap.py --version us --list sm [--to FILE]
    python3 tools/native/datamap.py --write
    python3 tools/native/datamap.py --check

Run `make` and `make VERSION=jp` first: the tool compares the two discs. It
reads the ELF files, the link maps and the linked objects. It also reads the
declarations in src/ with clang, in WSL or Linux. It changes no source file.
docs/data-map.md explains each table.

The usual run prints the tables, and it writes no list. --list prints one row
for each object of one image, with tabs between the fields. The kind column
tells what the content is, so keep that list in build/. --write writes the
tracked table config/data-map.txt. That table has no column from the content.

If something is missing, the tool prints SKIPPED and the reason.
"""
import argparse
import bisect
import collections
import concurrent.futures
import os
import re
import shutil
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import spike  # noqa: E402

ROOT = spike.ROOT
IMAGES = ("exe",) + spike.JOBS
RAM = spike.RAM
TABLE = os.path.join("config", "data-map.txt")
# LIBPRESS, the library code in JOB/DM.X (docs/sdk.md): (address, size).
PRESS = {
    "us": ((0x800A8B1C, 0x690), (0x800A91AC, 0x3A0)),  # US disc
    "jp": ((0x800A6C7C, 0x690), (0x800A730C, 0x3A0)),  # JP disc
}
R_32, R_26, R_HI16, R_LO16 = 2, 4, 5, 6
SPACE = 0x0FA0      # the glyph code of a space (docs/text.md)


class Missing(Exception):
    """A file that the tool needs is not there."""


def s16(value):
    return ((value & 0xFFFF) ^ 0x8000) - 0x8000


# ----------------------------------------------------------- the built files

class Elf:
    """Sections, symbols and REL relocations of a 32-bit little-endian ELF."""

    def __init__(self, path):
        try:
            with open(path, "rb") as f:
                data = f.read()
        except FileNotFoundError:
            raise Missing(f"{path} is missing. Run `make` first.") from None
        if data[:6] != b"\x7fELF\x01\x01":
            raise Missing(f"{path} is not a 32-bit little-endian ELF.")
        shoff, = struct.unpack_from("<I", data, 32)
        width, num, names = struct.unpack_from("<HHH", data, 46)
        self.heads = [struct.unpack_from("<10I", data, shoff + i * width) for i in range(num)]

        def text(table, off):
            start = self.heads[table][4] + off
            return data[start:data.index(b"\0", start)].decode("latin-1")

        self.names = [text(names, h[0]) for h in self.heads]
        self.data = [b"" if h[1] == 8 else data[h[4]:h[4] + h[5]] for h in self.heads]
        self.syms, self.relocs = [], {}     # (name, value, bind, type, section)
        for h in self.heads:
            if h[1] == 2:
                for off in range(h[4], h[4] + h[5], 16):
                    n, value, _size, info, _o, shndx = struct.unpack_from("<IIIBBH", data, off)
                    self.syms.append((text(h[6], n), value, info >> 4, info & 15, shndx))
            elif h[1] == 9:
                self.relocs[h[7]] = [(o, i & 255, i >> 8) for o, i in
                                     struct.iter_unpack("<II", data[h[4]:h[4] + h[5]])]

    def word(self, addr):
        for h, d in zip(self.heads, self.data):
            if h[2] & 2 and h[3] <= addr and addr + 4 <= h[3] + len(d):
                return struct.unpack_from("<I", d, addr - h[3])[0]
        return None

    def bytes(self, lo, hi):
        for h, d in zip(self.heads, self.data):
            if h[2] & 2 and h[3] <= lo and hi <= h[3] + len(d):
                return d[lo - h[3]:hi - h[3]]
        return None


class Obj:
    """One data object: the bytes from one label to the next."""

    def __init__(self, image, sect, addr, end, name, origin):
        self.image, self.sect, self.addr, self.end = image, sect, addr, end
        self.name, self.origin = name, origin       # origin: asm or c
        self.size = end - addr
        self.code = collections.Counter()   # "library"/"game" -> references
        self.users = set()                  # the objects (files) that refer to it
        self.from_data = set()              # objects whose words point to it
        self.reach = 0                      # the last byte that code names, + 1
        self.words = {}                     # offset -> target address
        self.hidden = {}                    # offset -> value, a possible address
        self.verdict = {}                   # offset -> what the twin tells about it
        self.addrs = {}                     # words, and hidden words that are addresses
        self.library_place = False
        self.decls = []                     # (kind, path, line, name)
        self.owner = self.owner_by = None
        self.twin = self.twin_by = None
        self.inside = None                  # the declared object that holds it
        self.names = {name}


class Program:
    """One image of one disc, from its link map and its ELF."""

    def __init__(self, tree, version, name, exe=None):
        self.name, self.version, self.exe = name, version, exe
        config = spike.Image(tree, version, None if name == "exe" else name)
        stem = spike.EXE[version] if name == "exe" else "job_" + name
        base = os.path.join(tree, "build", version, stem)
        self.elf = Elf(base + ".elf")
        try:
            with open(base + ".map", encoding="utf-8", errors="replace") as f:
                text = f.read()
        except FileNotFoundError:
            raise Missing(f"{base}.map is missing. Run `make` first.") from None
        self.parts = [(s, int(a, 16) & 0xFFFFFFFF, int(n, 16), o) for s, a, n, o in re.findall(
            r"(?m)^ (\.\w+)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s+(\S+\.o)$", text) if int(n, 16)]
        # The exe asm also has labels past the end of its BSS: they are in the
        # memory of the overlays. The config has the true end.
        self.parts = [(s, a, min(n, config.end - a), o) for s, a, n, o in self.parts
                      if RAM[0] <= a < config.end]
        self.address = dict(exe.address) if exe else {}
        self.funcs = {}
        labels = {}
        # The BSS that a C file defines (src/main/bss*.c). The compiler gives
        # its symbols no type, so the place tells that they are objects.
        cbss = [(a, a + n) for s, a, n, o in self.parts if s == ".bss" and "/src/" in o]
        for sym, value, bind, kind, shndx in self.elf.syms:
            if not bind or not shndx or not sym or sym.endswith(".NON_MATCHING"):
                continue
            self.address[sym] = value
            if kind == 2:
                self.funcs[value] = sym
            elif shndx < 0xFF00 and (kind == 1 or kind == 0 and any(
                    a <= value < b for a, b in cbss)):
                old = labels.get(value)
                if old is None or auto(old):
                    labels[value] = sym
        self.lib = PRESS[version] if name == "dm" else ()
        if name == "exe":
            lo, hi = spike.SDK[version]
            self.lib = ((lo, hi - lo),)
        self.objs, self.crodata = [], []
        for sect, addr, size, path in self.parts:
            if sect not in (".rodata", ".data", ".bss"):
                continue
            origin = "asm"
            if "/src/" in path:
                self.crodata.append((sect, addr, size, path))
                if sect != ".bss":
                    continue
                origin = "c"
            starts = sorted(a for a in labels if addr <= a < addr + size)
            if not starts or starts[0] != addr:
                starts.insert(0, addr)
            for a, b in zip(starts, starts[1:] + [addr + size]):
                self.objs.append(Obj(name, sect, a, b, labels.get(a, f"D_{a:08X}"), origin))
        self.objs.sort(key=lambda o: o.addr)
        self.starts = [o.addr for o in self.objs]
        self.lo = min(p[1] for p in self.parts)
        self.hi = max(p[1] + p[2] for p in self.parts)
        self.text = [(a, a + n) for s, a, n, _o in self.parts if s == ".text"]

    def find(self, addr):
        """The object of the map that holds an address of this image, or None."""
        i = bisect.bisect_right(self.starts, addr) - 1
        return self.objs[i] if i >= 0 and addr < self.objs[i].end else None

    def library(self, addr):
        return any(a <= addr < a + n for a, n in self.lib)


def auto(name):
    return re.match(r"(?:D|func|jtbl|jpt)_[0-9A-F]{8}(?:_jp)?$", name) is not None


class Side:
    """All eight images of one disc."""

    def __init__(self, tree, version):
        self.tree, self.version = tree, version
        if not os.path.isdir(os.path.join(tree, "asm", version)):
            raise Missing(f"{os.path.join(tree, 'asm', version)} is missing. Run `make` first.")
        exe = Program(tree, version, "exe")
        self.programs = {"exe": exe}
        for job in spike.JOBS:
            self.programs[job] = Program(tree, version, job, exe)
        self.sites = {}         # (image, function address) -> [(offset, symbol address)]
        for p in self.programs.values():
            self.references(p)
        for p in self.programs.values():
            self.candidates(p)
        self.owners()

    def all(self):
        return [o for p in self.programs.values() for o in p.objs]

    def find(self, image, addr):
        """The object at an address, as code or data of one image sees it."""
        p = self.programs[image]
        return p.find(addr) or self.programs["exe"].find(addr)

    def references(self, p):
        """Read the relocations of each linked object of one image."""
        where = collections.defaultdict(dict)
        for sect, addr, _size, path in p.parts:
            where[path].setdefault(sect, addr)
        funcs = sorted(p.funcs)
        for path, place in where.items():
            elf = Elf(os.path.join(self.tree, path))
            for index, relocs in elf.relocs.items():
                sect = elf.names[index]
                if sect not in place:
                    continue
                data, high = elf.data[index], {}
                for off, kind, sym in relocs:
                    name, value, bind, stype, shndx = elf.syms[sym]
                    word, = struct.unpack_from("<I", data, off)
                    if stype == 3 or not bind:
                        home = elf.names[shndx]
                        if home not in place:
                            continue
                        base = place[home] + value
                    elif name in p.address:
                        base = p.address[name]
                    else:
                        continue
                    site = place[sect] + off
                    if kind == R_32 and sect in (".rodata", ".data"):
                        here = p.find(site)
                        target = (base + word) & 0xFFFFFFFF
                        if here:
                            here.words[site - here.addr] = target
                            there = self.find(p.name, target)
                            if there and there is not here:
                                there.from_data.add(here)
                        continue
                    if sect != ".text" or kind not in (R_HI16, R_LO16):
                        continue
                    if kind == R_HI16:
                        high[sym] = (word & 0xFFFF) << 16
                    target = base + high.get(sym, 0) + s16(word)
                    i = bisect.bisect_right(funcs, site) - 1
                    if i >= 0:
                        self.sites.setdefault((p.name, funcs[i]), []).append((site - funcs[i], base))
                    if kind == R_HI16:
                        continue
                    obj = self.find(p.name, base)
                    if obj:
                        obj.code["library" if p.library(site) else "game"] += 1
                        obj.users.add(path)
                        obj.reach = max(obj.reach, target + 1 - obj.addr)

    def candidates(self, p):
        """Words that splat left as numbers, with a value in the RAM range."""
        for o in p.objs:
            if o.sect == ".bss":
                continue
            for a in range((o.addr + 3) & ~3, o.end - 3, 4):
                v = p.elf.word(a)
                if a - o.addr not in o.words and v is not None and RAM[0] <= v < RAM[1]:
                    o.hidden[a - o.addr] = v

    def owners(self):
        for o in self.all():
            if o.code:
                o.owner = "both" if len(o.code) == 2 else next(iter(o.code))
                o.owner_by = "code"
        # An object that only data refers to has the owner of that data.
        again = True
        while again:
            again = False
            for o in self.all():
                got = {d.owner for d in o.from_data if d.owner}
                if o.owner is None and got:
                    o.owner = got.pop() if len(got) == 1 else "both"
                    o.owner_by = "data"
                    again = True
        for p in self.programs.values():
            for sect in (".rodata", ".data", ".bss"):
                rows = [o for o in p.objs if o.sect == sect]
                known = [i for i, o in enumerate(rows) if o.owner]
                for i, o in enumerate(rows):
                    if o.owner:
                        continue
                    k = bisect.bisect(known, i)
                    near = {rows[j].owner for j in known[max(0, k - 1):k + 1]} - {"both"}
                    o.owner = near.pop() if len(near) == 1 else (
                        "game" if p.name != "exe" else "unclear")
                    o.owner_by = "place"


# --------------------------------------------------- the content of an object

def target_class(side, image, addr):
    p, exe = side.programs[image], side.programs["exe"]
    for where, q in (("own", p), ("exe", exe)):
        if q.lo <= addr < q.hi:
            tag = "own" if image == "exe" else where
            if any(a <= addr < b for a, b in q.text):
                return f"{tag} function" if addr in q.funcs else f"{tag} code, not a function start"
            o = q.find(addr)
            if o is None:
                return f"{tag} data of a C file"
            return f"{tag} BSS" if o.sect == ".bss" else f"{tag} data"
    if addr >= exe.hi and addr < max(q.hi for q in side.programs.values()):
        return "overlay memory" if image == "exe" else "past the end of the overlay"
    return "outside every image"


POINTS = ("own function", "own data", "own BSS", "exe function", "exe data", "exe BSS",
          "overlay memory")


def kind_of(side, o):
    """(kind, confidence) from cheap evidence.

    The range of the JP glyph codes is wide, so a JP object takes the answer
    of its US twin when that is text."""
    kind = own_kind(side, o)
    if side.version == "jp" and o.twin and kind[0] not in TEXT + ("zero", "jump table") and not o.addrs:
        other = own_kind(side.other, o.twin)
        if other[0] in TEXT:
            return other[0], "medium"
    return kind


def own_kind(side, o):
    if o.sect == ".bss":
        return "bss", "high"
    data = side.programs[o.image].elf.bytes(o.addr, o.end)
    if data is None:
        return "not read", "low"
    if o.addrs:
        rest = [a for a in range(0, o.size - 3, 4) if a not in o.addrs and data[a:a + 4] != b"\0\0\0\0"]
        if o.name.startswith("jtbl_"):
            return "jump table", "high"
        if not rest:
            code = all("function" in target_class(side, o.image, t) for t in o.addrs.values())
            return ("function pointers" if code else "data pointers"), "high"
        return "struct with addresses", "high"
    if not any(data):
        return "zero", "high"
    text = data.rstrip(b"\0")
    if len(text) >= 4 and len(text) < len(data) and all(32 <= b < 127 or b in (9, 10, 13) for b in text):
        return "ascii", "high" if o.sect == ".rodata" else "medium"
    parts = [t for t in data.split(b"\0") if t]
    if o.sect == ".rodata" and len(parts) > 1 and max(map(len, parts)) >= 4 and all(
            32 <= b < 127 or b in (9, 10, 13) for t in parts for b in t):
        return "ascii", "medium"        # more than one string
    if len(text) >= 4 and len(text) < len(data) and o.sect == ".rodata" and any(b >= 0x81 for b in text):
        try:
            text.decode("shift_jis")
            return "shift-jis", "medium"
        except UnicodeDecodeError:
            pass
    if o.size >= 8 and o.addr % 2 == 0:
        w = struct.unpack(f"<{len(data) // 2}H", data[:len(data) & ~1])
        full = [x for x in w if x not in (0, SPACE)]
        if side.version == "us":
            good = sum(0x500 <= x < 0x600 for x in full)
        else:
            good = sum(0x021 <= x < 0x106 for x in full)
        if len(full) >= 4 and good == len(full):
            return "glyph text", "high" if side.version == "us" else "medium"
        if len(full) >= 8 and good * 10 >= len(full) * 7 and all(x < 0x600 for x in full):
            return "glyph text", "medium" if side.version == "us" else "low"
    if o.size <= 4:
        return "scalar", "medium"
    kinds = [spike.plain(d[0]) for d in o.decls]
    if any(spike.element(k)[0] == "r" for k in kinds):
        return "structs", "medium"
    return "numbers", "medium" if kinds else "low"


# -------------------------------------------------------------- the C's view

SHORT = {"char": "char", "signed char": "s8", "unsigned char": "u8", "short": "s16",
         "unsigned short": "u16", "int": "s32", "unsigned int": "u32", "long": "s32",
         "unsigned long": "u32", "long long": "s64", "unsigned long long": "u64"}


def show(kind, tag=None):
    """A type in one line, with no comma and no space at the ends."""
    tail = ""
    while kind[0] == "a":
        tail += f"[{'' if kind[1] is None else kind[1]}]"
        kind = kind[2]
    if kind[0] == "p":
        if kind[1][0] == "f":
            return "func*" + tail
        return show(kind[1], tag) + "*" + tail
    if kind[0] == "r":
        if kind[1] == "name":
            return f"struct {kind[2]}{tail}"
        size = spike.layout(kind, 4)[0]
        return f"{tag or 'struct'}{{0x{size:X}}}{tail}"
    if kind[0] == "f":
        return "func" + tail
    return SHORT.get(kind[1], kind[1]) + tail


def leaves(kind, span, base=0, out=None):
    """{(offset, size, sort)} of a type. An open array fills the span."""
    out = set() if out is None else out
    if len(out) > 20000:
        return out
    if kind[0] == "a":
        size = spike.layout(kind[2], 4)[0]
        count = kind[1] if kind[1] is not None else (span - base) // size if size else 0
        for i in range(min(count, 20000)):
            leaves(kind[2], span, base + i * size, out)
    elif kind[0] == "r" and kind[1] != "name":
        bits = 0
        for field, width in kind[2]:
            size, align = spike.layout(field, 4)
            if kind[1] == "union":
                leaves(field, span, base, out)
                continue
            if width is not None:
                unit = size * 8
                if width == 0 or bits // unit != (bits + width - 1) // unit:
                    bits = -(-bits // unit) * unit
                out.add((base + bits // unit * size, size, "bits"))
                bits += width
                continue
            at = -(-bits // (align * 8)) * align
            leaves(field, span, base + at, out)
            bits = (at + size) * 8
    else:
        size = spike.layout(kind, 4)[0]
        sort = "pointer" if kind[0] == "p" else SHORT.get(kind[1], kind[1]) if kind[0] == "b" else kind[0]
        out.add((base, size, sort))
    return out


def bounded(kind):
    return kind[0] != "a" or (kind[1] is not None)


def propose(o):
    """(state, kind, tag): the one type that holds all declarations.

    state: one (they agree), widest (the others are parts of it), unclear."""
    kinds = {}
    for kind, _path, _line, _name, tag in o.decls:
        kinds.setdefault(spike.plain(kind), tag)
    opened = {spike.open_bound(k) for k in kinds}
    best = max(kinds, key=lambda k: (bounded(k), spike.layout(k, 4)[0]))
    if len(opened) == 1:
        return "one", best, kinds[best]
    span = max([o.size] + [spike.layout(k, 4)[0] for k in kinds])
    parts = {k: leaves(k, span) for k in kinds}
    fits = [k for k in kinds if all(parts[j] <= parts[k] for j in kinds)]
    if fits:
        best = max(fits, key=lambda k: (k[0] == "r" or spike.element(k)[0] == "r", bounded(k)))
        return "widest", best, kinds[best]
    return "unclear", None, None


def read_types(side, out):
    """Put the declarations of src/ on the objects. Return the missing names."""
    if os.name == "nt":     # spike.py cannot read a Windows path in a type
        return "the type tables need WSL or Linux"
    if not shutil.which("clang"):
        return "the type tables need clang, and it is not installed"
    disc = spike.Disc(side.tree, side.version)
    folder = os.path.join(out, side.version)
    os.makedirs(folder, exist_ok=True)
    plain, noasm, _changed = spike.copy_tree(side.tree, folder)
    files = sorted(disc.by_file)
    flags = ["--target=mipsel-none-elf"] + spike.BASE + [
        "-Iinclude", f"-DVERSION_{side.version.upper()}", "-include", spike.SHIM,
        "-Wno-incompatible-pointer-types"]      # clang 22 makes it an error
    with concurrent.futures.ProcessPoolExecutor(max(1, (os.cpu_count() or 2) // 2)) as pool:
        trees = dict(pool.map(spike.read_tree, [(f, flags, noasm) for f in files], chunksize=4))
    failed = sorted(f for f, t in trees.items() if t is None)
    if failed:
        return f"clang cannot read {len(failed)} files, {failed[0]} is the first"
    side.names_inside = collections.defaultdict(set)
    for path, (decls, _facts, _named) in sorted(trees.items()):
        with open(os.path.join(plain, path), encoding="utf-8") as f:
            lines = f.read().split("\n")
        image = disc.by_file[path].name
        p = side.programs[image]
        for name, function, _defined, kind, line in decls:
            if function or name.startswith("native_"):
                continue
            addr = p.address.get(name)
            if addr is None:
                addr = disc.address(disc.by_file[path], name)
            o = addr is not None and side.find(image, addr)
            if not o:
                continue
            # A declaration in a shared header has a line of that header, not of
            # this file. Then the line has no such name, and there is no tag.
            text = lines[line - 1] if line and line <= len(lines) else ""
            m = re.search(r"([A-Za-z_]\w*)\s*[\s*(]\s*\**" + re.escape(name) + r"\b", text)
            tag = m.group(1) if m and m.group(1) not in ("struct", "extern", "volatile", "const") else None
            if addr == o.addr:
                o.decls.append((kind, path, line, name, tag))
                o.names.add(name)
            else:
                side.names_inside[o].add((addr, name))
    return None


def edges(o):
    """How sure the end of an object is, from its declarations."""
    if not o.decls:
        return "no declaration"
    sizes = [spike.layout(spike.plain(d[0]), 4)[0] for d in o.decls if bounded(spike.plain(d[0]))]
    if sizes:
        big = max(sizes)
        if big > o.size:
            return "runs over the next label"
        if o.size - big < 4:
            return "agrees"
        if len(sizes) == len(o.decls):
            return "shorter than the space"
    step = min(spike.layout(spike.plain(d[0])[2], 4)[0] or 1 for d in o.decls if not bounded(spike.plain(d[0])))
    return "open, and the space fits" if o.size % step < 4 and o.size >= step else "open, and the space does not fit"


EDGES = ("agrees", "open, and the space fits", "open, and the space does not fit",
         "shorter than the space", "runs over the next label", "no declaration")


def nest(side):
    """Find the objects that start inside another declared object."""
    for p in side.programs.values():
        head, end = None, 0
        for o in p.objs:
            if head is not None and o.addr < end:
                o.inside = head
            size = max([spike.layout(spike.plain(d[0]), 4)[0] for d in o.decls] or [0])
            if o.addr + size > max(end, o.end) and o.addr + size > end:
                head, end = o if o.addr >= end else head, o.addr + size


# --------------------------------------------------------------- US against JP

def same_bytes(us, jp, a, b):
    """True if two objects of one size agree in each word that is no address."""
    x = us.programs[a.image].elf.bytes(a.addr, a.end)
    y = jp.programs[b.image].elf.bytes(b.addr, b.end)
    if x is None or y is None or len(x) != len(y):
        return False
    if set(a.words) != set(b.words):
        return False
    x, y = bytearray(x), bytearray(y)
    for off in a.words:
        x[off:off + 4] = y[off:off + 4] = b"\0\0\0\0"
    return x == y


def twins(us, jp):
    taken = set()

    def link(a, b, how):
        if a is None or b is None or a.twin or b in taken or a.sect != b.sect or a.image != b.image:
            return False
        a.twin, b.twin, a.twin_by, b.twin_by = b, a, how, how
        taken.add(b)
        return True

    # 1. The JP region map and the C use the US name.
    for image in IMAGES:
        p, q = us.programs[image], jp.programs[image]
        for o in p.objs:
            for name in sorted(o.names):
                addr = q.address.get(name)
                if addr is None or auto(name) and name.split("_")[1] == f"{addr:08X}":
                    continue
                b = q.find(addr)
                if b and b.addr == addr and link(o, b, "name"):
                    break
    # 2. Paired functions of the same size, and paired objects with addresses.
    pairs = []
    with open(os.path.join(us.tree, "config", "pairs.txt"), encoding="utf-8") as f:
        for line in f:
            r = line.rstrip("\n").split("\t")
            if len(r) == 11 and r[2][:2] == r[3][:2] == "0x" and r[4] == r[5]:
                pairs.append((r[0].lower().replace("job/", "").replace(".x", ""), int(r[2], 16), int(r[3], 16)))
    again = True
    while again:
        again = False
        for image, a, b in pairs:
            x, y = us.sites.get((image, a), []), jp.sites.get((image, b), [])
            if [s[0] for s in x] != [s[0] for s in y]:
                continue
            for (_o, s), (_p, t) in zip(x, y):
                m, n = us.find(image, s), jp.find(image, t)
                if m and n and m.addr == s and n.addr == t:
                    again |= link(m, n, "code")
        for o in us.all():
            if o.twin and set(o.words) == set(o.twin.words):
                for off, t in o.words.items():
                    m, n = us.find(o.image, t), jp.find(o.image, o.twin.words[off])
                    if m and n and m.addr == t and n.addr == o.twin.words[off]:
                        again |= link(m, n, "address word")
    # 3. The same content, one time only on each disc.
    for image in IMAGES:
        p, q = us.programs[image], jp.programs[image]

        def table(prog):
            t = collections.defaultdict(list)
            for o in prog.objs:
                data = o.sect != ".bss" and prog.elf.bytes(o.addr, o.end)
                if data and o.size >= 8 and any(data) and not o.words:
                    t[data].append(o)
            return t
        x, y = table(p), table(q)
        for data, rows in x.items():
            if len(rows) == 1 == len(y.get(data, ())):
                link(rows[0], y[data][0], "content")
        # 4. The same number of labels, with the same sizes, between two pairs.
        order = {id(o): i for i, o in enumerate(q.objs)}
        i, objs = 0, p.objs
        while i < len(objs):
            if objs[i].twin:
                i += 1
                continue
            j = i
            while j < len(objs) and not objs[j].twin:
                j += 1
            if i and j < len(objs):
                lo, hi = order[id(objs[i - 1].twin)], order[id(objs[j].twin)]
                mid = q.objs[lo + 1:hi]
                if len(mid) == j - i and [o.size for o in mid] == [o.size for o in objs[i:j]]:
                    for a, b in zip(objs[i:j], mid):
                        link(a, b, "order")
            i = j


HOW = ("name", "code", "address word", "content", "order")


def judge(us, jp):
    """Use the twin to tell if a plain number is an address.

    The two discs have other addresses for the same thing. So a word with the
    same value on both discs does not point to a thing that moved."""
    found = {}
    for side, other in ((us, jp), (jp, us)):
        exe, exe2 = side.programs["exe"], other.programs["exe"]
        for o in side.all():
            p, q = side.programs[o.image], other.programs[o.image]
            t = o.twin
            for off, v in o.hidden.items():
                w = q.elf.word(t.addr + off) if t and t.sect != ".bss" else None
                m, n = side.find(o.image, v), w is not None and other.find(o.image, w)
                if w == v:
                    how = VERDICTS[2]
                elif w is not None and off in t.words:
                    how = VERDICTS[0]
                elif w is None or t.size != o.size:
                    how = VERDICTS[4]
                elif m and n and m.twin is n and v - m.addr == w - n.addr:
                    how = VERDICTS[0]
                elif loaded(p, v) and loaded(q, w) or loaded(exe, v) and loaded(exe2, w):
                    how = VERDICTS[1]
                else:
                    how = VERDICTS[3]
                o.verdict[off] = how
            found[o] = {off: v for off, v in o.hidden.items() if o.verdict[off] in VERDICTS[:2]}
            o.addrs = {**o.words, **found[o]}
            o.false = {off for off, v in o.words.items()
                       if t and t.words.get(off) == v and v >= exe.lo}


def loaded(p, addr):
    """True if the address is in the file of the image, not in its BSS."""
    return any(a <= addr < a + n for s, a, n, _o in p.parts if s != ".bss")


VERDICTS = ("Address: it points to the twin object", "Address: each disc points into its own image",
            "Fixed address, the same on both discs", "Number", "Not decided")


# ------------------------------------------------------------------ the output

def is_library(o):
    return o.owner == "library" or o.library_place


def places(us, jp):
    """Find the library objects that game code also uses, or that only it uses.

    On US the library data is one run in each section of the exe. On JP the
    BSS of the library and of the game are mixed, so JP takes the US answer."""
    for side in (us, jp):
        side.runs = {}
        for sect in (".rodata", ".data", ".bss"):
            rows = [o for o in side.programs["exe"].objs if o.sect == sect]
            runs = []
            for o in rows:
                if o.owner == "both":
                    continue
                if runs and runs[-1][0] == o.owner:
                    runs[-1][1].append(o)
                else:
                    runs.append((o.owner, [o]))
            side.runs[sect] = runs
            if side is jp:
                continue
            for a, b, c in zip(runs, runs[1:], runs[2:]):
                if a[0] == c[0] == "library" and len(b[1]) == 1 and min(len(a[1]), len(c[1])) > 50:
                    b[1][0].library_place = True
            big = [r[1] for r in runs if r[0] == "library" and len(r[1]) > 50]
            for o in rows:
                if o.owner == "both" and big and big[0][0].addr <= o.addr < big[-1][-1].end:
                    o.library_place = True
    for o in jp.all():
        if o.image == "exe" and o.twin and (o.owner == "both" or o.owner_by == "place" or o.twin.library_place):
            o.library_place = is_library(o.twin)
            if o.owner_by == "place":
                o.owner = "library" if o.library_place else "game"
        elif o.image == "exe" and o.owner_by == "place" and o.sect == ".bss":
            o.owner = o.inside.owner if o.inside else "unclear"


def total(rows):
    rows = list(rows)
    return f"{len(rows):,} / {sum(o.size for o in rows):,}"


def report(side, clang):
    v = side.version.upper()
    games = {n: [o for o in p.objs if not is_library(o)] for n, p in side.programs.items()}

    def by_image(title, heads, tests, pool=None):
        rows = []
        sums = [[] for _ in tests]
        for n, p in side.programs.items():
            src = p.objs if pool is None else pool[n]
            got = [[o for o in src if t(o)] for t in tests]
            for s, g in zip(sums, got):
                s += g
            rows.append([n] + [total(g) for g in got])
        rows.append(["total"] + [total(s) for s in sums])
        spike.table(f"{title} ({v})", ["Image"] + list(heads), rows)

    print(f"\n# Data map of the {v} disc\n\nA cell is `objects / bytes`.")
    sects = (".rodata", ".data", ".bss")
    by_image("Asm data objects", sects, [lambda o, s=s: o.sect == s for s in sects])
    rows = []
    for n, p in side.programs.items():
        rows.append((n, len(p.crodata), f"{sum(c[2] for c in p.crodata):,}"))
    spike.table(f"Data that C files make now ({v})", ("Image", "Files", "Bytes"), rows)
    by_image("Owner", ("Library", "Game", "Both", "Unclear"),
             [lambda o, w=w: o.owner == w for w in ("library", "game", "both", "unclear")])
    by_image("Owner, by evidence", ("Code", "Data that points to it", "Place"),
             [lambda o, w=w: o.owner_by == w for w in ("code", "data", "place")])
    for s in sects:
        runs = side.runs[s]
        print(f"\nThe exe {s} has {len(runs)} runs of one owner. The longest: " + "; ".join(
            f"{w} 0x{r[0].addr:08X}-0x{r[-1].end:08X} ({len(r)})" for w, r in runs
            if len(runs) < 8 or len(r) > 15) + ".")
    by_image("Library data by section", sects,
             [lambda o, s=s: o.sect == s and is_library(o) for s in sects])
    both = [o for o in side.all() if o.owner == "both" and o.owner_by == "code" or o.library_place]
    print("\nObjects that library code and game code use, or that are between library objects: " + ", ".join(
        f"`{o.name}`" + ("" if o.library_place else " (game)") for o in both) + ".")

    full = {n: [o for o in g if o.sect != ".bss"] for n, g in games.items()}
    print("\nThe tables from here have the game objects only. \"Initialized\" is .rodata and .data.")
    by_image("Address words, game, initialized", ("No address word", "With address words", "With a fixed address"),
             [lambda o: not o.addrs, lambda o: o.addrs, lambda o: VERDICTS[2] in o.verdict.values()], full)
    by_image("Objects with address words, by the type in C", ("A pointer", "No pointer", "No C declaration"),
             [lambda o: o.addrs and any(spike.has_pointer(d[0]) for d in o.decls),
              lambda o: o.addrs and o.decls and not any(spike.has_pointer(d[0]) for d in o.decls),
              lambda o: o.addrs and not o.decls], full)
    by_image("Content, game, initialized", ("All bytes zero", "Text", "Other content"),
             [lambda o: kind_of(side, o)[0] == "zero", lambda o: kind_of(side, o)[0] in TEXT,
              lambda o: kind_of(side, o)[0] not in TEXT + ("zero",)], full)
    rows, sums = [], collections.Counter()
    for n in IMAGES:
        c = collections.Counter(target_class(side, n, t) for o in full[n] for t in o.addrs.values())
        sums.update(c)
        odd = {k: x for k, x in c.items() if k not in POINTS}
        rows.append([n, sum(c.values())] + [c[k] for k in POINTS] + [
            "; ".join(f"{k} {x}" for k, x in sorted(odd.items())) or 0])
    rows.append(["total", sum(sums.values())] + [sums[k] for k in POINTS] +
                [sum(x for k, x in sums.items() if k not in POINTS)])
    print("\nThe address words: those that splat writes as a symbol "
          f"({sum(len(o.words) for g in full.values() for o in g)} here, {sum(len(o.words) for o in side.all())} "
          "with the library), and those that the twin confirms.")
    spike.table(f"What the address words point to ({v})", ["Image", "Words"] + list(POINTS) + ["Other"], rows)
    inner = collections.defaultdict(set)
    for g in full.values():
        for o in g:
            for t in o.addrs.values():
                m = side.find(o.image, t)
                if m and m.addr != t:
                    inner[m].add(t)
    print(f"\nPlaces inside an object, with no label, that an address word points to: "
          f"{sum(map(len, inner.values()))}, in " + ", ".join(
              f"`{m.name}` ({m.image}, {len(x)})" for m, x in inner.items()) + ".")
    rows, sums = [], collections.Counter()
    for n in IMAGES:
        c = collections.Counter(w for o in full[n] for w in o.verdict.values())
        sums.update(c)
        rows.append([n] + [c[k] for k in VERDICTS])
    rows.append(["total"] + [sums[k] for k in VERDICTS])
    spike.table(f"Plain numbers in the RAM range ({v})", ["Image"] + list(VERDICTS), rows)
    bad = [f"`{o.name}`+0x{off:X}" for g in full.values() for o in g for off in sorted(o.false)]
    print(f"\nWords that splat writes as an address, with the same value on both discs: "
          f"{len(bad)}. {', '.join(bad[:12])}")
    hard = collections.defaultdict(list)
    for o in side.all():
        for a in range((o.addr + 3) & ~3, o.end - 3 if o.sect != ".bss" else 0, 4):
            if spike.HARDWARE[0] <= (side.programs[o.image].elf.word(a) or 0) < spike.HARDWARE[1]:
                hard[o.image, "library" if is_library(o) else "game"].append(o)
    print("Words with a hardware register address: " + "; ".join(
        f"{k[0]} {k[1]} {len(x)} in {len(set(x))} objects" for k, x in hard.items()) + ".")

    kinds = collections.defaultdict(lambda: collections.defaultdict(list))
    for n in IMAGES:
        for o in full[n]:
            k = kind_of(side, o)
            kinds[k][n].append(o)
    rows = [[k[0], k[1]] + [total(kinds[k][n]) if kinds[k][n] else 0 for n in IMAGES] +
            [total(o for n in IMAGES for o in kinds[k][n])] for k in sorted(kinds)]
    spike.table(f"Kind, game, initialized ({v})", ("Kind", "Confidence") + IMAGES + ("total",), rows)

    if clang:
        print(f"\nSKIPPED: {clang}.")
        return
    by_image("Declarations in C, game, initialized",
             ("One type", "Widest type holds the others", "Unclear", "No C declaration"),
             [lambda o, s=s: bool(o.decls) and propose(o)[0] == s for s in ("one", "widest", "unclear")] +
             [lambda o: not o.decls], full)
    bss = {n: [o for o in g if o.sect == ".bss"] for n, g in games.items()}
    by_image("Declarations in C, game, BSS",
             ("One type", "Widest type holds the others", "Unclear", "No C declaration"),
             [lambda o, s=s: bool(o.decls) and propose(o)[0] == s for s in ("one", "widest", "unclear")] +
             [lambda o: not o.decls], bss)
    by_image("Objects with no C declaration, game, initialized",
             ("Code refers to it", "Only data refers to it", "Nothing refers to it", "Inside another declared object"),
             [lambda o: not o.decls and o.code, lambda o: not o.decls and not o.code and o.from_data,
              lambda o: not o.decls and not o.code and not o.from_data,
              lambda o: not o.decls and o.inside], full)
    by_image("Shared by two or more files", ("Shared", "Exact agreement", "Not in exact agreement"),
             [lambda o: len({d[1] for d in o.decls}) > 1,
              lambda o: len({d[1] for d in o.decls}) > 1 and not disagree(o),
              lambda o: len({d[1] for d in o.decls}) > 1 and disagree(o)], games)
    by_image("End of the object, game, initialized", EDGES, [lambda o, e=e: edges(o) == e for e in EDGES], full)
    by_image("End of the object, game, BSS", EDGES, [lambda o, e=e: edges(o) == e for e in EDGES], bss)
    by_image("Overlap, game", ("Starts inside another declared object", "Code names an address past its end",
                               "C name inside it, with no label"),
             [lambda o: o.inside, lambda o: o.reach > o.size, lambda o: o in side.names_inside], games)
    rows = []
    for n in IMAGES + ("total",):
        g = [o for m in (IMAGES if n == "total" else (n,)) for o in full[m] if not o.inside]
        got = collections.defaultdict(list)
        for o in g:
            got[work(side, o)].append(o)
        rows.append([n, total(g)] + [total(got[w]) for w in WORK])
    spike.table(f"The work, game, initialized, without the inner objects ({v})",
                ("Image", "Definitions") + WORK, rows)


TEXT = ("ascii", "glyph text", "shift-jis")
WORK = ("All zero", "Plain", "Text with no declaration", "Address words", "Type not decided",
        "End not sure", "Two or more of these")


def work(side, o):
    """The one class of work of an object."""
    kind = kind_of(side, o)[0]
    if kind == "zero":
        return WORK[0]
    flags = []
    if o.addrs:
        flags.append(WORK[3])
    if o.decls and propose(o)[0] == "unclear" or not o.decls and kind not in TEXT:
        flags.append(WORK[4])
    if o.decls and not sure(o):
        flags.append(WORK[5])
    if len(flags) > 1:
        return WORK[6]
    return flags[0] if flags else WORK[1] if o.decls else WORK[2]


def disagree(o):
    return bool(spike.data_conflicts({spike.plain(d[0]) for d in o.decls}))


def sure(o):
    return edges(o) in ("agrees", "open, and the space fits")


def report_twins(us, jp):
    rows = []
    for n in IMAGES + ("total",):
        a = [o for m in (IMAGES if n == "total" else (n,)) for o in us.programs[m].objs if not is_library(o)]
        b = [o for m in (IMAGES if n == "total" else (n,)) for o in jp.programs[m].objs if not is_library(o)]
        t = [o for o in a if o.twin]
        rows.append([n, len(a), sum(o.twin.size == o.size for o in t), sum(o.twin.size != o.size for o in t),
                     len(a) - len(t), sum(o.twin is None for o in b)] +
                    [sum(o.twin_by == h for o in t) for h in HOW] +
                    [sum(o.sect != ".bss" and same_bytes(us, jp, o, o.twin) for o in t)])
    spike.table("US against JP, game objects", ["Image", "US objects", "Twin, same size", "Twin, other size",
                "US with no twin", "JP with no twin"] + ["by " + h for h in HOW] + ["Same content"], rows)


def names_of(o):
    kind, tag = None, None
    state = "none"
    if o.decls:
        state, kind, tag = propose(o)
    return state, show(kind, tag) if kind else "-"


def listing(side, image, f):
    f.write("address\tsize\tsection\towner\tby\ttype\ttype_state\tend\tinside\taddress_words\t"
            "fixed_addresses\tkind\tconfidence\ttwin\ttwin_size\tname\n")
    for o in side.programs[image].objs:
        kind, sure_ = kind_of(side, o)
        state, text = names_of(o)
        fixed = sum(w == VERDICTS[2] for w in o.verdict.values())
        f.write("\t".join(map(str, (
            f"0x{o.addr:08X}", f"0x{o.size:X}", o.sect, "library" if is_library(o) else o.owner, o.owner_by, text, state, edges(o),
            o.inside.name if o.inside else "-", len(o.addrs), fixed, kind, sure_,
            f"0x{o.twin.addr:08X}" if o.twin else "-", f"0x{o.twin.size:X}" if o.twin else "-",
            o.name))) + "\n")


HEAD = """# The data objects of Dragon Seeds that are still assembly, and all BSS objects.
# tools/native/datamap.py writes this file. Do not edit it by hand.
#
#   python3 tools/native/datamap.py --check   compares it with the two builds
#   python3 tools/native/datamap.py --write   writes it again
#
# It has no content of the game: docs/data-map.md, "The tracked table".
# us_ columns: the US disc, SLUS_007.34 and its JOB/*.X.
# jp_ columns: the JP disc, SLPS_015.14 and its JOB/*.X.
# Sizes are in bytes, from one label to the next. `-` is an empty field.
# A BSS object that a C file defines (src/main/bss*.c) has a row too. Its
# size is from its symbol to the next symbol.
# A tab divides the fields. refs is the number of address words.
# type is the type that the US C gives (the JP C, for a JP object with no twin).
# state: one, widest, unclear or none.
"""
COLUMNS = ("image", "section", "owner", "us_addr", "jp_addr", "us_size", "jp_size", "us_refs", "jp_refs",
           "state", "type", "inside", "us_name", "jp_name")


def tracked(us, jp):
    lines = [HEAD + "\t".join(COLUMNS)]
    for image in IMAGES:
        rows = [(o, o.twin) for o in us.programs[image].objs]
        rows += [(None, o) for o in jp.programs[image].objs if not o.twin]
        for a, b in rows:
            o = a or b
            state, text = names_of(o)
            lines.append("\t".join((
                image, o.sect, "library" if is_library(o) else o.owner,
                f"0x{a.addr:08X}" if a else "-", f"0x{b.addr:08X}" if b else "-",
                f"0x{a.size:X}" if a else "-", f"0x{b.size:X}" if b else "-",
                str(len(a.addrs)) if a else "-", str(len(b.addrs)) if b else "-",
                state, text, o.inside.name if o.inside else "-", a.name if a else "-", b.name if b else "-")))
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", choices=("us", "jp"), help="print the tables of one disc only")
    ap.add_argument("--list", choices=IMAGES, metavar="IMAGE",
                    help="print the object table of one image: " + ", ".join(IMAGES))
    ap.add_argument("--to", metavar="FILE", help="write the --list table to a file in build/")
    ap.add_argument("--check", action="store_true", help=f"compare {TABLE} with the two builds")
    ap.add_argument("--write", action="store_true", help=f"write {TABLE} again")
    ap.add_argument("--tree", default=ROOT, help="read another copy of the repo and its build")
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "native-data", "datamap"),
                    help="folder for the copies of the C (default: %(default)s)")
    args = ap.parse_args()
    if args.to and os.path.relpath(os.path.abspath(args.to), ROOT).replace(os.sep, "/").split("/")[0] != "build":
        ap.error("--to must be a file in build/, because the list tells about the content")
    try:
        us, jp = Side(args.tree, "us"), Side(args.tree, "jp")
    except Missing as e:
        print(f"SKIPPED: {e}")
        return 0 if not (args.check or args.write) else 2
    clang = {s.version: read_types(s, args.out) for s in (us, jp)}
    for s in (us, jp):
        if clang[s.version] is None:
            nest(s)
    us.other, jp.other = jp, us
    twins(us, jp)
    places(us, jp)
    judge(us, jp)
    if args.check or args.write:
        if any(clang.values()):
            print(f"SKIPPED: {clang['us'] or clang['jp']}.")
            return 2
        text, path = tracked(us, jp), os.path.join(ROOT, TABLE)
        if args.write:
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
            print(f"wrote {TABLE}")
            return 0
        try:
            with open(path, encoding="utf-8") as f:
                same = f.read() == text
        except FileNotFoundError:
            same = False
        print(f"{TABLE}: " + ("ok" if same else "it does not agree with the builds. Use --write."))
        return 0 if same else 1
    if args.list:
        side = jp if args.version == "jp" else us
        if clang[side.version]:
            print(f"The type columns are empty: {clang[side.version]}.", file=sys.stderr)
        if args.to:
            with open(args.to, "w", encoding="utf-8", newline="\n") as f:
                listing(side, args.list, f)
        else:
            listing(side, args.list, sys.stdout)
        return 0
    for s in (us, jp):
        if args.version in (None, s.version):
            report(s, clang[s.version])
    report_twins(us, jp)
    return 0


if __name__ == "__main__":
    sys.exit(main())

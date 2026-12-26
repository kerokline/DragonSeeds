#!/usr/bin/env python3
"""Resolve the relocations of a compiled C file, and compare with retail.

    python3 tools/match/reloc.py FILE.c [--func NAME] [--addr ADDR] [-q]
                                 [--rodata ADDR] [--all] [--aligned]
                                 [--version us|jp] [--image NAME]
                                 [--cc1-flags="..."] [--as-file src/...]

Run it in WSL or Linux from the repo root, after `make`. `try.py` masks the
relocated fields. This tool fills them in, as the linker does, and compares
each word with the retail word. Thus it finds a wrong symbol, a wrong
addend and a wrong jump table entry. Use it when `try.py` prints 0.

The tool gets the address of a symbol from these places, in this order:

  1. the object itself
  2. the symbol files that the splat config of the image names
  3. the linked ELF of the image
  4. the linked ELF of the exe

Each row: the place (.text or .rodata) and its offset, the retail address,
the relocation type, our symbol and addend, our address, the retail
address and its name. For HI16 and LO16, the address is the full address
of the pair. The count is the number of words that differ, plus one for
each section that the tool cannot check. The exit status is 0 only when
the count is 0.

  -q             print only the count
  --func NAME    compare only the .text of this function
  --addr ADDR    the retail address of --func, when the ELF has no such name
  --rodata ADDR  the retail address of the .rodata of the object
  --all          print all relocations, not only the rows that differ
  --aligned      align each function with the retail function first

The tool compares .rodata too. It gets the retail position from the link
map, if the function is in a C file of the build. If not, it calculates the
position from the retail code that uses the .rodata, and tells you. If it
cannot find the position, it tells you, and the count is not 0.

The length of each function must be the same as in retail. If it is not,
the tool stops with an error. With --aligned it does not stop: it aligns the
two on the opcodes and constants, and compares the rows that both sides
have. A jump or a branch to a shifted row is correct if the two rows are a
pair. Each word that only one side has counts as one that differs, so the
count is never 0 for a function with another length. The alignment can pair
two rows that look the same, so check a wrong symbol by hand.

The tool prints a warning if the object needs a symbol that the last link of
the image does not have: `make` can fail, also when the count is 0.
"""
import argparse
import bisect
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import align  # noqa: E402
import common as c  # noqa: E402

SHF_ALLOC = 2
SHN_ABS, SHN_COMMON = 0xFFF1, 0xFFF2
R_TYPES = {2: 'R_MIPS_32', 4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16'}
FIELD = {2: 0xFFFFFFFF, 4: 0x03FFFFFF, 5: 0xFFFF, 6: 0xFFFF}
# Sections that the linker script discards, or that hold no game data.
IGNORED = ('.reginfo', '.pdr', '.gnu.attributes', '.MIPS.abiflags')
# Names that splat gives to the ends of a segment. They name no object.
SEGMENT_NAME = re.compile(r'_(ROM_START|ROM_END|VRAM|VRAM_END|'
                          r'(TEXT|DATA|RODATA|BSS|SBSS|SDATA)_(START|END|SIZE))$|^_|^\.')


def sx16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def u32(v):
    return v & 0xFFFFFFFF


def config_syms(im):
    """{name: address} of the symbol files that the splat config names."""
    text = open(os.path.join(c.ROOT, im.config), encoding='utf-8').read()
    m = re.search(r'(?m)^[ \t]+symbol_addrs_path:[ \t]*(\S*)[ \t]*\n((?:[ \t]*(?:#.*)?\n|[ \t]+-.*\n)*)', text)
    if not m:
        c.die('%s has no symbol_addrs_path' % im.config)
    paths = re.findall(r'(?m)^[ \t]+-[ \t]*(\S+)', m.group(2))
    if m.group(1):
        paths.append(m.group(1).strip('[]'))
    if not paths:
        c.die('cannot read symbol_addrs_path in %s' % im.config)
    out = {}
    for p in paths:
        with open(os.path.join(c.ROOT, p), encoding='utf-8') as f:
            for line in f:
                m = re.match(r'\s*([A-Za-z_][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;', line)
                if m:
                    out[m.group(1)] = int(m.group(2), 16)
    return out


class Maps:
    """The address of a name, and the name of an address, for one image."""

    def __init__(self, im):
        self.addrs = {}
        if im.name != 'exe':
            self.addrs.update(c.load_elf(c.Image(im.version, 'exe')).globals())
        self.addrs.update(c.load_elf(im).globals())
        self.addrs.update(config_syms(im))
        best = {}
        for name, a in self.addrs.items():
            if SEGMENT_NAME.search(name):
                continue
            rank = (bool(re.match(r'(D|func|jtbl)_[0-9A-Fa-f]{8}$', name)), name)
            if a not in best or rank < best[a]:
                best[a] = rank
        self.names = {a: r[1] for a, r in best.items()}
        self.order = sorted(self.names)

    def name(self, addr):
        """`symbol+0xN` for ADDR, or ''. N is less than 0x4000."""
        k = bisect.bisect_right(self.order, addr) - 1
        if k < 0 or addr - self.order[k] >= 0x4000:
            return ''
        base = self.order[k]
        return self.names[base] + ('+0x%X' % (addr - base) if addr != base else '')


def link_map(im):
    """[(section, address, size, object path)] of the link map of IM."""
    path = os.path.join(c.ROOT, os.path.splitext(im.elf)[0] + '.map')
    if not os.path.exists(path):
        c.die('%s is missing: run `make` first' % os.path.relpath(path, c.ROOT))
    text = open(path, encoding='utf-8', errors='replace').read()
    return [(s, u32(int(a, 16)), int(n, 16), o) for s, a, n, o in re.findall(
        r'(?m)^ (\.\w+)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s+(\S+\.o)$', text)]


def build_is_retail(im):
    """False if the last build of IM does not have the retail bytes."""
    built = os.path.join(c.ROOT, im.baserom.replace('/baserom/', '/', 1))
    return os.path.exists(built) and open(built, 'rb').read() == im.rom()


class Rows:
    """The retail row of each of our words, from the loose alignment.

    PAIR holds the retail index of each of our words, or None for a word only
    in ours. TO holds the retail index that a jump to our index reaches: the
    first row at or after it that both sides have. If each word on both sides
    has a pair, the pairs are 0-0, 1-1 and so on, and the compare is as strict
    as without the alignment. If not, the count is not 0."""

    def __init__(self, ours, retail):
        self.pair, end = [None] * len(ours), len(retail)
        for _, j, i in align.rows_of(ours, retail, c.loosekey):
            if i is not None:
                self.pair[i] = j
        self.to = self.pair + [end]
        for i in range(len(ours) - 1, -1, -1):
            if self.to[i] is None:
                self.to[i] = self.to[i + 1]
        self.to[0] = 0
        self.missing = end - sum(j is not None for j in self.pair)

    def same_branch(self, i, w, rw):
        """True if our branch W at index I goes to the row that RW goes to."""
        j = self.pair[i]
        a, b = align.branch_target(w, i), align.branch_target(rw, j)
        return a is not None and b is not None and c.nobranch(w) == c.nobranch(rw) and \
            0 <= a < len(self.to) and self.to[a] == b


class Object:
    """The compiled object, with the retail position of each part."""

    def __init__(self, path, im, maps):
        self.elf = e = c.Elf(path)
        self.im, self.maps = im, maps
        if '.text' not in e.names:
            c.die('the object has no .text')
        self.text = e.names.index('.text')
        code = e.data[self.text]
        starts = sorted((v, n) for n, v, _, t, s in e.syms if s == self.text and t == c.STT_FUNC)
        if not starts or starts[0][0] != 0:
            c.die('the .text of the object does not start with a function')
        ends = [v for v, _ in starts[1:]] + [len(code)]
        self.funcs = {n: (v, end) for (v, n), end in zip(starts, ends)}
        self.words = {n: [w for w, in struct.iter_unpack('<I', code[a:b])]
                      for n, (a, b) in self.funcs.items()}
        self.func_addr = {}   # {name: retail address}
        self.sect_addr = {}   # {section index: retail address}
        self.rows = {}        # {name: Rows}, with --aligned only

    def align(self, name, retail, relocs):
        """Pair the words of a function with the retail words."""
        lo, hi = self.funcs[name]
        by_off = {r[0]: (R_TYPES[r[1]], '') for r in relocs}
        ours = [(w, '', by_off.get(o)) for o, w in zip(range(lo, hi, 4), self.words[name])]
        self.rows[name] = Rows(ours, retail)

    def data_sections(self):
        """Indexes of the sections with data or BSS, other than .text."""
        e = self.elf
        return [i for i, n in enumerate(e.names) if i != self.text and e.sizes[i] and
                e.flags[i] & SHF_ALLOC and n not in IGNORED]

    def place(self, shndx, off):
        """The retail address of offset OFF of a section, or None."""
        if shndx != self.text:
            base = self.sect_addr.get(shndx)
            return None if base is None else u32(base + off)
        for name, (a, b) in self.funcs.items():
            if a <= off < b or off == b == self.elf.sizes[self.text]:
                base = self.func_addr.get(name)
                if base is None:
                    return None
                rows = self.rows.get(name)
                return u32(base + (4 * rows.to[(off - a) // 4] + (off & 3) if rows else off - a))
        return None

    def target(self, sym, addend):
        """The address of symbol index SYM plus ADDEND, or None."""
        name, value, _, _, shndx = self.elf.syms[sym]
        if shndx == SHN_ABS:
            return u32(value + addend)
        if shndx in (0, SHN_COMMON):
            a = self.maps.addrs.get(name)
            return None if a is None else u32(a + addend)
        if self.elf.syms[sym][3] == c.STT_SECTION:
            return self.place(shndx, value + addend)
        a = self.place(shndx, value)
        return None if a is None else u32(a + addend)

    def label(self, sym, addend):
        name = self.elf.syms[sym][0]
        return name + ('%s0x%X' % ('-' if addend < 0 else '+', abs(addend)) if addend else '')

    def relocs(self, shndx):
        """[(offset, type, symbol, addend, partner)] of a section, in
        address order. PARTNER is the offset of the other half of a HI16 or
        LO16, or None. The linker takes the low half of a HI16 addend from
        the next LO16 with the same symbol."""
        data = self.elf.data[shndx]
        word = lambda o: struct.unpack_from('<I', data, o)[0]
        rel = self.elf.relocs.get(shndx, [])
        highs = [(o, s) for o, t, s in rel if t == 5]
        out, seen = [], set()
        for k, (o, t, s) in enumerate(rel):
            if t not in R_TYPES:
                c.die('relocation type %d at %s+0x%X: this tool cannot resolve it' % (
                    t, self.elf.names[shndx], o))
            if o in seen or o & 3:
                c.die('two relocations, or one that is not aligned, at %s+0x%X' % (
                    self.elf.names[shndx], o))
            seen.add(o)
            w, partner = word(o), None
            if t == 2:
                addend = w - (1 << 32) if w >> 31 else w
            elif t == 4:
                addend = (w & 0x3FFFFFF) << 2
                addend -= (1 << 28) if addend >> 27 else 0
            elif t == 5:
                partner = next((o2 for o2, t2, s2 in rel[k + 1:] if t2 == 6 and s2 == s), None)
                if partner is None:
                    c.die('the HI16 at %s+0x%X (%s) has no LO16' % (
                        self.elf.names[shndx], o, self.elf.syms[s][0]))
                addend = ((w & 0xFFFF) << 16) + sx16(word(partner))
            else:
                # The linker does not pair a LO16. This pair is for the row
                # only: the nearest HI16 before it, or the nearest one after.
                partner = min((o2 for o2, s2 in highs if s2 == s),
                              key=lambda o2: (o2 > o, abs(o2 - o)), default=None)
                addend = sx16(w) + ((word(partner) & 0xFFFF) << 16 if partner is not None else 0)
            if t in (5, 6) and addend >> 31:
                addend -= 1 << 32
            out.append((o, t, s, addend, partner))
        return sorted(out)


def fill(w, t, target):
    """The word that the linker makes."""
    if t == 2:
        return target
    if t == 4:
        return (w & 0xFC000000) | ((target >> 2) & 0x3FFFFFF)
    if t == 5:
        return (w & 0xFFFF0000) | (((target + 0x8000) >> 16) & 0xFFFF)
    return (w & 0xFFFF0000) | (target & 0xFFFF)


def retail_target(o, t, partner, addr, read):
    """The address that the retail word points at, or None. READ gives the
    retail word at an offset, or None."""
    w = read(o)
    if t == 2:
        return w
    if t == 4:
        return ((addr + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
    p = read(partner) if partner is not None else None
    if p is None:
        return None
    hi, lo = (w, p) if t == 5 else (p, w)
    return u32(((hi & 0xFFFF) << 16) + sx16(lo))


def reader(lo, retail, rows=None):
    """A function that gives the retail word for an offset of our section, or
    None. The part starts at offset LO."""
    def read(o):
        k = (o - lo) // 4
        if rows:
            k = rows.pair[k] if 0 <= k < len(rows.pair) else None
        return retail[k] if k is not None and 0 <= k < len(retail) else None
    return read


class Report:
    def __init__(self, obj, args):
        self.obj, self.quiet, self.all = obj, args.q, args.all
        self.count = self.relocs = 0
        self.undefined = {}   # {symbol: {retail address of the symbol: rows}}

    def say(self, text):
        if not self.quiet:
            print(text)

    def problem(self, text):
        self.count += 1
        self.say(text)

    def part(self, sect, lo, base, ours, retail, relocs, rows=None):
        """Compare one part: words from offset LO of a section at retail
        address BASE, row by row, or with the pairs of ROWS. Return
        (relocations, words that differ, words with a different opcode,
        register or constant)."""
        obj = self.obj
        read = reader(lo, retail, rows)
        by_off = {r[0]: r for r in relocs}
        name = obj.elf.names[sect]
        n = other = rows.missing if rows else 0
        for k, w in enumerate(ours):
            o, j = lo + 4 * k, rows.pair[k] if rows else k
            if j is None:                       # a word only in ours
                n, other = n + 1, other + 1
                if o in by_off:
                    self.say('- %s+0x%04X only in ours: %s' % (name, o, obj.label(*by_off[o][2:4])))
                continue
            addr, rw = base + 4 * j, retail[j]
            head = '%s+0x%04X %08X' % (name, o, addr)
            if o not in by_off:
                if w != rw and not (rows and rows.same_branch(k, w, rw)):
                    n, other = n + 1, other + 1
                    if sect != obj.text:
                        self.say('* %s no relocation: ours %08X, retail %08X' % (head, w, rw))
                continue
            _, t, s, addend, partner = by_off[o]
            target = obj.target(s, addend)
            same_op = not (w ^ rw) & ~FIELD[t] & 0xFFFFFFFF
            ok = target is not None and fill(w, t, target) == rw
            if not same_op:
                other += 1
            if not ok:
                n += 1
            theirs = retail_target(o, t, partner, addr, read) if same_op else None
            if target is None:
                found = self.undefined.setdefault(obj.elf.syms[s][0], {})
                key = u32(theirs - addend) if theirs is not None else None
                found[key] = found.get(key, 0) + 1
            if ok and not self.all:
                continue
            if not same_op:
                right = 'the instruction differs'
            elif theirs is None:
                right = 'field %04X' % (rw & 0xFFFF)
            else:
                right = ('0x%08X %s' % (theirs, obj.maps.name(theirs))).rstrip()
            self.say('%s %s %-11s %s = %s | retail %s' % (
                ' ' if ok else '*', head, R_TYPES[t], obj.label(s, addend),
                'NO ADDRESS' if target is None else '0x%08X' % target, right))
        self.relocs += len(relocs)
        self.count += n
        return len(relocs), n, other

    def finish(self):
        for name, rows in sorted(self.undefined.items()):
            places = ', '.join('0x%08X (%d rows)' % (a, n)
                               for a, n in sorted((a, n) for a, n in rows.items() if a is not None))
            if name.startswith('.'):
                self.say('NO POSITION: %s of the object has no retail position.' % name)
            else:
                self.say('UNDEFINED: %s is in no symbol file and no ELF.%s' % (
                    name, ' From the retail words, its address is %s.' % places if places else ''))


def code_base(obj, sect, parts):
    """The set of retail addresses of a section that the retail code gives."""
    found = set()
    for name, lo, addr, retail in parts:
        rows = obj.rows.get(name)
        hi = lo + 4 * len(obj.words[name])
        read = reader(lo, retail, rows)
        for o, t, s, addend, partner in obj.relocs(obj.text):
            if not lo <= o < hi or obj.elf.syms[s][4] != sect or t not in (2, 5):
                continue
            if read(o) is None:
                continue
            if (obj.words[name][(o - lo) // 4] ^ read(o)) & ~FIELD[t] & 0xFFFFFFFF:
                continue
            theirs = retail_target(o, t, partner, addr, read)
            if theirs is not None:
                found.add(u32(theirs - obj.elf.syms[s][1] - addend))
    return found


def place_sections(obj, args, parts, report):
    """Find the retail position of each data section of the object."""
    im, e = obj.im, obj.elf
    sections = obj.data_sections()
    if args.rodata and '.rodata' not in [e.names[i] for i in sections]:
        c.die('--rodata: the object has no .rodata')
    entries = link_map(im) if sections else []
    owners = {o for s, a, n, o in entries if s == '.text' and '/src/' in o
              for _, _, addr, _ in parts if a <= addr < a + n}
    for i in sections:
        name, size = e.names[i], e.sizes[i]
        linked = [(a, n) for s, a, n, o in entries if s == name and o in owners and n]
        if name == '.rodata' and args.rodata:
            base, how = int(args.rodata, 16), 'from --rodata'
        elif len(linked) == 1:
            base, how = linked[0][0], 'from the link map'
            if linked[0][1] != size:
                report.problem('* %s: our size is 0x%X, the size in the build is 0x%X' % (
                    name, size, linked[0][1]))
        else:
            found = code_base(obj, i, parts)
            if len(found) != 1:
                report.problem('NOT CHECKED: %s of the object (0x%X bytes). %s%s' % (
                    name, size,
                    'The retail code gives different positions: %s.' % ', '.join(
                        '0x%08X' % a for a in sorted(found)) if found else
                    'Its retail position is not known.',
                    ' Give --rodata ADDR.' if name == '.rodata' else ''))
                continue
            base, how = found.pop(), 'calculated from the retail code, not from the build'
        obj.sect_addr[i] = base
        report.say('%s is at 0x%08X (%s, %s)' % (name, base, im.version, how))


def compare_section(obj, i, report):
    """Compare the words of one data section of the object."""
    e, im = obj.elf, obj.im
    name, size, base = e.names[i], e.sizes[i], obj.sect_addr[i]
    if e.types[i] == c.SHT_NOBITS:
        return
    off = im.offset(base)
    if base & 3 or off < 0 or off + size > len(im.rom()):
        report.problem('NOT CHECKED: %s at 0x%08X is not in the image or is not aligned' % (name, base))
        return
    pad = b'\0' * (-size % 4)
    ours, retail = ([w for w, in struct.iter_unpack('<I', d + pad)]
                    for d in (e.data[i], im.rom()[off:off + size]))
    nrel, bad, _ = report.part(i, 0, base, ours, retail, obj.relocs(i))
    report.say('%s %s %s 0x%08X: %d words, %d relocations, %d words differ' % (
        im.version, im.name, name, base, len(ours), nrel, bad))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('file')
    ap.add_argument('--func')
    ap.add_argument('--addr')
    ap.add_argument('--rodata')
    ap.add_argument('-q', action='store_true')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--aligned', action='store_true')
    c.add_common_args(ap)
    args = ap.parse_args()
    if args.addr and not args.func:
        ap.error('--addr needs --func')

    if not os.path.exists(args.file):
        c.die('no file %s' % args.file)
    image = c.resolve_image(args, args.file) or c.build_image(args, args.file)
    if image is None:
        c.die('cannot tell the image of %s: give --image' % args.file)
    args.image = image.name
    # A folder of its own, so that a run of try.py at the same time is safe.
    path, image = c.build(args.file, args, outdir=c.object_dir(args.version, image, args.file, 'reloc'))
    if not build_is_retail(image):
        print('warning: the last build of %s (%s) is not the retail image. Its ELF can give '
              'wrong addresses.' % (image.name, args.version), file=sys.stderr)
    c.warn_link(path, image)
    obj = Object(path, image, Maps(image))
    report = Report(obj, args)

    rel = obj.relocs(obj.text)
    parts = []      # (name, offset in .text, retail address, retail words)
    for name, _, addr, size in c.target_funcs(obj.words, args, image):
        retail = image.words(addr, size)
        known = addr in [a for a, _ in image.funcs().values()]
        if args.aligned:
            obj.align(name, retail, rel)
            if not known:
                report.problem('NOT CHECKED: the length of %s. The ELF has no function at '
                               '0x%08X (%s).' % (name, addr, args.version))
        elif len(retail) != len(obj.words[name]):
            c.die('%s has %d instructions and retail has %d. The lengths must be the same. '
                  'Use try.py --aligned first, or give --aligned.' % (
                      name, len(obj.words[name]), len(retail)))
        elif not known:
            report.say('note: the ELF has no function at 0x%08X (%s). The tool cannot compare '
                       'the lengths.' % (addr, args.version))
        obj.func_addr[name] = addr
        parts.append((name, obj.funcs[name][0], addr, retail))
    for name in obj.funcs:          # other functions, when --func is given
        if name not in obj.func_addr and image.find(name):
            obj.func_addr[name] = image.find(name)[0]
    place_sections(obj, args, parts, report)

    for name, lo, addr, retail in parts:
        ours, rows = obj.words[name], obj.rows.get(name)
        mine = [r for r in rel if lo <= r[0] < lo + 4 * len(ours)]
        nrel, bad, other = report.part(obj.text, lo, addr, ours, retail, mine, rows)
        report.say('%s %s %s 0x%08X: %d words, %d relocations, %d words differ%s' % (
            args.version, image.name, name, addr, len(retail), nrel, bad,
            '. In %d of them, the difference is not in a relocated field: use try.py' % other
            if other else ''))
        if rows and (rows.missing or None in rows.pair):
            report.say('NOT A MATCH: %s has %d words, retail has %d. %d words are only in ours and '
                       '%d only in retail.' % (name, len(ours), len(retail),
                                               rows.pair.count(None), rows.missing))
    for i in obj.sect_addr:
        compare_section(obj, i, report)
    report.finish()
    if args.q:
        print(report.count)
    else:
        print('%d relocations, count %d' % (report.relocs, report.count))
    sys.exit(1 if report.count else 0)


if __name__ == '__main__':
    c.main_guard(main)

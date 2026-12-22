#!/usr/bin/env python3
"""Change the game's glyph codes to text, and the text back to the same codes.

    python3 tools/native/textcodec.py selftest
    python3 tools/native/textcodec.py check --version us|jp [--tree DIR]

The interface for other tools (gendata.py). `disc` is "us" or "jp":

    is_codec_shaped(size, is_integer=True) -> bool
        True if an array element of `size` bytes can hold a glyph code: an
        integer of 2 bytes. It tells the shape only. It does not tell that
        the object is text: the caller must know that.
    decode(codes, disc) -> str
        `codes` is a sequence of ints from -0x8000 to 0xFFFF, so the values
        of an s16 or of a u16 array are correct. No code in that range is an
        error. Any other value raises ValueError.
    encode(text, disc, signed=False, count=None) -> list of int
        The inverse of decode. The values are u16, or s16 if `signed`. With
        `count`, the text must give that number of codes. Raises TextError
        (a ValueError) for incorrect text. TextError.position is the index in
        the text, and the message gives it too.
    decode_bytes(data, disc) -> str
    encode_bytes(text, disc) -> bytes
        The same for the little-endian bytes of the disc. Any number of bytes
        is permitted, also an odd number.

    encode(decode(c, disc), disc) == c        for every sequence c of codes
    encode_bytes(decode_bytes(b, disc), disc) == b        for all bytes b

The text (docs/text-codec.md has the full grammar):

    A                a code in the map of the disc: its character
    {1A2F}           a code that is not in the map: 4 hexadecimal digits
    {0}  {0*12}      one code 0, or a run of 12 of them
    {nl}  {nl:16}    a new line, and a new line with a pause count of 16
    {page} {page:16} the end of a page, and the same with a pause count
    {wait-end}       wait for a button, then end the text
    {end}            the end of the text
    {byte:2F}        a last byte with no pair (the byte functions only)

The result of decode is one line of characters that JSON can hold. The caller
does the JSON escapes.

The text of the game is game data. Write it to build/ only. `check` prints
counts, addresses and code values, and no text.
"""
import argparse
import os
import re
import struct
import sys

DISCS = ("us", "jp")


class TextError(ValueError):
    """Text that encode cannot change to codes. `position` is an index."""

    def __init__(self, message, position):
        super().__init__(f"{message} (position {position} of the text)")
        self.position = position


# ------------------------------------------------------------- the code maps
#
# One row for each run of codes: (first code, characters). To add a code, add
# a row. One character can have one code only on a disc. If the font has the
# same character two times, the second code stays an escape. The build of the
# tables below stops if a row breaks a rule.
#
# "grid": the table of the game that gives a Shift-JIS character for each key
# of the name-entry grid. `check` compares the map with it.

US = (
    (0x0FA0, " "),       # US exe 0x8001B490 draws nothing for this code
    (0x05AD, ":"),       # the font picture
    (0x05AE, "'"),       # grid
    (0x05AF, ","),       # the font picture
    (0x05B0, ".!?\u30FB\"~"),            # grid. U+30FB is the middle dot
    (0x05B6, "0123456789"),              # grid
    (0x05C0, "ABCDEFGHIJKLMNOPQRSTUVWXYZ"),  # grid
    (0x05DB, "/()+-"),                   # grid
    (0x05E0, "abcdefghijklmnopqrstuvwxyz"),  # grid
    (0x05FA, "\u300C\u300D#&"),          # grid. U+300C, U+300D: corner brackets
    (0x05FE, "%"),       # the font picture
)


def _run(first, last):
    return "".join(map(chr, range(first, last + 1)))


JP = (
    (0x2710, "\u3000"),  # JP JOB/SM.X 0x800BA0D4 draws a blank for this code
    (0x0005, "\u30FB\u2019\u201D\uFF1F\uFF01\uFFE5\uFF06\uFF05"),  # grid, symbols
    (0x000F, "\u30FC"),                  # grid, the long-vowel mark
    (0x0011, "\u300C\u300D\uFF08\uFF09"),  # grid, brackets
    (0x001E, "\u2606"),                  # grid, a star
    (0x0021, _run(0xFF10, 0xFF19)),      # grid, digits 0 to 9
    (0x002B, _run(0xFF21, 0xFF3A)),      # grid, A to Z
    (0x0045, _run(0xFF41, 0xFF5A)),      # grid, a to z
    (0x005F, _run(0x3041, 0x308D)),      # grid, hiragana up to RO
    (0x00AD, "\u308F"),                  # grid, WA
    (0x00B0, "\u3092\u3093"),            # grid, WO and N
    (0x00B2, _run(0x30A1, 0x30DF)),      # grid, katakana up to MI
    (0x00F2, _run(0x30E0, 0x30ED)),      # grid, katakana MU to RO
    (0x0101, "\u30EF"),                  # grid, WA
    (0x0104, "\u30F2\u30F3"),            # grid, WO and N
    (0x0428, "\uFF04"),                  # grid, the dollar sign
    (0x046A, "\u301C"),                  # grid, the wave dash
)

# ------------------------------------------------------- the control codes
#
# Bits 12-15 of a code are a control number in Dlg_DrawPages (US JOB/O1.X
# 0x8009DF04, US JOB/DM.X 0x800A574C) and Text_DrawLines (US JOB/SM.X
# 0x800BF9AC). Bits 0-11 are a pause count for numbers 5 and 6. For the other
# numbers a value in bits 0-11 has no known effect on the page, so only the
# value 0 has a name.

NAMED = {0x1000: "wait-end", 0x2000: "nl", 0x4000: "page", 0x7000: "end"}
PAUSED = {5: "nl", 6: "page"}       # control number -> name, with :count

TOKEN = re.compile(
    r"\{(?:byte:(?P<byte>[0-9A-F]{2})"         # before the names: {byte:10}
    r"|(?P<hex>[0-9A-F]{4})"
    r"|0(?:\*(?P<run>[1-9][0-9]*))?"
    r"|(?P<name>[a-z][a-z-]*)(?::(?P<count>0|[1-9][0-9]*))?)\}")
MAX_RUN = 0x200000                  # more codes than the memory of a PS1


def _tables(rows, disc):
    """The two directions of one map. It stops if a row breaks a rule."""
    import unicodedata
    names, codes = {}, {}
    for first, chars in rows:
        for code, char in enumerate(chars, first):
            where = f"the {disc} map, code {code:04X}"
            if code == 0 or code > 0xFFFF:
                raise AssertionError(f"{where}: a map row cannot have this code")
            if code in names or code in NAMED or code >> 12 in PAUSED:
                raise AssertionError(f"{where}: the code has a character or a name already")
            if char in codes:
                raise AssertionError(f"{where}: code {codes[char]:04X} has the same character. "
                                     "Leave the second code out of the map")
            if char in "{}" or unicodedata.category(char)[0] == "C":
                raise AssertionError(f"{where}: this character is not permitted in a map")
            if unicodedata.normalize("NFC", char) != char or unicodedata.combining(char):
                raise AssertionError(f"{where}: the character is not stable in Unicode form NFC")
            names[code], codes[char] = char, code
    for code, name in NAMED.items():
        names[code] = "{" + name + "}"
    return names, codes


_DECODE, _ENCODE = {}, {}
for _disc, _rows in (("us", US), ("jp", JP)):
    _DECODE[_disc], _ENCODE[_disc] = _tables(_rows, _disc)
_NAMES = {name: code for code, name in NAMED.items()}
_PAUSED = {name: number for number, name in PAUSED.items()}


# ------------------------------------------------------------- the two ways

def is_codec_shaped(size, is_integer=True):
    return bool(is_integer) and size == 2


def _known(disc):
    if disc not in DISCS:
        raise ValueError(f'the disc must be "us" or "jp", not {disc!r}')


def decode(codes, disc):
    _known(disc)
    names, out, zeros = _DECODE[disc], [], 0
    for code in codes:
        if not -0x8000 <= code <= 0xFFFF:
            raise ValueError(f"{code} is not a 16-bit value. Test the element type with is_codec_shaped")
        code &= 0xFFFF
        if code == 0:
            zeros += 1
            continue
        if zeros:
            out.append(_zeros(zeros))
            zeros = 0
        if code in names:
            out.append(names[code])
        elif code >> 12 in PAUSED:
            out.append("{%s:%d}" % (PAUSED[code >> 12], code & 0xFFF))
        else:
            out.append("{%04X}" % code)
    if zeros:
        out.append(_zeros(zeros))
    return "".join(out)


def _zeros(n):
    return "{0}" if n == 1 else "{0*%d}" % n


def _parse(text, disc):
    """(codes, last byte or None). It raises TextError."""
    _known(disc)
    table, out, at, last = _ENCODE[disc], [], 0, None
    while at < len(text):
        char = text[at]
        if last is not None:
            raise TextError("Text comes after {byte:..}. It must be the last item", at)
        if char != "{":
            if char not in table:
                raise TextError(f"The {disc} map has no code for the character U+{ord(char):04X}", at)
            out.append(table[char])
            at += 1
            continue
        m = TOKEN.match(text, at)
        if not m:
            raise TextError("An item in braces is not correct, or its closing brace is missing", at)
        if m["hex"]:
            out.append(int(m["hex"], 16))
        elif m["byte"]:
            last = int(m["byte"], 16)
        elif m["name"]:
            out.append(_control(m["name"], m["count"], at))
        else:
            run = m["run"] or "1"
            if len(run) > 7 or int(run) > MAX_RUN:
                raise TextError("The number of zero codes is too large", at)
            out.extend([0] * int(run))
        at = m.end()
    return out, last


def _control(name, count, at):
    if count is None:
        if name in _NAMES:
            return _NAMES[name]
    elif name in _PAUSED:
        if len(count) > 4 or int(count) > 0xFFF:
            raise TextError("A pause count is 0 to 4095", at)
        return _PAUSED[name] << 12 | int(count)
    raise TextError("There is no control code with this name and form", at)


def encode(text, disc, signed=False, count=None):
    out, last = _parse(text, disc)
    if last is not None:
        raise TextError("{byte:..} is not a code. Use encode_bytes", len(text) - len("{byte:00}"))
    if count is not None and len(out) != count:
        raise TextError(f"The text gives {len(out)} codes, but the object has {count}", len(text))
    return [c - 0x10000 if c & 0x8000 else c for c in out] if signed else out


def decode_bytes(data, disc):
    n = len(data) // 2
    text = decode(struct.unpack(f"<{n}H", data[:n * 2]), disc)
    return text + "{byte:%02X}" % data[-1] if len(data) % 2 else text


def encode_bytes(text, disc):
    out, last = _parse(text, disc)
    return struct.pack(f"<{len(out)}H", *out) + (b"" if last is None else bytes([last]))


# --------------------------------------------------------------- the selftest

def selftest():
    """Tests that need no disc. It returns the list of the problems."""
    import json
    import random
    bad = []

    def test(ok, what):
        if not ok:
            bad.append(what)

    rng = random.Random(1)
    for disc in DISCS:
        names = _DECODE[disc]
        every = list(range(0x10000))
        forms = [decode([c], disc) for c in every]
        test(len(set(forms)) == len(every), f"{disc}: two codes have the same text")
        test(all(encode(f, disc) == [c] for c, f in zip(every, forms)), f"{disc}: one code")
        test(encode(decode(every, disc), disc) == every, f"{disc}: all codes in one text")
        for name in list(NAMED.values()) + list(PAUSED.values()) + ["byte"]:
            test(not re.fullmatch("[0-9A-F]{4}|0", name), f"{name}: the name looks like an escape")
        near = [0, 0, 0, 1, 0x5000, 0x6FFF, 0x8000, 0xFFFF] + sorted(names)
        for _ in range(3000):
            codes = [rng.choice(near) if rng.random() < .8 else rng.randrange(0x10000)
                     for _ in range(rng.randrange(24))]
            text = json.loads(json.dumps(decode(codes, disc)))
            test(encode(text, disc, count=len(codes)) == codes, f"{disc}: random codes")
            minus = [c - 0x10000 if c & 0x8000 else c for c in codes]
            test(decode(minus, disc) == text and encode(text, disc, signed=True) == minus,
                 f"{disc}: signed codes")
            data = bytes(rng.randrange(256) for _ in range(rng.randrange(24)))
            test(encode_bytes(decode_bytes(data, disc), disc) == data, f"{disc}: random bytes")
        for text, position in (("{", 0), ("}", 0), ("{}", 0), ("{12}", 0), ("{12ab}", 0), ("{0*0}", 0),
                               ("{0*99999999}", 0), ("{nl:4096}", 0), ("{nl:01}", 0), ("{end:1}", 0),
                               ("{wait}", 0), ("{nl}{x}", 4), ("{nl}\n", 4), ("{0}{byte:00}", 3),
                               ("{nl}\u00E9", 4), ("{0", 0), ("{{0}}", 0)):
            try:
                encode(text, disc)
                test(False, f"{disc}: no error for {text!r}")
            except TextError as e:
                test(e.position == position, f"{disc}: {text!r} gives position {e.position}")
        for call in (lambda: encode_bytes("{byte:00}{0}", disc), lambda: encode("{0}", disc, count=2),
                     lambda: decode([0x10000], disc)):
            try:
                call()
                test(False, f"{disc}: an error is missing")
            except ValueError:
                pass
    test(is_codec_shaped(2) and not is_codec_shaped(1) and not is_codec_shaped(4)
         and not is_codec_shaped(2, False), "is_codec_shaped")
    return bad


# ------------------------------------------------ the check against the discs

BASE = {"us": 0x8009D718, "jp": 0x8009BB38}     # the address of all overlays (docs/discs.md)
EXE = {"us": "SLUS_007.34", "jp": "SLPS_015.14"}
EXE_BASE = 0x80010000 - 0x800                   # the header of the exe is 0x800 bytes
GRID = (("dm", "D_800AAF58", "D_800AAF64"), ("sm", "D_800DF5B4", "D_800DF5C0"))


class Image:
    """The .data and .rodata objects of one image, with the bytes of the disc.

    An object is the bytes from one label to the next (docs/data-map.md). The
    labels come from the linked ELF, so data in C and data in asm are equal."""

    def __init__(self, tree, version, name):
        import datamap
        build = os.path.join(tree, "build", version)
        stem = datamap.spike.EXE[version] if name == "exe" else "job_" + name
        disc = EXE[version] if name == "exe" else f"JOB/{name.upper()}.X"
        elf = datamap.Elf(os.path.join(build, stem + ".elf"))
        with open(os.path.join(build, stem + ".map"), encoding="utf-8", errors="replace") as f:
            parts = re.findall(r"(?m)^ (\.data|\.rodata)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s+\S+\.o$", f.read())
        with open(os.path.join(build, "baserom", *disc.split("/")), "rb") as f:
            self.file = f.read()
        self.name, self.base = name, EXE_BASE if name == "exe" else BASE[version]
        self.label, self.address, self.objects = {}, {}, {}
        for sym, value, bind, kind, shndx in elf.syms:
            if bind and sym and kind != 2 and 0 < shndx < 0xFF00 and not sym.endswith(".NON_MATCHING"):
                self.label.setdefault(value, sym)
                self.address[sym] = value
        for _sect, a, n in parts:
            a, n = int(a, 16) & 0xFFFFFFFF, int(n, 16)
            if not n or a < EXE_BASE:           # the linker did not keep this section
                continue
            starts = sorted({a} | {v for v in self.label if a <= v < a + n})
            for lo, hi in zip(starts, starts[1:] + [a + n]):
                self.objects[lo] = self.read(lo, hi - lo)
        if not self.objects:
            raise ValueError(f"{version} {name}: no data object was found in the link map")

    def read(self, addr, size):
        data = self.file[addr - self.base:addr - self.base + size] if addr >= self.base else b""
        if len(data) != size:
            raise ValueError(f"{self.name}: 0x{addr:08X} is not in the image")
        return data

    def words(self, addr):
        data = self.objects[addr]
        return struct.unpack(f"<{len(data) // 4}I", data[:len(data) & ~3]) if addr % 4 == 0 else ()


def units(data):
    return struct.unpack(f"<{len(data) // 2}H", data[:len(data) & ~1])


def looks_like_text(addr, data, disc):
    """A test of the content, as in datamap.py, but it knows the control codes."""
    if addr % 2:
        return False
    blank = 0x0FA0 if disc == "us" else 0x2710
    full = [u for u in units(data) if u not in (0, blank) and u not in NAMED and u >> 12 != 5]
    good = sum(0x500 <= u < 0x600 if disc == "us" else 0x001 <= u < 0x106 for u in full)
    limit = 0x600 if disc == "us" else 0x500
    return (len(full) >= 4 and good == len(full)
            or len(full) >= 8 and good * 10 >= len(full) * 7 and all(u < limit for u in full))


def twins(us, jp):
    """US address -> JP address: the same name, then the same address word."""
    pair = {a: jp.address[n] for a, n in us.label.items()
            if a in us.objects and jp.address.get(n) in jp.objects}
    pair = {a: b for a, b in pair.items()
            if not re.fullmatch(f"D_{b:08X}(_jp)?", us.label[a]) or a == b}
    queue, taken = list(pair.items()), set(pair.values())
    while queue:
        a, b = queue.pop()
        for v, w in zip(us.words(a), jp.words(b)):
            if v in us.objects and w in jp.objects and v not in pair and w not in taken:
                pair[v] = w
                taken.add(w)
                queue.append((v, w))
    return pair


def library_rows(tree):
    """{(disc, image, address)} of the library data, from config/data-map.txt.

    Some tables of the library have numbers in the range of the glyph codes."""
    out = set()
    with open(os.path.join(tree, "config", "data-map.txt"), encoding="utf-8") as f:
        for line in f:
            row = line.split("\t")
            if len(row) > 4 and row[2] == "library":
                out |= {(d, row[0], int(a, 16)) for d, a in zip(DISCS, row[3:5]) if a != "-"}
    return out


def text_objects(us, jp, library):
    """The addresses of the text objects of one image on the two discs."""
    sys.path.insert(1, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    import glyphtext
    found = {a for a, d in us.objects.items() if looks_like_text(a, d, "us")}
    for off, _codes in glyphtext.runs(us.file, 4):      # the tables that glyphtext.py prints
        found |= {a for a, d in us.objects.items() if a <= us.base + off < a + len(d)}
    found = {a for a in found if ("us", us.name, a) not in library}
    if not found:               # an image with no text on US has none on JP
        return found, set()
    other = {b: a for a, b in twins(us, jp).items()}
    return found, {b for b, d in jp.objects.items() if ("jp", jp.name, b) not in library
                   and (other[b] in found if b in other else looks_like_text(b, d, "jp"))}


def compare_grid(image, disc, grid, strings):
    """Compare the map with the game's own table: (codes compared, problems)."""
    import unicodedata
    narrow = {"\u2019": "'", "\u201D": '"', "\u2212": "-", "\u301C": "~"}
    pages = struct.unpack("<3I", image.read(image.address[grid], 12))
    texts = struct.unpack("<270I", image.read(image.address[strings], 1080))
    good, bad = set(), []
    for page in range(3):
        for key, code in enumerate(units(image.read(pages[page], 180))):
            char = image.read(texts[page * 90 + key], 2).decode("shift_jis", "replace")
            if char[0] in "\0\u3000":           # no key, or an arrow key
                continue
            if disc == "us":
                char = narrow.get(char) or unicodedata.normalize("NFKC", char)
            if _DECODE[disc].get(code) == char:
                good.add(code)
            else:
                bad.append(f"{image.name}: grid code {code:04X} is U+{ord(char[0]):04X} in the table of the game")
    return good, bad


def share(part, whole):
    return f"{100 * part / whole:6.2f}" if whole else "     -"


def round_trip(data, disc):
    text = decode_bytes(data, disc)
    ok = encode_bytes(text, disc) == data
    if len(data) % 2 == 0:
        codes = list(units(data))
        ok = ok and encode(decode(codes, disc), disc, count=len(codes)) == codes
    return ok


def check(version, tree):
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import datamap
    images = {}
    library = library_rows(tree)
    try:
        for name in datamap.IMAGES:
            images[name] = [Image(tree, v, name) for v in DISCS]
    except (datamap.Missing, FileNotFoundError) as e:
        print(f"SKIPPED: the built images are necessary, and one is missing. {e}")
        print("Run `make` and `make VERSION=jp` first.")
        return 0
    names, failures = _DECODE[version], []
    print(f"{version}: text objects. A unit is one 16-bit code. Known: a character or a named control code.")
    print(f"{'image':6}{'objects':>8}{'units':>8}{'zeros':>8}{'known %':>9}{'escape %':>9}"
          f"{'known % with no zeros':>23}{'failures':>10}")
    total, seen = [0] * 6, set()
    side = DISCS.index(version)
    for name, pair in images.items():
        image, text = pair[side], text_objects(*pair, library)[side]
        row = [len(text), 0, 0, 0, 0, 0]        # objects, units, zeros, known, escapes, failures
        for addr in text:
            data = image.objects[addr]
            for u in units(data):
                known = u == 0 or u in names or u >> 12 in PAUSED
                row[1] += 1
                row[2] += u == 0
                row[3 if known else 4] += 1
                if u:
                    seen.add((u, known))
            if len(data) % 2 or not round_trip(data, version):
                row[5] += 1
                failures.append(f"{name} 0x{addr:08X}, a text object")
        total = [a + b for a, b in zip(total, row)]
        print_row(name, row)
    print_row("total", total)
    print(f"distinct codes in the text, with no zero: {len(seen)}. In the map or named: {sum(k for _u, k in seen)}.")

    print(f"\n{version}: all objects of .data and .rodata, text or not, as bytes")
    print(f"{'image':6}{'objects':>8}{'bytes':>9}{'odd length':>12}{'failures':>10}")
    for name, pair in images.items():
        objs = pair[side].objects
        lost = [a for a, d in objs.items() if not round_trip(d, version)]
        failures += [f"{name} 0x{a:08X}" for a in lost]
        print(f"{name:6}{len(objs):8}{sum(map(len, objs.values())):9}"
              f"{sum(len(d) % 2 for d in objs.values()):12}{len(lost):10}")

    print(f"\n{version}: the map against the character table of the name entry")
    for name, grid, strings in GRID:
        image = images[name][side]
        if grid not in image.address or strings not in image.address:
            print(f"{name}: SKIPPED: the symbols {grid} and {strings} are not in the ELF.")
            continue
        good, bad = compare_grid(image, version, grid, strings)
        failures += bad
        print(f"{name}: {len(good)} codes agree, {len(bad)} do not.")
    for f in failures:
        print("FAILED:", f)
    print("FAILED" if failures else "ok")
    return 1 if failures else 0


def print_row(name, row):
    objects, count, zeros, known, escapes, lost = row
    print(f"{name:6}{objects:8}{count:8}{zeros:8}{share(known, count):>9}{share(escapes, count):>9}"
          f"{share(known - zeros, count - zeros):>23}{lost:10}")


def main():
    ap = argparse.ArgumentParser(
        description="Change glyph codes to text and back. This tool tests that no code is lost.")
    sub = ap.add_subparsers(dest="command", required=True)
    sub.add_parser("selftest", help="test the maps and the syntax. This needs no disc")
    c = sub.add_parser("check", help="test each data object of one disc. This needs the builds of both discs")
    c.add_argument("--version", choices=DISCS, required=True, help="the disc to test")
    c.add_argument("--tree", default=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))),
                   help="read the build of another copy of the repo")
    args = ap.parse_args()
    bad = selftest()
    for line in sorted(set(bad)):
        print("FAILED: selftest:", line)
    if bad:
        return 1
    if args.command == "selftest":
        print("selftest: ok")
        return 0
    return check(args.version, args.tree)


if __name__ == "__main__":
    sys.exit(main())

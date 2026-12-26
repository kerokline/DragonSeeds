#!/usr/bin/env python3
"""Compare the game objects of the native program with those of the emulator.

    python3 tools/native/state.py NATIVE EMULATOR [--cpp "clang -E"]
    python3 tools/native/state.py NATIVE EMULATOR --object gSave

NATIVE is the file of --state of the native program. EMULATOR is the file of
tools/native/state_record.lua. Give the two runs the same input file. The two files
have the RAM of the PS1 in some passes of the main loop (native/platform/state_file.h).
The tool compares each pass that is in both files.

The C is the schema: the data files and the BSS files give the name, the address and
the type of each object (docs/native-data.md). So the tool compares the members one
by one, and it does not compare the bytes between them. It compares the objects of
the exe and of the overlay that is loaded.

It prints one line for each object that differs: the first pass, the count of passes,
and the members. --object prints each different member of one object with its two
values.

An object in tools/native/state_expected.txt has a known reason to differ. The tool
counts it apart. --all prints these objects too.

The fixed RAM (from 0x8010B000) and the scratchpad have no type. The tool prints how
many of their bytes differ, for information only.

The files hold the RAM of the game. Keep them in build/ (CLAUDE.md, rule 1).
The images of `make extract` show which overlay is in the RAM of the emulator.

Exit code: 0 if no object differs without a known reason, 1 if one does or if a run did
not come to its end, 2 if a file is not correct.
"""
import argparse
import bisect
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gendata  # noqa: E402
import names  # noqa: E402
import nativedata  # noqa: E402

ROOT, Error = gendata.ROOT, gendata.Error
EXPECTED = "tools/native/state_expected.txt"
RAM, RAM_SIZE, PAGE = 0x80000000, 0x200000, 0x1000
SCRATCHPAD, SCRATCHPAD_SIZE = 0x1F800000, 0x400
FIXED = 0x8010B000          # RAM_START in native/platform/ps1_addr.c
NO_ADDRESS = 0xBAD0BAD0     # STATE_NO_ADDRESS in native/platform/state_file.h
PACKETS = "gPacketAreas"      # the packet areas of the two frame buffers
POOL = "gFxPrimPool"         # the memory of the effects in VS, for packets of these types:
# words after the tag -> codes: POLY_FT3, FT4, GT3 and GT4
POOL_CODES = {7: (0x24,), 9: (0x2C, 0x34), 12: (0x3C,)}
MOST_PACKET_WORDS = 16
# The first byte of a GPU command: cache, fill, polygons, lines, sprites, copies, settings.
# A line has no texture, so 0x44 to 0x47 and 0x54 to 0x57 are not commands.
COMMANDS = ({0x01, 0x02, 0x80, 0xA0, 0xC0, *range(0x20, 0x80), *range(0xE1, 0xE7)}
            - {*range(0x44, 0x48), *range(0x54, 0x58)})
OVERLAY_PROOF = 0x10000     # the bytes at the start of an overlay that identify it


# --------------------------------------------------------------- the state files

class State:
    """A state file. next() goes to the next pass, and `memory` is the RAM in that pass."""

    def __init__(self, path, source):
        self.path, self.file = path, open(path, "rb")
        head = self.file.read(16)
        if head[:8] != b"DSSTATE1" or head[12:15] != source.encode():
            raise Error(f"{path} is not a state file of the {'native program' if source == 'nat' else 'emulator'}")
        self.disc = head[8:10].decode()
        self.memory, self.scratchpad = bytearray(RAM_SIZE), bytearray(PAGE)
        self.number, self.overlay, self.ended = 0, None, False

    def next(self):
        """The result is False after the last pass."""
        word = self.file.read(4)
        if word == b"ENDS":
            self.ended = True
        if word in (b"ENDS", b""):
            self.number = None
            return False
        head = self.file.read(12)
        if word != b"PASS" or len(head) != 12:
            raise Error(f"{self.path} is damaged after the pass {self.number}")
        self.number, overlay, count = struct.unpack("<I4sI", head)
        self.overlay = overlay.rstrip(b"\0").decode() or None
        data = self.file.read(count * (PAGE + 4))
        if len(data) != count * (PAGE + 4):
            # The program stopped while it wrote this pass.
            self.number = None
            return False
        for at in range(0, len(data), PAGE + 4):
            address = struct.unpack_from("<I", data, at)[0]
            page = data[at + 4:at + 4 + PAGE]
            if address == SCRATCHPAD:
                self.scratchpad[:] = page
            elif RAM <= address < RAM + RAM_SIZE and not address % PAGE:
                self.memory[address - RAM:address - RAM + PAGE] = page
            else:
                raise Error(f"{self.path} has a page at 0x{address:08X}")
        return True


def passes(native, emulator):
    """Go through the passes that the two files have."""
    more = native.next() and emulator.next()
    while more:
        if native.number == emulator.number:
            yield native.number
            more = native.next() and emulator.next()
        elif native.number < emulator.number:
            more = native.next()
        else:
            more = emulator.next()


# -------------------------------------------------------------------- the schema

class Object:
    def __init__(self, image, name, kind, address):
        self.image, self.name, self.kind, self.address = image, name, kind, address
        self.at, self.end = address - RAM, address - RAM + kind.size


def read_file(path, version, cpp):
    source = gendata.Source(os.path.join(ROOT, path), version, cpp)
    image = gendata.Image(source, read=False)
    return image, [Object(image.key, name, source.declared[name], image.where[name][1])
                   for name in list(source.defined) + source.bss]


def read_schema(version, cpp):
    """{image: [Object]}, the file of each overlay, and the address of the overlays."""
    files = [f for group in nativedata.data_files(version).values() for f in group]
    schema, overlays, base = {}, {}, None
    for image, objects in nativedata.run_all(read_file, [(f, version, cpp) for f in
                                                         files + nativedata.bss_files(version)]):
        schema.setdefault(image.key, []).extend(objects)
        base = image.overlay
        if image.key != "exe" and image.key not in overlays:
            overlays[image.key] = os.path.join(ROOT, "build", version, "baserom", "JOB", image.key.upper() + ".X")
    for objects in schema.values():
        objects.sort(key=lambda o: o.address)
    return schema, overlays, base


def read_overlays(paths, version):
    overlays = {}
    for name, path in paths.items():
        if not os.path.isfile(path):
            raise Error(f"{path} is missing. Run `make extract VERSION={version}`.")
        with open(path, "rb") as f:
            overlays[name] = f.read(OVERLAY_PROOF)
    return overlays


def find_overlay(memory, overlays, base):
    """The overlay in the RAM of the emulator: its code is the same as in the file.

    An overlay has data that changes, so not all bytes are the same."""
    best, most = None, 0
    for name, data in overlays.items():
        size = len(data) // 64 * 64
        now = memory[base - RAM:base - RAM + size]
        same = sum(now[i:i + 64] == data[i:i + 64] for i in range(0, size, 64)) * 64 / size
        if same > most:
            best, most = name, same
    return best if most > 0.8 else None


def read_expected(disc):
    """[(image, regular expression for the object, reason)]"""
    rows = []
    with open(os.path.join(ROOT, EXPECTED), encoding="utf-8") as f:
        for number, line in enumerate(f, 1):
            line = line.split("#")[0].strip()
            if not line:
                continue
            m = re.fullmatch(r"(us|jp|both)\s+(\w+)\s+([\w.\[\]*]+)\s+(\S.*)", line)
            if not m or m.group(2) not in gendata.IMAGES:
                raise Error(f"{EXPECTED}, line {number} is not correct")
            if m.group(1) in (disc, "both"):
                pattern = re.escape(m.group(3)).replace(r"\*", ".*")
                rows.append((m.group(2), re.compile(pattern + r"(?:[.\[].*)?"), m.group(4)))
    return rows


# ------------------------------------------------------------------- the compare

def different(kind, a, b, at, path=""):
    """Each number, pointer and bit field that differs: (path, type, offset)."""
    if a[at:at + kind.size] == b[at:at + kind.size]:
        return
    if kind.kind == "array":
        size = kind.elem.size
        for i in range(kind.count):
            here = at + i * size
            if a[here:here + size] != b[here:here + size]:
                yield from different(kind.elem, a, b, here, f"{path}[{i}]")
    elif kind.kind == "struct":
        for name, field, offset in gendata.members(kind):
            yield from different(field, a, b, at + offset, f"{path}.{name}")
    elif kind.kind == "bits":
        if gendata.raw_bits(kind, a[at:at + kind.size]) != gendata.raw_bits(kind, b[at:at + kind.size]):
            yield path, kind, at
    else:
        yield path, kind, at


class Library:
    """The rule for a pointer or a link to memory of the PsyQ library.

    The platform layer has its own objects there, and they have no PS1 address. So the
    native side says only "no address". The two sides agree if the emulator has the
    address of a place in the exe that is not in a game object."""

    def __init__(self, schema, base):
        self.base, self.count = base, 0
        self.game = sorted((o.address, o.address + o.kind.size) for o in schema["exe"])

    def agrees(self, kind, a, b, at):
        if kind.kind == "ptr":
            word, address = (int.from_bytes(m[at:at + 4], "little") for m in (a, b))
            if word != NO_ADDRESS:
                return False
        elif kind.kind == "bits" and kind.width == 24:
            word, address = (gendata.raw_bits(kind, m[at:at + kind.size]) for m in (a, b))
            if word != NO_ADDRESS & 0xFFFFFF:
                return False
            address |= RAM
        else:
            return False
        i = bisect.bisect_right(self.game, (address, 0xFFFFFFFF)) - 1
        inside = i >= 0 and address < self.game[i][1]
        if inside or not RAM + 0x10000 <= address < self.base:
            return False
        self.count += 1
        return True


def packet_tags(memory, start, end):
    """The places of the tags of the packets that start at START, and the end of the last one.

    The game puts the packets of a frame one after the other. A tag has the count of the
    words after it in its high byte, and then a command comes. The words after the last packet
    are from an older frame, and can look like a tag, but a command seldom comes after them."""
    tags, at = set(), start
    while at < end - 8 and 0 < memory[at + 3] <= MOST_PACKET_WORDS and memory[at + 7] in COMMANDS:
        tags.add(at)
        at += 4 + 4 * memory[at + 3]
    return tags, at


# The high half of a texture word that the game does not write and the GPU does not use, so it
# has an old value (docs/native-plan.md, "The 3D functions, and the battles"). The key is the
# count of the words after the tag and the command, and the value is the places from the tag.
FREE_HALVES = {
    (7, 0x24): (28,),           # POLY_FT3
    (9, 0x2C): (28, 36),        # POLY_FT4
    (9, 0x34): (36,),           # POLY_GT3
    (12, 0x3C): (36, 48),       # POLY_GT4
}


def is_free_half(memory, tags, at):
    return any(at - place in tags and memory[at - place + 3] == words
               and memory[at - place + 7] & 0xFC == command
               for (words, command), places in FREE_HALVES.items() for place in places)


def packet_differences(o, a, b):
    """The differences of the packet area that are not links.

    It is an array of bytes in the C, so the state file has the native links there with no
    change. Each link is the low 24 bits of a tag. The function stops after the last packet
    of the frame, because parts of older packets come after it and nothing reads them."""
    size = o.kind.elem.size
    for i in range(o.kind.count):
        start = o.at + i * size
        tags, last = packet_tags(b, start, start + size)
        for at in range(start, last, 4):
            if a[at:at + 4] == b[at:at + 4] or a[at + 3] == b[at + 3] and at in tags:
                continue
            if a[at:at + 2] != b[at:at + 2] or not is_free_half(b, tags, at):
                yield f"[{i}][{at - start}]", gendata.Type("int", 4, 4), at


def pool_differences(o, a, b):
    """The differences of the effect pool that are not links in the tag of a packet."""
    for at in range(o.at, o.end, 4):
        # The low 2 bits of the code are settings: half-transparent, and no shade.
        if a[at:at + 4] != b[at:at + 4] and not (
                a[at + 3] == b[at + 3] and a[at + 7] == b[at + 7]
                and b[at + 7] & 0xFC in POOL_CODES.get(b[at + 3], ())):
            yield f"[{at - o.at}]", gendata.Type("int", 4, 4), at


def value(kind, memory, at):
    data = memory[at:at + kind.size]
    if kind.kind == "bits":
        return f"0x{gendata.raw_bits(kind, data):X}"
    if kind.kind == "float":
        return f"{struct.unpack('<f', data)[0]:.9g}"
    if kind.kind == "int":
        return str(int.from_bytes(data, "little", signed=kind.signed))
    if kind.kind == "ptr":
        word = int.from_bytes(data, "little")
        return "no PS1 address" if word == NO_ADDRESS else f"0x{word:08X}"
    return data.hex()


class Result:
    """The differences of one object in all passes."""

    def __init__(self, first):
        self.first, self.count, self.members, self.lost = first, 0, {}, 0


def short(paths):
    """The members with no array index: `[3].x` and `[4].x` are one member."""
    seen = {}
    for path, count in paths.items():
        name = re.sub(r"\[\d+\]", "[]", path)
        seen[name] = seen.get(name, 0) + count
    rows = sorted(seen.items(), key=lambda row: -row[1])
    text = ", ".join(name or "(all)" for name, _count in rows[:4])
    return text + (f" and {len(rows) - 4} more" if len(rows) > 4 else "")


def compare(args):
    native, emulator = State(args.native, "nat"), State(args.emulator, "emu")
    if native.disc != emulator.disc:
        raise Error("the two files come from two different discs")
    schema, overlay_files, base = read_schema(native.disc, args.cpp)
    overlays = {}
    expected = read_expected(native.disc)
    known = {o.name for objects in schema.values() for o in objects}
    if args.object and args.object not in known:
        raise Error(f"there is no object {args.object}")
    library = Library(schema, base)
    results, total, compared, seen, wrong_overlay = {}, 0, 0, {}, []
    fixed = {}
    last = 0
    for number in passes(native, emulator):
        total, last = total + 1, number
        images, loaded = ["exe"], None
        if native.overlay is not None:
            overlays = overlays or read_overlays(overlay_files, native.disc)
            loaded = find_overlay(emulator.memory, overlays, base)
            if native.overlay != loaded:
                wrong_overlay.append((number, native.overlay, loaded))
            else:
                images.append(loaded)
        a, b = native.memory, emulator.memory
        for image in images:
            for o in schema[image]:
                seen[(image, o.name)] = True
                compared += 1
                if a[o.at:o.end] == b[o.at:o.end]:
                    continue
                found = (packet_differences(o, a, b) if o.name == PACKETS else
                         pool_differences(o, a, b) if (image, o.name) == ("vs", POOL) else
                         different(o.kind, a, b, o.at))
                rows = [row for row in found if not library.agrees(row[1], a, b, row[2])]
                if not rows:
                    continue        # only bytes between the members, or links
                result = results.setdefault((image, o.name), Result(number))
                result.count += 1
                for path, kind, at in rows:
                    result.members[path] = result.members.get(path, 0) + 1
                    if args.object == o.name:
                        print(f"pass {number}: {image} {o.name}{path} (0x{RAM + at:08X}): "
                              f"native {value(kind, a, at)}, emulator {value(kind, b, at)}")
        start = max(FIXED, max((o.end for o in schema["sm"]), default=0) + RAM if loaded == "sm" else 0)
        start = (start + PAGE - 1) // PAGE * PAGE
        for at in range(start - RAM, RAM_SIZE, PAGE):
            if a[at:at + PAGE] != b[at:at + PAGE]:
                fixed[RAM + at] = fixed.get(RAM + at, 0) + 1
        if native.scratchpad != emulator.scratchpad:
            fixed[SCRATCHPAD] = fixed.get(SCRATCHPAD, 0) + 1
    if not total:
        raise Error("the two files have no pass in common")
    # Read to the end, to know if the run came to its end.
    for state in (native, emulator):
        while state.number is not None and state.next():
            pass
    return report(args, native, emulator, dict(
        results=results, total=total, compared=compared, seen=seen, wrong_overlay=wrong_overlay, fixed=fixed, library=library.count,
        last=last, expected=expected))


def report(args, native, emulator, found):
    unknown = 0
    reasons = {}
    for (image, name), result in sorted(found["results"].items(), key=lambda row: (row[1].first, row[0])):
        left = dict(result.members)
        why = None
        for other, pattern, reason in found["expected"]:
            if other == image:
                hit = [path for path in left if pattern.fullmatch(name + path)]
                for path in hit:
                    del left[path]
                if hit:
                    why = reason
        if left:
            unknown += 1
        else:
            reasons[why] = reasons.get(why, 0) + 1
        if left or args.all:
            print(f"{'DIFF ' if left else 'known'} {image} {name}: from pass {result.first}, "
                  f"in {result.count} of {found['total']} passes, {len(left or result.members)} values: "
                  f"{short(left or result.members)}{'' if left else ': ' + why}")
    for number, one, other in found["wrong_overlay"][:3]:
        print(f"DIFF  pass {number}: the overlay is {one} in the native program, and {other} in the emulator")
    pages = found["fixed"]
    ram = sorted(p for p in pages if p != SCRATCHPAD)
    print(f"fixed RAM: {len(ram)} pages differ in one pass or more"
          + (f", from 0x{ram[0]:08X} to 0x{ram[-1] + PAGE - 1:08X}" if ram else "")
          + f". Scratchpad: it differs in {pages.get(SCRATCHPAD, 0)} passes")
    print(f"links and pointers to memory of the library: {found['library']}")
    for reason, count in sorted(reasons.items()):
        print(f"known: {count} objects: {reason}")
    for state in (native, emulator):
        if not state.ended:
            print(f"The run of {state.path} did not come to its end.")
    print(f"state: {native.disc}: {found['total']} passes to pass {found['last']}, {len(found['seen'])} objects, "
          f"{found['compared']} compares, {sum(reasons.values())} objects with a known difference, "
          f"{unknown} objects with a difference")
    return 1 if unknown or found["wrong_overlay"] or not (native.ended and emulator.ended) else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("native", help="the file of --state")
    parser.add_argument("emulator", help="the file of state_record.lua")
    parser.add_argument("--object", help="print each different value of this object")
    parser.add_argument("--all", action="store_true", help="also print the objects with a known difference")
    parser.add_argument("--cpp", default="cpp", help="the C preprocessor (default: cpp)")
    args = parser.parse_args()
    try:
        return compare(args)
    except (Error, names.Error, OSError) as e:
        print(f"state: {e}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())

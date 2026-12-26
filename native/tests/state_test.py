#!/usr/bin/env python3
"""The test of tools/native/state.py. It needs no disc: the two state files are invented.

    python3 native/tests/state_test.py --version us --cpp "clang -E" --out FOLDER

Each case puts one difference in the emulator file, or none. The tool must find each
difference that has no known reason, and it must not report the others. CTest runs it
(native/CMakeLists.txt).
"""
import argparse
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "native"))
import state  # noqa: E402


def state_file(path, disc, source, passes, ended=True):
    """PASSES is [(number, {address: bytes})]. The memory stays from pass to pass."""
    memory, text = bytearray(state.RAM_SIZE), b"DSSTATE1" + disc.encode() + b"\0\0" + source + b"\0"
    for number, changes in passes:
        pages = set()
        for address, data in changes.items():
            at = address - state.RAM
            memory[at:at + len(data)] = data
            pages.update(range(at // state.PAGE, (at + len(data) - 1) // state.PAGE + 1))
        text += b"PASS" + struct.pack("<III", number, 0, len(pages))
        for page in sorted(pages):
            at = page * state.PAGE
            text += struct.pack("<I", state.RAM + at) + memory[at:at + state.PAGE]
    with open(path, "wb") as f:
        f.write(text + (b"ENDS" if ended else b""))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    parser.add_argument("--cpp", required=True)
    parser.add_argument("--out", required=True)
    args = parser.parse_args()
    os.makedirs(args.out, exist_ok=True)
    schema, _files, base = state.read_schema(args.version, args.cpp)
    at = {o.name: o.address for o in schema["exe"]}
    size = {o.name: o.kind.size for o in schema["exe"]}

    def word(number):
        return struct.pack("<I", number)

    lost, link = word(state.NO_ADDRESS), word(state.NO_ADDRESS & 0xFFFFFF)
    library = base - 0x40               # after the last game object of the exe
    while any(o.address <= library < o.address + o.kind.size for o in schema["exe"]):
        library -= 4
    packets, table, tables = at[state.PACKETS], at["gOt1Tags"], at["gOt0"]
    # One packet of 4 words, and one of 5.
    # After them, a word of an old packet has a high byte that looks like a tag.
    color = word(0x28808080)
    chain = {packets: word(4 << 24 | 1) + color, packets + 20: word(5 << 24 | 2) + color,
             packets + 44: word(2 << 24 | 3)}
    quad = {packets: word(9 << 24 | 1) + word(0x2D808080)}
    shaded = {packets: word(12 << 24 | 1) + word(0x3C808080)}
    # One packet of 4 words, and then the end of an old triangle that looks like a line.
    old_line = {packets: word(4 << 24 | 1) + color, packets + 20: word(1 << 24) + word(0x44000000)}
    # name, the native memory, the emulator memory, the exit code, a text of the output
    cases = [
        ("same", {}, {}, 0, "0 objects with a difference"),
        ("number", {}, {at["gRngSeed"]: word(7)}, 1, "DIFF  exe gRngSeed: from pass 2, in 2 of 3 passes, 1 values"),
        ("last-byte", {}, {at["gSave"] + size["gSave"] - 1: b"\1"}, None, ""),
        ("known", {}, {at["gXaPosition"]: word(9)}, 0, "1 objects with a known difference"),
        ("link-library", {table: link}, {table: word(library & 0xFFFFFF)}, 0, "memory of the library: 2"),
        ("link-game", {table: link}, {table: word(packets & 0xFFFFFF)}, 1, "DIFF  exe gOt1Tags"),
        ("pointer-library", {tables + 4: lost}, {tables + 4: word(library)}, 0, "memory of the library: 2"),
        ("pointer-game", {tables + 4: lost}, {tables + 4: word(table)}, 1, "DIFF  exe gOt0: .*org"),
        ("packet-tag", chain, {**chain, packets + 20: word(5 << 24 | 99) + color}, 0, "0 objects with a difference"),
        ("packet-word", chain, {**chain, packets + 28: word(1)}, 1, "DIFF  exe gPacketAreas"),
        ("packet-free-half", quad, {**quad, packets + 30: b"\1\2"}, 0, "0 objects with a difference"),
        ("packet-texture", quad, {**quad, packets + 28: b"\1\2"}, 1, "DIFF  exe gPacketAreas"),
        ("packet-page", quad, {**quad, packets + 22: b"\1\2"}, 1, "DIFF  exe gPacketAreas"),
        ("packet-free-half-shaded", shaded, {**shaded, packets + 38: b"\1\2", packets + 50: b"\1\2"}, 0,
         "0 objects with a difference"),
        ("packet-color-shaded", shaded, {**shaded, packets + 34: b"\1\2"}, 1, "DIFF  exe gPacketAreas"),
        ("packet-old-line", old_line, {**old_line, packets + 24: word(0x44000001)}, 0, "0 objects with a difference"),
        ("packet-old", chain, {**chain, packets + 52: word(1)}, 0, "0 objects with a difference"),
        ("packet-length", chain, {**chain, packets + 20: word(6 << 24 | 2) + color}, 1, "DIFF  exe gPacketAreas"),
    ]
    bad = 0
    # The pool of the effects: one packet, and its link differs. Then the count, the code and a color differ.
    from types import SimpleNamespace
    for words, code, good in ((7, 0x26, True), (9, 0x2E, True), (9, 0x36, True), (12, 0x3E, True),
                              (9, 0x3E, False), (7, 0x36, False), (4, 0x2A, False)):
        packet = bytes([1, 2, 3, words, 128, 128, 128, code]) + bytes(4 * words - 4)
        o = SimpleNamespace(at=0, end=len(packet))
        for at, expected in ((0, not good), (3, True), (4, True), (7, True)):
            other = packet[:at] + bytes([packet[at] ^ 0x40]) + packet[at + 1:]
            found = bool(list(state.pool_differences(o, other, packet)))
            if found != expected:
                print(f"FAIL pool: {words} words, code {code:#x}, byte {at}")
                bad += 1

    def run(name, code, text):
        files = [os.path.join(args.out, f"{name}.{end}") for end in ("nat", "emu")]
        done = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "state.py"), *files,
                               "--cpp", args.cpp], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        output = done.stdout.decode("utf-8", "replace")
        good = done.returncode == code and state.re.search(text, output)
        print(f"{'ok  ' if good else 'FAIL'} {name}: exit code {done.returncode}")
        if not good:
            print(output)
        return not good

    for name, native, emulator, code, text in cases:
        for end, source, memory in (("nat", b"nat", native), ("emu", b"emu", emulator)):
            # The native file has one more pass, which the tool must not use.
            passes = [(1, {}), (2, memory), (3, {})] + ([(4, {packets: b"\xff" * 64})] if end == "nat" else [])
            state_file(os.path.join(args.out, f"{name}.{end}"), args.version, source, passes)
        bad += run(name, 1 if code is None else code, text)

    state_file(os.path.join(args.out, "cut.nat"), args.version, b"nat", [(1, {})])
    state_file(os.path.join(args.out, "cut.emu"), args.version, b"emu", [(1, {}), (2, {packets: b"\1"})], False)
    with open(os.path.join(args.out, "cut.emu"), "r+b") as f:
        f.truncate(os.path.getsize(f.name) - 100)
    bad += run("cut", 1, "did not come to its end")
    state_file(os.path.join(args.out, "no-pass.nat"), args.version, b"nat", [(1, {})])
    state_file(os.path.join(args.out, "no-pass.emu"), args.version, b"emu", [(2, {})])
    bad += run("no-pass", 2, "no pass in common")
    other = "jp" if args.version == "us" else "us"
    state_file(os.path.join(args.out, "discs.nat"), args.version, b"nat", [(1, {})])
    state_file(os.path.join(args.out, "discs.emu"), other, b"emu", [(1, {})])
    bad += run("discs", 2, "two different discs")
    print(f"{bad} cases are wrong")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python
"""Measure code-generation habits that tell PS1 compilers apart.

    python tools/codegen_fingerprint.py build/x/JOB/CM.X --raw
    python tools/codegen_fingerprint.py build/x/SLUS_007.34 --end 0x8001E2E0

Reads a PS-X EXE (or a raw overlay with --raw) and counts, in the range
given:

- global accesses: a `lui` of an address in 0x8001xxxx-0x8020xxxx and the
  first load, store or addiu that uses it. "at" means `lui $at` with the
  access right after it, which is how an assembler expands a macro
  (GCC 2.6/2.7 with ASPSX or GNU as). "split" means the compiler wrote
  the %hi/%lo pair itself, often in another register and scheduled apart
  (GCC 2.8 and later).
- divisions, and how many have a `break` trap in the five words after.
- loads and stores based on $gp.

Standard library only. It reads the file and writes nothing.
"""
import argparse
import struct

LOADS_STORES = set(range(0x20, 0x2F))


def measure(words):
    at = split = held = 0
    div = trapped = gp = 0
    for i, x in enumerate(words):
        op = x >> 26
        if op in LOADS_STORES and (x >> 21) & 31 == 28:
            gp += 1
        if op == 0 and (x & 0x3F) in (0x1A, 0x1B) and (x >> 6) & 0x3FF == 0:
            div += 1
            if any(y >> 26 == 0 and (y & 0x3F) == 0x0D for y in words[i + 1:i + 6]):
                trapped += 1
        if op != 0x0F or not 0x8001 <= (x & 0xFFFF) <= 0x8020:
            continue
        rt = (x >> 16) & 31
        for j in range(i + 1, min(i + 12, len(words))):
            y = words[j]
            yop = y >> 26
            if (yop in LOADS_STORES or yop == 0x09) and (y >> 21) & 31 == rt:
                if rt == 1 and j == i + 1:
                    at += 1
                else:
                    split += 1
                    held += 16 <= rt <= 23
                break
            if (y >> 16) & 31 == rt and yop not in LOADS_STORES and yop != 0:
                break
    return at, split, held, div, trapped, gp


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("file")
    p.add_argument("--raw", action="store_true", help="no PS-X EXE header (an overlay)")
    p.add_argument("--base", type=lambda s: int(s, 0), help="load address of a raw file")
    p.add_argument("--start", type=lambda s: int(s, 0), help="first address to measure")
    p.add_argument("--end", type=lambda s: int(s, 0), help="address to stop at")
    a = p.parse_args()
    data = open(a.file, "rb").read()
    if a.raw:
        base = a.base or 0
    else:
        if data[:8] != b"PS-X EXE":
            raise SystemExit("%s: not a PS-X EXE (use --raw for an overlay)" % a.file)
        base = struct.unpack_from("<I", data, 0x18)[0]
        data = data[0x800:]
    lo = (a.start - base) if a.start is not None else 0
    hi = (a.end - base) if a.end is not None else len(data)
    chunk = data[lo:hi]
    words = struct.unpack_from("<%dI" % (len(chunk) // 4), chunk)
    at, split, held, div, trapped, gp = measure(words)
    total = at + split or 1
    print("words measured        %d" % len(words))
    print("global accesses       %d via lui $at (%.1f%%), %d split by the compiler (%d with the %%hi in s0-s7)"
          % (at, 100.0 * at / total, split, held))
    print("divisions             %d, %d with a break trap after them" % (div, trapped))
    print("$gp loads and stores  %d" % gp)


if __name__ == "__main__":
    main()

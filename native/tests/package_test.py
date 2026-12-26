#!/usr/bin/env python3
"""The test of the checks of tools/native/package.py. It needs no disc, no program and no Windows.

    python3 native/tests/package_test.py
"""
import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))),
                                "tools", "native"))
import package


def program(dlls, late=()):
    """A small 64-bit PE file with one section. It loads DLLS, and LATE later."""
    names, tables = b"", []
    start = 0x1000
    lists = 20 * (len(dlls) + 1), 32 * (len(late) + 1)
    for group in (dlls, late):
        places = []
        for name in group:
            places.append(start + sum(lists) + len(names))
            names += name.encode("ascii") + b"\0"
        tables.append(places)
    body = b"".join(struct.pack("<12xII", place, 0) for place in tables[0]) + bytes(20)
    body += b"".join(struct.pack("<II24x", 1, place) for place in tables[1]) + bytes(32) + names
    entries = [0] * 32
    entries[2], entries[26] = start, start + lists[0]
    optional = struct.pack("<H110x32I", 0x20B, *entries)
    head = b"MZ".ljust(0x3C, b"\0") + struct.pack("<I", 0x40)
    head += b"PE\0\0" + struct.pack("<HH12xHH", 0x8664, 1, len(optional), 0) + optional
    head += struct.pack("<8sIIII16x", b".rdata", len(body), start, len(body), 0x400)
    return head.ljust(0x400, b"\0") + body


def stops(work, *words):
    try:
        work(*words)
    except package.PackageError:
        return True
    return False


def main():
    noise = b"".join(hashlib.sha256(bytes([i])).digest() for i in range(8))
    reverb = package.reverb_table()[1]
    alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ".encode("utf-16-le")
    good = ["KERNEL32.dll", "api-ms-win-crt-heap-l1-1-0.dll"]
    cases = {
        "the DLLs of Windows are good": package.check_dlls(program(good)) == 2,
        "a DLL that loads later counts": package.check_dlls(program(good, ["USER32.dll"])) == 3,
        "another DLL stops": stops(package.check_dlls, program(good + ["libwinpthread-1.dll"])),
        "another DLL that loads later stops": stops(package.check_dlls, program(good, ["SDL3.dll"])),
        "no DLL stops": stops(package.check_dlls, program([])),
        "another file stops": stops(package.check_dlls, b"PS-X EXE".ljust(0x400, b"\0")),
        "a path stops": stops(package.check_paths, b"..c:/users/Me/x.c..", ["C:\\Users\\me"]),
        "a path with the other bar stops": stops(package.check_paths, b"..C:\\Users\\me\\x.c..", ["C:/Users/me"]),
        "no path is good": not stops(package.check_paths, b"src/main/data.c", ["C:/Users/me"]),
        "a part of the disc is found": package.find_parts(b"abc" + noise[32:64] + b"d", [("F", noise)]) == ["F at 0x20"],
        "a part next to a reverb is found": package.find_parts(reverb + noise[:32], [("F", reverb + noise)]) == ["F at 0x40"],
        "other data is not found": package.find_parts(noise[:128], [("F", noise[128:])]) == [],
        "a reverb is not game data": package.find_parts(b"x" + reverb, [("F", reverb)]) == [],
        "an alphabet is not game data": package.find_parts(alphabet, [("F", alphabet)]) == [],
    }
    for name, is_good in cases.items():
        print(f"{'ok  ' if is_good else 'FAIL'} {name}")
    if not all(cases.values()):
        raise SystemExit("package_test: FAILED")
    print(f"package_test: {len(cases)} cases are good")


if __name__ == "__main__":
    main()

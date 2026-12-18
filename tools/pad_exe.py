#!/usr/bin/env python3
"""Pad a PS-X EXE to the size that its header gives: 0x800 + the text size.

The US exe stores its BSS as zeros, so the text size in its header covers
BSS (docs/overlays.md, "A correction to the exe size"). The JP exe stores
only the start of its BSS, up to a 2 KB edge. objcopy does not write BSS,
so this script adds the zeros. It stops if the file is already larger
than the header says.
"""
import struct
import sys


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: pad_exe.py EXE", file=sys.stderr)
        return 2
    path = sys.argv[1]
    with open(path, "rb") as f:
        data = f.read()
    if data[:8] != b"PS-X EXE":
        print(f"pad_exe: {path} is not a PS-X EXE", file=sys.stderr)
        return 1
    want = 0x800 + struct.unpack_from("<I", data, 0x1C)[0]
    if len(data) > want:
        print(f"pad_exe: {path} is {len(data):#x} bytes, more than the {want:#x} in its header",
              file=sys.stderr)
        return 1
    with open(path, "ab") as f:
        f.write(b"\0" * (want - len(data)))
    return 0


if __name__ == "__main__":
    sys.exit(main())

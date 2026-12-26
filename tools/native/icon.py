#!/usr/bin/env python3
"""Make the icon of the native program for Windows.

    python3 tools/native/icon.py --out build/dragon-seeds.ico

We drew the picture below for this program: a seed with two leaves and the eye of a dragon. It is
not from the game. Git holds the drawing as text, and CMake makes the .ico file for the Windows
build (native/CMakeLists.txt). Each size is the same drawing with larger pixels.
"""
import argparse
import struct
import zlib

COLORS = {
    ".": (0, 0, 0, 0),
    "o": (24, 30, 44, 255),       # the edge
    "g": (62, 140, 84, 255),      # a leaf
    "G": (122, 200, 112, 255),    # the light side of a leaf
    "s": (214, 120, 48, 255),     # the seed
    "S": (255, 196, 84, 255),     # the light side of the seed
    "d": (158, 74, 40, 255),      # the dark side of the seed
    "w": (250, 244, 214, 255),    # the eye
}
DRAWING = """
.oo..........oo.
oGgo........ogGo
oGGgo......ogGGo
.oGGgo....ogGGo.
..ooGgoooogGoo..
....oSSSsssdo...
...oSSSSsssddo..
..oSSSsssssssdo.
..oSSoooooossdo.
..oSowwoowwosdo.
..oSowwoowwosdo.
..osSoooooossdo.
...osssssssddo..
....ossssdddo...
.....oosddoo....
.......ooo......
""".split()
SIZES = (16, 32, 48, 256)


def pixels(size):
    """The rows of the picture, from the top."""
    scale = size // 16
    return [[COLORS[letter] for letter in row for _ in range(scale)] for row in DRAWING for _ in range(scale)]


def bitmap(size):
    """An image of an .ico file: a bitmap with 32 bits for a pixel, and an empty mask."""
    head = struct.pack("<IiiHHIIiiII", 40, size, size * 2, 1, 32, 0, 0, 0, 0, 0, 0)
    body = b"".join(bytes((b, g, r, a)) for row in reversed(pixels(size)) for r, g, b, a in row)
    return head + body + bytes((size + 31) // 32 * 4 * size)


def png(size):
    """The same as a PNG. Windows uses this form for the size 256."""
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    rows = b"".join(b"\0" + b"".join(map(bytes, row)) for row in pixels(size))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))


def icon():
    images = [png(size) if size == 256 else bitmap(size) for size in SIZES]
    out = struct.pack("<HHH", 0, 1, len(images))
    place = len(out) + 16 * len(images)
    for size, image in zip(SIZES, images):
        out += struct.pack("<BBBBHHII", size % 256, size % 256, 0, 0, 1, 32, len(image), place)
        place += len(image)
    return out + b"".join(images)


def main():
    parser = argparse.ArgumentParser(description="Make the icon of the native program for Windows.")
    parser.add_argument("--out", required=True, help="the .ico file")
    parser.add_argument("--png", help="also write the largest picture to this .png file, to look at it")
    args = parser.parse_args()
    if len(DRAWING) != 16 or any(len(row) != 16 for row in DRAWING):
        raise SystemExit("icon: the drawing must have 16 rows of 16 letters")
    with open(args.out, "wb") as file:
        file.write(icon())
    if args.png:
        with open(args.png, "wb") as file:
            file.write(png(256))


if __name__ == "__main__":
    main()

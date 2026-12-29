#!/usr/bin/env python3
"""The test of the wide picture (native/platform/wide_select.h, docs/widescreen.md).

    python3 native/tests/wide_test.py --version us --program PROGRAM --disc CUE --out FOLDER

It plays the demo battle with the ratio 4:3 and with each wide ratio. The 320 columns in the center must be
the same in each compared picture, and the passes, their times and the sound calls too. The GPU words must
differ, because the wide picture has more polygons, and they must have room in the memory of the game. The
sides must have a picture in the battle, and they must be black at the title. FOLDER then holds pictures from the disc of the player (CLAUDE.md, rule 1).
"""
import argparse
import concurrent.futures
import os
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "native"))
import media  # noqa: E402

RATIOS = {"16:10": 32, "16:9": 53, "21:9": 120}     # the columns at each side
PACKET_WORDS = 84000 // 4   # one of the two parts of gPacketAreas
PASSES = "1-9999/20"
TITLE_FRAMES = 1300     # the title is on the screen after this number of vertical blanks
FEW_COLORS = 8          # a side column of the arena has more colors than this


def read_bmp(path):
    """The rows of a picture, from the top. A pixel has three bytes."""
    with open(path, "rb") as f:
        data = f.read()
    start, width, height = struct.unpack_from("<I", data, 10)[0], *struct.unpack_from("<ii", data, 18)
    size = (width * 3 + 3) & ~3
    rows = [data[start + y * size:start + y * size + width * 3] for y in reversed(range(height))]
    return width, height, [[row[x * 3:x * 3 + 3] for x in range(width)] for row in rows]


def main():
    parser = argparse.ArgumentParser(description="Test the wide picture.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    for name in ("--program", "--disc", "--out"):
        parser.add_argument(name, required=True)
    parser.add_argument("--home", help="a home folder with the game data of the disc. The default is a new one in FOLDER")
    args = parser.parse_args()
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.abspath(args.home or os.path.join(args.out, "home")), 0

    def program(*options):
        done = subprocess.run([args.program, "--disc", args.disc, *options], stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {options}: {done.returncode} {ascii(done.stdout[-500:])}")

    def play(name, ratio, *options):
        path = os.path.join(args.out, name)
        program("--data", os.path.join(home, "cache", args.version, "data"), "--ratio", ratio, "--input",
                os.path.join(ROOT, "native", "tests", f"demo-{args.version}.txt"), "--picture", path + ".bmp", *options)
        return path

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    if not args.home:
        program("--prepare", "--home", home)
    names = {ratio: "wide-" + ratio.replace(":", "-") for ratio in RATIOS}
    with concurrent.futures.ThreadPoolExecutor(5) as pool:
        runs = [pool.submit(play, name, ratio, "--media", os.path.join(args.out, name + ".media"), "--media-passes", PASSES)
                for ratio, name in {"4:3": "retail", **names}.items()]
        title = pool.submit(play, "title", "21:9", "--frames", str(TITLE_FRAMES)).result()
        retail, *wides = (run.result() for run in runs)

    a = media.Media(retail + ".media", "nat")
    _, _, center = read_bmp(retail + ".bmp")
    for (ratio, columns), wide in zip(RATIOS.items(), wides):
        print(ratio)
        check_battle(check, a, center, wide, columns)
    width, _, rows = read_bmp(title + ".bmp")
    sides = [*range(RATIOS["21:9"]), *range(width - RATIOS["21:9"], width)]
    check("the sides are black at the title", all(row[x] == b"\0\0\0" for row in rows for x in sides))
    check("the title has a picture", any(pixel != b"\0\0\0" for row in rows for pixel in row))
    sys.exit(1 if bad else 0)


def check_battle(check, a, retail_center, wide, columns):
    """Compare the battle of the file WIDE with the retail one. A is the media of the retail picture."""
    b = media.Media(wide + ".media", "nat")
    wrong = [n for n in a.pictures if n not in b.pictures or a.pictures[n].data != b.pictures[n].data]
    check("the center of each picture is the same", a.pictures and not wrong, f"{len(a.pictures)} pictures, {len(wrong)} differ {wrong[:5]}")
    check("the passes and their times are the same", a.ended and b.ended and a.times == b.times)
    check("the sound calls are the same", a.calls == b.calls)
    check("the wide battle has more GPU words", sum(w[1] for w in b.work) > sum(w[1] for w in a.work))
    most = max(w[1] for w in b.work)
    check("the packets have room", most < PACKET_WORDS, f"{max(w[1] for w in a.work)} words in one pass, and now {most} of {PACKET_WORDS}")

    width, height, rows = read_bmp(wide + ".bmp")
    check("the size of the wide picture", (width, height) == (320 + 2 * columns, 240), f"{width} x {height}")
    sides = [*range(columns), *range(width - columns, width)]
    empty = [x for x in sides if len({row[x] for row in rows}) <= FEW_COLORS]
    check("each side column has a picture in the battle", not empty, f"{len(empty)} are empty {empty[:5]}")
    check("the center of the last picture", [row[columns:-columns] for row in rows] == retail_center)


if __name__ == "__main__":
    main()

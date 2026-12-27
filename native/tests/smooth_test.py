#!/usr/bin/env python3
"""The test of the smooth battles (native/platform/smooth_battle.h, docs/frame-rate.md).

    python3 native/tests/smooth_test.py --version us --program PROGRAM --disc CUE --out FOLDER

It plays the demo battle with and without them, with 4:3 and with 16:9. The game must not change: its memory,
its GPU words, its pictures, its sound calls and its times are the same. The pictures between two pictures of
the game must be there, and each must be between its two neighbors. FOLDER then holds pictures and memory from
the disc of the player (CLAUDE.md, rule 1).
"""
import argparse
import concurrent.futures
import filecmp
import os
import shutil
import subprocess
import sys

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "native", "tests"))
from wide_test import RATIOS  # noqa: E402

FIRST, LAST = 1786, 1846    # these passes have a camera that turns, two fighters and effects
# On US, an explosion is in front of a fighter in these passes, at these rows and columns. With a wrong depth, the
# fighter comes in front of it only in the pictures between two others: 64 to 146 pixels (2026-12-27).
EXPLOSION, EXPLOSION_PLACE, MOST_WRONG = range(1786, 1789), (slice(115, 150), slice(75, 105)), 20
MOST_FARTHER = 1.25         # a picture between two others is not farther from one of them than this part of their distance


def read_bmp(path):
    with open(path, "rb") as f:
        data = f.read()
    start = int.from_bytes(data[10:14], "little")
    width, height = (int.from_bytes(data[i:i + 4], "little") for i in (18, 22))
    size = (width * 3 + 3) & ~3
    return np.frombuffer(data, np.uint8, size * height, start).reshape(height, size)[::-1, :width * 3].reshape(height, width, 3).astype(int)


def wrong_pixels(before, middle, after):
    """The count of pixels that are different from the two neighbors, where these agree."""
    def step(a, b):
        return abs(a - b).sum(2)
    return int(((step(before, middle) > 90) & (step(middle, after) > 90) & (step(before, after) < 50)).sum())


def main():
    parser = argparse.ArgumentParser(description="Test the smooth battles.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    for name in ("--program", "--disc", "--out"):
        parser.add_argument(name, required=True)
    args = parser.parse_args()
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.join(args.out, "home"), 0

    def program(*options):
        done = subprocess.run([args.program, "--disc", args.disc, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {options}: {done.returncode} {ascii(done.stdout[-500:])}")

    def play(ratio, smooth):
        path = os.path.join(args.out, f"{ratio.replace(':', '-')}-{smooth}")
        program("--data", os.path.join(home, "cache", args.version, "data"), "--ratio", ratio, "--smooth-battles", smooth,
                "--input", os.path.join(ROOT, "native", "tests", f"demo-{args.version}.txt"), "--state", path + ".state",
                "--state-passes", "1-9999/20", "--media", path + ".media", "--media-passes", "1-9999/20",
                "--picture", path + ".bmp", "--picture-passes", f"{FIRST}-{LAST}/1")
        return path

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    program("--prepare", "--home", home)
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        runs = {(ratio, smooth): pool.submit(play, ratio, smooth) for ratio in ("4:3", "16:9") for smooth in ("no", "yes")}
        paths = {key: run.result() for key, run in runs.items()}

    middles = {}
    for ratio in ("4:3", "16:9"):
        print(ratio)
        off, on = paths[ratio, "no"], paths[ratio, "yes"]
        check("the memory of the game is the same", filecmp.cmp(off + ".state", on + ".state", False))
        check("the GPU words, the pictures, the sound and the times are the same", filecmp.cmp(off + ".media", on + ".media", False))
        passes = range(FIRST, LAST + 1)
        same = [n for n in passes if filecmp.cmp(f"{off}-{n}.bmp", f"{on}-{n}.bmp", False)]
        check("each picture of the game is the same", len(same) == len(passes), f"{len(same)} of {len(passes)}")
        check("no picture between two others without the option", not any(os.path.exists(f"{off}-{n}-between.bmp") for n in passes))
        middles[ratio] = {n: read_bmp(f"{on}-{n}-between.bmp") for n in passes if os.path.exists(f"{on}-{n}-between.bmp")}
        check("the pictures between two others", len(middles[ratio]) >= len(passes) - 3, f"{len(middles[ratio])} of {len(passes)}")
        far, new, most = [], 0, 0
        for n, middle in middles[ratio].items():
            if n == LAST:
                continue
            before, after = read_bmp(f"{on}-{n}.bmp"), read_bmp(f"{on}-{n + 1}.bmp")
            step, a, b = (abs(x - y).mean() for x, y in ((before, after), (before, middle), (middle, after)))
            new += a > 0 and b > 0
            most = max(most, max(a, b) / step if step else 0)
            if max(a, b) > step * MOST_FARTHER:
                far.append(n)
        check("they are new pictures", new >= len(middles[ratio]) * 3 // 4, f"{new} are equal to no neighbor")
        check("each one is between its neighbors", not far, f"the largest part of the distance is {most:.2f} {far[:5]}")
        if args.version == "us":
            side = RATIOS["16:9"] if ratio == "16:9" else 0
            rows, places = EXPLOSION_PLACE
            place = rows, slice(places.start + side, places.stop + side)
            wrong = [wrong_pixels(read_bmp(f"{on}-{n}.bmp")[place], middles[ratio][n][place], read_bmp(f"{on}-{n + 1}.bmp")[place])
                     if n in middles[ratio] else 9999 for n in EXPLOSION]
            check("the explosion stays in front of the fighter", max(wrong) <= MOST_WRONG, f"{wrong} wrong pixels")
    columns = RATIOS["16:9"]
    wrong = [n for n, middle in middles["4:3"].items()
             if n not in middles["16:9"] or (middles["16:9"][n][:, columns:-columns] != middle).any()]
    check("the center of each wide one is the same", middles["4:3"] and not wrong, f"{len(wrong)} differ {wrong[:5]}")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()

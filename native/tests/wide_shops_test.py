#!/usr/bin/env python3
"""The test of the junk shop with the wide picture (include/wide.h, docs/widescreen.md).

    python3 native/tests/wide_shops_test.py --version us --program PROGRAM --disc CUE --out FOLDER

It plays the input of the shops with 4:3 and with each wide ratio, and compares each word for the GPU.
The number of the words must be the same. A word can differ only if it is the place of a corner or of a
sprite: then its line is the same, and its column moves by the columns of one side. So nothing is drawn
more, or less, or at another height. The passes, their times, the sound calls and the memory card must be the
same too. The sides must have a picture in the junk shop, and they must be black on the map. FOLDER then holds
pictures from the disc of the player (CLAUDE.md, rule 1).
"""
import argparse
import concurrent.futures
import os
import shutil
import subprocess
import sys

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "native"))
import media  # noqa: E402
from wide_test import RATIOS, read_bmp  # noqa: E402

MAP_PASS, SHOP_PASS = 700, 820      # the map, and a text of the junk shop, on the two discs
POLY_FT4 = 0x2C                     # the code of the packet. The game sets no value in a half of two of its words
POLY_FT4_HALVES = (7, 9)            # the places of these words after the word of the code


def read_words(path):
    """The ports and the words of a file of --gpu-log. Each line has the same length."""
    data = np.fromfile(path, "u1")
    data = data.reshape(-1, 12 if data[10] == 13 else 11)
    digits = data[:, 2:10].astype(np.int64)
    digits = np.where(digits > 57, digits - 87, digits - 48)
    return data[:, 0], (digits << np.arange(28, -1, -4)).sum(1)


def is_unused(words, others, at):
    """1 if the two words differ only in the half that the GPU does not read."""
    return (words[at] ^ others[at]) & 0xFFFF == 0 and any(words[at - n] >> 24 & ~3 == POLY_FT4 for n in POLY_FT4_HALVES)


def column(words):
    return ((words & 0xFFFF) ^ 0x8000) - 0x8000


def main():
    parser = argparse.ArgumentParser(description="Test the junk shop with the wide picture.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    for name in ("--program", "--disc", "--out"):
        parser.add_argument(name, required=True)
    args = parser.parse_args()
    args.out, args.program, args.disc = (os.path.abspath(path) for path in (args.out, args.program, args.disc))
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.join(args.out, "home"), 0
    script = os.path.join(ROOT, "native", "tests", f"shops-{args.version}.txt")
    with open(script, encoding="utf-8") as f:
        lines = f.read().splitlines()

    def run(*command):
        done = subprocess.run(command, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {command}: {done.returncode} {ascii(done.stdout[-500:])}")

    def play(name, ratio, source, *options):
        path = os.path.join(args.out, name)
        shutil.copyfile(os.path.join(args.out, "card.mcd"), path + ".mcd")
        run(args.program, "--disc", args.disc, "--data", os.path.join(home, "cache", args.version, "data"), "--ratio", ratio,
            "--input", source, "--card1", path + ".mcd", *options)
        return path

    def play_all(name, ratio):
        path = os.path.join(args.out, name)
        return play(name, ratio, script, "--gpu-log", path + ".gpu", "--media", path + ".media", "--media-passes", "1-1/1")

    def picture(ratio, end):
        """The rows of the screen in the pass END."""
        name = f"{ratio.replace(':', '-')}-{end}"
        source = os.path.join(args.out, name + ".txt")
        with open(source, "w", encoding="utf-8") as f:
            f.write("\n".join([line for line in lines if not line[:1].isdigit() or int(line.split()[0]) < end] + [f"{end} end", ""]))
        return read_bmp(play(name, ratio, source, "--picture", os.path.join(args.out, name + ".bmp")) + ".bmp")[2]

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    run(args.program, "--disc", args.disc, "--prepare", "--home", home)
    run(sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version, "--player", "3",
        os.path.join(args.out, "card.mcd"))
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        runs = {ratio: pool.submit(play_all, "all-" + ratio.replace(":", "-"), ratio) for ratio in ("4:3", *RATIOS)}
        pictures = {(ratio, end): pool.submit(picture, ratio, end) for ratio in RATIOS for end in (MAP_PASS, SHOP_PASS)}
    retail = runs["4:3"].result()
    ports, words = read_words(retail + ".gpu")
    a = media.Media(retail + ".media", "nat")
    with open(retail + ".mcd", "rb") as f:
        card = f.read()
    for ratio, columns in RATIOS.items():
        print(ratio)
        wide = runs[ratio].result()
        wide_ports, wide_words = read_words(wide + ".gpu")
        b = media.Media(wide + ".media", "nat")
        same = len(words) == len(wide_words) and bool((ports == wide_ports).all())
        check("the number of the GPU words is the same", same, f"{len(words)} and {len(wide_words)}")
        if same:
            at = np.flatnonzero(words != wide_words)
            at = at[[not is_unused(words, wide_words, i) for i in at]]
            moves = column(wide_words[at]) - column(words[at])
            wrong = at[(np.abs(moves) != columns) | (words[at] >> 16 != wide_words[at] >> 16)]
            check("each other word is a place that moves by one side", not len(wrong), f"{len(wrong)} are not {wrong[:5]}")
            left, right = int((moves < 0).sum()), int((moves > 0).sum())
            check("places move to the two sides", left and right, f"{left} to the left, {right} to the right")
        check("the passes and their times are the same", a.ended and b.ended and a.times == b.times)
        check("the sound calls are the same", a.calls == b.calls)
        with open(wide + ".mcd", "rb") as f:
            check("the memory card is the same", f.read() == card)
        for end, name in ((MAP_PASS, "black on the map"), (SHOP_PASS, "not black in the junk shop")):
            rows = pictures[ratio, end].result()
            for side in (slice(None, columns), slice(-columns, None)):
                black = all(pixel == b"\0\0\0" for row in rows for pixel in row[side])
                check(f"a side is {name}", black == (end == MAP_PASS))
    for path in [retail] + [run.result() for run in runs.values()]:
        if os.path.exists(path + ".gpu"):
            os.remove(path + ".gpu")    # 80 MB each
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()

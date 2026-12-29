#!/usr/bin/env python3
"""The test of the scenes of the town with the wide picture (include/wide.h, docs/widescreen.md).

    python3 native/tests/wide_shops_test.py --input shops --version us --program PROGRAM --disc CUE --out FOLDER

It plays one input (SCENES) with 4:3 and with each wide ratio, and compares each word for the GPU. The
number of the words must be the same, except for the two black boxes of Wide_CoverSides and the blue boxes of
Wide_SortPanelSides. A word can differ
only if it is one of these:

- The place of a corner or of a sprite. Its line is the same, and its column moves by the columns of one side.
- The width of a box that goes to the two edges.
- The place of a glyph of a dialogue on the US disc, or of a button in that dialogue. It can also go up to the
  end of a row before it.
- The two columns of the drawing area that cuts the dragon of the map. They move by one side to the left.
- With --input training, the place of the picture that slides in. It moves by one side or less.
- With --input lab, the places of the name entry while it slides. They move to the left by one side or less.

So nothing is drawn more or less. The passes, their times, the sound calls and the memory card must be the
same too. An input with a battle ends before it, because wide_test.py tests the battles. The input lab is a new
game with no card: its test has the scenes before and after the first battle, and not the words of the battle
(BATTLE). There, the panels of the name entry slide by one side more. The sides must
have a picture in some passes (SIDE_PASSES). FOLDER then holds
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

# The input: the player of card_make.py, and the last pass for the US disc and for the JP disc (0: all passes)
SCENES = {
    "shops": (3, 0, 0),
    "shops-poor": (13, 0, 0),
    "breeding": (4, 0, 0),
    "nursery": (5, 0, 0),
    "biobank": (15, 4900, 3580),
    "training": (3, 5520, 4600),
    "tournament": (6, 2500, 2165),
    "bets": (6, 1900, 1950),
    "forest": (8, 0, 0),
    "home": (9, 0, 0),
    "lab": (None, 6900, 7000),
}
BATTLE = {"lab": ((4082, 6229), (4462, 6339))}  # the first pass and the end of the battle, for the US disc and for the JP disc
FOREST_CARD = 11                    # the player for the card in slot 2 of the forest
PICTURE_WIDTH, PICTURE_HEIGHT = 320, 240
BOX = 0x60                          # the code of the packet of a box. Its words: the color, the place, the size
BLACK_BOX = BOX << 24
PANEL_BOX = (BOX | 2) << 24 | 0x4B1900        # the box of Wide_SortPanelSides
GP1_SHOW = 5                        # the command that shows a picture, one time in each pass
# The passes where the sides have a picture, for the US disc and for the JP disc
SIDE_PASSES = {
    "shops": ({700: "on the map", 820: "in the junk shop"},) * 2,
    "lab": ({3100: "on the field before the battle", 6250: "on the field after the battle"},
            {3700: "on the field before the battle", 6360: "on the field after the battle"}),
}
SCENE_MAX = 53                      # with 21:9, the shop has the places of 16:9 (platform/wide.c)
# The dialogue of the US disc, from the place of its first glyph: the glyph, its row, and the rows of a page
GLYPH_WIDTH, ROW_HEIGHT, ROWS, ROW_GLYPHS = 8, 16, 3, 19
TEXT_TOPS = (0xB0, 0xAC)            # the first line of the text in the scenes, and in the two training games
COVER_BEFORE = 1                    # the words of the packet of a box before its color
GLYPH_LOW = 2                       # Text_DrawGlyph draws some small letters 2 lines lower
POLY_FT4 = 0x2C                     # the code of the packet. The game sets no value in a half of two of its words
POLY_FT4_HALVES = (7, 9)            # the places of these words after the word of the code


def read_words(path):
    """The ports and the words of a file of --gpu-log. Each line has the same length."""
    data = np.fromfile(path, "u1")
    data = data.reshape(-1, 12 if data[10] == 13 else 11)
    words = np.zeros(len(data), np.int64)
    for i in range(2, 10):      # one digit at a time: a long run has 24 million words
        digits = data[:, i]
        words = words << 4 | np.where(digits > 57, digits - 87, digits - 48)
    return data[:, 0].copy(), words


def is_unused(words, others, at):
    """1 if the two words differ only in the half that the GPU does not read."""
    return (words[at] ^ others[at]) & 0xFFFF == 0 and any(words[at - n] >> 24 & ~3 == POLY_FT4 for n in POLY_FT4_HALVES)


def column(words):
    return ((words & 0xFFFF) ^ 0x8000) - 0x8000


def row(words):
    return ((words >> 16) ^ 0x8000) - 0x8000


def area_column(words):
    """The column of a drawing area. The bit 19 makes it 1024 less (platform/gpu.h)."""
    return (words & 0x3FF) - (words >> 19 & 1) * 1024


def is_area(words, others, columns):
    """The words 0xE3 and 0xE4 of an area that moves by one side to the left."""
    lines = 0xFFF7FC00      # the command and the lines
    return (np.isin(words >> 24, (0xE3, 0xE4)) & (words & lines == others & lines)
            & (area_column(others) == area_column(words) - columns))


def without_battle(ports, words, first, end):
    """The words with no words of the passes FIRST to END."""
    shows = np.flatnonzero((ports == ord("1")) & (words >> 24 == GP1_SHOW))
    keep = np.ones(len(words), bool)
    keep[shows[first]:shows[end]] = False
    return ports[keep], words[keep]


def is_text(words, others, columns):
    """The places that are glyphs of a dialogue in a longer row, or the arrow after it."""
    more = columns // GLYPH_WIDTH * GLYPH_WIDTH
    # From the first glyph of the page: the center of the picture is the column 160 and the line 120.
    old, new = column(words) - (8 - 160), column(others) - (8 - 160 - columns)
    glyph = np.zeros(len(words), bool)
    for top in TEXT_TOPS:
        old_row, new_row = row(words) - (top - 120), row(others) - (top - 120)
        glyph |= ((old >= 0) & (old < ROW_GLYPHS * GLYPH_WIDTH) & (new >= 0) & (new < ROW_GLYPHS * GLYPH_WIDTH + more)
                  & (old % GLYPH_WIDTH == 0) & (new % GLYPH_WIDTH == 0) & (old_row >= 0) & (old_row < ROWS * ROW_HEIGHT)
                  & np.isin(old_row % ROW_HEIGHT, (0, GLYPH_LOW)) & (new_row % ROW_HEIGHT == old_row % ROW_HEIGHT)
                  & (new_row >= 0) & (new_row <= old_row))
    return glyph | ((old == 160) & (new == 160 + more) & (row(words) == 0x58) & (row(others) == row(words)))


def without_covers(ports, words, columns):
    """The words with no boxes of Wide_CoverSides and Wide_SortPanelSides, and the number of these boxes."""
    size = PICTURE_HEIGHT << 16 | columns
    places = [(-PICTURE_HEIGHT // 2 & 0xFFFF) << 16 | x & 0xFFFF
              for x in (-PICTURE_WIDTH // 2 - columns, PICTURE_WIDTH // 2)]
    at = np.flatnonzero((words[:-2] == BLACK_BOX) & np.isin(words[1:-1], places) & (words[2:] == size)
                        | (words[:-2] == PANEL_BOX))
    keep = np.ones(len(words), bool)
    for i in range(-COVER_BEFORE, 3):
        keep[at + i] = False
    return ports[keep], words[keep], len(at)


def main():
    parser = argparse.ArgumentParser(description="Test the town with the wide picture.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    parser.add_argument("--input", choices=SCENES, required=True)
    parser.add_argument("--ratios", nargs="+", choices=RATIOS, default=list(RATIOS))
    for name in ("--program", "--disc", "--out"):
        parser.add_argument(name, required=True)
    parser.add_argument("--home", help="a home folder with the game data of the disc. The default is a new one in FOLDER")
    args = parser.parse_args()
    args.out, args.program, args.disc = (os.path.abspath(path) for path in (args.out, args.program, args.disc))
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.abspath(args.home or os.path.join(args.out, "home")), 0
    player, *ends = SCENES[args.input]
    last = ends[args.version == "jp"]
    side_passes = SIDE_PASSES.get(args.input, ({}, {}))[args.version == "jp"]
    with open(os.path.join(ROOT, "native", "tests", f"{args.input}-{args.version}.txt"), encoding="utf-8") as f:
        lines = f.read().splitlines()

    def write_input(name, end):
        """The input, or its passes before END."""
        path = os.path.join(args.out, name + ".txt")
        rows = lines + [""] if not end else [
            line for line in lines if not line[:1].isdigit() or int(line.split()[0]) < end] + [f"{end} end", ""]
        with open(path, "w", encoding="utf-8") as f:
            f.write("\n".join(rows))
        return path

    def run(*command):
        done = subprocess.run(command, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {command}: {done.returncode} {ascii(done.stdout[-500:])}")

    def play(name, ratio, source, *options):
        path = os.path.join(args.out, name)
        if player is not None:
            shutil.copyfile(os.path.join(args.out, "card.mcd"), path + ".mcd")
            options += ("--card1", path + ".mcd")
        if args.input == "forest":
            shutil.copyfile(os.path.join(args.out, "card2.mcd"), path + "-2.mcd")
            options += ("--card2", path + "-2.mcd")
        run(args.program, "--disc", args.disc, "--data", os.path.join(home, "cache", args.version, "data"), "--ratio", ratio,
            "--input", source, *options)
        return path

    def play_all(name, ratio):
        path = os.path.join(args.out, name)
        return play(name, ratio, script, "--gpu-log", path + ".gpu", "--media", path + ".media", "--media-passes", "1-1/1")

    def picture(ratio, end):
        """The rows of the screen in the pass END."""
        name = f"{ratio.replace(':', '-')}-{end}"
        return read_bmp(play(name, ratio, write_input(name, end), "--picture", os.path.join(args.out, name + ".bmp")) + ".bmp")[2]

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    if not args.home:
        run(args.program, "--disc", args.disc, "--prepare", "--home", home)
    if player is not None:
        run(sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version, "--player",
            str(player), os.path.join(args.out, "card.mcd"))
    if args.input == "forest":
        run(sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version, "--player",
            str(FOREST_CARD), os.path.join(args.out, "card2.mcd"))
    script = write_input("input", last)
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        runs = {ratio: pool.submit(play_all, "all-" + ratio.replace(":", "-"), ratio) for ratio in ("4:3", *args.ratios)}
        pictures = {(ratio, end): pool.submit(picture, ratio, end) for ratio in args.ratios
                    for end in side_passes}
    retail = runs["4:3"].result()
    ports, words = read_words(retail + ".gpu")
    battle = BATTLE.get(args.input, (None, None))[args.version == "jp"]
    if battle:
        ports, words = without_battle(ports, words, *battle)
    a = media.Media(retail + ".media", "nat")
    if player is not None:
        with open(retail + ".mcd", "rb") as f:
            card = f.read()
    for ratio in args.ratios:
        picture_columns = RATIOS[ratio]
        print(ratio)
        columns = min(picture_columns, SCENE_MAX)
        outside = picture_columns - columns     # black columns next to the scene
        wide = runs[ratio].result()
        wide_ports, wide_words = read_words(wide + ".gpu")
        if battle:
            wide_ports, wide_words = without_battle(wide_ports, wide_words, *battle)
        b = media.Media(wide + ".media", "nat")
        wide_ports, wide_words, covers = without_covers(wide_ports, wide_words, columns)
        same = len(words) == len(wide_words) and bool((ports == wide_ports).all())
        check("the number of the GPU words is the same", same, f"{len(words)} and {len(wide_words)}, and {covers} boxes of the sides")
        if not same:
            shows = [np.flatnonzero((p == ord("1")) & (w >> 24 == GP1_SHOW)) for p, w in
                     ((ports, words), (wide_ports, wide_words))]
            many = min(len(show) for show in shows)
            sizes = [np.diff(show[:many]) for show in shows]
            print("     the first passes that are not the same:", np.flatnonzero(sizes[0] != sizes[1])[:5])
        if same:
            at = np.flatnonzero(words != wide_words)
            at = at[[not is_unused(words, wide_words, i) for i in at]]
            moves = column(wide_words[at]) - column(words[at])
            side = (np.abs(moves) == columns) & (words[at] >> 16 == wide_words[at] >> 16)
            text = is_text(words[at], wide_words[at], columns) & ~side
            same_row = words[at] >> 16 == wide_words[at] >> 16
            box = (same_row & (words[at] & 0xFFFF == PICTURE_WIDTH) & (wide_words[at] & 0xFFFF == PICTURE_WIDTH + 2 * columns)
                   & (words[at - 2] >> 24 & ~3 == BOX))
            slide = same_row & (np.abs(moves) < columns) & (
                (args.input == "training") | (args.input == "lab") & (moves < 0))
            if args.input == "lab" and args.version == "jp":
                text &= ~slide      # a glyph of the name entry can slide over the places of a dialogue
            area = is_area(words[at], wide_words[at], columns)
            wrong = at[~side & ~text & ~box & ~slide & ~area]
            check("each other word is a place that moves by one side, or a glyph", not len(wrong),
                  f"{len(wrong)} are not {[(hex(words[i]), hex(wide_words[i])) for i in wrong[:5]]}")
            check("the glyphs go to longer rows only on the US disc", bool(text.sum()) == (args.version == "us"),
                  f"{int(text.sum())}")
            left, right = int((side & (moves < 0)).sum()), int((side & (moves > 0)).sum())
            check("places move to the two sides", left and right, f"{left} to the left, {right} to the right")
        check("the passes and their times are the same", a.ended and b.ended and a.times == b.times)
        check("the sound calls are the same", a.calls == b.calls)
        if player is not None:
            with open(wide + ".mcd", "rb") as f:
                check("the memory card is the same", f.read() == card)
        for end, name in side_passes.items():
            rows = pictures[ratio, end].result()
            width = 320 + 2 * picture_columns

            def is_black(start, stop):
                return all(pixel == b"\0\0\0" for line in rows for pixel in line[start:stop])

            for start in (outside, width - outside - columns):
                check(f"a side is not black {name}", not is_black(start, start + columns))
            check("the columns next to the scene are black", is_black(0, outside) and is_black(width - outside, width))
    for path in [retail] + [run.result() for run in runs.values()]:
        if os.path.exists(path + ".gpu"):
            os.remove(path + ".gpu")    # 80 MB each
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()

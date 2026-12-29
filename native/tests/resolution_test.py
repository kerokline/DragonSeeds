#!/usr/bin/env python3
"""The test of the resolution of the picture (--resolution, docs/frame-rate.md, "The resolution").

    python3 native/tests/resolution_test.py --version us --program PROGRAM --disc CUE --out FOLDER

It plays the demo battle and an evade with 1x and with more. The game must not change: its memory, its GPU words, its
pictures, its sound calls and its times are the same. Each picture of the battle must have its fine pictures, with the
correct size. A fine picture that is made small again must be near to the picture of the game, and it must have more
detail than large pixels. It must have no dark lines that the picture of the game does not have. With the renderer on its own thread, the pictures are the same. FOLDER then holds pictures
and memory from the disc of the player (CLAUDE.md, rule 1).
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
from smooth_test import EVADE, read_bmp  # noqa: E402

DEMO = range(1786, 1792)    # two fighters, effects, and a camera that turns
BLOCK = 8                   # the pictures are compared in squares of 8 PS1 pixels: the noise of a texture is not a difference
MOST_FAR = 3                # the mean difference of these squares, of 255. It was 1.7 at most in the evades (2026-12-27)
# The part of the PS1 pixels with a fine pixel that is darker than all pixels near it in the picture of the game. With the lines
# between the squares of the floor, it was 0.027 (US, the passes before the evade). With no lines, it is 0.0011 at most (2026-12-27).
MOST_DARK, DARKER = 0.005, 60
LEAST_NEW = 0.02            # the part of the PS1 pixels that have more than one color in the fine picture


def squares(picture):
    height, width = (size // BLOCK * BLOCK for size in picture.shape[:2])
    return picture[:height, :width].reshape(height // BLOCK, BLOCK, width // BLOCK, BLOCK, 3).mean((1, 3))


def darkest_near(picture):
    """For each pixel, the darkest value of each color in the 5 by 5 pixels around it."""
    height, width = picture.shape[:2]
    wide = np.pad(picture, ((2, 2), (2, 2), (0, 0)), "edge")
    return np.min([wide[y:y + height, x:x + width] for y in range(5) for x in range(5)], 0)


def main():
    parser = argparse.ArgumentParser(description="Test the resolution of the picture.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    for name in ("--program", "--disc", "--out"):
        parser.add_argument(name, required=True)
    parser.add_argument("--home", help="a home folder with the game data of the disc. The default is a new one in FOLDER")
    args = parser.parse_args()
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.abspath(args.home or os.path.join(args.out, "home")), 0
    evade_run, player, frames, evade = EVADE[args.version]
    # An evade draws on its own old pictures. A run with a thread can skip pictures before the first one of the range, so the
    # range starts before the evade. The camera cuts at the first pass of the evade: it has no picture between two others.
    cut = evade[0]
    evade = range(cut - 4, cut + 6)

    def program(*options):
        done = subprocess.run([args.program, "--disc", args.disc, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {options}: {done.returncode} {ascii(done.stdout[-500:])}")

    def play(name, run, passes, ratio, scale, smooth, *options):
        path = os.path.join(args.out, name)
        if run == evade_run:
            options += "--frames", str(frames)
            if player is not None:
                # The game writes to its card.
                subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version,
                                "--player", str(player), os.path.abspath(path + ".mcd")], check=True, cwd=ROOT, stdout=subprocess.DEVNULL)
                options += "--card1", path + ".mcd"
        program("--data", os.path.join(home, "cache", args.version, "data"), "--ratio", ratio, "--resolution", str(scale),
                "--smooth-battles", smooth, "--input", os.path.join(ROOT, "native", "tests", f"{run}-{args.version}.txt"),
                "--state", path + ".state", "--state-passes", "1-9999/20", "--media", path + ".media", "--media-passes", "1-9999/20",
                "--picture", path + ".bmp", "--picture-passes", f"{passes[0]}-{passes[-1]}/1", *options)
        return path

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    if not args.home:
        program("--prepare", "--home", home)
    # The name: the input, the passes, the ratio, the scale, the pictures between two others, more options.
    runs = {
        "demo-1": ("demo", DEMO, "16:9", 1, "no"),
        "demo-9": ("demo", DEMO, "16:9", 9, "yes"),
        "demo-9-thread": ("demo", DEMO, "16:9", 9, "yes", "--render-thread", "yes"),
        "demo-3-whole": ("demo", DEMO, "16:9", 3, "no"),
        "evade-1": (evade_run, evade, "4:3", 1, "no"),
        "evade-5": (evade_run, evade, "4:3", 5, "yes"),
        "evade-5-thread": (evade_run, evade, "4:3", 5, "yes", "--render-thread", "yes"),
    }
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        paths = {name: pool.submit(play, name, *run) for name, run in runs.items()}
        paths = {name: run.result() for name, run in paths.items()}

    for name, (_, passes, _, scale, smooth, *more) in runs.items():
        if scale == 1:
            continue
        path, first = paths[name], paths[name.split("-")[0] + "-1"]
        print(name)
        check("the memory of the game is the same", filecmp.cmp(first + ".state", path + ".state", False))
        check("the GPU words, the pictures, the sound and the times are the same", filecmp.cmp(first + ".media", path + ".media", False))
        check("each picture of the game is the same", all(filecmp.cmp(f"{first}-{n}.bmp", f"{path}-{n}.bmp", False) for n in passes))
        names = [f"-{n}{end}.bmp" for n in passes for end in ("-whole", "-between", "-between2")
                 if end == "-whole" or smooth == "yes" and n != cut and (end == "-between" or n > cut)]
        if more:
            # The program does not wait for the picture of the pass before the first one, so that one can be missing.
            other = path[:-len("-thread")]
            names = names if os.path.exists(path + names[0]) else names[1:]
            wrong = [end for end in names if not os.path.exists(path + end) or not filecmp.cmp(other + end, path + end, False)]
            check("the pictures are the same as with no thread", not wrong, f"{len(names)} pictures {wrong[:3]}")
            continue
        missing = [end for end in names if not os.path.exists(path + end)]
        check("each picture has its fine pictures", not missing, f"{len(names)} pictures {missing[:3]}")
        check("no other fine pictures", smooth == "yes" or not any(os.path.exists(f"{path}-{n}-between.bmp") for n in passes))
        sizes, far, new, dark = True, 0, 1, 0
        for n in passes:
            if f"-{n}-whole.bmp" in missing:
                continue
            game, fine = read_bmp(f"{path}-{n}.bmp"), read_bmp(f"{path}-{n}-whole.bmp")
            if fine.shape[:2] != (game.shape[0] * scale, game.shape[1] * scale):
                sizes = False
                continue
            blocks = fine.reshape(game.shape[0], scale, game.shape[1], scale, 3)
            far = max(far, abs(squares(blocks.mean((1, 3))) - squares(game)).mean())
            dark = max(dark, (blocks.sum(4).min((1, 3)) < darkest_near(game).sum(2) - DARKER).mean())
            if (game == game[0, 0]).all():
                continue    # a flash: one color
            new = min(new, (blocks.max((1, 3)) != blocks.min((1, 3))).any(2).mean())
        check("the size of the pictures", sizes)
        check("they are near to the pictures of the game", far <= MOST_FAR, f"{far:.2f} of 255 at most")
        check("they have no new dark lines", dark <= MOST_DARK, f"{dark * 100:.2f} % of the pixels at most")
        check("they have more detail", new >= LEAST_NEW, f"{new * 100:.0f} % of the pixels at least")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()

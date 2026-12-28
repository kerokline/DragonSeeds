#!/usr/bin/env python3
"""The test of the smooth scenes: the prologue, the two training games and the row of tanks (docs/frame-rate.md).

    python3 native/tests/smooth_scenes_test.py --version us --run prologue --program PROGRAM --disc CUE --out FOLDER

It plays a scene with and without the smooth pictures, with 4:3 and with 21:9. The game must not change: its
memory, its GPU words, its pictures, its sound calls and its times are the same. In the scenes, the screen shows only
fine pictures (native/platform/gpu.h): the picture of the game at its exact place, and one halfway. The movement must
go by the same distance from each picture to the next one. With the renderer on its own thread, the pictures are the
same (native/platform/picture_jobs.h). FOLDER then holds pictures and memory from the disc of the
player (CLAUDE.md, rule 1).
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
from smooth_test import read_bmp  # noqa: E402

FINE = 4
RATIOS = ("4:3", "21:9")
# Each run: the input, and the player of its card (tools/native/card_make.py).
RUNS = {"prologue": None, "training": 3, "breeding": 4}
# The passes with pictures. Each range is in one scene, and parts move in all of it.
# In the last one of the training, the shot of the special training flies.
PASSES = {
    "us": {"prologue": (400, 1000, 1700, 3000), "training": (1660, 2130, 4066), "breeding": (2200, 2300)},
    "jp": {"prologue": (400, 1000, 1700, 3000), "training": (1524, 1884, 3358), "breeding": (1960, 2200)},
}
COUNT = 8           # the passes of each range


def frames(first):
    """The vertical blank to stop at. A pass has two of them, and a load has more."""
    return str((first + COUNT) * 2 + 1500)


def main():
    parser = argparse.ArgumentParser(description="Test the smooth scenes.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    parser.add_argument("--run", choices=tuple(RUNS), required=True)
    for name in ("--program", "--disc", "--out"):
        parser.add_argument(name, required=True)
    args = parser.parse_args()
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.join(args.out, "home"), 0
    run, all_first = args.run, PASSES[args.version][args.run]

    def program(*options):
        done = subprocess.run([args.program, "--disc", args.disc, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {options}: {done.returncode} {ascii(done.stdout[-500:])}")

    def play(ratio, smooth, first, *options, name=None):
        path = os.path.join(args.out, f"{ratio.replace(':', '-')}-{name or smooth}-{first}")
        if RUNS[run] is not None:
            # The game writes to its card.
            subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version,
                            "--player", str(RUNS[run]), os.path.abspath(path + ".mcd")], check=True,
                            cwd=ROOT, stdout=subprocess.DEVNULL)
            options += "--card1", path + ".mcd"
        program("--data", os.path.join(home, "cache", args.version, "data"), "--ratio", ratio, "--smooth-battles", smooth,
                "--input", os.path.join(ROOT, "native", "tests", f"{run}-{args.version}.txt"),
                "--picture", path + ".bmp", "--picture-passes", f"{first}-{first + COUNT - 1}/1" if first != "all" else "1-1/1", *options)
        return path

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    program("--prepare", "--home", home)
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        plays = {}
        for ratio in RATIOS:
            for first in all_first:
                plays[ratio, first] = pool.submit(play, ratio, "yes", first, "--frames", frames(first))
            for smooth in ("no", "yes"):
                path = os.path.join(args.out, f"{ratio.replace(':', '-')}-{smooth}")
                plays[ratio, smooth] = pool.submit(
                    play, ratio, smooth, "all", "--frames", frames(all_first[-1]), "--state", path + ".state",
                    "--state-passes", "1-9999/50", "--media", path + ".media", "--media-passes", "1-9999/10")
        thread = [pool.submit(play, RATIOS[-1], "yes", first, "--frames", frames(first), "--render-thread", "yes", name="thread")
                  for first in all_first]
        thread = [done.result() for done in thread]
        paths = {key: done.result() for key, done in plays.items()}

    for ratio in RATIOS:
        print(run, ratio)
        off, on = (os.path.join(args.out, f"{ratio.replace(':', '-')}-{smooth}") for smooth in ("no", "yes"))
        check("the memory of the game is the same", filecmp.cmp(off + ".state", on + ".state", False))
        check("the GPU words, the pictures, the sound and the times are the same", filecmp.cmp(off + ".media", on + ".media", False))
        for first in all_first:
            on = paths[ratio, first]
            # In a pass, the screen shows a picture of the game, and then the one that is halfway to the next one.
            names = [f"{on}-{n}{end}.bmp" for n in range(first, first + COUNT) for end in ("-whole", "-between")]
            missing = [os.path.basename(name) for name in names if not os.path.exists(name)]
            check(f"two fine pictures for each picture from {first}", not missing, f"{missing[:3]}")
            if missing:
                continue
            shown = [read_bmp(name) for name in names]
            game = read_bmp(f"{on}-{first}.bmp")
            size = game.shape[0] * FINE, game.shape[1] * FINE
            check(f"the size of the pictures from {first}", all(picture.shape[:2] == size for picture in shown))
            steps = [abs(a - b).mean() for a, b in zip(shown, shown[1:])]
            new = sum(step > 0 for step in steps)
            check(f"the pictures from {first} move", new >= len(steps) * 3 // 4, f"{new} of {len(steps)}")
            # A halfway picture that does not move, or that moves too far, makes one of the two steps larger. The
            # median drops a step with a new picture of an animated texture: that has no halfway picture.
            odd, even = np.median(steps[0::2]), np.median(steps[1::2])
            check(f"the steps from {first} are even", max(odd, even) <= 1.25 * min(odd, even), f"{odd:.3f} {even:.3f}")
    print(run, "with the renderer on its own thread")
    for first, other in zip(all_first, thread):
        # The program does not wait for the picture of the pass before the first one. So that one can be missing.
        names = [f"-{n}{end}.bmp" for n in range(first, first + COUNT) for end in ("-whole", "-between")]
        if not os.path.exists(other + names[0]):
            names = names[1:]
        wrong = [name for name in names if not os.path.exists(other + name)
                 or not filecmp.cmp(paths[RATIOS[-1], first] + name, other + name, False)]
        check(f"the pictures from {first} are the same", not wrong, f"{wrong[:3]}")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()

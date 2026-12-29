#!/usr/bin/env python3
"""The test of the smooth scenes: the prologue, the two training games, the row of tanks, the forest and the panels of the town (docs/frame-rate.md).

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
sys.path.insert(0, os.path.join(ROOT, "tools", "native"))
import state  # noqa: E402
from smooth_test import read_bmp  # noqa: E402

FINE = 4
RATIOS = ("4:3", "21:9")
# Each run: the input, and the players of its cards (tools/native/card_make.py).
RUNS = {"prologue": (), "training": (3,), "breeding": (4,), "forest": (8, 11), "shops": (3,), "home": (9,), "lab": (), "wager": (1, 2)}
# The passes with pictures. Each range is in one scene, and parts move in all of it.
# In the first one of the training, the picture of the program comes in, and in the last one, the shot of the special
# training flies. In the shops, the stock of the weapon shop goes
# out, and the items of the junk shop go out. In the home, the records go to the left. After that, the panels of the
# tournament come. In the lab run, the two panels of the name of the player go out. In the wager run, the title goes brighter
# and darker (nothing moves), and then the prize comes in.
PULSE_RUN = "wager"  # in its first range, only colors change
PASSES = {
    "us": {"prologue": (400, 1000, 1700, 3000), "training": (1202, 1660, 2130, 4066), "breeding": (2200, 2300),
           "forest": (722, 3809), "shops": (2389, 4006), "home": (800, 1850), "lab": (2482,), "wager": (240, 2115)},
    "jp": {"prologue": (400, 1000, 1700, 3000), "training": (1170, 1524, 1884, 3358), "breeding": (1960, 2200),
           "forest": (732, 3369), "shops": (2063, 2822), "home": (811, 2045), "lab": (3192,), "wager": (80, 2498)},
}
COUNT = 8           # the passes of each range
# In the forest, the host comes in from the right by 16 pixels in a pass. In the last range, the picture of its eyes comes
# in the middle of the way: it must move with the face.
HOST_STEP = 16
# The left edge of the host in the first picture of a range, in columns from the center of the picture.
HOST_START = {"4:3": 120, "21:9": 120 + 54}     # the persons of the town have the places of 16:9 there
HOST_EDGE = {"4:3": 160, "21:9": 160 + 54}
FACE = 24, 88, 64, 96                           # its columns and lines, from the place of the host
FACE_LEAST = 32                                 # the columns that must show. With fewer, many steps look the same


def host_steps(shown, ratio):
    """The step of the face of the host between two pictures, in fine pixels. It is the one with the smallest difference."""
    steps = []
    for i, (a, b) in enumerate(zip(shown, shown[1:])):
        place = HOST_START[ratio] - i * HOST_STEP // 2
        center = a.shape[1] // 2
        left, right = center + (place + FACE[0]) * FINE, center + min(place + FACE[1], HOST_EDGE[ratio]) * FINE
        if right - left < FACE_LEAST * FINE:
            continue
        rows = slice((16 + FACE[2]) * FINE, (16 + FACE[3]) * FINE)
        face = a[rows, left:right].astype(int)
        errors = {step: abs(face - b[rows, left - step:right - step]).mean() for step in range(0, 81, 4)}
        steps.append(min(errors, key=errors.get))
    return steps


# gPacketAreas (docs/names-exe.md): the packets of the two frame buffers.
PACKET_AREAS = {"us": 0x8005B2F8, "jp": 0x800657A0}
PACKET_AREA_SIZE = 0x14820


def memory_differences(one, other):
    """The passes and the places where the memory of two runs is different.

    The game does not write the last half of some texture words of a packet, and the GPU does not use it. The half has
    an old value of the stack, which changes with the program (state.FREE_HALVES). Only these halves can be different."""
    a, b, found = state.State(one, "nat"), state.State(other, "nat"), []
    for number in state.passes(a, b):
        if a.overlay != b.overlay or a.scratchpad != b.scratchpad:
            found.append((number, "the overlay or the scratchpad"))
        if a.memory == b.memory:
            continue
        start = PACKET_AREAS[a.disc] - state.RAM
        tags = set()
        for area in (start, start + PACKET_AREA_SIZE):
            tags |= state.packet_tags(b.memory, area, area + PACKET_AREA_SIZE)[0]
        for page in range(0, state.RAM_SIZE, state.PAGE):
            if a.memory[page:page + state.PAGE] == b.memory[page:page + state.PAGE]:
                continue
            for at in range(page, page + state.PAGE, 4):
                if a.memory[at:at + 4] != b.memory[at:at + 4] and (
                        a.memory[at:at + 2] != b.memory[at:at + 2] or not state.is_free_half(b.memory, tags, at)):
                    found.append((number, hex(state.RAM + at)))
    for run in (a, b):
        while run.number is not None and run.next():
            found.append((run.number, "a pass of one run only"))
        if not run.ended:
            found.append((run.path, "no end"))
    return found


def pulse_places(shown):
    """How far each halfway color is from the picture before it (0) to the picture after it (1).

    A color of the screen has 32 levels, so the steps of a slow pulse are not even. This takes the mean of the pixels that
    change the most. That mean can change by less than one level, but not by almost nothing.
    """
    pictures = np.stack(shown).astype(int)
    change = (pictures.max(0) - pictures.min(0)).max(2)
    levels = pictures[:, change >= change.max() * 0.8].mean((1, 2))
    return [(half - old) / (new - old) for old, half, new in zip(levels[0::2], levels[1::2], levels[2::2]) if abs(new - old) >= 3]


def frames(first):
    """The vertical blank to stop at. A pass has two of them, and a load has more."""
    return str((first + COUNT) * 2 + 4000)


def main():
    parser = argparse.ArgumentParser(description="Test the smooth scenes.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    parser.add_argument("--run", choices=tuple(RUNS), required=True)
    for name in ("--program", "--disc", "--out"):
        parser.add_argument(name, required=True)
    parser.add_argument("--home", help="a home folder with the game data of the disc. The default is a new one in FOLDER")
    args = parser.parse_args()
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.abspath(args.home or os.path.join(args.out, "home")), 0
    run, all_first = args.run, PASSES[args.version][args.run]

    def program(*options):
        done = subprocess.run([args.program, "--disc", args.disc, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {options}: {done.returncode} {ascii(done.stdout[-500:])}")

    def play(ratio, smooth, first, *options, name=None):
        path = os.path.join(args.out, f"{ratio.replace(':', '-')}-{name or smooth}-{first}")
        for slot, player in enumerate(RUNS[run], 1):
            # The game writes to its card.
            card = f"{path}.{slot}.mcd"
            subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version,
                            "--player", str(player), os.path.abspath(card)], check=True,
                            cwd=ROOT, stdout=subprocess.DEVNULL)
            options += f"--card{slot}", card
        program("--data", os.path.join(home, "cache", args.version, "data"), "--ratio", ratio, "--smooth-battles", smooth,
                "--input", os.path.join(ROOT, "native", "tests", f"{run}-{args.version}.txt"),
                "--picture", path + ".bmp", "--picture-passes", f"{first}-{first + COUNT - 1}/1" if first != "all" else "1-1/1", *options)
        return path

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    if not args.home:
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
        different = memory_differences(off + ".state", on + ".state")
        check("the memory of the game is the same", not different, f"{different[:4]}")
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
            if run == "forest":
                host = host_steps(shown, ratio)
                check(f"the host from {first} moves by 8 pixels in each picture", len(host) == 2 * COUNT - 3 and set(host) == {HOST_STEP * FINE // 2}, f"{host}")
            if run == PULSE_RUN and first == all_first[0]:
                places = pulse_places(shown)
                # One color can round to a neighbor. With no mark, all places are 0 or all are 1.
                good = len(places) >= COUNT // 2 and 0 <= min(places) and max(places) <= 1 and 0.3 <= np.mean(places) <= 0.7
                check(f"the colors from {first} are halfway", good, f"{[round(float(place), 2) for place in places]}")
                continue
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

#!/usr/bin/env python3
"""The test of the fine pictures on the graphics card (--graphics, docs/frame-rate.md, "The graphics card").

    python3 native/tests/graphics_test.py --version us --scene demo --program PROGRAM --disc CUE --out FOLDER

It plays a scene (the demo battle, an evade, or the row of tanks) with the processor, with Vulkan and with Direct3D 12.
The game must not change: its memory, its GPU words, its pictures, its sound calls and its times are the same. The fine pictures of the card must be
near to those of the processor. They are not the same: the card rounds the edges of a triangle in another way, and it keeps
more bits of a mix. With the renderer on its own thread, the card gives the same pictures. An interface that this computer does not have
has no test. The result is 77 if there is none. FOLDER then holds pictures and memory from the disc of the player (CLAUDE.md, rule 1).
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
from smooth_scenes_test import COUNT, PASSES, RUNS, frames as scene_frames  # noqa: E402
from smooth_test import EVADE, read_bmp  # noqa: E402

FAR = 16    # of 255: two steps of the PS1. A pixel with a color that is farther than this is wrong
INTERFACES = {"vulkan": "Vulkan", "direct3d12": "Direct3D 12"}


def main():
    parser = argparse.ArgumentParser(description="Test the fine pictures on the graphics card.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    parser.add_argument("--scene", choices=("demo", "evade", "tanks"), required=True)
    for name in ("--program", "--disc", "--out"):
        parser.add_argument(name, required=True)
    parser.add_argument("--home", help="a home folder with the game data of the disc. The default is a new one in FOLDER")
    args = parser.parse_args()
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.abspath(args.home or os.path.join(args.out, "home")), 0
    evade_run, player, frames, evade = EVADE[args.version]
    first = PASSES[args.version]["breeding"][0]
    # The first pictures of the evade start from older pictures, and the later ones start from those.
    # The name: the input, the player of its card, the last frame, the passes, the ratio, the scale, and the most wrong pixels, in 100.
    scenes = {
        "demo": ("demo", None, None, range(1786, 1792), "16:9", 9, 0.1),
        "evade": (evade_run, player, frames, range(evade[0] - 4, evade[-1] + 2), "21:9", 5, 0.3),
        "tanks": ("breeding", RUNS["breeding"][0], scene_frames(first), range(first, first + COUNT), "21:9", 9, 0.1),
    }
    scenes = {args.scene: scenes[args.scene]}

    def program(*options):
        done = subprocess.run([args.program, "--disc", args.disc, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {options}: {done.returncode} {ascii(done.stdout[-500:])}")
        return done.stdout.decode(errors="replace")

    def play(scene, name, graphics, *options):
        run, player, frames, passes, ratio, scale, _ = scenes[scene]
        path = os.path.join(args.out, f"{scene}-{name}")
        if frames is not None:
            options += "--frames", str(frames)
        if player is not None:
            # The game writes to its card.
            subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version,
                            "--player", str(player), os.path.abspath(path + ".mcd")], check=True, cwd=ROOT, stdout=subprocess.DEVNULL)
            options += "--card1", path + ".mcd"
        text = program("--data", os.path.join(home, "cache", args.version, "data"), "--ratio", ratio, "--resolution", str(scale),
                       "--smooth-battles", "yes", "--input", os.path.join(ROOT, "native", "tests", f"{run}-{args.version}.txt"),
                       "--state", path + ".state", "--state-passes", "1-9999/20", "--media", path + ".media", "--media-passes", "1-9999/20",
                       "--picture", path + ".bmp", "--picture-passes", f"{passes[0]}-{passes[-1]}/1", "--graphics", graphics, *options)
        return path, text

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    def compare(end, scene, name):
        """The part of the wrong pixels of a picture, in 100. A picture of another size has only wrong pixels."""
        old = read_bmp(os.path.join(args.out, f"{scene}-processor{end}")).astype(np.int16)
        new = read_bmp(os.path.join(args.out, f"{scene}-{name}{end}")).astype(np.int16)
        return 100.0 if old.shape != new.shape else (abs(old - new).max(2) > FAR).mean() * 100

    if not args.home:
        program("--prepare", "--home", home)
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        jobs = {(scene, name): pool.submit(play, scene, name, *options) for scene in scenes for name, *options in (
            ("processor", "processor"), ("vulkan", "vulkan"), ("direct3d12", "direct3d12"),
            ("thread", "automatic", "--render-thread", "yes"))}
        results = {job: run.result() for job, run in jobs.items()}
        there = [name for name, text in INTERFACES.items() if f"The graphics card draws the pictures: {text}," in results[args.scene, name][1]]
        for scene, (_, _, _, passes, _, _, limit) in scenes.items():
            names = [f"-{n}{end}.bmp" for n in passes for end in ("", "-whole", "-between", "-between2")
                     if os.path.exists(os.path.join(args.out, f"{scene}-processor-{n}{end}.bmp"))]
            first = os.path.join(args.out, f"{scene}-processor")
            for name in there:
                path = results[scene, name][0]
                print(f"{scene}, {INTERFACES[name]}")
                check("the memory of the game is the same", filecmp.cmp(first + ".state", path + ".state", False))
                check("the GPU words, the pictures, the sound and the times are the same", filecmp.cmp(first + ".media", path + ".media", False))
                missing = [end for end in names if not os.path.exists(path + end)]
                check("each picture is there", not missing and len(names) > 2 * len(passes), f"{len(names)} pictures {missing[:3]}")
                ends = [end for end in names if end not in missing]
                check("each picture of the game is the same", all(filecmp.cmp(first + end, path + end, False) for end in ends if end.count("-") == 1))
                fine = [end for end in ends if end.count("-") > 1]
                wrong = list(pool.map(lambda end: compare(end, scene, name), fine))
                check("they are near to the pictures of the processor", max(wrong) <= limit,
                      f"{max(wrong):.3f} % of the pixels at most ({fine[wrong.index(max(wrong))]}), {np.mean(wrong):.3f} % in the mean")
            text = results[scene, "thread"][1]
            other = next((name for name in there if f"The graphics card draws the pictures: {INTERFACES[name]}," in text), None)
            if other is not None:
                path, base = results[scene, "thread"][0], results[scene, other][0]
                # The program does not wait for the picture of the pass before the first one, so that one can be missing.
                names = names if os.path.exists(path + names[1]) else [end for end in names if end != names[1]]
                wrong = [end for end in names if not os.path.exists(path + end) or not filecmp.cmp(base + end, path + end, False)]
                print(f"{scene}, the renderer on its own thread")
                check("the pictures are the same as with no thread", not wrong, f"{len(names)} pictures {wrong[:3]}")
    if not there:
        print("skip: this computer has no graphics card for this test")
        sys.exit(77)
    print("The interfaces of this computer:", ", ".join(INTERFACES[name] for name in there))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()

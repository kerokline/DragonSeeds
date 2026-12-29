#!/usr/bin/env python3
"""The test of the double speed (native/platform/frame_clock.h, docs/double-speed.md).

    python3 native/tests/double_speed_test.py --version us --run demo --program PROGRAM --disc CUE --out FOLDER --cpp "clang -E"

It plays the same buttons at the two speeds. The game must not change: the GPU words, the pictures and the sound
calls of each pass are the same, and so is its memory. Only the objects that hold the place of the music on the disc
can differ. The run must need half of the time. The music must keep its speed: pieces of it that are some seconds
apart in the one recording are as far apart in the other one. FOLDER then holds the sound and the memory from the
disc of the player (CLAUDE.md, rule 1).
"""
import argparse
import concurrent.futures
import os
import shutil
import subprocess
import sys
import wave

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "native"))
import media  # noqa: E402
import state  # noqa: E402

# The place of the music. The game reads it from the drive, and the drive goes on with the sound.
MUSIC = {"gXaPosition", "gXaDone", "gCdStatus"}
RATE = 44100
# The seconds of the normal recording with the start of the music of the battle, before most of its sounds.
PIECES = {"demo": (48, 50, 54)}
# The prologue ends when its music ends, or at its own timer (Prologue_Run). The music needs more passes at double speed,
# so the timer ends it, some passes later. These are the passes before the first of the two.
SAME_PASSES = {"prologue": 3380}
MOST_APART = 0.05       # seconds
LEAST_LIKE = 0.7


def read_sound(path):
    with wave.open(path) as f:
        return np.frombuffer(f.readframes(f.getnframes()), np.int16).reshape(-1, 2).astype(float).mean(1)


def place_of(piece, sound):
    """The second of SOUND where PIECE is, and how like it is (1 is the same)."""
    size = 1 << int(len(sound) + len(piece)).bit_length()
    like = np.fft.irfft(np.fft.rfft(sound, size) * np.conj(np.fft.rfft(piece, size)), size)[:len(sound) - len(piece)]
    power = np.concatenate([[0], np.cumsum(sound * sound)])
    power = power[len(piece):len(sound)] - power[:len(sound) - len(piece)]
    like /= np.sqrt((piece * piece).sum() * np.maximum(power, 1e6))
    return like.argmax() / RATE, like.max()


def different_objects(paths, cpp, last):
    """The names of the objects that differ, with their first pass, and the count of passes."""
    a, b = (state.State(path, "nat") for path in paths)
    schema, _, base = state.read_schema(a.disc, cpp)
    library, found, count = state.Library(schema, base), {}, 0
    for number in state.passes(a, b):
        if number > last:
            break
        count += 1
        if a.overlay != b.overlay:
            found.setdefault("the overlay", number)
            continue
        for image in ("exe", a.overlay) if a.overlay else ("exe",):
            for o in schema[image]:
                if a.memory[o.at:o.end] != b.memory[o.at:o.end] and any(
                        not library.agrees(row[1], a.memory, b.memory, row[2])
                        for row in state.different(o.kind, a.memory, b.memory, o.at)):
                    found.setdefault(o.name, number)
    return found, count


def main():
    parser = argparse.ArgumentParser(description="Test the double speed.")
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    parser.add_argument("--run", choices=("demo", "prologue"), required=True)
    for name in ("--program", "--disc", "--out", "--cpp"):
        parser.add_argument(name, required=True)
    parser.add_argument("--home", help="a home folder with the game data of the disc. The default is a new one in FOLDER")
    args = parser.parse_args()
    shutil.rmtree(args.out, ignore_errors=True)
    os.makedirs(args.out)
    home, bad = os.path.abspath(args.home or os.path.join(args.out, "home")), 0

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name} {text}")
        bad += not good

    def program(*options):
        done = subprocess.run([args.program, "--disc", args.disc, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {options}: {done.returncode} {ascii(done.stdout[-500:])}")

    def play(speed):
        path = os.path.join(args.out, "double" if speed == "yes" else "normal")
        program("--data", os.path.join(home, "cache", args.version, "data"), "--double-speed", speed,
                "--input", os.path.join(ROOT, "native", "tests", f"{args.run}-{args.version}.txt"),
                "--state", path + ".state", "--state-passes", "1-9999/20",
                "--media", path + ".media", "--media-passes", "1-9999/20", "--wave", path + ".wav")
        return path

    if not args.home:
        program("--prepare", "--home", home)
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        normal, double = pool.map(play, ("no", "yes"))

    last = SAME_PASSES.get(args.run, 9999)
    found, count = different_objects((normal + ".state", double + ".state"), args.cpp, last)
    check(f"the memory of the game is the same in {count} passes", count > 100 and set(found) <= MUSIC, found)
    a, b = (media.Media(path + ".media", "nat") for path in (normal, double))
    check("the GPU words of each pass are the same", a.work[:last] == b.work[:last], f"{len(a.work)} and {len(b.work)} passes")
    check("the pictures are the same", a.pictures.keys() == b.pictures.keys() and
          all(a.pictures[n].data == b.pictures[n].data for n in a.pictures if n <= last), len(a.pictures))
    calls = [[(c[0], c[2]) for c in m.calls if c[0] <= last] for m in (a, b)]
    check("the sound calls are the same", calls[0] == calls[1], len(calls[0]))
    a, b = (read_sound(path + ".wav") for path in (normal, double))
    check("the run needs half of the time", 0.49 < len(b) / len(a) < 0.54, f"{len(a) / RATE:.1f} s and {len(b) / RATE:.1f} s")
    places = [(at, *place_of(a[at * RATE:(at + 1) * RATE], b)) for at in PIECES.get(args.run, ())]
    if places:
        away = [at - place for at, place, _ in places]
        check("the music keeps its speed", max(away) - min(away) < MOST_APART and min(like for *_, like in places) > LEAST_LIKE,
              ", ".join(f"{at} s is at {place:.2f} s ({like:.3f})" for at, place, like in places))
    print(f"{bad} errors.")
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())

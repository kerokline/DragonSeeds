#!/usr/bin/env python3
"""Run input files from the disc and from the game files of the cache, and compare the two.

    python3 tools/native/cache_run.py --home HOME [--jobs 5] [NAME ...]

HOME is a home folder that --prepare made for the two discs. A name is a file of native/tests/ with
no .txt, and no name is all of them. The tool runs the native program two times with the same buttons
and the same cards: with --disc, and with --game. These must be the same, byte for byte: the words
for the GPU with the pictures and the sound calls (--media), the objects of the game (--state), the
sound (--wave), and the memory cards at the end. It needs no emulator. media_run.py compares the
program with the emulator.

Some words of the state are not the same in two runs from the disc: memory that the game copies and
never sets. If only the state differs, the tool runs the disc again. A word that differs between the
two runs from the disc is not a difference of the cache, and the tool gives the count of these words.

A run with no memory card gets an empty one here, because a home folder always gives a card. So the
game can go another way than in media_run.py, but it is the same way in the two runs.

The output has pictures and sound from the disc of the player, so the tool deletes it at the end.

Exit code: 0 if nothing differs, 1 if something does or a run stopped.
"""
import argparse
import concurrent.futures
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile
import time

import media_run

OUT = os.path.join(media_run.ROOT, "build", "native", "cache-run")     # one folder in it for each run of the tool


def digest(path):
    with open(path, "rb") as f:
        return hashlib.file_digest(f, "sha1").hexdigest() + f" {os.path.getsize(path)}"


def unlike_words(one, two):
    """The places of the words that are not the same, or None if the length is not the same."""
    if len(one) != len(two):
        return None
    if one == two:
        return set()
    return {at + i for at in range(0, len(one), 4096) if one[at:at + 4096] != two[at:at + 4096]
            for i in range(0, 4096, 4) if one[at + i:at + i + 4] != two[at + i:at + i + 4]}


def play(name, side, options, args):
    folder = os.path.join(args.out, f"{name}-{side}")
    os.makedirs(folder)
    files = {k: os.path.join(folder, k) for k in ("media", "state", "wave.wav", "card1.mcd", "card2.mcd")}
    cards, _ = media_run.read_needs(name)
    command = [os.path.abspath(args.program), "--home", args.home, *options,
               "--input", os.path.join("native", "tests", name + ".txt"), "--media", files["media"],
               "--state", files["state"], "--wave", files["wave.wav"], "--card1", files["card1.mcd"]]
    for slot, source in cards.items():
        media_run.make_card(name, slot, source, files[f"card{slot}.mcd"])
    if 2 in cards:
        command += ["--card2", files["card2.mcd"]]
    else:
        del files["card2.mcd"]
    done = subprocess.run(command, cwd=media_run.ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True,
                          errors="replace", timeout=media_run.TIME_LIMIT)
    # A stop of the game must be the same too, so it is a result and not an error of the tool.
    result = {"end": f"{done.returncode} {done.stderr.strip()[-300:]}"}
    result.update((k, digest(path)) for k, path in files.items() if os.path.isfile(path))
    with open(files["state"], "rb") as f:
        state = f.read()
    shutil.rmtree(folder)
    return result, state


def compare(name, args):
    start, version = time.time(), name[-2:]
    disc = os.path.join(media_run.ROOT, "inputs", "discs", media_run.DISCS[version])
    one, state = play(name, "disc", ("--disc", disc), args)
    two, other = play(name, "cache", ("--game", version), args)
    unlike = [k for k in sorted(one.keys() | two.keys()) if one.get(k) != two.get(k)]
    stopped = not one["end"].startswith("0 ")
    note = ""
    if unlike == ["state"]:
        words = unlike_words(state, other)
        again = unlike_words(state, play(name, "again", ("--disc", disc), args)[1])
        if words is not None and again is not None and words <= again:
            unlike, note = [], f", but {len(again)} words of the state also differ between two runs from the disc"
    text = f"differs: {', '.join(unlike)}: {one['end']} | {two['end']}" if unlike else "the same" + note
    if stopped:
        text += f", but the program stopped: {one['end']}"
    print(f"{name}: {text} ({time.time() - start:.0f} s, state and media {one.get('state')}, {one.get('media')})", flush=True)
    return bool(unlike or stopped)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("names", nargs="*")
    parser.add_argument("--home", required=True)
    parser.add_argument("--jobs", type=int, default=5)
    parser.add_argument("--program", default=os.path.join(media_run.ROOT, "build", "native", "win", "dragon-seeds.exe"))
    args = parser.parse_args()
    args.home = os.path.abspath(args.home)
    names = args.names or media_run.all_names()
    os.makedirs(OUT, exist_ok=True)
    args.out = tempfile.mkdtemp(dir=OUT)
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        bad = sum(pool.map(lambda name: compare(name, args), names))
    shutil.rmtree(args.out, ignore_errors=True)
    print(f"{len(names)} runs, {bad} with a difference or a stop")
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""The test of the folder of saves (native/platform/card_file.h) in the game itself.

    python3 native/tests/save_test.py --version us --program PROGRAM --disc CUE --out FOLDER

The game loads a save and writes over it (trophy-<disc>.txt). It makes its first save in a new game
(new-save-<disc>.txt), and then the program starts again and continues with that save (reload-<disc>.txt).
Each run is done two times, with the same buttons: with a memory card file, and with a home folder that
has the same saves as files. At the end the saves must be the same, byte for byte. The compare with
PCSX-Redux uses the memory card file, so it is also a proof for the folder.
"""
import argparse
import concurrent.futures
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SECTOR, BLOCK, BLOCKS = 128, 0x2000, 15
RUNS = {("trophy",): 14, ("new-save", "reload"): 11}  # the input files, and the player of card_make.py


def saves_of_card(path):
    """The name and the data of each file of a memory card."""
    with open(path, "rb") as f:
        card = f.read()
    saves = {}
    for i in range(1, BLOCKS + 1):
        entry = card[i * SECTOR:(i + 1) * SECTOR]
        if entry[0] != 0x51:
            continue
        data, block = b"", i
        while block != 0x10000:
            data += card[block * BLOCK:(block + 1) * BLOCK]
            at = block * SECTOR + 8
            block = int.from_bytes(card[at:at + 2], "little") + 1
        assert len(data) == int.from_bytes(entry[4:8], "little")
        saves[entry[10:30].split(b"\0")[0].decode("ascii") + ".sav"] = data
    return saves


def saves_of_folder(folder):
    saves = {}
    for name in os.listdir(folder):
        with open(os.path.join(folder, name), "rb") as f:
            saves[name] = f.read()
    return saves


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    parser.add_argument("--program", required=True)
    parser.add_argument("--disc", required=True)
    parser.add_argument("--out", required=True)
    args = parser.parse_args()
    out = os.path.abspath(args.out)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    bad = 0

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name}")
        if not good:
            bad += 1
            print(ascii(text))

    def program(*options):
        done = subprocess.run([os.path.abspath(args.program), "--disc", os.path.abspath(args.disc), *options],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        return done.returncode, done.stdout.decode("utf-8", "backslashreplace")[-500:]

    first = os.path.join(out, "data")
    code, text = program("--prepare", "--home", first)
    check("prepare", code == 0, text)
    if code:
        return 1
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        starts = []
        for names, player in RUNS.items():
            card, home = os.path.join(out, names[0] + ".mcd"), os.path.join(out, names[0])
            subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version,
                            "--player", str(player), card], check=True, cwd=ROOT, stdout=subprocess.DEVNULL)
            shutil.copytree(os.path.join(first, "cache"), os.path.join(home, "cache"))
            os.makedirs(os.path.join(home, "saves"))
            for save, data in saves_of_card(card).items():
                with open(os.path.join(home, "saves", save), "wb") as f:
                    f.write(data)
            starts.append((names, card, home))

        def play(names, home, card, saves):
            """The runs, one after the other. The result has the saves after each one."""
            results = []
            for name in names:
                done = program("--input", os.path.join(ROOT, "native", "tests", f"{name}-{args.version}.txt"), "--home", home,
                               *(("--card1", card) if card else ()))
                results.append((done, saves()))
            return results

        runs = [(names, saves_of_card(card), pool.submit(play, names, home, card, lambda card=card: saves_of_card(card)),
                 pool.submit(play, names, home, None, lambda home=home: saves_of_folder(os.path.join(home, "saves"))))
                for names, card, home in starts]
        for names, old, with_card, with_folder in runs:
            for name, ((code, text), want), ((code2, text2), found) in zip(names, with_card.result(), with_folder.result()):
                check(f"{name}: the run with a card file", code == 0, text)
                check(f"{name}: the run with the folder", code2 == 0, text2)
                check(f"{name}: the game wrote a save", want != old)
                check(f"{name}: the same {len(want)} saves", want == found,
                      sorted(n for n in want.keys() | found.keys() if want.get(n) != found.get(n)))
                old = want
    # These folders have game data.
    shutil.rmtree(out, ignore_errors=True)
    print(f"{bad} errors")
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())

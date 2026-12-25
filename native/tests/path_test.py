#!/usr/bin/env python3
"""The test of paths with letters of other languages. It needs no disc: it makes a small one.

    python3 native/tests/path_test.py --version us --program PROGRAM --card-test CARD_TEST --out FOLDER

The program must use each file with exactly the name that the player gives. On Windows, a
program that does not use UTF-8 gets another name: a letter that the code page does not have
becomes "?" or a similar letter, for example O for the Greek letter omega. The program can then
open or write the wrong file. CTest runs this test (native/CMakeLists.txt).
"""
import argparse
import ctypes
import os
import shutil
import struct
import subprocess
import sys

BOOT_FILES = {"us": b"SLUS_007.34;1", "jp": b"SLPS_015.14;1"}
CARD_SIZE = 131072
DATA_FILE = "text.json"     # a data file of the two discs. Here it is not complete
WORD = "\u7a2e\u03a9\u00e9"         # Japanese, Greek and French
OMEGA, SIMILAR = "\u03a9", "O"      # Windows changes the first one to the second one
IS_WINDOWS = os.name == "nt"


def disc(boot):
    """A disc with one file in its folder, as raw sectors."""
    data = [bytes(2048)] * 20
    data[16] = (b"\1CD001\1".ljust(0x8C, b"\0") + struct.pack("<I", 18)).ljust(2048, b"\0")
    data[18] = (b"\1\0" + struct.pack("<IH", 19, 1)).ljust(2048, b"\0")
    entries = b""
    for name in (b"\0", b"\1", boot):
        size = 33 + len(name) + (33 + len(name)) % 2
        entry = struct.pack("<BBIIII", size, 0, 17, 0, 2048, 0).ljust(32, b"\0") + bytes([len(name)]) + name
        entries += entry.ljust(size, b"\0")
    data[19] = entries.ljust(2048, b"\0")
    raw = b""
    for sector, part in enumerate(data):
        time = sector + 150
        head = bytes(int(str(value), 16) for value in (time // 4500, time // 75 % 60, time % 75))
        raw += b"\0" + b"\xff" * 10 + b"\0" + head + b"\2" + bytes(8) + part + bytes(280)
    return raw


def can_encode(letter, page):
    try:
        return bool(letter.encode(page))
    except UnicodeEncodeError:
        return False


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--version", choices=sorted(BOOT_FILES), required=True)
    parser.add_argument("--program", required=True)
    parser.add_argument("--card-test", required=True)
    parser.add_argument("--out", required=True)
    args = parser.parse_args()
    program, card_test = os.path.abspath(args.program), os.path.abspath(args.card_test)
    out = os.path.abspath(args.out)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    image = disc(BOOT_FILES[args.version])
    bad = 0

    def path(*names):
        return os.path.join(out, *names)

    def write(name, data=b""):
        os.makedirs(os.path.dirname(path(name)), exist_ok=True)
        with open(path(name), "wb") as f:
            f.write(data)
        return path(name)

    def cue(name, target):
        text = target if isinstance(target, bytes) else target.encode()
        return write(name, b'FILE "' + text + b'" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n')

    def check(name, good, text=""):
        nonlocal bad
        print(f"{'ok  ' if good else 'FAIL'} {name}")
        if not good:
            bad += 1
            print(ascii(text))

    def run(name, message, *options):
        """Run the program. Its output must have MESSAGE."""
        done = subprocess.run([program, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=60)
        text = done.stdout.decode("utf-8", "backslashreplace")
        check(name, message in text, text)

    # A full start: each file has a name in other languages, and so has the folder. The program
    # stops at the data file, which it opens last.
    folder = f"{WORD}-full"
    names = {option: f"{folder}/{option}-{WORD}" for option in ("sound-log", "gpu-log", "wave", "state", "card1", "card2")}
    options = [text for option, name in names.items() for text in (f"--{option}", path(name))]
    write(f"{folder}/{WORD}.bin", image)
    source = os.path.join(os.path.dirname(os.path.abspath(__file__)), f"menus-{args.version}.txt")
    shutil.copyfile(source, path(folder, f"{WORD}.txt"))
    write(f"{folder}/data/{WORD}/{DATA_FILE}", b"{")
    disc_options = ("--disc", cue(f"{folder}/{WORD}.cue", f"{WORD}.bin"))
    run("start", f"The data file {DATA_FILE} is not correct JSON", "--data", path(folder, "data", WORD), *disc_options,
        "--input", path(folder, f"{WORD}.txt"), *options)
    for option, name in names.items():
        check(f"file of --{option}", os.path.isfile(path(name)))
    card = path(names["card1"])
    check("size of a new card", os.path.isfile(card) and os.path.getsize(card) == CARD_SIZE)
    # The saves: the second file takes the place of the card file.
    done = subprocess.run([card_test, args.version, "state", path(folder, f"{WORD}-save")], stdout=subprocess.PIPE,
                          stderr=subprocess.STDOUT, timeout=60)
    check("saves", done.returncode == 0, done.stdout)

    # Only a file with a similar name is there. The program must not use it.
    data = ("--data", path(folder, "data", WORD))
    write(f"similar/{SIMILAR}.bin", image)
    cue(f"similar/{SIMILAR}.cue", f"{SIMILAR}.bin")
    cue("similar/other.cue", f"{OMEGA}.bin")
    os.makedirs(path("similar", f"{SIMILAR}-data"))
    write(f"similar/{SIMILAR}.txt")
    cannot = "The program cannot open the disc file "
    run("similar .cue", cannot + path("similar", f"{OMEGA}.cue"), *data, "--disc", path("similar", f"{OMEGA}.cue"))
    run("similar .bin", cannot + path("similar", f"{OMEGA}.bin"), *data, "--disc", path("similar", f"{OMEGA}.bin"))
    run("similar .bin in a .cue", cannot + path("similar", f"{OMEGA}.bin"), *data, "--disc", path("similar", "other.cue"))
    run("similar input file", "cannot read the input file", *data, *disc_options,
        "--input", path("similar", f"{OMEGA}.txt"))
    run("similar data folder", "The program cannot open the data folder", *disc_options,
        "--data", path("similar", f"{OMEGA}-data"))
    # A file that the program writes must not take the place of the other one.
    for option in ("sound-log", "gpu-log", "wave", "state", "card1"):
        keep = write(f"similar/{SIMILAR}-{option}", b"keep")
        run(f"similar name for --{option}", "is not correct JSON", *data, *disc_options,
            f"--{option}", path("similar", f"{OMEGA}-{option}"))
        with open(keep, "rb") as f:
            check(f"  the other file of --{option}", f.read() == b"keep")
        check(f"  the file of --{option}", os.path.isfile(path("similar", f"{OMEGA}-{option}")))

    if IS_WINDOWS:
        # Windows ignores the case of a letter in all languages, so these are one file.
        run("one card in two slots", "The two slots have the same memory card file", *data, *disc_options,
            "--card1", path("\u00e9\u03c9.mcr"), "--card2", path("\u00c9\u03a9.mcr"))
        # An old program can write the .cue file in the code page of the computer. Python has no
        # UTF-8 setting of its own, so GetACP gives that code page.
        page = f"cp{ctypes.windll.kernel32.GetACP()}"
        letter = next((c for c in WORD if page != "cp65001" and can_encode(c, page)), None)
        if letter:
            write(f"old/{letter}.bin", image)
            run(f".cue file in {page}", "is not correct JSON", *data,
                "--disc", cue("old/old.cue", f"{letter}.bin".encode(page)))
    print(f"{bad} errors")
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())

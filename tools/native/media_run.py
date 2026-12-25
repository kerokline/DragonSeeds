#!/usr/bin/env python3
"""Run input files in the emulator and in the native program, and compare picture and sound.

    python3 tools/native/media_run.py --all [--jobs 6]
    python3 tools/native/media_run.py menus-us shops-jp

A name is a file of native/tests/ with no .txt. For each one the tool makes a settings folder for
PCSX-Redux with the controllers and the memory cards of the run, and gives each side its own copy
of the cards. The comments at the start of the input file tell which cards it needs. Then it runs
tools/native/media_record.lua and the native program, and tools/native/media.py on the results.

The output goes to build/native/media/: NAME.txt is the report, and NAME.png has the pictures that
differ most. The large files go away after a compare with no difference, but --keep keeps them.
They hold pictures and sound from the disc of the player (CLAUDE.md, rule 1).

A run with a memory card can need some tries of the native program (LATE below). The tool keeps the
try with the fewest passes that differ, and then the fewest passes with another time. A
pass that agrees in one of the tries is not a difference.

--reuse uses the emulator files that are there, for example after a change to the native program.
It needs a run with --keep before it.

The tool needs numpy, the two discs in inputs/discs/, PCSX-Redux in inputs/emu/pcsx-redux/, the
data files of nativedata.py, and a native build. --program gives its path, with {v} for the disc.

Exit code: 0 if nothing differs in all runs, 1 if something does, 2 if a run stopped, 3 if there are
only parts with another time (media.py).
"""
import argparse
import concurrent.futures
import glob
import json
import os
import re
import shutil
import subprocess
import sys
import threading
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TESTS = os.path.join(ROOT, "native", "tests")
OUT = os.path.join(ROOT, "build", "native", "media")
EMULATOR = os.path.join(ROOT, "inputs", "emu", "pcsx-redux", "pcsx-redux.exe")
DISCS = {"us": "Dragon Seeds (USA).cue", "jp": "Dragon Seeds - Saishuu Shinka Keitai (Japan).cue"}
TOOLS = os.path.join(ROOT, "tools", "native")
FAST = 1024             # the speed of the audio sink. The samples do not change with it.
TIME_LIMIT = 3600
# The values of --media-late, in the order of the tries. A card command ends at a vertical blank, and
# with the correct value the menus go on at the passes of the emulator. One value is not always
# correct for all commands of a run. The words of a real defect differ with each value.
LATE = (6, 8, 4, 10, 2, 12)


class Error(Exception):
    pass


def all_names():
    names = [os.path.basename(p)[:-4] for p in glob.glob(os.path.join(TESTS, "*-??.txt"))]
    return sorted(n for n in names if n[-2:] in DISCS)


def read_needs(name):
    """The cards ({slot: number of card_make.py, or the name of a run}) and the count of controllers."""
    with open(os.path.join(TESTS, name + ".txt"), encoding="utf-8") as f:
        lines = f.read().splitlines()
    text = " ".join(line[1:].strip() for line in lines if line.startswith("#"))
    cards = {}
    if "two cards of" in text:
        cards = {1: 1, 2: 2}
    found = re.search(r"--player (\d+) CARD", text)
    if found:
        cards[1] = int(found.group(1))
    found = re.search(r"Card 1 is the card at the end of the run ([\w-]+)\.txt", text)
    if found:
        cards[1] = found.group(1)
    found = re.search(r"Card 2 is the card of --player (\d+)", text)
    if found:
        cards[2] = int(found.group(1))
    return cards, sum(line.startswith("port ") for line in lines)


def settings(cards, ports):
    return {
        "SPU": {"Backend": "dummy", "Speed": FAST},
        "emulator": {"AutoUpdate": False, "ShownAutoUpdateConfig": True, "Dynarec": False,
                     "Mcd1": "memcard1.mcd", "Mcd2": "memcard2.mcd",
                     "Mcd1Inserted": 1 in cards, "Mcd2Inserted": 2 in cards},
        "pads": [{"Connected": port <= ports, "DeviceType": 0} for port in (1, 2)],
    }


def make_card(name, slot, source, path):
    if isinstance(source, int):
        command = [sys.executable, os.path.join(TOOLS, "card_make.py"), "--version", name[-2:],
                   "--player", str(source), path]
        made = subprocess.run(command, cwd=ROOT, capture_output=True, text=True)
        if made.returncode:
            raise Error(f"card_make.py: {made.stderr.strip()}")
    else:
        card = os.path.join(OUT, source, "memcard1.mcd")
        if not os.path.isfile(card):
            raise Error(f"the card at the end of {source} is not there")
        shutil.copyfile(card, path)


def run_one(name, args):
    """The result is (exit code, seconds, the last lines of the report)."""
    start, version = time.time(), name[-2:]
    folder = os.path.join(OUT, name)
    files = {k: os.path.join(OUT, name + "." + k) for k in ("nat", "emu", "nat.wav", "emu.wav", "txt", "png", "log")}
    disc = os.path.join(ROOT, "inputs", "discs", DISCS[version])
    program = os.path.abspath(args.program.replace("{v}", version))
    script = os.path.join("native", "tests", name + ".txt")
    cards, ports = read_needs(name)
    os.makedirs(folder, exist_ok=True)
    own = {}
    for slot, source in cards.items():
        own[slot] = os.path.join(folder, f"native{slot}.mcd")
        make_card(name, slot, source, own[slot])
    if not (args.reuse and os.path.isfile(files["emu"]) and os.path.isfile(files["emu.wav"])):
        for slot in (1, 2):
            card = os.path.join(folder, f"memcard{slot}.mcd")
            if slot in own:
                shutil.copyfile(own[slot], card)
        with open(os.path.join(folder, "pcsx.json"), "w", encoding="utf-8") as f:
            json.dump(settings(cards, ports), f)
        environment = dict(os.environ, DS_DISC=version, DS_INPUT=script, DS_OUT=files["emu"], DS_PASSES=args.passes)
        command = [EMULATOR, "-no-ui", "-interpreter", "-debugger", "-fastboot", "-run", "-noupdate",
                   "-portable", folder, "-bios", os.path.join(os.path.dirname(EMULATOR), "openbios.elf"),
                   "-iso", disc, "-dofile", os.path.join("tools", "native", "media_record.lua"),
                   "-logfile", files["log"], "-wavdump", files["emu.wav"]]
        code = subprocess.run(command, cwd=ROOT, env=environment, stdout=subprocess.DEVNULL,
                              stderr=subprocess.DEVNULL, timeout=TIME_LIMIT).returncode
        if code:
            raise Error(f"the emulator stopped with the code {code}. Read {files['log']}")
    command = [program, "--data", os.path.join(ROOT, "build", version, "native", "data"), "--disc", disc,
               "--input", script, "--media", files["nat"], "--media-passes", args.passes,
               "--media-times", files["emu"], "--wave", files["nat.wav"]]
    for slot, card in own.items():
        command += [f"--card{slot}", card]

    def run_native(late):
        for slot, source in cards.items():      # the run writes on its cards
            make_card(name, slot, source, own[slot])
        done = subprocess.run(command + ["--media-late", str(late)], cwd=ROOT, stdout=subprocess.DEVNULL,
                              stderr=subprocess.PIPE, text=True, errors="replace", timeout=TIME_LIMIT)
        if done.returncode:
            raise Error(f"the native program stopped with the code {done.returncode}: {done.stderr.strip()[-300:]}")

    tries = {}
    for late in LATE if cards else LATE[:1]:
        run_native(late)
        done = subprocess.run([sys.executable, os.path.join(TOOLS, "media.py"), "--unlike", files["nat"], files["emu"]],
                              cwd=ROOT, capture_output=True, text=True)
        if done.returncode:
            raise Error(done.stderr.strip())
        moved, *differ = (int(n) for n in done.stdout.split())
        tries[late] = (len(differ), moved, differ)
        if tries[late][:2] == (0, 0):
            break
    else:
        best = min(tries, key=tries.get)
        if best != late:
            run_native(best)
            late = best
    always = set.intersection(*(set(t[2]) for t in tries.values()))
    agree = [str(n) for n in tries[late][2] if n not in always]
    if os.path.isfile(files["png"]):
        os.remove(files["png"])
    done = subprocess.run([sys.executable, os.path.join(TOOLS, "media.py"), files["nat"], files["emu"], "--wave",
                           files["nat.wav"], files["emu.wav"], "--sheet", files["png"], "--agree", *agree],
                          cwd=ROOT, capture_output=True, text=True)
    with open(files["txt"], "w", encoding="utf-8") as f:
        f.write(f"native: --media-late {late}\n" + done.stdout + done.stderr)
    if done.returncode == 0 and not args.keep:
        for kind in ("nat", "emu", "nat.wav", "emu.wav"):
            os.remove(files[kind])
    lines = [line for line in done.stdout.splitlines() if not line.startswith(("sheet:", "media:"))]
    code = done.returncode if done.returncode in (0, 1, 3) and lines else 2
    if late != LATE[0]:
        lines.insert(0, f"The native program ran with --media-late {late}")
    return code, time.time() - start, lines or [done.stderr.strip()]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("names", nargs="*", help="the runs, for example menus-us")
    parser.add_argument("--all", action="store_true", help="all runs of native/tests/")
    parser.add_argument("--jobs", type=int, default=4, help="the runs at one time (default: 4)")
    parser.add_argument("--passes", default="1-999999/50", help="the passes with a picture (default: 1-999999/50)")
    parser.add_argument("--program",
                        default=os.path.join(ROOT, "build", "native", "{v}", "win", "dragon-seeds-{v}.exe"),
                        help="the native program, with {v} for the disc")
    parser.add_argument("--keep", action="store_true", help="keep the large files")
    parser.add_argument("--reuse", action="store_true", help="use the emulator files that are there")
    args = parser.parse_args()
    known = all_names()
    names = known if args.all else args.names
    wrong = [n for n in names if n not in known]
    if not names or wrong:
        print(f"media_run: {'there is no run ' + ', '.join(wrong) if wrong else 'give the names of runs, or --all'}",
              file=sys.stderr)
        return 2
    os.makedirs(OUT, exist_ok=True)
    codes, lock, finished = {}, threading.Lock(), {n: threading.Event() for n in names}

    def work(name):
        try:
            code, seconds, lines = run_one(name, args)
            head = f"{ {0: 'ok  ', 2: 'STOP', 3: 'time'}.get(code, 'DIFF')} {name}, {seconds:.0f} s"
        except (Error, OSError, subprocess.TimeoutExpired) as e:
            code, head, lines = 2, f"STOP {name}", [str(e)]
        with lock:
            codes[name] = code
            print("\n".join([head] + ["     " + line for line in lines]), flush=True)
        finished[name].set()

    # A run that needs the card of another run comes after it.
    sources = {n: [c for c in read_needs(n)[0].values() if isinstance(c, str) and c in finished] for n in names}
    first = [n for n in names if not sources[n]]
    # The longest runs start first, so that the last one does not run alone.
    first.sort(key=lambda n: -sum(1 for _ in open(os.path.join(TESTS, n + ".txt"), encoding="utf-8")))
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        list(pool.map(work, first))
        list(pool.map(work, [n for n in names if sources[n]]))
    print(f"media_run: {len(names)} runs, {sum(c == 0 for c in codes.values())} with no difference, "
          f"{sum(c == 3 for c in codes.values())} with only another time, "
          f"{sum(c == 1 for c in codes.values())} with a difference, {sum(c == 2 for c in codes.values())} stopped")
    return next(code for code in (2, 1, 3, 0) if code in codes.values())


if __name__ == "__main__":
    sys.exit(main())

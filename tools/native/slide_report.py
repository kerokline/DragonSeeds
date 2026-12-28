#!/usr/bin/env python3
"""Count the parts of the 2D scenes that the program can find again in the next picture (docs/picture-pilots.md, B0).

    python3 tools/native/slide_report.py --program PROGRAM --version us --disc CUE --out FOLDER [RUN...]
    python3 tools/native/slide_report.py --program PROGRAM LOG...

The first form plays the input files native/tests/RUN-VERSION.txt with --sort-log, and then reads the logs. The second
form reads logs that are there. With no RUN, it plays each run that goes to the town with one player.
--program must be the program that wrote the logs, with its debug data: the tool reads the names of the functions from it.

For each scene (the function with WIDE_SCENE) it prints a row:

- paired: the game drew this object one time in the two pictures. The address is a sufficient name.
- still, move, large: the paired parts by their step. A large step is more than --limit pixels.
- shared: the game drew the object more than one time, or it is on the stack. The address is not sufficient.
- shared+move: the shared parts that move. The name is then the line of the call and its number in the picture, and
  only a line with the same count in the two pictures counts. These parts need a mark.
- new: the picture before does not have the object.

Then it prints the lines of the parts that move. Only these need work: a part that stays needs no mark.
The output has names, lines and numbers only.
"""
import argparse
import collections
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TESTS = os.path.join(ROOT, "native", "tests")
# Each scene of the town is in one of these. The other runs have the same scenes, and long battles.
RUNS = """junior bets story training breeding shops home biobank forest lab nursery trophy shops-poor refused-gear""".split()
KINDS = {"S": "sprite", "F": "fast sprite", "B": "box", "G": "polygon", "L": "line"}
Part = collections.namedtuple("Part", "kind object caller x y w h texture")


def passes(path):
    """The base of the log, and then (overlay, scene, parts) for each pass. A battle has its own marks, so it is not here."""
    parts = []
    with open(path, encoding="ascii") as f:
        yield int(f.readline().split()[1], 16)
        for line in f:
            a = line.split()
            if a[0] == "P":
                if a[2] != "vs":
                    yield a[2], int(a[3], 16), [Part(b[0], b[1], int(b[2], 16), *map(int, b[3:7]), b[7]) for b in parts]
                parts = []
            else:
                parts.append(a)


def play(args, run):
    text = open(os.path.join(TESTS, f"{run}-{args.version}.txt"), encoding="utf-8").read()
    log = os.path.join(args.out, f"{run}-{args.version}.log")
    options = []
    # The comment of an input file names its cards. The first one is in slot 1.
    for slot, player in enumerate(re.findall(r"^#.*?--player (\d+)", text, re.M)[:2], 1):
        card = os.path.abspath(f"{log}.{slot}.mcd")
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version,
                        "--player", player, card], check=True, cwd=ROOT, stdout=subprocess.DEVNULL)
        options += [f"--card{slot}", card]
    done = subprocess.run([args.program, "--data", os.path.join(args.out, "home", "cache", args.version, "data"),
                           "--disc", args.disc, "--input", os.path.join(TESTS, f"{run}-{args.version}.txt"),
                           "--sort-log", log, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if done.returncode:
        raise SystemExit(f"{run}: the program gave {done.returncode}: {ascii(done.stdout[-400:])}")
    return log


class Names:
    """The function, the file and the line of an address in a log."""

    def __init__(self, program):
        nm = subprocess.run(["llvm-nm", program], stdout=subprocess.PIPE, check=True).stdout.decode()
        self.start = int(re.search(r"^([0-9a-fA-F]+) \w SortLog_Start$", nm, re.M).group(1), 16)
        self.program, self.known = program, {}

    def load(self, places):
        new = sorted(p for p in places if p not in self.known)
        # An address is after its call. One byte sooner is in the call.
        text = "\n".join(hex(self.start + p - 1) for p in new)
        out = subprocess.run(["llvm-symbolizer", "--no-inlines", "-e", self.program], input=text.encode(),
                             stdout=subprocess.PIPE, check=True).stdout.decode()
        for place, block in zip(new, out.replace("\r", "").strip().split("\n\n")):
            function, line = block.split("\n")[:2]
            line = line.replace("\\", "/").rsplit(":", 1)[0]
            line = line.split("/src/")[-1] if "/src/" in line else os.path.basename(line)
            self.known[place] = re.sub(r"^(us|jp)_((sm|dm|vs|vm|tm|cm|o1)_(?=[A-Z]))?", "", function), line

    def __getitem__(self, place):
        return self.known[place]


def new_line():
    return {"steps": collections.Counter(), "how": collections.Counter(), "kinds": set()}


class Scene:
    def __init__(self):
        self.pictures = 0
        self.count = collections.Counter()
        self.lines = collections.defaultdict(new_line)


def compare(scene, before, now, base, limit):
    """Add the pairs of two pictures to SCENE."""
    def groups(parts, name):
        out = collections.defaultdict(list)
        for part in parts:
            out[name(part)].append(part)
        return out

    objects = [groups(parts, lambda p: (p.object, p.kind)) for parts in (before, now)]
    calls = [groups(parts, lambda p: p.caller) for parts in (before, now)]
    scene.pictures += 1
    shared = set()

    def moved(part, old, how):
        step = max(abs(part.x - old.x), abs(part.y - old.y))
        if step:
            line = scene.lines[part.caller - base]
            line["steps"][step] += 1
            line["how"][how] += 1
            line["kinds"].add(part.kind)
        return step

    for (name, _), parts in objects[1].items():
        old = objects[0].get((name, parts[0].kind), [])
        if name != "stack" and len(parts) == 1 and len(old) == 1:
            step = moved(parts[0], old[0], "paired")
            scene.count["paired"] += 1
            scene.count["still" if step == 0 else "move" if step <= limit else "large"] += 1
        elif name != "stack" and len(parts) == 1 and not old:
            scene.count["new"] += 1
        else:
            scene.count["shared"] += len(parts)
            shared.update(id(part) for part in parts)
    for caller, parts in calls[1].items():
        old = calls[0].get(caller, [])
        if len(old) == len(parts):
            for part, other in zip(parts, old):
                if id(part) in shared:
                    scene.count["shared+move"] += 0 < moved(part, other, "shared") <= limit


def read(log, limit):
    """The scenes of LOG: the key is the overlay and the place of the scene in the code."""
    rows = passes(log)
    base, last, found = next(rows), None, {}
    for overlay, scene, parts in rows:
        key = overlay, scene - base if scene else 0
        # A load draws nothing, and the picture after it is a new one.
        if last is not None and last[0] == key and last[1] and parts:
            compare(found.setdefault(key, Scene()), last[1], parts, base, limit)
        last = key, parts
    return found


def main():
    parser = argparse.ArgumentParser(description="Count the parts that slide in the 2D scenes.")
    parser.add_argument("--program", required=True)
    parser.add_argument("--version", choices=("us", "jp"))
    parser.add_argument("--disc")
    parser.add_argument("--out")
    parser.add_argument("--limit", type=int, default=40, help="the largest step of a slide, as SPRITE_MAX of renderer.c")
    parser.add_argument("--least", type=int, default=8, help="print a line only with this many steps")
    parser.add_argument("names", nargs="*", metavar="RUN or LOG")
    args = parser.parse_args()
    args.program = os.path.abspath(args.program)
    if args.version:
        if not args.disc or not args.out:
            parser.error("--version needs --disc and --out")
        args.out = os.path.abspath(args.out)
        home = os.path.join(args.out, "home")
        shutil.rmtree(home, ignore_errors=True)
        os.makedirs(home)
        subprocess.run([args.program, "--prepare", "--home", home, "--disc", args.disc], check=True, stdout=subprocess.DEVNULL)
        with concurrent.futures.ThreadPoolExecutor(5) as pool:
            logs = list(pool.map(lambda run: play(args, run), args.names or RUNS))
    else:
        logs = args.names
    names, scenes = Names(args.program), collections.defaultdict(Scene)
    with concurrent.futures.ProcessPoolExecutor(5) as pool:
        results = list(pool.map(read, logs, [args.limit] * len(logs)))
    for found in results:
        names.load({key[1] for key in found if key[1]} | {p for s in found.values() for p in s.lines})
        for (overlay, place), scene in found.items():
            total = scenes[overlay, names[place][0] if place else "(no WIDE_SCENE)"]
            total.pictures += scene.pictures
            total.count.update(scene.count)
            for caller, line in scene.lines.items():
                out = total.lines[names[caller]]
                out["steps"].update(line["steps"])
                out["how"].update(line["how"])
                out["kinds"] |= line["kinds"]
    columns = "paired still move large shared shared+move new".split()
    print("| Overlay | Scene | Pictures |", " | ".join(columns), "|")
    print("|---" * (3 + len(columns)) + "|")
    order = sorted(scenes.items(), key=lambda item: -item[1].count["move"] - item[1].count["shared+move"])
    for (overlay, name), scene in order:
        print(f"| {overlay} | `{name}` | {scene.pictures:,} |", " | ".join(f"{scene.count[c]:,}" for c in columns), "|")
    for (overlay, name), scene in order:
        lines = [(line, data) for line, data in scene.lines.items() if sum(data["steps"].values()) >= args.least]
        if not lines:
            continue
        print(f"\n{overlay} {name}: the lines of the parts that move")
        for (function, place), data in sorted(lines, key=lambda item: -sum(item[1]["steps"].values())):
            steps = " ".join(f"{step}x{count}" for step, count in data["steps"].most_common(6))
            kinds = ", ".join(sorted(KINDS[k] for k in data["kinds"]))
            print(f"  {function} {place} ({kinds}; {' '.join(f'{k} {v}' for k, v in data['how'].items())}): steps {steps}")


if __name__ == "__main__":
    main()

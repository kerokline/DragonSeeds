#!/usr/bin/env python3
"""List the 2D parts that move outside the battles, and tell which of them have marks (docs/smooth-catalog.md).

    python3 tools/native/slide_report.py --program PROGRAM --version us --disc CUE --out FOLDER [RUN...]
    python3 tools/native/slide_report.py --program PROGRAM LOG...

The first form plays the input files native/tests/RUN-VERSION.txt with --sort-log and --smooth-battles yes, and then
reads the logs. The second form reads logs that are there. With no RUN, it plays each run but "reload", which needs the
card of another run. --program must be the program that wrote the logs, with its debug data: the tool reads the names
of the functions from it.

For each scene it prints a row. A scene is the function with WIDE_SCENE, or else the function of the overlay that draws
the most parts in the picture and is not a helper ("_Draw" in its name):

- smooth: the pictures with SMOOTH_SCENE. The program draws no picture between two others in the rest.
- marked: the steps of the parts with a mark (include/smooth.h), also those on a panel.
- slide: the steps with no mark, of a part that moves in two pictures one after the other, or more.
- jump: the steps with no mark of a part that moves in one picture only, for example a cursor.
- large: the steps of more than --limit pixels with no mark. The program never makes a picture in the middle of these.
- color: the changes of the color with no mark.

A part is the same one in two pictures if the game draws it one time from the same object. If not, its name is the line
of the call and its number in the picture, and only a line with the same count in the two pictures counts. So a wrong
pair is possible, and a line that draws more parts now has no count. A model is not in the log.

After the rows come the functions that draw in each scene that is not smooth, and the lines with no mark that move or
change their color. RUN:PASS is the first place. The output has names, lines and numbers only.
"""
import argparse
import bisect
import collections
import concurrent.futures
import functools
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TESTS = os.path.join(ROOT, "native", "tests")
# These runs need the cards of another run.
NOT_PLAYED = {"reload"}
KINDS = {"S": "sprite", "F": "fast sprite", "B": "box", "G": "polygon", "L": "line"}
Part = collections.namedtuple("Part", "kind object caller x y w h texture color mark")


def passes(path):
    """The base of the log, and then (pass, overlay, scene, is smooth, parts) for each pass, without the battles."""
    parts = []
    with open(path, encoding="ascii") as f:
        yield int(f.readline().split()[1], 16)
        for line in f:
            a = line.split()
            if a[0] == "P":
                if a[2] != "vs":
                    yield (int(a[1]), a[2], int(a[3], 16), a[4] == "1",
                           [Part(b[0], b[1], int(b[2], 16), *map(int, b[3:7]), b[7], b[8], b[9] != "0") for b in parts])
                parts = []
            else:
                parts.append(a)


def all_runs(version):
    end = f"-{version}.txt"
    return sorted({name[:-len(end)] for name in os.listdir(TESTS) if name.endswith(end)} - NOT_PLAYED)


def play(args, run):
    text = open(os.path.join(TESTS, f"{run}-{args.version}.txt"), encoding="utf-8").read()
    log = os.path.join(args.out, f"{run}-{args.version}.log")
    options = []
    # The comment of an input file names its cards. The first one is in slot 1.
    comment = "\n".join(re.findall(r"^#.*", text, re.M))
    players = re.findall(r"--player (\d+)", comment)[:2] or (["1", "2"] if "two cards" in comment else [])
    for slot, player in enumerate(players, 1):
        card = os.path.abspath(f"{log}.{slot}.mcd")
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "card_make.py"), "--version", args.version,
                        "--player", player, card], check=True, cwd=ROOT, stdout=subprocess.DEVNULL)
        options += [f"--card{slot}", card]
    done = subprocess.run([args.program, "--data", os.path.join(args.out, "home", "cache", args.version, "data"),
                           "--disc", args.disc, "--input", os.path.join(TESTS, f"{run}-{args.version}.txt"),
                           "--smooth-battles", "yes", "--render-thread", "yes", "--sort-log", log, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if done.returncode:
        raise SystemExit(f"{run}: the program gave {done.returncode}: {ascii(done.stdout[-400:])}")
    return log


def nm(program):
    """The addresses of the functions of PROGRAM in order, their names, and the address of SortLog_Start."""
    text = subprocess.run(["llvm-nm", "-n", program], stdout=subprocess.PIPE, check=True).stdout.decode()
    rows = [(int(a, 16), name) for a, name in re.findall(r"^([0-9a-fA-F]+) [tT] (\S+)$", text, re.M)]
    return [a for a, _ in rows], [name for _, name in rows], next(a for a, name in rows if name == "SortLog_Start")


def plain(name):
    return re.sub(r"^(us|jp)_((sm|dm|vs|vm|tm|cm|o1)_(?=[A-Z]))?", "", name)


class Names:
    """The function, the file and the line of an address in a log."""

    def __init__(self, program):
        self.start = nm(program)[2]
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
            self.known[place] = plain(function), line

    def __getitem__(self, place):
        return self.known[place]


COLUMNS = "smooth marked slide jump large color".split()


class Scene:
    def __init__(self):
        self.pictures = 0
        self.count = collections.Counter()
        self.drawn = collections.Counter()      # the place of a call: the pictures with it
        self.lines = {}                         # the place of a call: a Line


class Line:
    def __init__(self):
        self.count, self.steps, self.kinds, self.first = collections.Counter(), collections.Counter(), set(), None

    def add(self, column, kind, where):
        self.count[column] += 1
        self.kinds.add(kind)
        self.first = min(self.first or where, where, key=lambda w: w[1])


def compare(scene, before, now, base, limit, number, moves):
    """Add the pairs of two pictures to SCENE, and the small steps with no mark to MOVES."""
    def groups(parts, name):
        out = collections.defaultdict(list)
        for part in parts:
            out[name(part)].append(part)
        return out

    objects = [groups(parts, lambda p: (p.object, p.kind)) for parts in (before, now)]
    calls = [groups(parts, lambda p: p.caller) for parts in (before, now)]
    for caller, parts in calls[1].items():
        others = calls[0].get(caller, [])
        for i, part in enumerate(parts):
            name = part.object, part.kind
            if part.object != "stack" and len(objects[1][name]) == 1:
                old, key = objects[0].get(name, []), name
                old = old[0] if len(old) == 1 else None
            else:
                old, key = others[i] if len(others) == len(parts) else None, (caller, i)
            if old is None:
                continue
            step = max(abs(part.x - old.x), abs(part.y - old.y))
            if part.mark:
                scene.count["marked"] += step != 0
                continue
            if step > limit:
                yield caller - base, "large", part.kind, step
            elif step:
                moves[key][number] = caller - base, part.kind, step
            if part.color != old.color:
                yield caller - base, "color", part.kind, 0


def read(log, limit, table):
    """The scenes of LOG: the key is the overlay and the name of the scene. TABLE is from nm()."""
    run = os.path.basename(log).rsplit(".", 1)[0]
    rows = passes(log)
    base, last, found = next(rows), None, {}
    moves, keys = collections.defaultdict(dict), {}

    @functools.cache
    def function(place):
        return table[1][bisect.bisect_right(table[0], place - base + table[2] - 1) - 1]

    def scene_name(scene, overlay, parts):
        if scene:
            return plain(function(scene))
        names = collections.Counter(function(part.caller) for part in parts)
        own = [name for name, _ in names.most_common() if re.match(f"(us|jp)_{overlay}_", name)]
        # A helper draws for more than one screen, so it is the name only if nothing else draws.
        screens = [name for name in own if not re.search(r"_(Draw|Scroll)", name)]
        return plain((screens or own or [name for name, _ in names.most_common()])[0])

    def add(key, place, column, kind, step, number):
        scene = found[key]
        scene.count[column] += 1
        line = scene.lines.setdefault(place, Line())
        line.add(column, kind, (run, number))
        if step:
            line.steps[step] += 1

    for number, overlay, scene, is_smooth, parts in rows:
        if parts:
            key = overlay, scene_name(scene, overlay, parts)
            data = found.setdefault(key, Scene())
            data.pictures += 1
            data.count["smooth"] += is_smooth
            data.drawn.update({part.caller - base for part in parts})
            # A load draws nothing, and the picture after it is a new one.
            if last is not None and last[0] == (overlay, scene) and last[1]:
                for place, column, kind, step in compare(data, last[1], parts, base, limit, number, moves):
                    add(key, place, column, kind, step, number)
            keys[number] = key
        last = (overlay, scene), parts
    for steps in moves.values():
        for number, (place, kind, step) in steps.items():
            add(keys[number], place, "slide" if number - 1 in steps or number + 1 in steps else "jump", kind, step, number)
    return found


def main():
    parser = argparse.ArgumentParser(description="List the 2D parts that move outside the battles.")
    parser.add_argument("--program", required=True)
    parser.add_argument("--version", choices=("us", "jp"))
    parser.add_argument("--disc")
    parser.add_argument("--out")
    parser.add_argument("--limit", type=int, default=40, help="the largest step of a slide, as SPRITE_MAX of renderer.c")
    parser.add_argument("--least", type=int, default=8, help="print a line only with this many steps or changes")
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
        with concurrent.futures.ThreadPoolExecutor(6) as pool:
            logs = list(pool.map(lambda run: play(args, run), args.names or all_runs(args.version)))
    else:
        logs = args.names
    names, scenes = Names(args.program), collections.defaultdict(Scene)
    with concurrent.futures.ProcessPoolExecutor(5) as pool:
        results = list(pool.map(read, logs, [args.limit] * len(logs), [nm(args.program)] * len(logs)))
    for found in results:
        names.load({p for s in found.values() for p in (*s.lines, *s.drawn)})
        for key, scene in found.items():
            total = scenes[key]
            total.pictures += scene.pictures
            total.count.update(scene.count)
            total.drawn.update({names[p]: count for p, count in scene.drawn.items()})
            for place, line in scene.lines.items():
                out = total.lines.setdefault(names[place], Line())
                out.count.update(line.count)
                out.steps.update(line.steps)
                out.kinds |= line.kinds
                out.first = out.first or line.first
    print("| Overlay | Scene | Pictures |", " | ".join(COLUMNS), "|")
    print("|---" * (3 + len(COLUMNS)) + "|")
    order = sorted(scenes.items(), key=lambda item: (-item[1].count["slide"], item[0]))
    for (overlay, name), scene in order:
        print(f"| {overlay} | `{name}` | {scene.pictures:,} |", " | ".join(f"{scene.count[c]:,}" for c in COLUMNS), "|")
    for (overlay, name), scene in order:
        if scene.count["smooth"] < scene.pictures:
            drawn = collections.Counter()
            for (function, _), count in scene.drawn.items():
                drawn[function] = max(drawn[function], count)
            print(f"\n{overlay} {name}: the functions that draw (pictures)")
            print("  " + ", ".join(f"{function} {count:,}" for function, count in drawn.most_common()))
        lines = [item for item in scene.lines.items() if sum(item[1].count.values()) >= args.least]
        if lines:
            print(f"\n{overlay} {name}: the lines with no mark")
        for (function, place), line in sorted(lines, key=lambda item: -sum(item[1].count.values())):
            steps = " ".join(f"{step}x{count}" for step, count in line.steps.most_common(6))
            print(f"  {function} {place} ({', '.join(sorted(KINDS[k] for k in line.kinds))}):",
                  ", ".join(f"{column} {line.count[column]}" for column in COLUMNS if line.count[column]),
                  f"; steps {steps}; {line.first[0]}:{line.first[1]}")


if __name__ == "__main__":
    main()

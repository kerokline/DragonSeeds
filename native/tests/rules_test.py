#!/usr/bin/env python3
"""The test of the rules of play (include/rules.h, native/platform/rule_select.h).

    python3 native/tests/rules_test.py --version jp --program PROGRAM --disc CUE --out FOLDER [--ending]

Most rules bring a thing of the US game to the JP game. For JP, the test plays the same buttons with no
rule and with one rule, and it reads the RAM of the game from the state file (--state). Without the rule,
the game must do what the JP disc does. For US, all rules together must change nothing in the menus: the two
state files must be the same. Two rules are for US. The test of "trade-music" removes a controller during the
exchange of a trade, and measures the music after it. The test of "dragon-names" catches a dragon in the forest,
and reads its name and the table of names, also in the team battle and at the title.
"random-dragons" has a test on the two discs: it reads the dragons of the forest and of the team battle.
--ending does the ending of the JP game only, because the way to it is long. --dragons does the test of
"random-dragons" only. --names does the test of "shared-names" only, on the two discs: it types names for a
new dragon and reads their effect. --all-names types each name of native/data/shared-names.json.
"""
import argparse
import array
import collections
import concurrent.futures
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import wave

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "native"))
import card_make  # noqa: E402
import shared_names  # noqa: E402
import state  # noqa: E402
import textcodec  # noqa: E402
import wdc_names  # noqa: E402

LOGO, TITLE, DEMO = 0xD, 6, 5        # the low half of gDmModeState
WAITS = range(0, 15, 3)
MUSIC_SECONDS, QUIET, LOUD = 4, 50, 300        # the mean level of the samples at the end of the trade
SPECIAL_DRAGON = 2862      # the pass of the button in forest-us.txt that selects it
FOREST_CAUGHT, TEAM_SHOWN, TITLE_SHOWN = 3150, 800, 60     # a pass after the catch, with the teams, and with the title
USUAL, SPECIAL = 432, 32     # the rows of the list of dragons
RANDOM_WAITS = (0, 1, 2, 7)
AFTER_LOGO = 120
# The names of a new dragon: the passes from one button to the next one, the passes from one state to the next one, the
# buttons to the next name, the passes for the name entry to come back, and the most names in one run.
STEP, GRID, AGAIN, BACK, BATCH = 8, 32, 20, 48, 50
FIRST_LINE, LINES = 0x35, {0x35, 0x36, 0x37}     # of a lost title defense


# The rules that change nothing in the US menus. "dragon-names" changes the table of names.
US_NO_CHANGE = "caught-dragon,skip-logo,skip-demo,skip-ending,wdc-lines,trade-music"


def address(name, version="jp", files=("symbol_addrs", "job/sm.symbol_addrs", "job/dm.symbol_addrs")):
    for file in (f"config/{file}.{version}.txt" for file in files):
        with open(os.path.join(ROOT, file), encoding="utf-8") as f:
            found = re.search(rf"^{name} = 0x80(\w+)", f.read(), re.M)
        if found:
            return int(found.group(1), 16)
    raise SystemExit(f"rules_test.py: no address for {name}")


def presses(buttons):
    """The lines of an input file for [(pass, button)]. Each button is down for three passes."""
    return "".join(f"{at} {button}\n{at + 3} -\n" for at, button in buttons)


def start_of(name, last):
    """The input file NAME, up to the pass LAST. All buttons are up at its end."""
    out = []
    with open(os.path.join(ROOT, "native", "tests", name), encoding="utf-8") as f:
        for line in f:
            word = line.split()
            if word and word[0].isdigit() and int(word[0]) >= last:
                break
            out.append(line)
    return "".join(out) + f"{last} -\n"


class Test:
    def __init__(self, args):
        self.args, self.out, self.bad = args, args.out, 0
        shutil.rmtree(self.out, ignore_errors=True)
        os.makedirs(self.out)
        self.home = os.path.abspath(args.home or os.path.join(self.out, "home"))
        if not args.home:
            self.program("--prepare", "--home", self.home)
        self.data = os.path.join(self.home, "cache", args.version, "data")
        self.pool = concurrent.futures.ThreadPoolExecutor(4)

    def program(self, *options):
        done = subprocess.run([self.args.program, "--disc", self.args.disc, *options],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if done.returncode:
            raise SystemExit(f"FAIL {options}: {done.returncode} {ascii(done.stdout[-500:])}")

    def check(self, name, good, text=""):
        print(f"{'ok  ' if good else 'FAIL'} {name}")
        if not good:
            self.bad += 1
            print(ascii(text))

    def play(self, name, rules, buttons, first, players=(), change=(), more=(), step=1):
        """Play the text BUTTONS. The result is the path of the state file, from the pass FIRST."""
        path = os.path.join(self.out, name)
        with open(path + ".txt", "w", encoding="utf-8", newline="\n") as f:
            f.write(buttons)
        options = ["--data", self.data, "--rules", rules, "--input", path + ".txt", "--state", path + ".state",
                   "--state-passes", f"{first}-999999/{step}", *more]
        for slot, player in enumerate(players, 1):
            card = f"{path}-{slot}.mcd"
            subprocess.run([sys.executable, card_make.__file__, "--version", self.args.version, "--player", str(player),
                            card], check=True)
            if slot == 1 and change:
                self.change_card(card, change)
            options += [f"--card{slot}", card]
        self.program(*options)
        return path + ".state"

    def change_card(self, card, change):
        """Change bytes [(offset, value)] in the two copies of the save, which is the first file of the card."""
        size = card_make.Block(self.args.version).kind.size
        with open(card, "r+b") as f:
            data = bytearray(f.read())
            for copy in (card_make.BLOCK, card_make.BLOCK + card_make.SECOND_COPY):
                for at, value in change:
                    data[copy + at] = value
                end = copy + size - 1
                data[end] = 0
                data[end] = sum(data[copy:end]) & 0xFF
            f.seek(0)
            f.write(data)

    def read(self, path, **places):
        """The last values, and {name: [(pass, value)]} of each change. A place is (address, size)."""
        file, log, last = state.State(path, "nat"), {name: [] for name in places}, {}
        while file.next():
            for name, (at, size) in places.items():
                value = int.from_bytes(file.memory[at:at + size], "little")
                if last.get(name) != value:
                    log[name].append((file.number, value))
                    last[name] = value
        file.file.close()
        os.remove(path)
        return last, log

    def run(self, name, rules, buttons, first, places, players=(), change=()):
        return self.pool.submit(lambda: self.read(self.play(name, rules, buttons, first, players, change), **places))


def us_test(t):
    with open(os.path.join(ROOT, "native", "tests", "menus-us.txt"), encoding="utf-8") as f:
        text = f.read()
    paths = list(t.pool.map(lambda name, rules: t.play(name, rules, text, 1),
                            ("us-original", "us-rules"), ("original", US_NO_CHANGE)))
    data = []
    for path in paths:
        with open(path, "rb") as f:
            data.append(f.read())
        os.remove(path)
    t.check("US: the rules change nothing", len(data[0]) > 100000 and data[0] == data[1])


def level(path):
    """The mean level of the last seconds of a WAV file."""
    with wave.open(path, "rb") as f:
        count = MUSIC_SECONDS * f.getframerate()
        f.setpos(f.getnframes() - count)
        samples = array.array("h", f.readframes(count))
    return sum(map(abs, samples)) / len(samples)


def trade_test(t):
    """The exchange of a trade, with and without a pause, and with and without the rule."""
    way = start_of("trade-us.txt", 1200)
    # Player 2 loses the controller, connects it again, and goes on with START.
    pause = "1201 - out\n1216 - -\n1260 - start\n1263 - -\n"

    def play(name, rule, buttons):
        path = os.path.join(t.out, name)
        state_file = t.play(name, rule, way + buttons + "1900 end\n", 1900, (1, 2),
                            more=("--wave", path + ".wav", "--sound-log", path + ".log"))
        os.remove(state_file)
        with open(path + ".log", encoding="utf-8") as f:
            return path + ".wav", f.read()

    runs = {(kind, rule): t.pool.submit(play, f"trade-{kind}-{rule}", rule, buttons)
            for kind, buttons in (("plain", ""), ("pause", pause)) for rule in ("original", "trade-music")}
    runs = {key: run.result() for key, run in runs.items()}
    data = []
    for rule in ("original", "trade-music"):
        with open(runs["plain", rule][0], "rb") as f:
            data.append(f.read())
    t.check("US: with no pause, the rule does not change the sound of a trade",
            len(data[0]) > 1000000 and data[0] == data[1])
    levels = {key: level(path) for key, (path, _log) in runs.items()}
    pauses = {key: log.count("SsSeqPause(") for key, (_path, log) in runs.items()}
    t.check("US: the music plays after a trade with no pause", levels["plain", "original"] > LOUD, levels)
    t.check("US: the controller pause comes in the exchange",
            pauses["pause", "original"] == pauses["plain", "original"] + 1, pauses)
    t.check("US: after a pause in the exchange there is no music", levels["pause", "original"] < QUIET, levels)
    t.check("  with the rule, the music plays", levels["pause", "trade-music"] > LOUD, levels)
    print("     levels:", {" ".join(key): round(value) for key, value in levels.items()})
    for path, _log in runs.values():
        os.remove(path)


def names_test(t):
    """The names of the WDC dragons: the table of the forest, of the team battle and of the title, and a caught dragon."""
    rows, size = 464, wdc_names.LIMIT * 2
    kind = card_make.Block("us").kind
    name = address("gSave", "us") + card_make.gendata.part_of(kind, ".unk320[2].name")[1]
    forest = {"table": (address("gRosterNames", "us", ("job/sm.symbol_addrs",)), rows * size), "name": (name, size)}
    team = {"table": (address("gRosterNames", "us", ("job/cm.symbol_addrs",)), rows * size)}
    viewer = {"table": (0xAB424, rows * size)}      # gRosterNames of JOB/DM.X
    names = wdc_names.load(wdc_names.FILE)["names"]

    def text(value, count):
        """COUNT names of the game."""
        data = value.to_bytes(count * size, "little")
        rows = [struct.unpack_from(f"<{size // 2}H", data, i * size) for i in range(count)]
        return ["".join(textcodec.decode([code], "us") if code else " " for code in row).rstrip() for row in rows]

    def buttons(place, last):
        """The input file to the pass LAST. In the forest, with no move to the special dragon of the list."""
        lines = start_of(f"{place}-us.txt", last).splitlines(True)
        if place == "forest":
            lines.remove(f"{SPECIAL_DRAGON} down\n")
        return "".join(lines) + f"{last + 1} end\n"

    runs = {(place, rule): t.run(f"names-{place}-{rule}", rule, buttons(place, last),
                                 last - 20, places, players)
            for place, last, places, players in (("forest", FOREST_CAUGHT, forest, (8, 11)), ("team", TEAM_SHOWN, team, (1, 2)),
                                                 ("menus", TITLE_SHOWN, viewer, ()))
            for rule in ("original", "dragon-names")}
    last = {key: run.result()[0] for key, run in runs.items()}
    for place in ("forest", "team", "menus"):
        old, new = (text(last[place, rule]["table"], rows) for rule in ("original", "dragon-names"))
        t.check(f"US: the names of the {place}, original", old[:wdc_names.COUNT] == wdc_names.KEYS, old[:3])
        t.check("  with the rule, each WDC dragon has a name", new[:wdc_names.COUNT] == list(names.values()), new[:3])
        old, new = old[wdc_names.COUNT:], new[wdc_names.COUNT:]
        want = [name if name == "GTX" else " ".join(word.capitalize() for word in name.split()) for name in old]
        t.check("  and the other 32 names have only the first letter of a word as a capital",
                all(name.isupper() for name in old) and new == want, new)
    print("     the caught dragon:", *(text(last["forest", rule]["name"], 1)[0] for rule in ("original", "dragon-names")))
    old, new = (text(last["forest", rule]["name"], 1)[0] for rule in ("original", "dragon-names"))
    t.check("US: a caught dragon is WDC and a number", old in names, old)
    t.check("  with the rule, it has the name of the same row", new == names.get(old), new)


def later(buttons, wait):
    """The input BUTTONS, with each line after the first long pause after the logo WAIT passes later."""
    lines = buttons.splitlines()
    steps = [(i, int(line.split()[0]), line.split()[1:]) for i, line in enumerate(lines) if line[:1].isdigit()]
    for (_i, at, words), (following, then, _words) in zip(steps, steps[1:]):
        if at >= AFTER_LOGO and set(words) == {"-"} and then - at >= 40:
            for i, number, rest in steps:
                if i >= following:
                    lines[i] = " ".join((str(number + wait), *rest))
            return "\n".join(lines) + "\n"
    raise SystemExit("rules_test.py: the input file has no long pause")


def dragons_test(t):
    """The dragons of the forest and of the team battle, with no card and with a card of other games."""
    version = t.args.version
    kind = address("gSave", version) + card_make.gendata.part_of(card_make.Block(version).kind, ".unk320[2].kind")[1]
    forest = {"ids": (address("gForestWildIds", version, ("job/sm.symbol_addrs",)), 12), "caught": (kind, 1)}
    team = {"ids": (address("gTeamIds", version, ("job/cm.symbol_addrs",)), 24)}
    rule = "random-dragons"

    def play(place, name, rules, players, wait=0):
        """The player comes WAIT passes later. The number of the pass is a part of the random numbers."""
        last, places = (FOREST_CAUGHT, forest) if place == "forest" else (TEAM_SHOWN, team)
        buttons = start_of(f"{place}-{version}.txt", last) + f"{last + 1} end\n"
        buttons = later(buttons, wait)
        return t.run(f"dragons-{place}-{name}", rules, buttons, last + wait - 20, places, players)

    # In the forest, slot 2 is empty. In the team battle, slot 1 has a save of this game, or nothing.
    runs = {}
    for place, own, other in (("forest", (8,), (8, 11)), ("team", (5,), (1, 11))):
        runs[place, "original"] = play(place, "original", "original", own)
        for wait in RANDOM_WAITS:
            runs[place, wait] = play(place, f"rule-{wait}", rule, own, wait)
        runs[place, "other"] = play(place, "other", rule, other)
        runs[place, "other original"] = play(place, "other-original", "original", other)
    runs["team", "none"] = play("team", "none", rule, ())
    last = {key: run.result()[0] for key, run in runs.items()}

    def teams(key):
        value = last[key]["ids"]
        ids = [value >> 32 * i & 0xFFFFFFFF for i in range(3 if key[0] == "forest" else 6)]
        return [tuple(ids[i:i + 3]) for i in range(0, len(ids), 3)]

    def good(ids):
        return ids[0] != ids[1] and max(ids[:2]) < USUAL <= ids[2] < USUAL + SPECIAL

    for place in ("forest", "team"):
        rolls = [teams((place, wait)) for wait in RANDOM_WAITS]
        t.check(f"{version}: the {place} has two usual dragons and a special one", all(good(ids) for r in rolls for ids in r), rolls)
        t.check("  and other ones each time", len({str(r) for r in rolls}) == len(rolls), rolls)
        t.check("  a card with saves of other games selects them as on the PS1",
                teams((place, "other")) == teams((place, "other original")) and
                teams((place, "other"))[0] != (0, 1, 2), teams((place, "other")))
        print("     ", *rolls)
    t.check(f"{version}: the team battle needs no card", all(good(ids) for ids in teams(("team", "none"))), teams(("team", "none")))
    t.check("  the two teams are different", teams(("team", "none"))[0] != teams(("team", "none"))[1])
    t.check(f"{version}: with no card in slot 2, there is no catch, original", last["forest", "original"]["caught"] == 0,
            last["forest", "original"])
    t.check("  with the rule, the player catches a dragon", last["forest", 0]["caught"] == 2, last["forest", 0])


class NameEntry:
    """The letters of the name entry (NameEntry_Update), and the buttons that type a name."""

    def __init__(self, t):
        with open(os.path.join(t.data, "text.json"), encoding="utf-8") as f:
            pages = json.load(f)["images"]["sm"]["objects"]["gNameGrids"]["value"]
        self.version = t.args.version
        self.pages = [[[*self.cells(row)] for row in page] for page in pages]
        self.last = 12 if self.version == "jp" else 9       # the row of the button that ends the entry

    @staticmethod
    def cells(row):
        """The ten letters of a row. A cell with no letter is an empty text, and {04D6} is the space."""
        for item in re.findall(r"\{[^}]*\}|.", row):
            count = re.fullmatch(r"\{0(?:\*(\d+))?\}", item)
            yield from [""] * int(count.group(1) or 1) if count else [" " if item == "{04D6}" else item]

    def moves(self, at):
        """[(button, place)] from the place (page, row, column)."""
        page, row, column = at
        grid = self.pages[page]
        if row < 9:
            for button, step in (("left", -1), ("right", 1)):
                to = (column + step) % 10
                while not grid[row][to]:
                    to = (to + step) % 10
                yield button, (page, row, to)
            if column < 6:
                yield "up", (page, (row - 1) % 9, column)
            elif row > 0:
                to = row - 1
                while to and not grid[to][column]:
                    to -= 1
                if grid[to][column]:
                    yield "up", (page, to, column)
        elif self.version == "jp" and row < 12:
            yield "circle", (row - 9, row, column)
        if column < 6:
            if row < 9:
                yield "down", (page, (row + 1) % 9, column)
            return
        to = row + 1
        while to < 9 and not grid[to][column]:
            to += 1
        yield "down", (page, to if to <= self.last else 0, column)

    def buttons(self, name):
        """The buttons that type NAME and end the entry."""
        ok, at, out = "circle" if self.version == "jp" else "cross", (0, 0, 0), []
        for letter in name:
            ways, places = {at: []}, collections.deque([at])
            while places:
                at = places.popleft()
                if at[1] < 9 and self.pages[at[0]][at[1]][at[2]] == letter:
                    break
                for button, to in self.moves(at):
                    if to not in ways:
                        ways[to] = ways[at] + [button]
                        places.append(to)
            else:
                raise SystemExit(f"rules_test.py: the name entry has no {ascii(letter)}")
            out += ways[at] + [ok]
        # After the last letter that fits, the game goes to the button that ends the entry.
        return out + ([] if len(name) == shared_names.LIMIT[self.version] else ["start"]) + [ok]


def shared_names_test(t, everything):
    """Type names for a new dragon. A name must have the same list and the same replies in the two games."""
    version, data = t.args.version, shared_names.load(shared_names.FILE)
    entry, other = NameEntry(t), shared_names.OTHER[version]
    files, first = ("job/sm.symbol_addrs", "symbol_addrs"), {"us": 2945, "jp": 2520}[version]
    way = start_of(f"breeding-{version}.txt", first)
    limit = shared_names.LIMIT[version]
    places = {name: (address(symbol, version, files), size) for name, symbol, size in
              (("list", "gBreedNameCategory", 1), ("phase", "gBreedNamePhase", 1), ("text", "gNameEntryText", limit * 2),
               ("reply", "gDlgText", 4))}
    comments = {n: (address(f"gBreedNameComments{n}", version, files), count) for n, count in
                enumerate((7, 5, 5, 4, 5, 7, 5, 6), 1)}
    places.update({f"replies{n}": (at, count * 4) for n, (at, count) in comments.items()})
    with open(os.path.join(t.data, "names.json"), encoding="utf-8") as f:
        lists = json.load(f)["images"]["sm"]["objects"]

    def disc_name(at):
        """The name of the player's disc at a place of the lists, with a space for each code of 0 in it."""
        row = lists[f"gBreedNameList{at[0]}"]["value"][at[1]]
        return re.sub(r"\{0(\*\d+)?\}$", "", row).replace("{0}", " ")[:limit]

    def second(at):
        return shared_names.stand_in(at)[1] > 0

    names = []      # (the typed name, the rules, the place in the lists with its effect, or None)
    for record in data["names"][other]:
        at = tuple(record["at"][0])
        names += [(form, "shared-names", at) for form in record["forms"]]
    chosen = {}
    for name in names:
        chosen.setdefault((name[2][0], second(name[2])), name)
    if not everything:
        names = list(chosen.values())
    names += [(form, "original", None) for form, _rules, _at in list(chosen.values())[:2]]
    own = data["names"][version]
    if not everything:
        own = [next(r for r in own if r["at"][0][0] == n) for n in (4, 7)]
    names += [(disc_name(at), "shared-names", tuple(at)) for record in own for at in record["at"]]
    for pair in data["same"]:
        differs = shared_names.stand_in(pair["us"][0]) != shared_names.stand_in(pair["jp"][0])
        if everything or differs:
            for rules, disc in (("original", version), ("shared-names", "jp")):
                names.append((disc_name(pair[version][0]), rules, tuple(pair[disc][0])))
    # Other capital letters or the other kana set, and a name with a space at another place.
    name = disc_name(own[0]["at"][0])
    changed = name.swapcase() if version == "us" else "".join(
        chr(ord(c) + 0x60) if "ぁ" <= c <= "ゖ" else chr(ord(c) - 0x60) if "ァ" <= c <= "ヶ" else c for c in name)
    names += [(changed, "original", None), (changed, "shared-names", tuple(own[0]["at"][0]))]
    unknown = "Zqxj" if version == "us" else "ぬぬぬ"
    names += [(unknown, "original", None), (unknown, "shared-names", None)]

    def play(number, rules, batch):
        """Type the names of BATCH in one run, and answer no after each one. The result has the memory after each name."""
        at, presses_, ends = first, [], []
        again = ("cross",) if version == "jp" else ("square", "triangle")      # go on, and go back at the question
        for name in batch:
            steps = entry.buttons(name)
            presses_ += [(at + STEP * i, button) for i, button in enumerate(steps, 1)]
            # The state file has one pass of each GRID passes.
            ends.append(-(-(at + STEP * len(steps) + 6 - first) // GRID) * GRID + first)
            presses_ += [(ends[-1] + STEP * i, again[i % len(again)]) for i in range(1, AGAIN + 1)]
            at = ends[-1] + STEP * AGAIN + BACK
        path = t.play(f"shared-{number}", rules, way + presses([p for p in presses_ if p[0] < ends[-1]]) + f"{ends[-1] + 2} end\n", first, (4,),
                      step=GRID)
        file, found = state.State(path, "nat"), {}
        while file.next():
            if file.number in ends:
                found[file.number] = {key: int.from_bytes(file.memory[a:a + size], "little")
                                      for key, (a, size) in places.items()}
        file.file.close()
        os.remove(path)
        return [found[end] for end in ends]

    results = {}
    batches = []
    for rules in ("original", "shared-names"):
        rows = [i for i, name in enumerate(names) if name[1] == rules]
        count = -(-len(rows) // BATCH)
        batches += [(rules, rows[i::count]) for i in range(count)]
    runs = [t.pool.submit(play, number, rules, [names[i][0] for i in rows]) for number, (rules, rows) in enumerate(batches)]
    for (_rules, rows), run in zip(batches, runs):
        results.update(zip(rows, run.result()))
    counts = collections.Counter()
    for i, (name, rules, at) in enumerate(names):
        last = results[i]
        codes = struct.unpack(f"<{limit}H", last["text"].to_bytes(limit * 2, "little"))
        typed = "".join(textcodec.decode([code], version) if code else " " for code in codes).rstrip()
        good = typed == name and last["phase"] >= 2 and last["list"] == (at[0] if at else 0)
        if at:
            replies = struct.unpack(f"<{comments[at[0]][1]}I", last[f"replies{at[0]}"].to_bytes(comments[at[0]][1] * 4, "little"))
            split = {4: 3, 6: 2}.get(at[0])
            if split is not None:
                replies = replies[split:] if second(at) else replies[:split]
            good = good and last["reply"] in replies
        counts[rules, bool(at)] += 1
        if not everything or not good:
            t.check(f"{version}: {ascii(name)}, {rules}: list {at[0] if at else 'none'}", good, (typed, last, at))
    t.check(f"{version}: {len(names)} names were typed", counts["shared-names", True] >= 14 and counts["original", False] >= 3,
            counts)


def jp_tests(t):
    save, kind = address("gSave"), card_make.Block("jp").kind

    def member(path):
        return card_make.gendata.part_of(kind, path)[1]

    head = "port 1 digital\n"
    mode = {"mode": (address("gDmModeState"), 2)}
    caught = {name: (save + member(".unk320[2]." + path), 1) for name, path in
              (("marker", "kind"), ("division", "rank[0]"), ("rank", "rank[1]"))}
    slot0 = (save + member(".unk320[0].kind"), 1)
    last_cell = {"cell": (address("gBiobankLastCell"), 1), "slot0": slot0}
    line = {"line": (address("D_8010D230") + 4, 1), "slot0": slot0}
    logo = head + presses([(30, "start")]) + "60 end\n"
    demo = head + presses([(60, "start"), (1300, "circle")]) + "1400 end\n"
    take_out = start_of("biobank-jp.txt", 2700) + "2701 end\n"
    forest = start_of("forest-jp.txt", 3000) + "3001 end\n"
    bout = start_of("defense-jp.txt", 1541)
    wild = ((member(".unk320[2].kind"), 2),)
    runs = {}
    for form in ("original", "rule"):
        def play(name, rule, *rest):
            return t.run(f"{name}-{form}", rule if form == "rule" else "original", *rest)

        runs["logo", form] = play("logo", "skip-logo", logo, 1, mode)
        runs["demo", form] = play("demo", "skip-demo", demo, 1000, mode)
        runs["forest", form] = play("forest", "caught-dragon", forest, 2900, caught, (8, 11))
        runs["biobank", form] = play("biobank", "caught-dragon", take_out, 2600, last_cell, (15,), wild)
        # The player gives up. The time of the last button selects the random number.
        for wait in WAITS:
            buttons = [(1740, "start"), (1754, "circle"), (1768, "up"), (1782 + wait, "circle")]
            runs["line", form, wait] = play(f"line-{wait}", "wdc-lines", bout + presses(buttons) + "2200 end\n", 1900,
                                            line, (12,))
    result = {key: run.result() for key, run in runs.items()}

    def modes(key):
        return [value for _pass, value in result[key][1]["mode"]]

    # Without the rule, the movie is one pass of the main loop, because it does not read the buttons.
    for form, good, text in (("original", range(1, 10), "JP: the logo does not read the buttons"),
                             ("rule", range(30, 35), "  with the rule, START ends it")):
        log = result["logo", form][1]["mode"]
        begin = next(p for p, value in log if value == LOGO)
        t.check(text, next(p for p, value in log if p > begin) in good, log)
    t.check("JP: circle does not end the demo", modes(("demo", "original"))[-1] == DEMO, result["demo", "original"])
    t.check("  with the rule, it does", modes(("demo", "rule"))[-1] == TITLE and DEMO in modes(("demo", "rule")),
            result["demo", "rule"])
    for rules, want in (("original", (2, 5, 0)), ("rule", (2, 3, 5))):
        last = result["forest", rules][0]
        t.check(f"JP: the rank of a caught dragon, {rules}", tuple(last.values()) == want, last)
    for rules, want in (("original", (2, 2)), ("rule", (0, 2))):
        last = result["biobank", rules][0]
        t.check(f"JP: the cell of a wild dragon, {rules}", tuple(last.values()) == want, last)
    for rules in ("original", "rule"):
        lasts = [result["line", rules, wait][0] for wait in WAITS]
        lines = {last["line"] for last in lasts}
        good = lines == {FIRST_LINE} if rules == "original" else len(lines) > 1 and lines <= LINES
        t.check(f"JP: the lines of a lost title defense, {rules}", good and all(last["slot0"] == 1 for last in lasts), lasts)


def ending_test(t):
    way = start_of("wdc-jp.txt", 8480)
    places = {"step": (address("gEndingStep"), 1), "scene": (address("gSmScene"), 4)}
    confirm = way + presses([(8650, "circle"), (8760, "circle"), (8800, "circle")]) + "8840 end\n"
    runs = [t.run("ending-original", "original", confirm, 8486, places, (7,)),
            t.run("ending-confirm", "skip-ending", confirm, 8486, places, (7,)),
            t.run("ending-start", "skip-ending", way + presses([(8650, "start")]) + "8700 end\n", 8486, places, (7,))]
    original, confirm, start = [run.result() for run in runs]
    steps = [[value for _pass, value in log["step"]] for _last, log in (original, confirm, start)]
    t.check("JP: circle does not skip the ending", steps[0][-1] == 1, original)
    t.check("  with the rule, it goes to the poster, and then to the end", steps[1][-2:] == [4, 5] and
            confirm[0]["scene"] == 1, confirm)
    t.check("  with the rule, START ends it", 10 in steps[2] and 4 not in steps[2] and start[0]["scene"] == 1, start)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--version", choices=("us", "jp"), required=True)
    p.add_argument("--program", required=True)
    p.add_argument("--disc", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("--ending", action="store_true")
    p.add_argument("--dragons", action="store_true")
    p.add_argument("--names", action="store_true")
    p.add_argument("--all-names", action="store_true")
    p.add_argument("--cpp")
    p.add_argument("--home", help="a home folder with the game data of the disc. The default is a new one in FOLDER")
    args = p.parse_args()
    if args.cpp:
        os.environ["CPP"] = args.cpp
    args.program, args.disc, args.out = (os.path.abspath(p) for p in (args.program, args.disc, args.out))
    os.chdir(ROOT)      # card_make.py gives the preprocessor paths from here
    t = Test(args)
    if args.dragons:
        dragons_test(t)
    elif args.names or args.all_names:
        shared_names_test(t, args.all_names)
    elif args.version == "us":
        us_test(t)
        trade_test(t)
        names_test(t)
    elif args.ending:
        ending_test(t)
    else:
        jp_tests(t)
    print(f"{t.bad} failed")
    return 1 if t.bad else 0


if __name__ == "__main__":
    sys.exit(main())

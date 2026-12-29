#!/usr/bin/env python3
"""Check native/data/shared-names.json: one set of dragon names for the two games.

    python3 tools/native/shared_names.py                  the checks that need no disc
    python3 tools/native/shared_names.py --discs build    also compare with the lists of the two
                                                          discs (`make extract` for US and for JP)
    python3 tools/native/shared_names.py --c FILE         also write the tables of the native build

docs/shared-names.md has the design. The file has only our own forms, and the place of the name on its
disc: the list (1 to 8) and the row (from 0). A name has more than one place if the disc has more than
one spelling of it. The file has no name that comes from a disc (CLAUDE.md, hard
rule 1). Thus a message about a disc name gives its place, and not its text.

It exits with 0 if the file is good, 1 if it has errors, and 2 if a check could not run.
"""
import argparse
import json
import os
import re
import struct
import sys
import unicodedata

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import textcodec    # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FILE = os.path.join(ROOT, "native", "data", "shared-names.json")
FORMAT, FORMAT_VERSION = "dragon-seeds-shared-names", 1
OTHER = {"us": "jp", "jp": "us"}
LIMIT = {"us": 10, "jp": 6}         # the characters that the name entry of a game accepts
LISTS = 8
SECOND_REPLY = {4: 9, 6: 10}        # the first row of the second group of replies (Breed_NameDragon)

# The characters of the name entry that a form can use. JP has no small wa and no vu.
LATIN = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"
HIRAGANA = ("あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん"
            "ぁぃぅぇぉゃゅょっがぎぐげござじずぜぞだぢづでどばびぶべぼぱぴぷぺぽ")
LETTERS = {"us": set(LATIN),
           "jp": set(HIRAGANA) | {chr(ord(c) + 0x60) for c in HIRAGANA} | {"ー"}
                 | {chr(ord(c) + 0xFEE0) for c in LATIN}}

# In JOB/SM.X: the address of the image, the table of the eight lists, the codes in a row, and the
# characters of the name entry with their number (docs/breeding.md, src/job/sm/sm.h).
SM = {"us": (0x8009D718, 0x8009FB58, 10, 0x800DF500, 90),
      "jp": (0x8009BB38, 0x8009E958, 8, 0x800DBF54, 270)}


class CheckError(Exception):
    """A check could not run. This is never the same as a good result."""


def key(text):
    """The text that the shared search compares: no capital letters, no spaces, and one kana set."""
    text = unicodedata.normalize("NFKC", text).casefold().replace(" ", "")
    return "".join(chr(ord(c) - 0x60) if "ァ" <= c <= "ヶ" else c for c in text)


def stand_in(at):
    """A row with the effect and the replies of the place AT. The two discs have this row in each list."""
    row = SECOND_REPLY.get(at[0])
    return at[0], row if row is not None and at[1] >= row else 0


def moves(data):
    """[(place on US, stand-in)] of the names that JP has with another effect or another reply."""
    return [(pair["us"][0], stand_in(pair["jp"][0])) for pair in data["same"]
            if stand_in(pair["us"][0]) != stand_in(pair["jp"][0])]


def c_table(data):
    """The tables of native/platform/shared_names.h. The numbers of the lists are from 0 there."""
    out = ["/* tools/native/shared_names.py makes this file from native/data/shared-names.json. */",
           '#include "shared_names.h"', ""]
    for disc, name in (("jp", "gSharedFormsUs"), ("us", "gSharedFormsJp")):
        out.append(f"const SharedForm {name}[] = {{")
        for record in data["names"][disc]:
            number, row = stand_in(record["at"][0])
            for form in record["forms"]:
                text = "".join(f"\\{byte:03o}" for byte in form.encode())
                out.append(f'    {{ "{text}", {number - 1}, {row} }},')
        out += ["    { 0, 0, 0 },", "};", ""]
    out.append("const SharedMove gSharedMovesUs[] = {")
    out += [f"    {{ {at[0] - 1}, {at[1]}, {to[0] - 1}, {to[1]} }}," for at, to in moves(data)]
    out += ["};", "const int gSharedMoveCount = sizeof gSharedMovesUs / sizeof gSharedMovesUs[0];", ""]
    return "\n".join(out)


def place(disc, at):
    return f"{disc} list {at[0]} row {at[1]}"


def is_places(places):
    """True for one or more places, all in one list: a name has one effect."""
    return (isinstance(places, list) and bool(places)
            and all(isinstance(at, list) and len(at) == 2 and all(type(n) is int for n in at)
                    and 1 <= at[0] <= LISTS and at[1] >= 0 for at in places)
            and len({at[0] for at in places}) == 1)


def check_file(data):
    """The errors that need no disc."""
    if not isinstance(data, dict) or set(data) != {"format", "format_version", "same", "names"}:
        return ["the file does not have exactly the parts format, format_version, same and names"]
    if data["format"] != FORMAT or data["format_version"] != FORMAT_VERSION:
        return [f"the format is not {FORMAT} {FORMAT_VERSION}"]
    if not isinstance(data["names"], dict) or set(data["names"]) != set(OTHER):
        return ["names does not have exactly the parts us and jp"]
    bad, used = [], {"us": set(), "jp": set()}

    def use(disc, places):
        for at in places:
            if tuple(at) in used[disc]:
                bad.append(f"{place(disc, at)}: two records have this place")
            used[disc].add(tuple(at))

    for pair in data["same"]:
        if not isinstance(pair, dict) or set(pair) != set(OTHER) or not all(map(is_places, pair.values())):
            bad.append(f"same: {pair} does not have places in one list on each disc")
            continue
        for disc, at in pair.items():
            use(disc, at)
    for disc, names in data["names"].items():
        game, seen = OTHER[disc], {}
        for name in names:
            if (not isinstance(name, dict) or set(name) != {"at", "forms"} or not is_places(name["at"])
                    or not isinstance(name["forms"], list) or not all(isinstance(f, str) for f in name["forms"])):
                bad.append(f"{disc}: {name} is not a record")
                continue
            where = place(disc, name["at"][0])
            use(disc, name["at"])
            if not name["forms"]:
                bad.append(f"{where}: no form")
            for form in name["forms"]:
                if not 1 <= len(form) <= LIMIT[game]:
                    bad.append(f"{where}: {form} has {len(form)} characters. The limit is {LIMIT[game]}")
                wrong = sorted(set(form) - LETTERS[game])
                if wrong:
                    bad.append(f"{where}: {form} has {' '.join(wrong)}, which the name entry of {game} does not have")
                if key(form) in seen:
                    bad.append(f"{where}: {form} is also a form of {seen[key(form)]}")
                seen[key(form)] = where
    return bad


class Disc:
    """The name lists and the name entry of one disc."""

    def __init__(self, tree, disc):
        path = os.path.join(tree, disc, "baserom", "JOB", "SM.X")
        try:
            with open(path, "rb") as f:
                self.data = f.read()
        except OSError as e:
            raise CheckError(f"{path}: {e.strerror}. Run `make extract` for {disc}") from e
        self.base, table, width, grid, count = SM[disc]
        self.rows, self.places = {}, {}     # place -> key, and key -> the first place
        for number, address in enumerate(self.read(table, "I", LISTS), 1):
            for row in range(1000):
                codes = self.read(address + row * width * 2, "H", width)
                if codes[0] == 0:
                    break
                codes = codes[:LIMIT[disc]]
                while codes[-1] == 0:
                    codes = codes[:-1]
                text = key(textcodec.decode(codes, disc).replace("{0}", ""))
                self.rows[number, row] = text
                self.places.setdefault(text, (number, row))
            else:
                raise CheckError(f"{path}: list {number} has no end")
        self.letters = set(re.sub(r"\{[^}]*\}", "", textcodec.decode(self.read(grid, "H", count), disc)))

    def read(self, address, kind, count):
        try:
            return struct.unpack_from(f"<{count}{kind}", self.data, address - self.base)
        except struct.error as e:
            raise CheckError(f"0x{address:08X} is not in the image") from e


def check_discs(data, discs):
    """The errors that the lists of the two discs show. check_file found no error."""
    bad = []
    for disc in OTHER:
        wrong = LETTERS[disc] - discs[disc].letters
        if wrong:
            bad.append(f"the name entry of {disc} does not have {' '.join(sorted(wrong))}")
    done = {disc: set() for disc in OTHER}

    def use(disc, places):
        for at in places:
            use_one(disc, at)

    def use_one(disc, at):
        text = discs[disc].rows.get(tuple(at))
        if text is None:
            bad.append(f"{place(disc, at)}: the disc has no name there")
        elif discs[disc].places[text] != tuple(at):
            bad.append(f"{place(disc, at)}: the game finds this name first in {place(disc, discs[disc].places[text])}")
        elif text in done[disc]:
            bad.append(f"{place(disc, at)}: two records have this name")
        done[disc].add(text)

    for pair in data["same"]:
        for disc, at in pair.items():
            use(disc, at)
    for disc, names in data["names"].items():
        game = OTHER[disc]
        for name in names:
            use(disc, name["at"])
            for form in name["forms"]:
                if key(form) in discs[game].places:
                    bad.append(f"{place(disc, name['at'][0])}: {form} is already "
                               f"{place(game, discs[game].places[key(form)])}")
    for disc in OTHER:
        needed = {stand_in(name["at"][0]) for name in data["names"][OTHER[disc]]}
        if disc == "us":
            needed |= {to for _at, to in moves(data)}
        for at in sorted(needed):
            text = discs[disc].rows.get(at)
            if text is None or discs[disc].places[text] != at:
                bad.append(f"{place(disc, at)}: the game cannot use this row for the names of the other disc")
        for text, at in discs[disc].places.items():
            if text not in done[disc]:
                bad.append(f"{place(disc, at)}: no record has this name")
    return bad


def load(path):
    try:
        with open(path, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError) as e:
        raise CheckError(f"{path}: {e}") from e


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--file", default=FILE)
    parser.add_argument("--discs", metavar="TREE", help="the folder with us/baserom and jp/baserom")
    parser.add_argument("--c", metavar="FILE", help="write the tables as C to FILE")
    args = parser.parse_args()
    sys.stdout.reconfigure(encoding="utf-8")
    try:
        data = load(args.file)
        bad = check_file(data)
        if not bad and args.discs:
            bad = check_discs(data, {disc: Disc(args.discs, disc) for disc in OTHER})
    except CheckError as e:
        print(f"error: {e}")
        return 2
    for line in bad:
        print(line)
    if not bad:
        if args.c:
            with open(args.c, "w", encoding="utf-8", newline="\n") as f:
                f.write(c_table(data))
        count = {disc: len(names) for disc, names in data["names"].items()}
        print(f"ok: {count['us']} US names, {count['jp']} JP names and {len(data['same'])} names of the two discs"
              + (", compared with the discs" if args.discs else ". The discs were not compared"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())

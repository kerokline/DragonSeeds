#!/usr/bin/env python3
"""Check native/data/wdc-names.json: the US names of the 432 dragons that are only WDC and a number.

    python3 tools/native/wdc_names.py                  the checks that need no disc
    python3 tools/native/wdc_names.py --discs build    also compare with the name table of the two
                                                       discs (`make extract` for US and for JP)
    python3 tools/native/wdc_names.py --c FILE         also write the names as C, for the native build

docs/shared-names.md, "The names of the 464 dragons", has the rules for the names. The key of a name
is the US text, and its number gives the row of gRosterNames: WDC431 is row 0. The file has no name
that comes from the JP disc (CLAUDE.md, hard rule 1). Thus a message about a JP name gives its row.

It exits with 0 if the file is good, 1 if it has errors, and 2 if a check could not run.
"""
import argparse
import json
import os
import string
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import textcodec    # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FILE = os.path.join(ROOT, "native", "data", "wdc-names.json")
FORMAT, FORMAT_VERSION = "dragon-seeds-wdc-names", 1
FIRST, COUNT, LIMIT = 431, 432, 10      # the number of row 0, the rows, and the letters of a US name
LETTERS = set(string.ascii_letters + string.digits)
KEYS = [f"WDC{FIRST + row}" for row in range(COUNT)]

# gRosterNames in JOB/SM.X: the address of the image, the address of the table, the codes in a row
SM = {"us": (0x8009D718, 0x800DFD50, 10), "jp": (0x8009BB38, 0x800DC83C, 6)}


class CheckError(Exception):
    """A check could not run. This is never the same as a good result."""


def check_file(data):
    """The errors that need no disc."""
    if not isinstance(data, dict) or set(data) != {"format", "format_version", "names"}:
        return ["the file does not have exactly the parts format, format_version and names"]
    if data["format"] != FORMAT or data["format_version"] != FORMAT_VERSION:
        return [f"the format is not {FORMAT} {FORMAT_VERSION}"]
    names = data["names"]
    if not isinstance(names, dict) or list(names) != KEYS:
        return [f"names does not have exactly the keys {KEYS[0]} to {KEYS[-1]}, in order"]
    bad = []
    for key, name in names.items():
        if not isinstance(name, str) or not 1 <= len(name) <= LIMIT:
            bad.append(f"{key}: {name} does not have 1 to {LIMIT} letters")
        elif set(name) - LETTERS:
            bad.append(f"{key}: {name} has a character that is not a Latin letter or a digit")
    return bad


def read_table(tree, disc):
    """The text of the first 432 rows of gRosterNames."""
    path = os.path.join(tree, disc, "baserom", "JOB", "SM.X")
    base, table, width = SM[disc]
    try:
        with open(path, "rb") as f:
            image = f.read()
        rows = [struct.unpack_from(f"<{width}H", image, table - base + row * width * 2) for row in range(COUNT)]
    except OSError as e:
        raise CheckError(f"{path}: {e.strerror}. Run `make extract` for {disc}") from e
    except struct.error as e:
        raise CheckError(f"{path}: the image is too short") from e
    return [textcodec.decode([code for code in row if code], disc) for row in rows]


def check_discs(data, us, jp):
    """The errors that the two tables show. check_file found no error."""
    bad = [f"row {row}: the US disc does not have {key}" for row, key in enumerate(KEYS) if us[row] != key]
    names, by_jp, by_us = list(data["names"].values()), {}, {}
    for row, name in enumerate(names):
        first = by_jp.setdefault(jp[row], row)
        if names[first] != name:
            bad.append(f"{KEYS[row]}: {name} is not {names[first]}, but the JP name is that of {KEYS[first]}")
        first = by_us.setdefault(name.casefold(), row)
        if jp[first] != jp[row]:
            bad.append(f"{KEYS[row]}: {name} is also {KEYS[first]}, but the JP names are different")
    return bad


def c_table(data):
    """The names as C, for native/platform/wdc_names.c."""
    return "\n".join(["/* tools/native/wdc_names.py wrote this file from native/data/wdc-names.json. Do not change it. */",
                      '#include "wdc_names.h"', "", "const char *const gWdcNames[WDC_COUNT] = {",
                      *(f'    "{name}",' for name in data["names"].values()), "};", ""])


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
    parser.add_argument("--c", metavar="FILE", help="write the names as C to FILE")
    args = parser.parse_args()
    try:
        data = load(args.file)
        bad = check_file(data)
        if not bad and args.discs:
            bad = check_discs(data, read_table(args.discs, "us"), read_table(args.discs, "jp"))
    except CheckError as e:
        print(f"error: {e}")
        return 2
    for line in bad:
        print(line)
    if not bad:
        if args.c:
            with open(args.c, "w", encoding="utf-8", newline="\n") as f:
                f.write(c_table(data))
        print(f"ok: {COUNT} names" + (", compared with the discs" if args.discs else ". The discs were not compared"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())

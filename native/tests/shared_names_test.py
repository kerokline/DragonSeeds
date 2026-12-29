#!/usr/bin/env python3
"""The test of tools/native/shared_names.py and of native/data/shared-names.json.

    python3 native/tests/shared_names_test.py                  no disc
    python3 native/tests/shared_names_test.py --discs build    also with the lists of the two discs

The file must have no error. Then the test makes one error at a time in a copy, and the check must
find each one. The test makes its own small lists, so it needs no disc for that. CTest runs this test
(native/CMakeLists.txt).
"""
import argparse
import copy
import os
import sys
import types

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "native"))
import shared_names as names    # noqa: E402


def good():
    """A small correct file, for the lists of small_discs."""
    return {"format": names.FORMAT, "format_version": names.FORMAT_VERSION,
            "same": [{"us": [[3, 0]], "jp": [[2, 0], [2, 1]]}, {"us": [[2, 0]], "jp": [[1, 0]]},
                     {"us": [[4, 0]], "jp": [[3, 0]]}],
            "names": {"us": [{"at": [[1, 0]], "forms": ["アイウ"]}],
                      "jp": [{"at": [[4, 0]], "forms": ["Yuji", "Yuuji"]}]}}


def small_discs():
    rows = {"us": {(3, 0): "both", (1, 0): "one", (2, 0): "two", (4, 0): "four"},
            "jp": {(2, 0): "both", (2, 1): "bothtoo", (4, 0): "ゆうじ", (1, 0): "two", (3, 0): "four"}}
    return {disc: types.SimpleNamespace(rows=dict(r), places={text: at for at, text in r.items()},
                                        letters=set(names.LETTERS[disc])) for disc, r in rows.items()}


def us(data):
    return data["names"]["us"][0]


def jp(data):
    return data["names"]["jp"][0]


FILE_CASES = {      # an error in the file, and a part of the message for it
    "format": (lambda d: d.update(format_version=2), "the format is not"),
    "part": (lambda d: d.pop("same"), "exactly the parts"),
    "game": (lambda d: d["names"].pop("us"), "exactly the parts us and jp"),
    "field": (lambda d: us(d).update(name="x"), "is not a record"),
    "no place": (lambda d: us(d).update(at=[]), "is not a record"),
    "list 9": (lambda d: us(d).update(at=[[9, 0]]), "is not a record"),
    "two effects": (lambda d: us(d).update(at=[[1, 0], [2, 0]]), "is not a record"),
    "same": (lambda d: d["same"][0].pop("jp"), "on each disc"),
    "place two times": (lambda d: us(d).update(at=[[3, 0]]), "two records have this place"),
    "no form": (lambda d: us(d).update(forms=[]), "no form"),
    "empty form": (lambda d: us(d).update(forms=[""]), "has 0 characters"),
    "7 characters": (lambda d: us(d).update(forms=["アイウエオカキ"]), "The limit is 6"),
    "11 letters": (lambda d: jp(d).update(forms=["Abcdefghijk"]), "The limit is 10"),
    "vu": (lambda d: us(d).update(forms=["ヴア"]), "does not have"),
    "kana on US": (lambda d: jp(d).update(forms=["ア"]), "does not have"),
    "capital letters": (lambda d: jp(d).update(forms=["Yuji", "YUJI"]), "is also a form of"),
    "kana sets": (lambda d: d["names"]["us"].append({"at": [[1, 1]], "forms": ["あいう"]}), "is also a form of"),
}
DISC_CASES = {
    "no row": (lambda d, s: us(d).update(at=[[1, 5]]), "the disc has no name there"),
    "not covered": (lambda d, s: d["names"]["us"].clear(), "no record has this name"),
    "second spelling": (lambda d, s: d["same"][0].update(jp=[[2, 0]]), "no record has this name"),
    "already there": (lambda d, s: s["us"].places.update(yuji=(5, 0)), "is already us list 5 row 0"),
    "later row": (lambda d, s: s["us"].places.update(one=(1, -1)), "finds this name first"),
    "stand-in row": (lambda d, s: s["us"].rows.pop((4, 0)), "the game cannot use this row"),
    "name entry": (lambda d, s: s["jp"].letters.discard("ー"), "the name entry of jp does not have ー"),
}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--discs", metavar="TREE")
    args = parser.parse_args()
    sys.stdout.reconfigure(encoding="utf-8")
    failed = []

    def test(name, is_good, found):
        print(("ok      " if is_good else "FAILED  ") + name)
        if not is_good:
            failed.append(name)
            print("        the check found:", *(found or ["nothing"]), sep="\n          ")

    data = names.load(names.FILE)
    found = names.check_file(data)
    test("the file", not found, found)
    if args.discs and not found:
        found = names.check_discs(data, {disc: names.Disc(args.discs, disc) for disc in names.OTHER})
        test("the file and the two discs", not found, found)

    found = names.check_file(good()) + names.check_discs(good(), small_discs())
    test("a small correct file", not found, found)
    for name, (change, message) in FILE_CASES.items():
        data = copy.deepcopy(good())
        change(data)
        found = names.check_file(data)
        test(f"an error in the file: {name}", any(message in line for line in found), found)
    for name, (change, message) in DISC_CASES.items():
        data, discs = good(), small_discs()
        change(data, discs)
        found = names.check_discs(data, discs)
        test(f"a difference from the discs: {name}", any(message in line for line in found), found)
    print(f"{len(failed)} failed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())

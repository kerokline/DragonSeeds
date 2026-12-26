#!/usr/bin/env python3
"""The test of the launcher and of the settings file (native/platform/launcher.h, settings.h).

    python3 native/tests/launcher_test.py --version us --program PROGRAM --out FOLDER [--disc CUE]

With no --disc, it tests the pages and the settings, with an invented disc that is not correct. With the
disc of the player, it also prepares the game data and starts the game. No window opens. CTest runs the
two forms.
"""
import argparse
import os
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import path_test  # noqa: E402

WORD = path_test.WORD
LANGUAGES = {"us": "English (US)", "jp": "Japanese (JP)"}
OK, FAILED_STEP, WRONG_OPTIONS, STOPPED = 0, 1, 2, 3


class Test:
    def __init__(self, args):
        self.program, self.out = os.path.abspath(args.program), os.path.abspath(args.out)
        self.bad = 0
        shutil.rmtree(self.out, ignore_errors=True)
        os.makedirs(self.out)

    def path(self, *names):
        return os.path.join(self.out, *names).replace("\\", "/")

    def run(self, *options):
        done = subprocess.run([self.program, *options], stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=120)
        return done.returncode, (done.stdout + done.stderr).decode("utf-8", "backslashreplace")

    def check(self, name, good, text=""):
        print(f"{'ok  ' if good else 'FAIL'} {name}")
        if not good:
            self.bad += 1
            print(ascii(text).replace("\\n", "\n"))

    def steps(self, name, home, steps, code=OK, text=""):
        """The launcher must do the steps and end with CODE, and its output must have TEXT."""
        file = self.path(name.replace(" ", "-") + ".txt")
        with open(file, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(line.strip() for line in steps.strip().splitlines()) + "\n")
        is_code, output = self.run("--launcher-steps", file, "--home", home)
        self.check(name, is_code == code and text in output, f"{is_code} {output}")

    def settings(self, home):
        with open(os.path.join(home, "settings.txt"), encoding="utf-8") as f:
            return dict(line.rstrip("\n").split(" = ", 1) for line in f if not line.startswith("#"))

    def write_ready(self, home, *versions):
        """Files as after a preparation of VERSIONS by an older program. The last one is the last disc."""
        for version in versions:
            os.makedirs(os.path.join(home, "cache", version), exist_ok=True)
            for folder, text in ((version, "an older version"), ("", version)):
                with open(os.path.join(home, "cache", folder, "ready.txt"), "w", encoding="utf-8") as f:
                    f.write(text + "\n")

    def write_settings(self, home, data):
        os.makedirs(home, exist_ok=True)
        with open(os.path.join(home, "settings.txt"), "wb") as f:
            f.write(data)


def language_tests(t, version):
    other = "jp" if version == "us" else "us"
    here, there = LANGUAGES[version], LANGUAGES[other]

    home = t.path("one language")
    t.write_ready(home, version)
    t.steps("one game has no list", home, f"""
        see Play
        not {LANGUAGES["us"]}
        not {LANGUAGES["jp"]}
        press Configure
        see Your disc file: {here}""")

    home = t.path("two languages")
    t.write_ready(home, other, version)
    t.steps("the list of the languages", home, f"""
        see {here}
        not {there}
        key Down
        focus Language
        key Return
        focus {here}
        see {there}
        not Configure
        key Escape
        focus Language
        see Configure
        not {there}
        click 160 152
        see {there}
        click 5 5
        not {there}
        press Language
        press {here}
        not {there}
        press Language
        press Language
        not {there}""")
    t.check("  no settings with no change", not os.path.exists(os.path.join(home, "settings.txt")))
    t.steps("another language", home, f"""
        press Language
        press {there}
        focus Language
        see {there}
        not {here}
        press Configure
        see Your disc file: {there}""")
    t.check("  the settings file", t.settings(home).get("game") == other, t.settings(home))
    t.steps("the language comes back, and its game starts", home, f"""
        see {there}
        press Play
        wait
        see The game data is not ready
        see it does not know your disc file
        see {there}
        press Back
        see Play""")

    # The settings of an older version: one disc file, of the last disc that it prepared.
    t.write_settings(home, f"disc = old {WORD}.cue\n".encode())
    t.steps("the disc file of an older version", home, f"""
        press Configure
        see Your disc file: {here}
        see old {WORD}.cue
        press Back
        press Language
        press {there}
        press Configure
        see You have not selected a disc file.""")
    have = t.settings(home)
    t.check("  the settings file", have.get("disc." + version) == f"old {WORD}.cue" and "disc" not in have and
            "disc." + other not in have, have)


def page_tests(t, version):
    wrong = t.path(f"wrong {WORD}.bin")
    with open(wrong, "wb") as f:
        f.write(path_test.disc(path_test.BOOT_FILES[version]))

    home = t.path("pages")
    t.steps("pages", home, """
        see Select your disc
        focus Play
        key Down
        focus Configure
        key Return
        see You have not selected a disc file.
        pad Pad right
        focus Controls
        pad Lower
        see Use the default controls
        key Down
        key Down
        focus Down key
        key Right
        focus Down pad
        key Left
        focus Down key
        pad Right
        focus Configure
        key Down
        key Down
        focus Exit
        key Return
        end""")
    t.check("no file with no change", not os.path.exists(home))

    t.steps("mouse", home, """
        click 160 152
        see Your disc file
        click 100 17
        see Use the default controls
        click 5 5
        see Use the default controls
        click 280 17
        focus Configure
        click 160 171
        end""")

    t.steps("a wrong disc", home, f"""
        press Play
        pick {wrong}
        wait
        see You cannot use this disc file
        see This is the {version.upper()} game, but
        press Select disc
        pick
        see You cannot use this disc file
        press Back
        see Select your disc""")
    t.check("no settings after a wrong disc", not os.path.exists(home))

    home = t.path(f"controls {WORD}")
    t.steps("controls", home, """
        press Configure
        press Controls
        press Cross key
        see Press a key for Cross.
        key F11
        see F11 is for the full screen.
        key K
        focus Cross key
        see K
        press Circle key
        key Escape
        press L1 key
        key W
        press L2 key
        press Remove
        press Start key
        pad Start
        see Use the default controls
        press Square pad
        pad L trigger
        press Triangle pad
        key A
        press Screen
        press Start the game in full screen
        press 16:9
        press 21:9
        press Use only whole multiples of the picture
        press Rules
        press Use the recommended rules""")
    want = {"full-screen": "yes", "ratio": "21:9", "whole-multiples": "yes", "rules": "original", "key.cross": "K", "key.circle": "X", "key.l1": "W", "key.r1": "Q", "key.l2": "none",
            "key.start": "Return", "pad.square": "left-trigger", "pad.l2": "west", "pad.triangle": "north"}
    have = t.settings(home)
    t.check("  the settings file", {k: have.get(k) for k in want} == want and not any(k == "game" or k.startswith("disc") for k in have), have)
    t.steps("the settings come back", home, """
        press Configure
        press Controls
        see K
        press Default controls
        see Backspace""")
    have = t.settings(home)
    t.check("  the default controls", have["key.cross"] == "Z" and have["pad.l2"] == "left-trigger" and
            have["full-screen"] == "yes" and have["ratio"] == "21:9" and have["rules"] == "original", have)

    # A person can change the file: other line ends, a comment, and the first bytes of some editors.
    t.write_settings(home, f"\ufeff# A comment\r\ndisc=none {WORD}.cue\r\n\r\nkey.cross  =  Left Shift\r\n".encode())
    t.steps("a file from an editor", home, """
        see Play
        press Play
        wait
        see You cannot use this disc file
        see The program cannot open the disc file
        press Back
        press Configure
        press Controls
        see Left Shift""")
    for name, data in {"an unknown name": b"key.crosses = Z", "an unknown key": b"key.cross = Zz", "an unknown button": b"pad.cross = up2",
                       "no value": b"disc", "a wrong word": b"full-screen = maybe", "wrong rules": b"rules = new", "a wrong ratio": b"ratio = 16:8",
                       "a wrong multiple": b"whole-multiples = 2", "a wrong game": b"game = eu", "a disc of a wrong game": b"disc.eu = a.cue",
                       "a long line": b"disc = " + b"a" * 5000}.items():
        t.write_settings(home, b"# One\n" + data + b"\n")
        t.steps(f"settings: {name}", home, "see Play", STOPPED, "The line 2 of the settings file")

    home = t.path("steps")
    t.steps("a false step", home, "see No such text", FAILED_STEP, "the page does not have this text")
    t.steps("a widget that is not there", home, "press Jump\nsee Exit", FAILED_STEP, "does not have this widget")
    t.steps("a wait for nothing", home, "wait", FAILED_STEP, "no program started")
    t.steps("no end", home, "end", FAILED_STEP, "the launcher did not end")
    t.steps("an early end", home, "press Exit\nsee Exit", FAILED_STEP, "the launcher ended before it")
    code, output = t.run("--home", home, "--window")
    t.check("the game with no disc", code == WRONG_OPTIONS and "Select it in the launcher" in output, f"{code} {output}")


def disc_tests(t, version, disc):
    home = t.path(f"game {WORD}")
    t.steps("the first game", home, f"""
        press Play
        pick {os.path.abspath(disc)}
        wait
        see The game data is ready.
        press Play
        wait
        end""")
    t.check("  the disc", t.settings(home).get("disc." + version) == os.path.abspath(disc) and
            t.settings(home).get("game") == version, t.settings(home))
    ready = os.path.join(home, "cache", version, "ready.txt")
    with open(ready, "w", encoding="utf-8") as f:
        f.write("an older version\n")
    t.steps("the game after a new version", home, "press Play\nwait\nend")
    with open(ready, encoding="utf-8") as f:
        t.check("  the data is new", len(f.read().strip()) == 40)
    t.steps("the disc check", home, """
        press Configure
        press Check disc
        wait
        see Your disc is correct.
        press Back
        not Your disc is correct.""")
    t.steps("an answer of the dialog during a preparation", home, """
        press Configure
        press Select disc
        press Check disc
        pick
        see Checking your disc
        wait
        see Your disc is correct.""")
    t.steps("a preparation that stops", home, """
        press Configure
        press Check disc
        press Stop
        see Your disc file""")
    code, output = t.run("--home", home, "--frames", "60")
    t.check("the game with the files of the launcher", code == OK, f"{code} {output}")
    t.write_settings(home, b"disc = a disc that is not there.cue\n")
    t.steps("the game with no disc file", home, "press Play\nwait\nend")


def two_disc_tests(t, discs):
    """Prepare the two discs in the launcher, and play each game. An old version number of one game at a
    time shows which game started: the launcher prepares only that one again."""
    home = t.path(f"two games {WORD}")
    first, second = discs
    t.steps("the two discs", home, f"""
        press Play
        pick {os.path.abspath(discs[first])}
        wait
        see The game data is ready.
        not {LANGUAGES[first]}
        press Configure
        press Select disc
        pick {os.path.abspath(discs[second])}
        wait
        see Your disc file: {LANGUAGES[second]}
        press Back
        see {LANGUAGES[second]}""")
    have = t.settings(home)
    t.check("  the settings file", all(have.get("disc." + v) == os.path.abspath(discs[v]) for v in discs) and
            have.get("game") == second, have)
    for version, other in ((first, second), (second, first)):
        for name in discs:
            with open(os.path.join(home, "cache", name, "ready.txt"), "w", encoding="utf-8") as f:
                f.write("an older version\n")
        t.steps(f"play {version}", home, f"""
            press Language
            press {LANGUAGES[version]}
            press Play
            wait
            end""")
        lines = {}
        for name in discs:
            with open(os.path.join(home, "cache", name, "ready.txt"), encoding="utf-8") as f:
                lines[name] = f.read().strip()
        t.check("  only this game is new", len(lines[version]) == 40 and lines[other] == "an older version", lines)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--version", choices=("us", "jp"), required=True)
    p.add_argument("--program", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("--disc")
    p.add_argument("--other-disc", help="the disc of the other version: test the change of the language")
    args = p.parse_args()
    t = Test(args)
    if args.disc and args.other_disc:
        two_disc_tests(t, {args.version: args.disc, "jp" if args.version == "us" else "us": args.other_disc})
    elif args.disc:
        disc_tests(t, args.version, args.disc)
    else:
        page_tests(t, args.version)
        language_tests(t, args.version)
    print(f"{t.bad} failed")
    return 1 if t.bad else 0


if __name__ == "__main__":
    sys.exit(main())

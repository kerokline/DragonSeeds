#!/usr/bin/env python3
"""The test of the launcher and of the settings file (native/platform/launcher.h, settings.h).

    python3 native/tests/launcher_test.py --version us --program PROGRAM --out FOLDER [--disc CUE]

With no --disc, it tests the pages and the settings, with an invented disc that is not correct. With the
disc of the player, it also prepares the game data and starts the game. No window opens. CTest runs the
two forms.
"""
import argparse
import array
import os
import re
import shutil
import subprocess
import sys
import wave

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import path_test  # noqa: E402

WORD = path_test.WORD
LANGUAGES = {"us": "English (US)", "jp": "Japanese (JP)"}
# The rows of the page "Data". No other text of that page has these words.
DISCS = {"us": "US disc", "jp": "Japanese disc"}
OK, FAILED_STEP, WRONG_OPTIONS, STOPPED = 0, 1, 2, 3


class Test:
    def __init__(self, args):
        self.program, self.out = os.path.abspath(args.program), os.path.abspath(args.out)
        self.bad = 0
        shutil.rmtree(self.out, ignore_errors=True)
        os.makedirs(self.out)

    def path(self, *names):
        return os.path.join(self.out, *names).replace("\\", "/")

    def run(self, *options, **more):
        done = subprocess.run([self.program, *options], stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=120,
                              env={**os.environ, **more})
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
        see {here}
        see Add your discs on the page Data.
        press Language
        not {there}
        key Escape
        press Data
        see {DISCS[version]}
        not {DISCS[other]}
        see The program does not know the disc file.""")

    home = t.path("two languages")
    t.write_ready(home, other, version)
    t.steps("the list of the languages", home, f"""
        see Play
        not {here}
        press Configure
        see {here}
        not {there}
        key Down
        focus Language
        key Return
        focus {here}
        see {there}
        key Escape
        focus Language
        not {there}
        click 180 43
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
        press Configure
        press Language
        focus {here}
        key {"Down" if version == "us" else "Up"}
        focus {there}
        key Return
        focus Language
        see {there}
        not {here}
        press Data
        see {DISCS[version]}
        see {DISCS[other]}
        press Display
        see {there}
        not {here}
        press Language
        press {here}
        see {here}
        press Back
        press Configure
        see {here}
        press Language
        press {there}
        see {there}
        not Add your discs on the page Data.""")
    t.check("  the settings file", t.settings(home).get("game") == other, t.settings(home))
    t.steps("the language comes back, and its game starts", home, f"""
        press Play
        wait
        see The game data is not ready
        see it does not know your disc file
        see this disc: {DISCS[other]}.
        press Back
        see Play""")
    t.steps("the gallery is there with a game", home, f"""
        focus Play
        key Down
        focus Gallery
        key Return
        wait
        see The game data is not ready
        press Back
        key Down
        focus Gallery
        key Down
        focus Jukebox
        shot {t.path("title.png")}
        key Return
        wait
        see The game data is not ready""")

    # The settings of an older version: one disc file, of the last disc that it prepared.
    t.write_settings(home, f"disc = old {WORD}.cue\n".encode())
    t.steps("the disc file of an older version", home, f"""
        press Configure
        press Data
        see {DISCS[version]}
        see old {WORD}.cue
        see The file is not there now.
        press Display
        press Language
        press {there}
        press Data
        see old {WORD}.cue
        see The program does not know the disc file.""")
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
        not Gallery
        not Jukebox
        focus Play
        key Down
        focus Configure
        key Return
        see Picture filter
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
        see Picture filter
        click 230 17
        see You have not added a disc.
        click 180 17
        see 2x speed mode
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
        press Extras
        press 2x speed mode key
        see Press a key for 2x speed mode.
        key F2
        focus 2x speed mode key
        see F2
        press 2x speed mode pad
        pad R stick
        focus 2x speed mode pad
        see R stick
        press Display
        press Start the game in full screen (F11)
        press Picture shape
        press 16:9
        press Picture shape
        focus 16:9
        key Down
        key Return
        see 21:9
        focus Picture shape
        press Picture filter
        see Smooth
        key Escape
        see Start the game in full screen (F11)
        not Smooth
        press Picture filter
        not Options
        press CRT: an old television
        press CRT options
        focus Light trail
        key Escape
        focus CRT options
        key Return
        see Light trail
        press Back
        press Resolution
        press 9x: 2880 x 2160, for 4K
        press Draw it with
        press Processor: slow
        press Draw it with
        press Vulkan
        press Screen sync
        press Mailbox: newest picture
        press Show 60 pictures a second (trial)
        press Use only whole multiples of the picture
        press Rules
        press Use the recommended rules""")
    want = {"full-screen": "yes", "ratio": "21:9", "smooth-battles": "yes", "resolution": "9", "graphics": "vulkan", "screen-sync": "mailbox", "whole-multiples": "yes", "filter": "crt", "rules": "original", "key.cross": "K", "key.circle": "X", "key.l1": "W", "key.r1": "Q", "key.l2": "none",
            "key.start": "Return", "pad.square": "left-trigger", "pad.l2": "west", "pad.triangle": "north",
            "key.2x-speed": "F2", "pad.2x-speed": "right-stick", "pad.r3": "none"}
    have = t.settings(home)
    t.check("  the settings file", {k: have.get(k) for k in want} == want and not any(k == "game" or k.startswith("disc") for k in have), have)
    t.check("  the CRT options are the defaults", have.get("crt.trail") == "0.65" and have.get("crt.gamma") == "2.30" and
            have.get("crt.dark-corners") == "yes" and have.get("crt.mask") == "off", have)
    t.steps("the CRT options", home, """
        press Configure
        press CRT options
        click 114 40
        focus Light trail
        see 0.00
        key Left
        see 0.00
        key Right
        key Right
        see 0.10
        key Down
        focus Gamma
        pad Pad right
        see 2.40
        click 269 82
        focus Horizontal blur
        see 5.00
        press Screen mask
        press Color stripes
        press Dark corners
        press Ghost picture""")
    want = {"crt.trail": "0.10", "crt.gamma": "2.40", "crt.color-edges": "0.70", "crt.blur-across": "5.00",
            "crt.blur-down": "0.00", "crt.mask": "colors", "crt.dark-corners": "no", "crt.ghost": "yes", "filter": "crt"}
    have = t.settings(home)
    t.check("  the settings file", {k: have.get(k) for k in want} == want, have)
    t.steps("the CRT options come back", home, """
        press Configure
        press CRT options
        see 0.10
        see Color stripes
        press Default options
        see 0.65
        not Color stripes""")
    have = t.settings(home)
    t.check("  the default CRT options", have.get("crt.trail") == "0.65" and have.get("crt.ghost") == "no", have)
    t.steps("the settings come back", home, """
        press Configure
        press Controls
        see K
        press Default controls
        see Backspace""")
    have = t.settings(home)
    t.check("  the default controls", have["key.cross"] == "Z" and have["key.2x-speed"] == "F1" and have["pad.2x-speed"] == "none" and have["pad.l2"] == "left-trigger" and
            have["full-screen"] == "yes" and have["ratio"] == "21:9" and have["rules"] == "original", have)

    # An older file with F1 for a button: the button keeps it.
    t.write_settings(home, b"key.cross = F1\npad.r3 = right-stick\npad.2x-speed = right-stick\n")
    t.steps("an input with two uses", home, "press Configure\npress Use only whole multiples of the picture")
    have = t.settings(home)
    t.check("  the button keeps it", have["key.cross"] == "F1" and have["key.2x-speed"] == "none" and
            have["pad.r3"] == "right-stick" and have["pad.2x-speed"] == "none", have)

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
    for name, data in {"an unknown name": b"key.crosses = Z", "a CRT value that is too large": b"crt.gamma = 9",
                       "a CRT value that is no number": b"crt.trail = 0.5x", "a wrong mask": b"crt.mask = on", "an unknown key": b"key.cross = Zz", "an unknown button": b"pad.cross = up2",
                       "no value": b"disc", "a wrong word": b"full-screen = maybe", "wrong rules": b"rules = new", "a wrong ratio": b"ratio = 16:8",
                       "a wrong filter": b"filter = crt2", "a wrong multiple": b"whole-multiples = 2", "wrong smooth battles": b"smooth-battles = 60", "a wrong resolution": b"resolution = 10", "wrong graphics": b"graphics = opengl", "a wrong screen sync": b"screen-sync = fifo", "a wrong game": b"game = eu", "a disc of a wrong game": b"disc.eu = a.cue",
                       "a long line": b"disc = " + b"a" * 5000}.items():
        t.write_settings(home, b"# One\n" + data + b"\n")
        t.steps(f"settings: {name}", home, "see Play", STOPPED, "The line 2 of the settings file")

    home = t.path("steps")
    t.steps("a false step", home, "see No such text", FAILED_STEP, "the page does not have this text")
    t.steps("a widget that is not there", home, "press Jump\nsee Exit", FAILED_STEP, "does not have this widget")
    t.steps("a wait for nothing", home, "wait", FAILED_STEP, "no program started")
    t.steps("no end", home, "end", FAILED_STEP, "the launcher did not end")
    t.steps("an early end", home, "press Exit\nsee Exit", FAILED_STEP, "the launcher ended before it")
    for options in (("--jukebox",), ("--jukebox", "--gallery-view", "--window"), ("--jukebox", "--window", "--data", home),
                    ("--gallery-view",), ("--gallery-view", "--gallery", home), ("--gallery-motion", "yes"),
                    ("--gallery", home, "--gallery-family", "4"), ("--gallery", home, "--window")):
        code, output = t.run("--home", home, *options)
        t.check(f"wrong options: {' '.join(options[:1] + options[2:])}", code == WRONG_OPTIONS, f"{code} {output}")
    code, output = t.run("--home", home, "--window")
    t.check("the game with no disc", code == WRONG_OPTIONS and "Select it in the launcher" in output, f"{code} {output}")


def gallery_tests(t, version, home):
    """The gallery from the launcher, the live gallery with buttons, and the files of one family."""
    ready = os.path.join(home, "cache", version, "ready.txt")
    with open(ready, "w", encoding="utf-8") as f:
        f.write("an older version\n")
    t.steps("the gallery comes back to the launcher", home, """
        press Gallery
        wait
        focus Gallery
        press Gallery
        wait
        focus Gallery
        press Play
        wait
        end""")
    with open(ready, encoding="utf-8") as f:
        t.check("  the data is new", len(f.read().strip()) == 40)

    # A dragon at the start, the next form, its next movement, a turn, and the wild one. Circle ends the run.
    buttons = t.path("gallery.txt")
    with open(buttons, "w", encoding="utf-8") as f:
        f.write("port 1 digital\n20 right\n22 -\n40 right\n42 -\n60 cross\n62 -\n80 r2\n95 -\n"
                "100 square\n102 -\n120 circle\n400 end\n")
    code, output = t.run("--home", home, "--gallery-view", "--input", buttons, "--picture", t.path("view.bmp"),
                         "--picture-passes", "15-395/20")
    names = [t.path(f"view-{n}.bmp") for n in range(15, 400, 20)]
    there = [n for n in names if os.path.exists(n)]
    pictures = set()
    for name in there:
        with open(name, "rb") as f:
            pictures.add(f.read())
    t.check("the live gallery", code == OK and there == names[:6] and len(pictures) == 6,
            f"{code} {output} {there} {len(pictures)}")

    folder = t.path("family")
    os.makedirs(folder)
    code, output = t.run("--home", home, "--gallery", folder, "--gallery-family", "9")
    sizes = {os.path.getsize(os.path.join(folder, n)) for n in os.listdir(folder)}
    t.check("the files of a family", code == OK and len(os.listdir(folder)) == 18 and sizes == {54 + 640 * 480 * 4},
            f"{code} {output} {sizes}")


def loudest(path):
    """The loudest sample of a WAV file, for each second."""
    with wave.open(path, "rb") as f:
        rate, data = f.getframerate(), array.array("h", f.readframes(f.getnframes()))
    size = rate * 2
    return [max(map(abs, data[i:i + size])) for i in range(0, len(data) - size + 1, size)]


def jukebox_tests(t, version, home):
    """The jukebox from the launcher, the names of the player, and the sound of a song and of a stream."""
    t.steps("the jukebox comes back to the launcher", home, """
        press Jukebox
        wait
        focus Jukebox""")

    # A window with no screen. The filter smooth takes the same way as CRT, but it needs no Vulkan. The jukebox
    # does not use the filter.
    with open(os.path.join(home, "settings.txt"), "rb") as f:
        settings = f.read()
    for name in ("sharp", "smooth"):
        t.write_settings(home, re.sub(rb"(?m)^filter = \w+", b"filter = " + name.encode(), settings))
        for option in ("--jukebox", "--gallery-view"):
            code, output = t.run("--home", home, option, "--window", "--frames", "60", SDL_VIDEO_DRIVER="dummy",
                                 SDL_AUDIO_DRIVER="dummy", SDL_RENDER_DRIVER="software")
            t.check(f"{option} in a window, {name}", code == OK, f"{code} {output}")
    t.write_settings(home, settings)

    names = os.path.join(home, "track-names.txt")
    buttons, sound = t.path("jukebox.txt"), t.path("jukebox.wav")

    def run(steps, end):
        with open(buttons, "w", encoding="utf-8") as f:
            f.write(f"port 1 digital\n{steps}")
        code, output = t.run("--home", home, "--jukebox", "--input", buttons, "--wave", sound,
                             "--picture", t.path("jukebox.bmp"), "--picture-passes", f"{end}-{end}/1")
        with open(t.path(f"jukebox-{end}.bmp"), "rb") as f:
            return code, output, loudest(sound), f.read()

    # A pass is 1/30 second. A song from the pass 30, a stop at 150, and a stream (the prologue) from 280.
    code, output, loud, first = run("30 cross\n32 -\n150 cross\n152 -\n170 right\n172 -\n180 right\n182 -\n"
                                    "280 cross\n282 -\n460 circle\n900 end\n", 440)
    t.check("the jukebox plays and stops", code == OK and loud[0] == 0 and min(loud[3:5]) > 1000 and loud[8] < 50 and
            max(loud[10:14]) > 1000 and len(loud) == 16, f"{code} {output} {loud}")

    # The result of a battle has an end, and then it does not start again: 11 seconds for the defeat.
    code, output, loud, _ = run("30 right\n32 -\n40 right\n42 -\n50 down\n52 -\n60 down\n62 -\n70 cross\n72 -\n"
                                "600 end\n", 590)
    t.check("a track ends", code == OK and max(loud[3:9]) > 500 and max(loud[16:]) < 50, f"{code} {output} {loud}")

    with open(names, "w", encoding="utf-8", newline="\n") as f:
        f.write("# a comment\n\nbgm02 = A name of the player\n")
    code, output, _, second = run("460 circle\n900 end\n", 440)
    t.check("a name of the player", code == OK and second != first, f"{code} {output}")
    for wrong in ("bgm01 = No such track\n", "bgm02\n", f"bgm02 = {'x' * 36}\n"):
        with open(names, "w", encoding="utf-8", newline="\n") as f:
            f.write("bgm03 = Good\n" + wrong)
        code, output = t.run("--home", home, "--jukebox", "--frames", "10")
        t.check(f"a wrong line: {wrong[:9].strip()}", code == STOPPED and "The line 2 of the file" in output, f"{code} {output}")
    os.remove(names)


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
    t.steps("the disc check", home, f"""
        press Configure
        press Data
        press Check {version}
        wait
        see Your disc is correct.
        press Back
        not Your disc is correct.""")
    t.steps("an answer of the dialog during a preparation", home, f"""
        press Configure
        press Data
        press Select disc
        press Check {version}
        pick
        see Checking your disc
        wait
        see Your disc is correct.""")
    t.steps("a preparation that stops", home, f"""
        press Configure
        press Data
        press Check {version}
        press Stop
        see {os.path.basename(disc)}""")
    code, output = t.run("--home", home, "--frames", "60")
    t.check("the game with the files of the launcher", code == OK, f"{code} {output}")
    gallery_tests(t, version, home)
    jukebox_tests(t, version, home)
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
        press Configure
        press Data
        press Select disc
        pick {os.path.abspath(discs[second])}
        wait
        see {os.path.basename(discs[first])}
        see {os.path.basename(discs[second])}
        press Check {first}
        wait
        see Your disc is correct.
        press Display
        see {LANGUAGES[second]}""")
    have = t.settings(home)
    t.check("  the settings file", all(have.get("disc." + v) == os.path.abspath(discs[v]) for v in discs) and
            have.get("game") == second, have)
    for version, other in ((first, second), (second, first)):
        for name in discs:
            with open(os.path.join(home, "cache", name, "ready.txt"), "w", encoding="utf-8") as f:
                f.write("an older version\n")
        t.steps(f"play {version}", home, f"""
            press Configure
            press Language
            press {LANGUAGES[version]}
            press Back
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

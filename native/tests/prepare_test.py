#!/usr/bin/env python3
"""The test of --prepare, --check-dump and --home (native/platform/home.h).

    python3 native/tests/prepare_test.py --version us --program PROGRAM --out FOLDER
            [--disc CUE --cpp "clang -E"]

With no --disc, it tests only the stops, with small invented discs. With the disc of the
player, it also prepares the game data. The data files must be the same, byte for byte, as those
of tools/native/nativedata.py, which needs `make extract` first. CTest runs the two forms.
"""
import argparse
import concurrent.futures
import os
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import path_test  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WORD = path_test.WORD
OK, WRONG_OPTIONS, STOPPED, WRONG_DISC, NOT_READY, FAILED = 0, 2, 3, 20, 23, 24


class Test:
    def __init__(self, args):
        self.version, self.program, self.out = args.version, os.path.abspath(args.program), os.path.abspath(args.out)
        self.bad = 0
        shutil.rmtree(self.out, ignore_errors=True)
        os.makedirs(self.out)

    def path(self, *names):
        return os.path.join(self.out, *names)

    def write(self, name, data):
        os.makedirs(os.path.dirname(self.path(name)), exist_ok=True)
        with open(self.path(name), "wb") as f:
            f.write(data)
        return self.path(name)

    def check(self, name, good, text=""):
        print(f"{'ok  ' if good else 'FAIL'} {name}")
        if not good:
            self.bad += 1
            print(ascii(text))

    def run(self, *options, launcher=None, user=None):
        """The exit code and the lines of the standard output. USER is the folder of the user."""
        env = {k: v for k, v in os.environ.items()
               if k not in ("RECOMPLAUNCHER_DATA", "APPDATA", "XDG_DATA_HOME", "HOME")}
        if user:
            env["APPDATA" if os.name == "nt" else "HOME"] = user
        if launcher:
            env["RECOMPLAUNCHER_DATA"] = launcher
        done = subprocess.run([self.program, *options], stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env,
                              timeout=120)
        self.errors = done.stderr.decode("utf-8", "backslashreplace")
        return done.returncode, done.stdout.decode("utf-8", "backslashreplace").splitlines()

    def expect(self, name, code, last, *options, **more):
        """The program must end with CODE, and its last line must have LAST."""
        is_code, lines = self.run(*options, **more)
        self.check(name, is_code == code and last in (lines[-1:] or [""])[0], f"{is_code} {lines[-2:]} {self.errors[:300]}")
        return lines


def files_of(folder):
    out = {}
    for name in os.listdir(folder):
        with open(os.path.join(folder, name), "rb") as f:
            out[name] = f.read()
    return out


def small_tests(t):
    """The stops. They need no disc of the player."""
    home = t.path(f"home-{WORD}")
    other = t.write("other.bin", path_test.disc(b"SLUS_999.99;1"))
    short = t.write("short.bin", path_test.disc(path_test.BOOT_FILES[t.version]))
    wrong = "wrong-input game "
    t.expect("no file", WRONG_DISC, wrong + "The program cannot open", "--prepare", "--disc", t.path("none.cue"), "--home", home)
    t.expect("another game", WRONG_DISC, "is not a disc of Dragon Seeds", "--prepare", f"--disc={other}", f"--home={home}")
    t.expect("a disc that is too small", WRONG_DISC, f"This is the {t.version.upper()} game, but",
             "--prepare", f"--disc={short}", f"--home={home}")
    t.check("no folder after a wrong disc", not os.path.exists(home))
    t.expect("--check-dump", STOPPED, "", "--check-dump", short)
    t.check("  its message", "Make the disc file again" in t.errors, t.errors)
    t.expect("no game data in the home folder", NOT_READY, "", "--home", home, "--disc", short)
    t.check("  its message", "with --prepare" in t.errors, t.errors)
    t.expect("the folder of a launcher", NOT_READY, "", "--disc", short, launcher=home)
    t.check("  its message", ascii(home)[1:-1] in ascii(t.errors), t.errors)
    user = t.path(f"user-{WORD}")
    default = os.path.join(user, *(("DragonSeeds",) if os.name == "nt" else (".local", "share", "dragon-seeds")))
    t.expect("the folder of the user", NOT_READY, "", "--disc", short, user=user)
    t.check("  its message", ascii(default)[1:-1].replace("\\\\", "/") in ascii(t.errors).replace("\\\\", "/"), t.errors)
    t.expect("--prepare with the folder of the user", WRONG_DISC, "This is the", "--prepare", f"--disc={short}", user=user)
    t.expect("a launcher and a user", NOT_READY, "", "--disc", short, launcher=home, user=user)
    t.check("  the launcher is first", ascii(home)[1:-1] in ascii(t.errors), t.errors)
    t.check("no folder after a stop", not os.path.exists(user))
    t.expect("--game with no game data", NOT_READY, "", "--home", home, "--game", t.version)
    t.expect("no disc and no game data", WRONG_OPTIONS, "", "--home", home, "--frames", "1")
    for name, options in {
            "no disc": ("--prepare", "--home", home), "no folder of the user": ("--prepare", "--disc", short),
            "one more option": ("--prepare", "--disc", short, "--home", home, "--frames", "1"),
            "two words for --prepare": ("--prepare=1", "--disc", short, "--home", home),
            "an empty value": ("--prepare", "--disc=", "--home", home),
            "--game and --disc": ("--home", home, "--game", t.version, "--disc", short),
            "--game and --data": ("--data", home, "--game", t.version),
            "a wrong --game": ("--home", home, "--game", "eu"),
            "--home and --data": ("--home", home, "--data", home, "--disc", short),
            "--check-dump and --window": ("--check-dump", short, "--window")}.items():
        t.expect(f"options: {name}", WRONG_OPTIONS, "", *options)


def disc_tests(t, disc, cpp):
    """The preparation. The runs that do not need each other go at the same time."""
    version = t.version
    home = t.path(f"home-{WORD}")
    data = os.path.join(home, "cache", version, "data")
    ready, last = os.path.join(home, "cache", version, "ready.txt"), os.path.join(home, "cache", "ready.txt")
    prepare = ("--prepare", f"--disc={disc}", f"--home={home}")

    def reference():
        done = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "nativedata.py"), "json", "--version",
                               version, "--cpp", cpp, "--out", t.path("reference")], stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT)
        return done.returncode, done.stdout.decode("utf-8", "replace")[-500:]

    def one(name, code, text, make):
        """A test with its own output, for a run at the same time as others."""
        part = Test.__new__(Test)
        part.__dict__.update(t.__dict__)
        part.bad = 0
        make(part, name, code, text)
        return part.bad

    def damaged(part, name, code, text):
        """One changed byte in the last sector, which no file of the disc has."""
        source = disc
        if disc.lower().endswith(".cue"):
            with open(disc, encoding="utf-8") as f:
                source = os.path.join(os.path.dirname(disc), f.read().split('"')[1])
        copy = shutil.copyfile(source, part.path("damaged.bin"))
        with open(copy, "r+b") as f:
            f.seek(-1, os.SEEK_END)
            byte = f.read(1)[0]
            f.seek(-1, os.SEEK_END)
            f.write(bytes([byte ^ 1]))
        part.expect(name, code, text, "--prepare", f"--disc={copy}", f"--home={part.path('damaged')}")
        os.remove(copy)

    def blocked(part, name, code, text):
        """The home folder cannot have the folder cache."""
        part.write("blocked/cache", b"a file")
        part.expect(name, code, text, "--prepare", f"--disc={disc}", f"--home={part.path('blocked')}")

    def first(part, name, code, text):
        lines = part.expect(name, code, text, *prepare)
        numbers = [float(line.split()[1]) for line in lines if line.startswith("progress ")]
        part.check("  each line is progress, and it goes from 0 to 1", len(numbers) == len(lines)
                   and numbers == sorted(numbers) and numbers[0] == 0 and numbers[-1] == 1, lines)

    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        made = pool.submit(reference)
        runs = [pool.submit(one, *words) for words in (
            ("prepare", OK, "progress 1 The game data is ready", first),
            ("a damaged disc", WRONG_DISC, "has an error or a change", damaged),
            ("a folder that cannot be made", FAILED, "cannot make the folder", blocked))]
        t.bad += sum(run.result() for run in runs)
        code, text = made.result()
    t.check("nativedata.py json", code == 0, text)
    if code or t.bad:
        return
    want, found = files_of(t.path("reference")), files_of(data)
    t.check(f"the same {len(want)} files as nativedata.py", want == found,
            sorted(n for n in want.keys() | found.keys() if want.get(n) != found.get(n)))
    with open(last) as f:
        t.check("ready.txt names the disc", f.read() == version + "\n")

    t.expect("prepare again", OK, "progress 1 Already built", *prepare)
    # Each of these makes the data files again: a file that is not there, and another program version.
    os.remove(os.path.join(data, "text.json"))
    t.write(os.path.join(data, "old.json"), b"{}")
    t.expect("the game with a data file missing", NOT_READY, "", "--home", home, "--disc", disc, "--frames", "1")
    t.expect("a data file is missing", OK, "The game data is ready", *prepare)
    t.check("  the same files again", files_of(data) == want)
    with open(ready, "w") as f:
        f.write("0" * 40 + "\n")
    t.expect("data files of another version", OK, "The game data is ready", *prepare)
    t.check("  the same files again", files_of(data) == want)

    file_tests(t, disc, home, prepare)

    # The game must start with the home folder, and show the same picture as with --data. The home folder
    # gives a card in slot 1 (its saves), and the game starts later with a card, so --data gets one too.
    pictures = []
    for name, options, launcher in (("home", ("--home", home, "--disc", disc), None),
                                    ("launcher", ("--disc", disc), home),
                                    ("the game files", ("--home", home, "--game", version), None),
                                    ("the game files, the last disc", ("--home", home), None),
                                    ("data", ("--data", t.path("reference"), "--card1", t.path("empty.mcd"),
                                              "--disc", disc), None)):
        picture = t.path(name + ".bmp")
        t.expect(f"the game with the folder of {name}", OK, "", *options, "--frames", "600", "--picture", picture,
                 launcher=launcher)
        with open(picture, "rb") as f:
            pictures.append(f.read())
    t.check("  the same picture", len(set(pictures)) == 1)
    t.check("  the folder of saves", os.path.isdir(os.path.join(home, "saves")))


def file_tests(t, disc, home, prepare):
    """The game files of the cache. Each must have the bytes of the disc (tools/disc.py reads it)."""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import disc as disc_tool
    source = disc_tool.Disc(disc)
    cache = os.path.join(home, "cache")
    index = os.path.join(cache, t.version, "files.txt")
    folders = {"shared": os.path.join(cache, "shared", "files"), "own": os.path.join(cache, t.version, "files")}
    with open(index, encoding="ascii") as f:
        lines = f.read().splitlines()
    unlike, names, kept = [], set(), {folder: set() for folder in folders}
    for line in lines[2:-1]:
        sector, size, kind, folder, _, name = line.split()
        names.add(name)
        if kind == "code":
            continue
        kept[folder].add(name)
        with open(os.path.join(folders[folder], name), "rb") as f:
            data = f.read()
        if name == "FONT.BIN":
            want = source.file(source.boot())
            good = data in want
        elif kind == "stream":
            start = int(sector)
            good = data == b"".join(source.data[i * 2352 + 16:(i + 1) * 2352]
                                    for i in range(start, start + (int(size) + 2047) // 2048))
        else:
            good = data == source.file(name)
        if not good or name in source.files and source.files[name] != (int(sector), int(size)):
            unlike.append(name)
    t.check(f"the {len(names)} game files are the same as on the disc", not unlike, unlike)
    t.check("  each file of the disc is there", set(source.files) - names == {"DUMMY.DAT"}, set(source.files) - names)
    for folder, want in kept.items():
        is_there = {os.path.relpath(os.path.join(at, name), folders[folder]).replace(os.sep, "/")
                    for at, _, files in os.walk(folders[folder]) for name in files}
        t.check(f"  no other file in the folder {folder}", is_there == want, is_there ^ want)

    # A file that is not correct. The size is enough to find a copy that stopped in the middle.
    path = os.path.join(folders["shared"], "CD", "RF.DAT")
    with open(path, "rb") as f:
        good = f.read()
    cases = {"a game file is missing": lambda: os.remove(path),
             "a game file is too short": lambda: t.write(path, good[:-1]),
             "the index has no end": lambda: t.write(index, "\n".join(lines[:-1]).encode() + b"\n"),
             "the index has another version": lambda: t.write(index, b"dragon-seeds-files 0\n")}
    for name, damage in cases.items():
        damage()
        t.expect(name, NOT_READY, "", "--home", home, "--game", t.version, "--frames", "1")
        t.expect("  prepare", OK, "The game data is ready", *prepare)
        with open(path, "rb") as f:
            t.check("  the same file again", f.read() == good)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--version", choices=sorted(path_test.BOOT_FILES), required=True)
    parser.add_argument("--program", required=True)
    parser.add_argument("--out", required=True)
    parser.add_argument("--disc")
    parser.add_argument("--cpp", default="cpp")
    args = parser.parse_args()
    t = Test(args)
    if args.disc:
        disc_tests(t, os.path.abspath(args.disc), args.cpp)
        # These folders have game data.
        shutil.rmtree(t.out, ignore_errors=True)
    else:
        small_tests(t)
    print(f"{t.bad} errors")
    return t.bad != 0


if __name__ == "__main__":
    sys.exit(main())

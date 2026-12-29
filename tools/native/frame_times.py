#!/usr/bin/env python3
"""Play the runs of native/tests/ and tell the time of each picture (docs/performance.md).

    python3 tools/native/frame_times.py sweep --program PROGRAM --home HOME --all
    python3 tools/native/frame_times.py window --program PROGRAM --home HOME demo-us shops-us
    python3 tools/native/frame_times.py read FOLDER [--top 5]

"sweep" plays each run with no window, as fast as the computer can, one after the other. It tells the time that the
renderer needs for each step of the game: this finds the scenes that cost the most. A step has 33.4 ms for all of its
pictures, and "halfway" is the longest time for a picture between two others, which has 16.7 ms.
"window" plays each run in a window at the real speed. It tells what the player sees: the mean, the 1% low and the 0.1%
low (the mean of the slowest 1 % and 0.1 %, as a rate), the longest wait for a picture, and the late frames.
"read" tells the numbers of a folder again.

Do not use the computer at the same time, and do not start two of these tools together: they change the times.
"sweep --jobs 4" plays 4 runs together. The times are then too long, so use it only to find the runs to measure
alone.
PROGRAM --prepare makes HOME. Its settings.txt gives the filter of the window. The two files that the program writes for
each run have only times, sizes and names of images, so the numbers can go in a document.
"""
import argparse
import concurrent.futures
import csv
import os
import shutil
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import media_run  # noqa: E402

STEP = 2 * 3413.0 * 263.0 / 53693.175    # ms: two vertical blanks, the time of a step of the game
BLANK = STEP / 2
LATE = 1.0                               # ms after its vertical blank: the frame is late
START = 60                               # the first vertical blanks: the window opens


def low(times, part):
    """The mean of the slowest PART of TIMES, as a rate for each second."""
    worst = sorted(times, reverse=True)[:max(1, int(len(times) * part))]
    return 1000 * len(worst) / sum(worst)


def at(times, part):
    return sorted(times)[min(len(times) - 1, int(len(times) * part))]


def read(path):
    if not os.path.isfile(path):
        return []
    with open(path, encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


def others():
    """The count of the other programs of the game or of its tests that run now. They make all times too long."""
    if os.name == "nt":
        text = subprocess.run(["tasklist", "/fo", "csv", "/nh"], capture_output=True, text=True, errors="replace").stdout
    else:
        text = subprocess.run(["ps", "-eo", "comm"], capture_output=True, text=True, errors="replace").stdout
    return sum(any(name in line for name in ("dragon-seeds", "ctest", "pcsx-redux")) for line in text.splitlines())


def play(name, args, folder, has_window):
    """Play one run. The result is the seconds."""
    version = name[-2:]
    path = os.path.join(folder, name)
    command = [os.path.abspath(args.program), "--home", os.path.abspath(args.home), "--game", version,
               "--input", os.path.join(ROOT, "native", "tests", name + ".txt"), "--ratio", args.ratio,
               "--smooth-battles", args.smooth, "--resolution", args.resolution, "--graphics", args.graphics,
               *(("--screen-sync", args.sync) if has_window else ()), "--render-log", path + ".render.csv"]
    if args.frames:
        command += ["--frames", str(args.frames)]
    cards, _ = media_run.read_needs(name)
    for slot, source in cards.items():
        card = f"{path}.{slot}.mcd"
        if isinstance(source, str):     # the card at the end of another run
            old = os.path.join(folder, source + ".1.mcd")
            if not os.path.isfile(old):
                raise media_run.Error(f"it needs the card of {source}: play that one first")
            shutil.copyfile(old, card)
        else:
            media_run.make_card(name, slot, source, card)
        command += [f"--card{slot}", card]
    if not cards:
        command += ["--card1", path + ".1.mcd"]     # and not the saves of HOME
        if os.path.exists(path + ".1.mcd"):
            os.remove(path + ".1.mcd")
    if has_window:
        command += ["--window", "--window-log", path + ".window.csv", "--render-thread", "yes"]
    # The sound goes nowhere, and the window does not take the keyboard.
    environment = dict(os.environ, SDL_AUDIO_DRIVER="dummy", SDL_WINDOW_ACTIVATE_WHEN_SHOWN="0")
    start = time.time()
    done = subprocess.run(command, env=environment, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, errors="replace")
    if done.returncode:
        raise media_run.Error(f"the program stopped with the code {done.returncode}: {done.stderr.strip()[-300:]}")
    with open(path + ".txt", "w", encoding="utf-8") as f:
        f.write(done.stderr)
    return time.time() - start


def tell_render(name, rows, seconds=None):
    """The time of the renderer for each step: the halfway pictures and the whole picture of one record."""
    steps = {}
    for row in rows:
        steps.setdefault(row["record"], []).append(row)
    for title, scene in (("battle", "0"), ("scene", "1")):
        times = [sum(float(row["ms"]) for row in step) for step in steps.values() if step[0]["scene"] == scene]
        # The screen shows a halfway picture one vertical blank after the game gives the record. An evade has two of them.
        halves = [sum(float(row["ms"]) for row in step[:i + 1]) / (i + 1) for step in steps.values() if step[0]["scene"] == scene
                  for i, row in enumerate(step) if float(row["part"]) < 1]
        if times:
            print(f"{name:18} {title:7} {len(times):6} {sum(times) / len(times):7.2f} {at(times, 0.99):7.2f} "
                  f"{at(times, 0.999):7.2f} {max(times):7.2f} {sum(t > STEP for t in times):5} "
                  f"{max(halves, default=0):8.2f} {sum(t > BLANK for t in halves):5}"
                  + (f"  {seconds:.0f} s" if seconds is not None else ""))


def tell_window(name, rows, render, top):
    rows = rows[START:]
    if len(rows) < 2:
        print(f"{name}: no frames")
        return
    number = {key: [float(row[key]) for row in rows] for key in
              ("shown_ms", "game_ms", "draw_ms", "present_ms", "late_ms")}
    shown = number["shown_ms"]
    gaps = [b - a for a, b in zip(shown, shown[1:])]
    # The program tells the refresh of the screen for each picture. The last picture before the next refresh shows.
    refreshes = [int(float(row["refresh"])) for row in rows]
    if refreshes[0] > 0:
        last = {at: row["number"] for at, row in zip(refreshes, rows)}
        lost = len({row["number"] for row in rows} - set(last.values()))
        minutes = (refreshes[-1] - refreshes[0]) * (shown[-1] - shown[0]) / (refreshes[-1] - refreshes[0]) / 60000
        empty = refreshes[-1] - refreshes[0] + 1 - len(last)
        place = [float(row["refresh"]) % 1 for row in rows]
        print(f"  screen     {lost / minutes:.1f} pictures a minute never show, {empty / minutes:.1f} refreshes a minute have no new frame, "
              f"place 1% {at(place, 0.01):.2f}, middle {at(place, 0.5):.2f}, 99% {at(place, 0.99):.2f}")
    late = [i for i, value in enumerate(number["late_ms"]) if value > LATE]
    drawn = len(render)
    seen = len({row["number"] for row in rows if row["number"] != "0"})
    print(f"{name}: {len(rows)} frames, mean {1000 * len(gaps) / sum(gaps):.2f} a second, 1% low {low(gaps, 0.01):.2f}, "
          f"0.1% low {low(gaps, 0.001):.2f}, longest {max(gaps):.1f} ms, {len(late)} late")
    for key in ("game_ms", "draw_ms", "present_ms"):
        times = number[key]
        print(f"  {key:10} mean {sum(times) / len(times):6.3f}  99% {at(times, 0.99):6.2f}  99.9% {at(times, 0.999):6.2f}  most {max(times):6.2f}")
    if drawn:
        times = [float(row["ms"]) for row in render]
        print(f"  renderer   mean {sum(times) / drawn:6.3f}  99% {at(times, 0.99):6.2f}  99.9% {at(times, 0.999):6.2f}  "
              f"most {max(times):6.2f}  drawn {drawn}, shown {seen}")
    for i in sorted(late, key=lambda i: -number["late_ms"][i])[:top]:
        row = rows[i]
        print(f"    pass {row['pass']:>6} {row['image']:9} {number['late_ms'][i]:7.1f} ms late "
              f"(game {row['game_ms']}, draw {row['draw_ms']}, present {row['present_ms']})")


HEAD = f"{'run':18} {'':7} {'steps':>6} {'mean':>7} {'99%':>7} {'99.9%':>7} {'most':>7} {'late':>5} {'halfway':>8} {'late':>5}"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("work", choices=("sweep", "window", "read"))
    parser.add_argument("names", nargs="*", help="the runs, for example demo-us. For read, the folder")
    parser.add_argument("--all", choices=("us", "jp"), nargs="?", const="us", help="all runs of one disc (default: us)")
    parser.add_argument("--program")
    parser.add_argument("--home")
    parser.add_argument("--out", default=os.path.join(ROOT, "build", "native", "frame-times"))
    parser.add_argument("--ratio", default="16:9")
    parser.add_argument("--resolution", default="4")
    parser.add_argument("--smooth", default="yes", choices=("yes", "no"))
    parser.add_argument("--graphics", default="automatic")
    parser.add_argument("--sync", default="vsync", choices=("vsync", "mailbox", "immediate"), help="for window")
    parser.add_argument("--jobs", type=int, default=1, help="for sweep: the runs at one time (default: 1)")
    parser.add_argument("--frames", type=int, help="stop each run after this number of vertical blanks")
    parser.add_argument("--top", type=int, default=5, help="the late frames to list for each run")
    args = parser.parse_args()
    if args.work == "read":
        folder = args.names[0] if args.names else args.out
        names = sorted({file.split(".")[0] for file in os.listdir(folder) if file.endswith(".render.csv")})
    else:
        folder = args.out
        names = [name for name in media_run.all_names() if name.endswith("-" + args.all)] if args.all else args.names
        if not names or not args.program or not args.home:
            parser.error("give --program, --home, and the names of the runs or --all")
        os.makedirs(folder, exist_ok=True)
    print(HEAD if args.work == "sweep" else "", flush=True)
    bad = 0
    if args.work == "sweep" and args.jobs > 1:
        def work(name):
            try:
                return play(name, args, folder, False)
            except media_run.Error as error:
                return error

        # The long runs come first, so that the last one does not run alone. A run with the card of another one is last.
        def order(name):
            needs = any(isinstance(card, str) for card in media_run.read_needs(name)[0].values())
            return needs, -os.path.getsize(os.path.join(ROOT, "native", "tests", name + ".txt"))

        names = sorted(names, key=order)
        first = [name for name in names if not order(name)[0]]
        with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
            played = dict(zip(first, pool.map(work, first)))
            played.update(zip(names[len(first):], pool.map(work, names[len(first):])))
        for name in names:
            if isinstance(played[name], media_run.Error):
                print(f"{name:18} no numbers: {played[name]}")
                bad += 1
            else:
                tell_render(name, read(os.path.join(folder, name) + ".render.csv"), played[name])
        return 1 if bad else 0
    for name in names:
        seconds = None
        path = os.path.join(folder, name)
        if args.work != "read":
            try:
                busy = others()
                seconds = play(name, args, folder, args.work == "window")
                if busy or others():
                    print(f"{name}: BUSY. Another game or test ran at the same time. Do not use these times.")
                    bad += 1
            except media_run.Error as error:
                print(f"{name:18} no numbers: {error}", flush=True)
                bad += 1
                continue
        render, window = read(path + ".render.csv"), read(path + ".window.csv") if args.work != "sweep" else []
        if window:
            tell_window(name, window, render, args.top)
        else:
            tell_render(name, render, seconds)
        sys.stdout.flush()
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())

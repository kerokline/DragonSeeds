#!/usr/bin/env python3
"""Make a GIF file of each form of each dragon: its idle animation, as the town map shows it.

    python tools/native/gallery.py --program build/native/win/dragon-seeds.exe --out build/gallery/gif
        [--home HOME] [--game us|jp] [--jobs COUNT]

The game draws all pictures (native/platform/gallery.h). Pillow is necessary (pip install pillow).
The output is made from your disc, so it is game data: OUT must be a folder that git ignores.
"""
import argparse
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from PIL import Image, ImageChops

WIDTH, HEIGHT = 640, 480
BYTES = WIDTH * HEIGHT * 3
FAMILIES = {0: "saurian", 1: "winged", 2: "beetle", 3: "wasp", 5: "crustacean", 6: "natura", 8: "spirit", 9: "evil"}
FORMS = [None, "baby-a", "baby-b", "adult-a", "adult-b", "senior-a1", "senior-a2", "senior-b1", "senior-b2",
         "mutant", "super"]
MARGIN = 8


def read_pictures(path):
    data = path.read_bytes()
    if not data or len(data) % BYTES:
        sys.exit(f"The file {path} does not have full pictures.")
    return [Image.frombytes("RGB", (WIDTH, HEIGHT), data[i:i + BYTES]) for i in range(0, len(data), BYTES)]


def write_gif(source, target):
    pictures = read_pictures(source)
    back = Image.new("RGB", (WIDTH, HEIGHT), pictures[0].getpixel((0, HEIGHT - 1)))
    # One frame for all pictures, so the dragon moves and the frame does not.
    boxes = [ImageChops.difference(picture, back).getbbox() for picture in pictures]
    if None in boxes:
        sys.exit(f"A picture of {target.stem} is empty.")
    box = (max(min(b[0] for b in boxes) - MARGIN, 0), max(min(b[1] for b in boxes) - MARGIN, 0),
           min(max(b[2] for b in boxes) + MARGIN, WIDTH), min(max(b[3] for b in boxes) + MARGIN, HEIGHT))
    pictures = [picture.crop(box) for picture in pictures]
    # One palette for all pictures: with one for each, the colors flicker.
    width, height = pictures[0].size
    some = pictures[::max(1, len(pictures) // 8)]
    sheet = Image.new("RGB", (width, height * len(some)))
    for i, picture in enumerate(some):
        sheet.paste(picture, (0, i * height))
    palette = sheet.quantize(255)
    pictures = [picture.quantize(palette=palette, dither=Image.Dither.NONE) for picture in pictures]
    # The game shows 30 pictures in a second. A GIF counts in 1/100 second.
    times = [(round((i + 1) * 10 / 3) - round(i * 10 / 3)) * 10 for i in range(len(pictures))]
    pictures[0].save(target, save_all=True, append_images=pictures[1:], duration=times, loop=0, optimize=False)
    return len(pictures)


def make_family(args, family):
    with tempfile.TemporaryDirectory(dir=args.out) as folder:
        command = [str(args.program), "--game", args.game, "--gallery", folder, "--gallery-motion", "yes",
                   "--gallery-family", str(family)]
        if args.home:
            command += ["--home", str(args.home)]
        run = subprocess.run(command, capture_output=True, text=True)
        if run.returncode:
            sys.exit(f"The program stopped for the family {family}:\n{run.stderr or run.stdout}")
        lines = []
        for source in sorted(Path(folder).glob("*.rgb")):
            _, _, kind, form = source.stem.split("-")
            target = args.out / f"{FAMILIES[family]}-{kind}-{FORMS[int(form)]}.gif"
            lines.append(f"{target.name}: {write_gif(source, target)} pictures")
            source.unlink()
        return lines


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--program", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--home", type=Path)
    parser.add_argument("--game", choices=("us", "jp"), default="us")
    parser.add_argument("--family", type=int, choices=tuple(FAMILIES), action="append", help="only this family")
    parser.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        lines = [line for part in pool.map(lambda f: make_family(args, f), args.family or FAMILIES) for line in part]
    print("\n".join(lines))
    print(f"{len(lines)} files are in the folder {args.out}.")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Compare the GPU words of the native program with a record of the emulator.

Make the record in PCSX-Redux with DS_END=overlay, movie, loading, prologue, title or input
(tools/native/picture_record.lua). The native program must run to that end or further:
the tool compares only as many words as the record has.
Make the log with the option --gpu-log of the native program. Then:

    python3 tools/native/gpulog.py build/native/loop-us.txt build/native/gpu-us.log

The record has each list of packets, each write to the control port and each call of
LoadImage, from the boot to that end. The tool compares the three in
their order. It draws nothing: the two programs give the same picture if the words
are the same, because picture-test checks the model of the GPU.

A record with DS_END=loading also has the logo movie. The decoder of the emulator is an
approximation, so the pixels of the movie differ by small numbers. The tool counts these
differences for each byte, and MOVIE_LIMIT is the largest one that it accepts.

The files hold pictures from the disc of the player. Keep them in build/ (CLAUDE.md,
rule 1). The tool prints no words of a picture.

Exit code: 0 if all words are the same, 1 if not, 2 if a file is not correct.
"""
import argparse
import array
import collections
import sys

# What the native LoadImage writes before the place of the image. The library writes
# the first two with no call that the record has.
LOAD_START = [(1, 0x04000000), (0, 0x01000000), (0, 0xA0000000)]


# The first word of the native program: the reset of the GPU. The record does not have it,
# because ResetGraph writes it directly to the port.
RESET = 0x00000000
QUERY = 0x10
# ResetGraph(1) also writes these two directly to the port: stop the transfer, clear the FIFO.
END_WORK = [(1, 0x02000000), (1, 0x01000000)]

# One part of a movie picture: 16 pixels of 24 bits, in pixels of 16 bits.
MOVIE_PART = [24, 240]
# Measured: against an exact decoder, the native one differs by 3 at most, and the
# emulator by 10 (docs/native-plan.md).
MOVIE_LIMIT = 11


def stop(message):
    print(f"ERROR: {message}", file=sys.stderr)
    sys.exit(2)


def read_record(path):
    """The control words, the list words and the images of a record."""
    control, lists, loads, ended, movie = [], [], [], False, False
    with open(path, encoding="ascii") as file:
        for line in file:
            name, _, rest = line.rstrip().partition(" ")
            if name == "error":
                stop(f"the record has the error: {rest.strip()}")
            elif name == "control":
                control.append(int(rest, 16))
            elif name == "list":
                lists += [int(word, 16) for word in rest.split()]
            elif name == "load":
                loads.append([int(word, 16) for word in rest.split()])
            elif name == "codes":
                movie = True
            elif name in ("overlay", "movie", "loading", "prologue", "title", "input"):
                ended = True
    if not ended:
        stop("the record does not come to its end. Use DS_END=overlay, movie, loading, prologue, title or input.")
    return control, lists, loads, movie


def read_log(path):
    """The same three parts of a log of the native program."""
    with open(path, encoding="ascii") as file:
        words = [(int(line[0]), int(line[2:], 16)) for line in file]
    control, lists, loads = [], [], []
    at = 0
    while at < len(words):
        if words[at:at + 2] == END_WORK:
            at += 2
            continue
        if words[at:at + 3] != LOAD_START:
            port, word = words[at]
            # ClearImage asks the GPU for its settings. The record does not have these
            # words, because the library writes them directly to the port.
            if not (port and word >> 24 == QUERY):
                (control if port else lists).append(word)
            at += 1
            continue
        if len(words) < at + 5:
            stop("the log ends in an image")
        place, size = words[at + 3][1], words[at + 4][1]
        width, height = size & 0xFFFF, size >> 16
        count = (width * height + 1) // 2
        data = words[at + 5:at + 5 + count]
        if len(data) != count or any(port for port, _ in data):
            stop("the log ends in an image")
        loads.append([place & 0xFFFF, place >> 16, width, height] + [word for _, word in data])
        at += 5 + count
    if not control or control[0] != RESET:
        stop("the log does not start with the reset of the GPU")
    return control[1:], lists, loads


def compare(name, native, record):
    """Print the counts and the first difference. The result is the number of differences.
    The native program can have more, because it can run further than the record."""
    total = len(native)
    native = native[:len(record)]
    wrong = [i for i, pair in enumerate(zip(native, record)) if pair[0] != pair[1]]
    differences = len(wrong) + abs(len(native) - len(record))
    print(f"{name}: {total} in the native program, {len(record)} in the emulator, "
          f"{differences} differences")
    if wrong:
        print(f"  the first difference is number {wrong[0]}")
    return differences


def compare_movie(native, record):
    """Compare each byte of the parts of the movie. The result is the number of bytes
    with a difference above the limit."""
    counts = collections.Counter()
    for one, other in zip(native, record):
        one, other = (array.array("I", image[4:]).tobytes() for image in (one, other))
        counts.update(abs(a - b) for a, b in zip(one, other))
    total = sum(counts.values())
    print(f"bytes of the movie: {total}, largest difference {max(counts)}")
    for difference in sorted(counts):
        print(f"  difference {difference}: {counts[difference]} bytes, {counts[difference] / total:.3%}")
    return sum(count for difference, count in counts.items() if difference > MOVIE_LIMIT)


def main():
    parser = argparse.ArgumentParser(description="Compare a GPU log with a record of the emulator.")
    parser.add_argument("record", help="the file of picture_record.lua with DS_END")
    parser.add_argument("log", help="the file of --gpu-log")
    args = parser.parse_args()
    native, record = read_log(args.log), read_record(args.record)
    if not record[0] or not record[1] or not record[2]:
        stop("the record has no control word, no list or no image")
    images = native[2], record[2]
    if record[3]:
        # The place and the size of each image must be the same, also in the movie.
        images = [[image[:4] if image[2:4] == MOVIE_PART else image for image in part[2]]
                  for part in (native, record)]
    differences = compare("words to the control port", native[0], record[0])
    differences += compare("words in lists", native[1], record[1])
    differences += compare("images", *images)
    if record[3]:
        differences += compare_movie(*([image for image in part[2] if image[2:4] == MOVIE_PART]
                                       for part in (native, record)))
    return 1 if differences else 0


if __name__ == "__main__":
    sys.exit(main())

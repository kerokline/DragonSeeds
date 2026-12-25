#!/usr/bin/env python3
"""Compare what the player sees and hears in the native program and in the emulator.

    python3 tools/native/media.py NATIVE EMULATOR [--wave NATIVE.wav EMULATOR.wav] [--sheet OUT.png]

NATIVE is the file of --media of the native program, and EMULATOR is the file of
tools/native/media_record.lua. Give the two runs the same input file. The WAV files come from
--wave and from -wavdump. tools/native/media_run.py makes the four files and runs this tool.

The pass of the main loop is the clock of the two sides, because the PS1 needs more time for a
load. The tool compares four things:

  words     The hash of the GPU words and of the images, in each pass. No pass is left out.
  pictures  The pixels of the screen, in the passes with a picture. If the words are the same,
            a difference comes from the model of the GPU or from the decoder of the movie. The
            emulator approximates some of that (docs/native-plan.md), so there is a limit for it.
  calls     The calls of the sound library: the name, the numbers, the order and the pass.
  sound     The two waves, in windows of 0.5 seconds. The place of a window in the other file
            comes from the passes and from the calls. Then the tool finds the best place near it.

A pass can be some passes sooner or later on one side, because a card command ends at another
vertical blank. The tool then says "moved". Some things in a scene follow the moved menu, and
others follow the count of the passes, so other passes near it have no equal pass. A part of the
run where most of the passes that are not equal moved is a "part with another time". Its pictures
are not a difference here, but look at them in the sheet.

media_run.py runs the native program some times, each with another limit for its waits
(--media-late). A pass that agrees with the emulator in one of these tries follows the time of a
card command, and --agree names it. A defect of the program differs in each try.

One or two windows alone with a small difference are "short". Two sounds that play together, and
the end of a fade, change much if the music is some vertical blanks sooner or later. A defect of
the music library gives longer parts. For a short part, compare the writes to the sound chip
(native/tests/sound_replay.c).

--sheet writes the pictures that differ most: the native one, the emulator, and the difference.
The files hold pictures and sound from the disc of the player. Keep them in build/ (CLAUDE.md,
rule 1). The tool needs numpy.

Exit code: 0 if nothing differs, 1 if something does or if a run did not come to its end, 2 if a
file is not correct, 3 if there are only parts with another time or short parts of the sound.
"""
import argparse
import difflib
import re
import struct
import sys
import wave
import zlib

try:
    import numpy as np
except ImportError:
    sys.exit("media: this tool needs numpy (python -m pip install numpy)")

NEAR = 8                # the most passes that a moved picture or call can be away
GAP = 30                # equal passes between two parts of the run that are not equal
WORK = 3                # the passes whose GPU work makes one picture (two frame buffers)
STEPS = 2               # a color can differ by this many steps of 5 bits: dither, and lost bits
EDGE_LIMIT = 0.02       # the part of the pixels that can differ by more: edges of polygons
# The emulator loses more low bits when it mixes a texture, and layers of light add that up. So a
# larger part of the pixels can differ, but only by few steps (docs/native-plan.md).
LAYER_STEPS, LAYER_LIMIT, LAYER_EDGES = 6, 0.10, 0.0001
MOVIE_LIMIT = 11        # as in tools/native/gpulog.py
RATE = 44100
WINDOW = RATE // 2
SEARCH = RATE // 8      # how far from its place a window can be
QUIET = 20              # a window with less sound than this (of 32,767) is silent
SAME_WAVE, NEAR_WAVE = 0.99, 0.9
# A short part: the most windows, the loudness of a faint sound, and the limits for the others.
SHORT, FAINT, SHORT_RATIO, SHORT_ALIKE = 2, 350, 2.5, 0.6
ALIKE = 0.9             # the likeness of the spectrum, for a window whose parts moved apart
# The lines of the native log that the emulator record does not have.
NOT_COMPARED = ("SsSetTableSize", "SsVabTransCompleted", "the sound of the CD")
POINTER_CALLS = ("SsVabOpenHead", "SsVabTransBody", "SsSeqOpen")


class Error(Exception):
    pass


class Picture:
    def __init__(self, on, width, height, bits, data):
        self.on, self.width, self.height, self.bits, self.data = on, width, height, bits, data

    def parts(self):
        """Three numbers for each pixel: 5 bits, or 8 bits for a movie."""
        if self.bits == 24:
            return np.frombuffer(self.data, "u1").reshape(self.height, self.width, 3).astype(np.int16)
        pixels = np.frombuffer(self.data, "<u2").reshape(self.height, self.width)
        return np.stack([pixels >> shift & 31 for shift in (0, 5, 10)], 2).astype(np.int16)


class Media:
    """A media file (native/platform/media_file.h)."""

    def __init__(self, path, source):
        with open(path, "rb") as f:
            data = f.read()
        if data[:8] != b"DSMEDIA1" or data[12:15] != source.encode():
            raise Error(f"{path} is not a media file of the {'native program' if source == 'nat' else 'emulator'}")
        self.path, self.disc = path, data[8:10].decode()
        self.times, self.work, self.pictures, self.calls = [], [], {}, []
        self.ended, at = False, 16
        try:
            while at < len(data) and not self.ended:
                kind, at = data[at:at + 4], at + 4
                if kind == b"PASS":
                    number, time, *work = struct.unpack_from("<IQ4I", data, at)
                    at += 28
                    if number != len(self.times) + 1:
                        raise Error(f"{path} has the pass {number} after the pass {len(self.times)}")
                    self.times.append(time)
                    self.work.append(tuple(work))
                elif kind == b"PICT":
                    number, on, width, height, bits = struct.unpack_from("<5I", data, at)
                    size = width * height * bits // 8
                    pixels = data[at + 20:at + 20 + size]
                    if len(pixels) != size:
                        break
                    self.pictures[number] = Picture(on, width, height, bits, pixels)
                    at += 20 + size
                elif kind == b"CALL":
                    time, length = struct.unpack_from("<QI", data, at)
                    text = data[at + 12:at + 12 + length].decode("ascii")
                    at += 12 + length
                    if not text.startswith(NOT_COMPARED):
                        self.calls.append((len(self.times), time, clean_call(text)))
                elif kind == b"ENDS":
                    self.ended = True
                else:
                    raise Error(f"{path} is damaged after the pass {len(self.times)}")
        except struct.error:
            pass        # the program stopped while it wrote
        if not self.times:
            raise Error(f"{path} has no pass")


def clean_call(text):
    """The part of a line that the two sides have: no result, and no address of a buffer."""
    text = text.split(" = ")[0].split("):")[0].rstrip(")") + ")"
    if text.startswith(POINTER_CALLS):
        text = re.sub(r"\(0x[0-9A-F]+, ", "(", text)
    return text


# ----------------------------------------------------------------------- the picture

def spans(numbers):
    """[3, 4, 5, 9] is '3-5, 9'."""
    rows = []
    for n in numbers:
        if rows and n == rows[-1][1] + 1:
            rows[-1][1] = n
        else:
            rows.append([n, n])
    text = ", ".join(str(a) if a == b else f"{a}-{b}" for a, b in rows[:8])
    return text + (f" and {len(rows) - 8} more" if len(rows) > 8 else "")


def compare_words(native, emulator):
    """The passes whose work moved, and those whose work differs."""
    a, b = native.work, emulator.work
    count = min(len(a), len(b))
    moved, differ = [], []
    for i in range(count):
        if a[i] != b[i]:
            near = b[max(0, i - NEAR):i + NEAR + 1]
            (moved if a[i] in near else differ).append(i + 1)
    return count, moved, differ


def time_parts(moved, differ):
    """The parts of the run with another time, and the passes that differ outside them."""
    parts, unlike = [], set(differ)
    for n in sorted(moved + differ):
        if parts and n - parts[-1][-1] <= GAP:
            parts[-1].append(n)
        else:
            parts.append([n])
    late = [p for p in parts if 2 * sum(n in unlike for n in p) <= len(p)]
    inside = {n for p in late for n in p}
    return [(p[0], p[-1]) for p in late], [n for n in differ if n not in inside]


def native_pass(native, emulator, number):
    """The native pass that has the same work as this pass of the emulator, or None."""
    want = emulator.work[max(0, number - WORK):number]
    for away in sorted(range(-NEAR, NEAR + 1), key=abs):
        n = number + away
        if n in native.pictures and native.work[max(0, n - WORK):n] == want:
            return n
    return None


def compare_pictures(native, emulator):
    """[(kind, pass, native pass, part of the pixels that differs much, largest, difference)]"""
    rows = []
    for number, other in sorted(emulator.pictures.items()):
        found = native_pass(native, emulator, number)
        n = found or number
        one = native.pictures.get(n)
        if one is None:
            continue
        shape = (one.on, one.width, one.height, one.bits)
        if not one.on and not other.on:
            rows.append(("same", number, n, 0, 0, None))
            continue
        if shape != (other.on, other.width, other.height, other.bits):
            rows.append(("shape", number, n, 1, 0, None))
            continue
        difference = np.abs(one.parts() - other.parts())
        largest = int(difference.max(initial=0))
        limit = MOVIE_LIMIT if one.bits == 24 else STEPS
        much = float((difference.max(2) > limit).mean()) if largest else 0.0
        if not largest:
            kind = "same"
        elif found is None:
            kind = "words"
        elif much <= (0 if one.bits == 24 else EDGE_LIMIT):
            kind = "model"
        elif (one.bits == 16 and much <= LAYER_LIMIT and
              (difference.max(2) > LAYER_STEPS).mean() <= LAYER_EDGES):
            kind = "model"
        else:
            kind = "pixels"
        rows.append((kind, number, n, much, largest, float((difference.max(2) > 0).mean())))
    return rows


def write_png(path, pixels):
    height, width = pixels.shape[:2]
    lines = b"".join(b"\0" + pixels[y].tobytes() for y in range(height))

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(lines, 6)) + chunk(b"IEND", b""))


def write_sheet(path, native, emulator, rows, count):
    """The worst pictures, one in each line: native, emulator, difference."""
    order = {"shape": 0, "pixels": 0, "words": 0, "time": 1, "model": 2}
    worst = sorted((r for r in rows if r[0] in order), key=lambda r: (order[r[0]], -r[3], -r[4]))
    lines, used = [], []
    for row in worst:
        if any(abs(row[1] - n) < 25 for n in used):
            continue        # the pictures near a sample look the same
        used.append(row[1])
        images = []
        for picture in (native.pictures[row[2]], emulator.pictures[row[1]]):
            parts = picture.parts() if picture.on else np.zeros((picture.height, picture.width, 3), np.int16)
            images.append(parts if picture.bits == 24 else parts * 255 // 31)
        if images[0].shape == images[1].shape:
            images.append(np.minimum(np.abs(images[0] - images[1]) * 8, 255))
        height = max(i.shape[0] for i in images) + 4
        lines.append(np.hstack([np.pad(i, ((0, height - i.shape[0]), (0, 4), (0, 0))) for i in images]))
        if len(lines) == count:
            break
    if lines:
        width = max(i.shape[1] for i in lines)
        write_png(path, np.vstack([np.pad(i, ((0, 0), (0, width - i.shape[1]), (0, 0)))
                                   for i in lines]).astype(np.uint8))
        print(f"sheet: {path}, the passes {', '.join(map(str, used))} (native, emulator, difference x 8)")


# ------------------------------------------------------------------------- the sound

def compare_calls(native, emulator):
    """The pairs of equal calls, and the calls that only one side has."""
    a, b = ([call[2] for call in media.calls] for media in (native, emulator))
    pairs, lost = [], []
    for tag, a1, a2, b1, b2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == "equal":
            pairs += zip(range(a1, a2), range(b1, b2))
        else:
            lost += [("native", native.calls[i]) for i in range(a1, a2)]
            lost += [("emulator", emulator.calls[i]) for i in range(b1, b2)]
    return pairs, lost


def read_wave(path):
    with wave.open(path) as f:
        if (f.getnchannels(), f.getsampwidth(), f.getframerate()) != (2, 2, RATE):
            raise Error(f"{path} is not stereo with 16 bits and {RATE} samples a second")
        data = f.readframes(f.getnframes())
    return np.frombuffer(data[:len(data) // 4 * 4], "<i2").reshape(-1, 2).astype(np.float32)


def loudness(samples):
    return float(np.sqrt(np.mean(np.square(samples, dtype=np.float64)))) if len(samples) else 0.0


def best_place(window, other):
    """The place in OTHER where WINDOW is most like it, the likeness with no regard to the loudness,
    and the likeness with it. 1 is an equal wave. The second one selects the place, because music
    can have the same part again at another loudness."""
    size, room = len(window), len(other)
    length = 1 << (size + room - 1).bit_length()
    total = np.zeros(room - size + 1)
    for side in (0, 1):
        product = np.fft.rfft(other[:, side], length) * np.conj(np.fft.rfft(window[:, side], length))
        total += np.fft.irfft(product, length)[:len(total)]
    power = np.concatenate([[0], np.cumsum(np.square(other, dtype=np.float64).sum(1))])
    power = np.maximum(power[size:] - power[:-size], 1)
    own = np.square(window, dtype=np.float64).sum()
    full = 2 * total / (own + power)
    place = int(full.argmax())
    return place, float(total[place] / np.sqrt(own * power[place])), float(full[place])


def spectrum(samples):
    """The strength in 24 bands from 60 Hz to 16,000 Hz. It does not change with a small move."""
    size = 2048
    parts = samples.mean(1)[:len(samples) // size * size].reshape(-1, size) * np.hanning(size)
    power = np.square(np.abs(np.fft.rfft(parts))).mean(0)
    edges = np.geomspace(60, 16000, 25) * size / RATE
    return np.sqrt([power[int(a):max(int(b), int(a) + 1)].mean() for a, b in zip(edges, edges[1:])])


def quietest(samples):
    """The loudness of the quietest window."""
    power = np.concatenate([[0], np.cumsum(np.square(samples, dtype=np.float64).mean(1))])
    return float(np.sqrt(max((power[WINDOW:] - power[:-WINDOW]).min(), 0) / WINDOW))


def compare_sound(native, emulator, pairs, paths):
    """[(seconds, native loudness, emulator loudness, move in samples, wave, spectrum)]"""
    one, other = (read_wave(path) for path in paths)
    ends = min(len(native.times), len(emulator.times)) - 1
    count = min(len(native.times), len(emulator.times))
    places = [(native.calls[i][1], emulator.calls[k][1], native.calls[i][2]) for i, k in pairs]
    rows = []
    for start in range(native.times[0], min(len(one), native.times[count - 1]) - WINDOW, WINDOW):
        window = one[start:start + WINDOW]
        # The places to look: from the passes, from the last call, and from the last start of music.
        guesses = [int(np.interp(start, native.times[:count], emulator.times[:count]))]
        before = [p for p in places if p[0] <= start + WINDOW // 2]
        for last in (before[-1:], [p for p in before if p[2].startswith("SsSeqPlay")][-1:],
                     [p for p in before if p[2].startswith("DsMix")][-1:]):
            guesses += [emulated + start - at for at, emulated, _text in last]
        loud = loudness(window)
        best, most = None, 0
        ranges = [(max(0, g - SEARCH), g + WINDOW + SEARCH, g) for g in sorted(set(guesses), key=guesses.index)]
        # The last try is all the time from the pass before the window to the pass after it. In a
        # load, one pass can have some seconds, and the emulator needs more of them.
        low = max(0, int(np.searchsorted(native.times, start, "right")) - 2)
        high = min(ends, int(np.searchsorted(native.times, start + WINDOW)) + 1)
        ranges.append((max(0, emulator.times[low] - SEARCH), emulator.times[high] + WINDOW + SEARCH, guesses[0]))
        for low, high, guess in ranges:
            there = other[low:high]
            if len(there) < WINDOW:
                continue
            here = other[max(0, guess):max(0, guess) + WINDOW]
            if loud < QUIET:
                row = (loudness(here) if (low, high) != ranges[-1][:2] else quietest(there), 0, 1.0, 1.0)
                if best is None or row[0] < best[0]:
                    best = row
                if best[0] < QUIET:
                    break
                continue
            place, likeness, full = best_place(window, there)
            if best is None or full > most:
                most = full
                match = there[place:place + WINDOW]
                x, y = spectrum(window), spectrum(match)
                alike = float(x @ y / max(np.sqrt((x @ x) * (y @ y)), 1e-9))
                best = (loudness(match), low + place - guess, likeness, alike)
            if full >= SAME_WAVE:
                break
        if best is not None:
            rows.append((start / RATE, loud, *best))
    return rows


def sound_kind(row):
    _time, one, other, _move, likeness, alike = row
    if one < QUIET and other < QUIET:
        return "silent"
    if (one < QUIET) != (other < QUIET) and max(one, other) > 2 * QUIET:
        return "one side"
    # The likeness does not see the loudness, so each kind has a limit for it too.
    ratio = max(one, other) / max(min(one, other), 1)
    if likeness >= SAME_WAVE and ratio < 1.1:
        return "same"
    if likeness >= NEAR_WAVE and ratio < 1.25:
        return "near"
    return "alike" if alike >= ALIKE and ratio < 2 else "differ"


def is_small(row):
    """A faint sound, or two sounds with almost the same loudness and tone."""
    _time, one, other, _move, _likeness, alike = row
    return max(one, other) < FAINT or (max(one, other) < SHORT_RATIO * min(one, other) and alike >= SHORT_ALIKE)


def mark_short(rows):
    """The kind of each window. A small difference of one or two windows alone is "short"."""
    kinds = [sound_kind(row) for row in rows]
    i = 0
    while i < len(kinds):
        end = i
        while end < len(kinds) and kinds[end] in ("differ", "one side"):
            end += 1
        if 0 < end - i <= SHORT and all(is_small(row) for row in rows[i:end]):
            kinds[i:end] = ["short"] * (end - i)
        i = max(end, i + 1)
    return kinds


# ------------------------------------------------------------------------ the report

def report(args):
    native, emulator = Media(args.native, "nat"), Media(args.emulator, "emu")
    if native.disc != emulator.disc:
        raise Error("the two files come from two different discs")
    bad = late = 0
    count, moved, differ = compare_words(native, emulator)
    if args.unlike:
        print(len(moved), *differ, *range(count + 1, max(len(native.work), len(emulator.work)) + 1))
        return 0
    print(f"words: {count} passes, {sum(w[1] for w in native.work)} words and "
          f"{sum(w[3] for w in native.work)} images, {len(moved)} passes moved, {len(differ)} differ")
    agree = sorted(set(args.agree) & set(differ))
    parts, differ = time_parts(sorted(moved + agree), [n for n in differ if n not in args.agree])
    if parts:
        late += 1
        print("  TIME: the parts with another time: " + ", ".join(f"{a}-{b}" for a, b in parts))
    if agree:
        print(f"    these agree in another try: {spans(agree)}")
    if differ:
        bad += 1
        print(f"  DIFF: {spans(differ)}")
    if len(native.work) != len(emulator.work):
        bad += 1
        print(f"  DIFF: {len(native.work)} passes in the native program, {len(emulator.work)} in the emulator")

    # A picture shows the work of the passes before it.
    rows = [("time", *r[1:]) if r[0] in ("words", "shape") and any(a <= r[1] < b + WORK for a, b in parts) else r
            for r in compare_pictures(native, emulator)]
    kinds = {k: [r for r in rows if r[0] == k] for k in ("same", "model", "time", "pixels", "words", "shape")}
    print(f"pictures: {len(rows)} compared, {len(kinds['same'])} equal, {len(kinds['model'])} inside the limits of "
          f"the GPU model, {len(kinds['time'])} at another time, "
          f"{sum(len(kinds[k]) for k in ('pixels', 'words', 'shape'))} differ")
    if kinds["model"]:
        worst = max(kinds["model"], key=lambda r: r[3])
        print(f"  the most pixels over {STEPS} steps with the same words: {worst[3]:.3%} in pass {worst[1]}")
    for kind, text in (("pixels", "the words are the same, and the pixels are not"),
                       ("words", "the words before it differ"), ("shape", "the size or the display differs")):
        if kinds[kind]:
            bad += 1
            worst = max(kinds[kind], key=lambda r: r[3])
            print(f"  DIFF: {text}: passes {spans([r[1] for r in kinds[kind]])}. "
                  f"The largest: pass {worst[1]}, {worst[3]:.3%} of the pixels")
    if args.sheet:
        write_sheet(args.sheet, native, emulator, rows, args.count)

    pairs, lost = compare_calls(native, emulator)
    away = [(i, k) for i, k in pairs if native.calls[i][0] != emulator.calls[k][0]]
    print(f"calls: {len(pairs)} equal, {len(away)} of them in another pass, {len(lost)} on one side only")
    if away:
        worst = max(away, key=lambda p: abs(native.calls[p[0]][0] - emulator.calls[p[1]][0]))
        print(f"  moved: the largest is {native.calls[worst[0]][2]}, pass {native.calls[worst[0]][0]} in the native "
              f"program and {emulator.calls[worst[1]][0]} in the emulator")
    if lost:
        bad += 1
        for side, (number, _time, text) in lost[:10]:
            print(f"  DIFF: only in the {side}: {text}, pass {number}")

    if args.wave:
        rows = compare_sound(native, emulator, pairs, args.wave)
        kinds = {}
        for kind, row in zip(mark_short(rows), rows):
            kinds.setdefault(kind, []).append(row)
        print(f"sound: {len(rows)} windows of 0.5 s: " + ", ".join(
            f"{len(kinds.get(k, []))} {text}" for k, text in (
                ("silent", "silent"), ("same", "equal"), ("near", "near"), ("alike", "with the same spectrum"),
                ("short", "in short parts that differ"),
                ("differ", "differ"), ("one side", "with sound on one side only"))))
        for kind in ("short", "differ", "one side"):
            if kinds.get(kind):
                late += kind == "short"
                bad += kind != "short"
                for time, one, other, move, likeness, alike in kinds[kind][:10 if not args.all else None]:
                    number = int(np.searchsorted(native.times, time * RATE, "right"))
                    print(f"  {'SHORT' if kind == 'short' else 'DIFF'}: at {time:.1f} s, pass {number}: "
                          f"loudness {one:.0f} and {other:.0f}, wave {likeness:.3f}, spectrum {alike:.3f}")
        if args.all:
            for row in rows:
                print("  {:.1f} s: loudness {:.0f} and {:.0f}, move {}, wave {:.4f}, spectrum {:.3f}".format(*row),
                      sound_kind(row))
    for media in (native, emulator):
        if not media.ended:
            bad += 1
            print(f"The run of {media.path} did not come to its end.")
    print(f"media: {native.disc}: " + (f"{bad} types of difference" if bad else
                                       "only parts with another time, or short parts of the sound" if late else "nothing differs"))
    return 1 if bad else 3 if late else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("native", help="the file of --media")
    parser.add_argument("emulator", help="the file of media_record.lua")
    parser.add_argument("--wave", nargs=2, metavar=("NATIVE", "EMULATOR"), help="the two WAV files")
    parser.add_argument("--sheet", help="write the pictures that differ most to this PNG file")
    parser.add_argument("--count", type=int, default=8, help="the pictures in the sheet (default: 8)")
    parser.add_argument("--unlike", action="store_true", 
                        help="print only the count of the passes with another time, and the passes that differ")
    parser.add_argument("--agree", type=int, nargs="*", default=[], metavar="PASS",
                        help="these passes agree with the emulator in another try of the native program")
    parser.add_argument("--all", action="store_true", help="print each window of the sound")
    args = parser.parse_args()
    try:
        return report(args)
    except (Error, OSError, wave.Error, EOFError) as e:
        print(f"media: {e}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())

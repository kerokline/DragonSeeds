#!/usr/bin/env python3
"""The test of tools/native/media.py. It needs no disc: the files are invented.

    python3 native/tests/media_test.py --out FOLDER

Each case puts one difference in the emulator files, or none. The tool must find each one, and it
must not report the others. CTest runs it (native/CMakeLists.txt). It needs numpy: with no numpy
the exit code is 77, and CTest skips the test.
"""
import argparse
import os
import struct
import subprocess
import sys
import wave

try:
    import numpy as np
except ImportError:
    print("The test needs numpy.")
    sys.exit(77)

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TOOL = os.path.join(ROOT, "tools", "native", "media.py")
PASSES, TICK, WIDTH, HEIGHT = 200, 1500, 64, 48
LOAD = 100              # the emulator needs one second more in this pass


def times(source):
    return [n * TICK + (44100 if source == "emu" and n > LOAD else 0) for n in range(1, PASSES + 1)]


def media_file(path, source, work, pictures, calls, ended=True):
    at = times(source)
    with open(path, "wb") as f:
        f.write(b"DSMEDIA1us\0\0" + source.encode() + b"\0")
        for n in range(1, PASSES + 1):
            f.write(b"PASS" + struct.pack("<IQ4I", n, at[n - 1], work[n], 10, 1, 0))
            if n in pictures:
                pixels = pictures[n]
                f.write(b"PICT" + struct.pack("<5I", n, 1, pixels.shape[1], pixels.shape[0], 16)
                        + pixels.astype("<u2").tobytes())
            for number, text in calls:
                if number == n:
                    f.write(b"CALL" + struct.pack("<QI", at[n - 1], len(text)) + text.encode())
        f.write(b"ENDS" if ended else b"")


def wave_file(path, source, sounds):
    """SOUNDS is [(pass, samples)]."""
    at = times(source)
    samples = np.zeros((at[-1] + TICK, 2))
    for n, sound in sounds:
        there = samples[at[n - 1]:at[n - 1] + len(sound)]
        there += sound[:len(there), None]
    with wave.open(path, "wb") as f:
        f.setnchannels(2)
        f.setsampwidth(2)
        f.setframerate(44100)
        f.writeframes(samples.astype("<i2").tobytes())


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", required=True)
    args = parser.parse_args()
    os.makedirs(args.out, exist_ok=True)
    random = np.random.default_rng(1998)

    work = {n: 1000 + n for n in range(-9, PASSES + 9)}
    shown = [n for n in range(1, PASSES + 1) if n % 50 in (48, 49, 0, 1, 2)]
    pictures = {n: random.integers(0, 0x8000, (HEIGHT, WIDTH)) for n in range(-9, PASSES + 9)}
    native_pictures = {n: pictures[n] for n in shown}
    calls = [(20, "SsVoKeyOn(0x100, 0x3C00, 90, 90)"), (60, "SsSeqPlay(0, 1, 1)"), (120, "SsVoKeyOff(0x100, 0x3C00)")]
    # Noise with a filter: each part of it is different.
    noise = np.convolve(random.normal(0, 4000, 90000), np.ones(8) / 8, "same")
    sounds = [(20, noise[:30000]), (60, noise[30000:60000]), (120, noise[60000:])]

    def with_picture(number, change):
        changed = dict(native_pictures)
        changed[number] = change(changed[number].copy())
        return dict(pictures=changed)

    def one_step(pixels):
        return pixels ^ 1                               # one step of red, in each pixel

    def box(pixels):
        pixels[10:20, 10:30] ^= 0x4210                  # half of the range, in 200 of 3,072 pixels
        return pixels

    def dots(pixels):
        pixels[5, :20] ^= 0x4210                        # 20 pixels: the edge of a polygon
        return pixels

    def light(pixels):
        pixels[10:20, 10:30] ^= 4                       # 4 steps of red: a layer of light
        return pixels

    late = range(90, 111)                               # these passes are one pass later
    lost = dict(work)
    lost[70] = 5
    # (name, the changes, exit code, a text that the report must have)
    cases = [
        ("same", {}, 0, "nothing differs"),
        ("one-step", with_picture(50, one_step), 0, "1 inside the limits"),
        ("edges", with_picture(50, dots), 0, "1 inside the limits"),
        ("box", with_picture(50, box), 1, "the words are the same, and the pixels are not: passes 50."),
        ("light", with_picture(50, light), 0, "1 inside the limits"),
        ("word", dict(work=lost), 1, "DIFF: 70"),
        ("late", dict(work={n: work[n - 1] if n in late else work[n] for n in work},
                      pictures={n: pictures[n - 1] if n in late else pictures[n] for n in shown}),
         3, "TIME: the parts with another time: 90-110"),
        ("agree", dict(work=lost, options=["--agree", "70"]), 3, "these agree in another try: 70"),
        ("agree-other", dict(work=lost, options=["--agree", "71"]), 1, "DIFF: 70"),
        ("no-call", dict(calls=calls[:1] + calls[2:]), 1, "only in the native: SsSeqPlay(0, 1, 1), pass 60"),
        ("call-number", dict(calls=[(20, "SsVoKeyOn(0x100, 0x3C00, 90, 91)")] + calls[1:]), 1,
         "only in the emulator: SsVoKeyOn(0x100, 0x3C00, 90, 91)"),
        ("call-pass", dict(calls=[(21, calls[0][1])] + calls[1:]), 0, "1 of them in another pass"),
        ("no-sound", dict(sounds=sounds[:2]), 1, "with sound on one side only"),
        ("other-sound", dict(sounds=[(20, 3000 * np.sin(np.arange(30000) / 7))] + sounds[1:]), 1, "DIFF: at"),
        # A faint sound for half a second: a small difference that the report still names.
        ("short-sound", dict(sounds=sounds + [(170, noise[:22050] / 25)]), 3, "SHORT: at"),
        ("quiet-sound", dict(sounds=[(20, noise[:30000] / 3)] + sounds[1:]), 1, "DIFF: at"),
        ("cut", dict(ended=False), 1, "did not come to its end"),
    ]
    files = {side: os.path.join(args.out, side) for side in ("nat", "nat.wav")}
    media_file(files["nat"], "nat", work, native_pictures, calls)
    wave_file(files["nat.wav"], "nat", sounds)
    failed = 0
    for name, change, code, text in cases:
        emulator = os.path.join(args.out, name + ".emu")
        media_file(emulator, "emu", change.get("work", work), change.get("pictures", native_pictures),
                   change.get("calls", calls), change.get("ended", True))
        wave_file(emulator + ".wav", "emu", change.get("sounds", sounds))
        sheet = os.path.join(args.out, name + ".png")
        done = subprocess.run([sys.executable, TOOL, files["nat"], emulator, "--wave", files["nat.wav"],
                               emulator + ".wav", "--sheet", sheet, *change.get("options", [])],
                              capture_output=True, text=True)
        good = done.returncode == code and text in done.stdout
        print(f"{'ok  ' if good else 'FAIL'} {name}: exit code {done.returncode}")
        if not good:
            failed += 1
            print(f"  expected the exit code {code} and the text '{text}':\n{done.stdout}{done.stderr}")
    print(f"media-test: {len(cases)} cases, {failed} failed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())

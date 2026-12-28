#!/usr/bin/env python3
"""Reject game data before it reaches git (CLAUDE.md, hard rule 1).

    tools/check-game-data.sh               check every tracked file
    tools/check-game-data.sh --staged      check what is staged (the pre-commit hook)
    tools/check-game-data.sh --history REV check each file of each commit that REV can reach (CI)

The check reads the blobs in git and not the files on the disk, so it finds a file that was
corrected after `git add`, and a file that a later commit removed.

What it rejects:
  - the file types and names of discs, of files from a disc, and of memory and state dumps
  - each file that is not UTF-8 text. An image in docs/images/ is the one exception
  - anything under asm/ or assets/, and splat disassembly in any place
  - the files with game data that the tools write: JSON data files and value headers
  - text that holds a dump: lines of numbers only, base64 lines, and data lines in .s and .inc
  - a file that is too large, and a submodule

It exits with 0 if all files are good, 1 if it found game data, and 2 if it could not check.
A new rule needs a case in tools/check_game_data_test.py.
"""
import argparse
import re
import subprocess
import sys

TEXT_LIMIT = 256 * 1024
IMAGE_LIMIT = 4 * 1024 * 1024
DATA_LINE_LIMIT = 16    # lines of numbers only, in one file
ASM_LINE_LIMIT = 32     # .word lines in one .s or .inc file

# Files with a table that is not from the game, and the number of its lines of numbers.
KNOWN_TABLES = {
    "native/platform/spu.c": 68,     # the interpolation table of the sound chip
    "native/platform/libsnd.c": 40,  # the tables of our own LIBSND
    "native/platform/crt_shaders.h": 748,  # our own shaders, compiled (tools/native/shaders.py)
    "native/platform/fine_shaders.h": 655,  # the same
    "native/platform/libpress.c": 18,  # the code tables of MPEG-1
}

DISC_TYPES = set("""
    bin cue iso img chd ccd sub mds mdf pbp ecm
    x dat str xa vb vh vab vag seq sep tim tmd mcd mcr mc gme sav srm
    exe elf nat emu gpu wav bmp ppm raw ram dmp dump sstate
""".split())
DISC_NAME = re.compile(r"(slus|slps|scus|sles|sces|scps)[_-]\d{3}\.?\d{2}(\.(?!ya?ml$).*)?$")

IMAGE_TYPES = {
    "png": (b"\x89PNG\r\n\x1a\n",), "gif": (b"GIF87a", b"GIF89a"),
    "jpg": (b"\xff\xd8\xff",), "jpeg": (b"\xff\xd8\xff",),
}

SPLAT_LINE = re.compile(r"/\* [0-9A-Fa-f]+ [0-9A-Fa-f]{8} [0-9A-Fa-f]{8} \*/")
ASM_DATA = re.compile(r"^\s*\.(word|half|short|byte|4byte|2byte)\s", re.M)
NUMBER = re.compile(r"(?<![\w.])-?(?:0[xX][0-9A-Fa-f]+|[0-9A-Fa-f]{2}|[0-9A-Fa-f]{4}|[0-9A-Fa-f]{8}|\d+)[uUlL]*(?![\w.])")
LONG_HEX = re.compile(r"(?<![\w:])(?:[0-9A-Fa-f]{2}){24,}(?!\w)")
# No hash has more than 128 digits.
HEX_RUN = re.compile(r"[0-9A-Fa-f]{129,}")
BASE64_LINE = re.compile(r"^\s*[\"']?(?=[^\s]*[A-Z])(?=[^\s]*[a-z])(?=[^\s]*\d)[A-Za-z0-9+/]{60,}={0,2}[\"',\\n]*\s*$")
# A row of a Markdown table that starts with a word: a measurement, and not a dump.
TABLE_ROW = re.compile(r"\s*\|[ `*]*(?!0[xX])(?![0-9A-Fa-f]{2,8}[ `*]*\|)[A-Za-z]")
CONTROL = re.compile(r"[\x00-\x08\x0b\x0e-\x1f\x7f]")


class CheckError(Exception):
    """The check could not run. This is never the same as a good result."""


def is_data_line(line):
    """True for a line that has numbers and almost nothing else."""
    if TABLE_ROW.match(line):
        return False
    if len(NUMBER.findall(line)) >= 8:
        rest = re.sub(r"[\s,:;|{}()\[\]\\\"'-]", "", NUMBER.sub("", line))
        return len(rest) <= 8
    # One long run of hex digits. A line with a name and a hash is not a dump.
    run = LONG_HEX.search(line)
    return bool(run) and len(run.group()) > len(line.strip()) * 3 // 4


def check(path, data):
    """The reason to reject this file, or None."""
    lower = path.lower()
    parts = lower.split("/")
    name = parts[-1]
    kind = name.rsplit(".", 1)[1] if "." in name else ""

    if kind in DISC_TYPES:
        return "file type of a disc or a dump"
    if DISC_NAME.match(name):
        return "name of a file on the disc"
    if "asm" in parts[:-1] or "assets" in parts[:-1]:
        return "splat output (asm/ and assets/ are generated)"
    if data is None:
        return "submodule (the check cannot read it)"

    if lower.startswith("docs/images/") and kind in IMAGE_TYPES:
        if not data.startswith(IMAGE_TYPES[kind]):
            return "not an image of the type in its name"
        return f"image over {IMAGE_LIMIT} bytes ({len(data)})" if len(data) > IMAGE_LIMIT else None

    if data.startswith(b"PS-X EXE"):
        return "PS-X executable"
    try:
        text = data.decode("utf-8")
    except UnicodeDecodeError:
        return "binary file (not UTF-8 text)"
    if CONTROL.search(text):
        return "binary file (control characters)"
    if len(data) > TEXT_LIMIT:
        return f"file over {TEXT_LIMIT} bytes ({len(data)})"

    if text.lstrip("\ufeff \t\r\n").startswith("{") and '"image_sha1"' in text and '"objects"' in text:
        return "data file of the native build (nativedata.py)"
    if "This is game data." in text[:400]:
        return "generated file with game data (gendata.py)"
    if SPLAT_LINE.search(text):
        return "splat disassembly (retail instruction words)"
    if kind in ("s", "inc"):
        count = len(ASM_DATA.findall(text))
        if count > ASM_LINE_LIMIT:
            return f"data table in assembly ({count} data lines)"
    if HEX_RUN.search(text):
        return "dump (a run of more than 128 hex digits)"
    lines = text.splitlines()
    count = sum(map(is_data_line, lines))
    if count > KNOWN_TABLES.get(path, DATA_LINE_LIMIT):
        return f"dump or data table ({count} lines of numbers only)"
    count = sum(1 for line in lines if BASE64_LINE.match(line))
    if count > DATA_LINE_LIMIT:
        return f"encoded data ({count} base64 lines)"
    return None


def git(*args):
    try:
        result = subprocess.run(("git",) + args, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    except OSError as error:
        raise CheckError(f"cannot run git: {error}")
    if result.returncode != 0:
        raise CheckError(f"git {args[0]} failed: {result.stderr.decode('utf-8', 'replace').strip()}")
    return result.stdout


def parse_raw(out):
    """The (path, mode, blob) of each `:` record of `git ... --raw -z --no-renames`."""
    fields = out.split(b"\0")
    entries = set()
    i = 0
    while i < len(fields):
        field = fields[i].lstrip(b"\n")
        if not field.startswith(b":"):
            i += 1
            continue
        _, mode, _, blob, _ = field.split(b" ")
        entries.add((fields[i + 1].decode("utf-8", "surrogateescape"), mode.decode(), blob.decode()))
        i += 2
    return entries


def list_files(args):
    raw = ("--raw", "-z", "--no-renames", "--no-abbrev", "--diff-filter=ACMRT")
    if args.staged:
        return parse_raw(git("diff", "--cached", *raw))
    if args.history:
        if git("rev-parse", "--is-shallow-repository").strip() == b"true":
            raise CheckError("the clone is shallow, so the history is not complete.")
        # -m and --root: also what a merge and a first commit add.
        entries = parse_raw(git("log", "--format=", "-m", "--root", *raw, args.history, "--"))
    else:
        entries = set()
        for record in git("ls-files", "-s", "-z", "--full-name", ":/").split(b"\0"):
            if record:
                head, path = record.split(b"\t", 1)
                mode, blob, _ = head.decode().split(" ")
                entries.add((path.decode("utf-8", "surrogateescape"), mode, blob))
    if not entries:
        raise CheckError("git gives no files.")
    return entries


def read_blobs(blobs):
    """Give (blob, data) for each blob, from one git process."""
    process = subprocess.Popen(("git", "cat-file", "--batch"), stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    try:
        for blob in blobs:
            process.stdin.write(blob.encode() + b"\n")
            process.stdin.flush()
            head = process.stdout.readline().split()
            if len(head) != 3 or head[1] != b"blob":
                raise CheckError(f"git cannot read the blob {blob}.")
            size = int(head[2])
            data = process.stdout.read(size)
            if len(data) != size or process.stdout.read(1) != b"\n":
                raise CheckError(f"git gives only a part of the blob {blob}.")
            yield blob, data
    except OSError as error:
        raise CheckError(f"git cat-file stopped: {error}")
    finally:
        process.stdin.close()
        process.stdout.close()
        process.wait()


def main():
    parser = argparse.ArgumentParser(description="Reject game data before it reaches git.")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--staged", action="store_true", help="check what is staged")
    group.add_argument("--history", metavar="REV", help="check each file of each commit that REV can reach")
    args = parser.parse_args()

    found = []
    try:
        entries = list_files(args)
        places = {}
        for path, mode, blob in entries:
            if mode == "160000":
                found.append((path, check(path, None), blob))
            else:
                places.setdefault(blob, []).append(path)
        for blob, data in read_blobs(sorted(places)):
            for path in places[blob]:
                reason = check(path, data)
                if reason:
                    found.append((path, reason, blob))
    except CheckError as error:
        print(f"check-game-data: the check did not run. {error}", file=sys.stderr)
        return 2

    for path, reason, blob in sorted(found):
        shown = path.encode("utf-8", "backslashreplace").decode()
        print(f"game data: {reason}: {shown}" + (f" (blob {blob[:12]})" if args.history else ""))
    if found:
        print("Game data must never be committed (CLAUDE.md rule 1, CONTRIBUTING.md).\n"
              "Generated asm, assets and data files come from your own disc at build time.")
        return 1
    mode = "staged" if args.staged else f"history of {args.history}" if args.history else "tracked"
    print(f"ok: {len(entries)} files checked ({mode})")
    return 0


if __name__ == "__main__":
    sys.exit(main())

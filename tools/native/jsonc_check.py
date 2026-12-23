#!/usr/bin/env python3
"""Test the json-c pin with the data files of a disc (docs/native-data.md, "json-c").

    python3 tools/native/jsonc_check.py --version jp --prefix PREFIX [--cc gcc] [--sanitize]

PREFIX is the folder where json-c is installed (tools/setup.sh puts it in
$DS_TOOLS/json-c). The tool does these steps:

1. It writes the JSON file of each data file, src/**/data*.c, with gendata.py,
   to build/<version>/jsonc-check/. Give --keep to use the files that are there.
2. It compiles tools/native/jsonc_check.c with json-c. That program reads each
   file in strict mode with the UTF-8 check, and writes the tree again.
3. It reads each input and each output with Python, and compares the two.

--sanitize adds the address and leak checks of the compiler (Linux).
The JSON files are game data. They stay in build/.
"""
import argparse
import glob
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def count_strings(value, counts):
    if isinstance(value, str):
        counts[0] += 1
        counts[1] += any(ord(c) > 0x7F for c in value)
    elif isinstance(value, list):
        for v in value:
            count_strings(v, counts)
    elif isinstance(value, dict):
        for k, v in value.items():
            count_strings(k, counts)
            count_strings(v, counts)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--version", choices=("us", "jp"), default="us")
    parser.add_argument("--prefix", required=True, help="the folder where json-c is installed")
    parser.add_argument("--cc", default="cc", help="the host C compiler (default: cc)")
    parser.add_argument("--cpp", default="cpp", help="the C preprocessor for gendata.py (default: cpp)")
    parser.add_argument("--sanitize", action="store_true", help="add -fsanitize=address,undefined")
    parser.add_argument("--keep", action="store_true", help="do not write the JSON files again")
    args = parser.parse_args()

    work = os.path.join(ROOT, "build", args.version, "jsonc-check")
    src, out = os.path.join(work, "in"), os.path.join(work, "out")
    os.makedirs(out, exist_ok=True)
    if not args.keep:
        for path in sorted(glob.glob(os.path.join(ROOT, "src", "**", "data*.c"), recursive=True)):
            rel = os.path.relpath(path, os.path.join(ROOT, "src"))
            folder = os.path.join(src, rel[:-2].replace(os.sep, "_"))
            os.makedirs(folder, exist_ok=True)
            run = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "gendata.py"), "json", path,
                                  "--version", args.version, "--cpp", args.cpp, "--by-tag", "--out", folder],
                                 capture_output=True, text=True, cwd=ROOT)
            # A data file can have no object on one disc. gendata.py says so and gives 1.
            if run.returncode and "defines no object" not in run.stderr:
                sys.exit(f"jsonc_check: gendata.py failed for {rel}:\n{run.stderr}")
    inputs = sorted(glob.glob(os.path.join(src, "**", "*.json"), recursive=True))
    if not inputs:
        sys.exit(f"jsonc_check: no JSON file in {src}")
    pairs = [(p, os.path.join(out, os.path.relpath(p, src).replace(os.sep, "_"))) for p in inputs]
    for _p, q in pairs:
        if os.path.exists(q):
            os.remove(q)
    listing = os.path.join(work, "list.txt")
    with open(listing, "w", encoding="utf-8", newline="\n") as f:
        f.writelines(f"{p}\t{q}\n" for p, q in pairs)

    exe = os.path.join(work, "jsonc_check.exe")
    command = [args.cc, "-O1", "-Wall", "-Wextra", "-I" + os.path.join(args.prefix, "include"),
               os.path.join(ROOT, "tools", "native", "jsonc_check.c"),
               os.path.join(args.prefix, "lib", "libjson-c.a"), "-lm", "-o", exe]
    if args.sanitize:
        command[1:1] = ["-fsanitize=address,undefined", "-g"]
    subprocess.run(command, check=True)
    run = subprocess.run([exe, listing], capture_output=True, text=True)
    print(run.stdout.strip())
    if run.returncode:
        sys.exit(f"jsonc_check: the reader gave {run.returncode}:\n{run.stderr[-2000:]}")

    diff, counts = 0, [0, 0]
    for p, q in pairs:
        with open(p, encoding="utf-8") as f:
            a = json.load(f)
        with open(q, encoding="utf-8") as f:
            b = json.load(f)
        count_strings(a, counts)
        if a != b:
            diff += 1
            print(f"jsonc_check: not equal: {os.path.relpath(p, src)}")
    print(f"jsonc_check: {args.version}: {len(pairs)} files, {diff} not equal, {counts[0]} strings, "
          f"{counts[1]} with a character above U+007F")
    sys.exit(1 if diff else 0)


if __name__ == "__main__":
    main()

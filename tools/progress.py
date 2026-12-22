#!/usr/bin/env python3
"""Count the matched functions in a built image.

    python3 tools/progress.py [--version us|jp] [--format text|yaml]

Run it after `make` prints OK. It reads two kinds of file from build/<version>/:

- the linked ELF: every function symbol in .text, with its size. splat
  writes the size of each asm function (the `endlabel` macro).
- the objects built from C (build/<version>/src/**/*.o): the functions in
  them are matched, because `make` checks the whole image against its SHA-1.

A symbol of size 0 is a label, not a function, and it is not counted.
A function in HANDWRITTEN is assembly source in the original game. It can
not match as C, so it is counted apart (`functions_asm`, `bytes_asm`) and
not in `functions`.
If splat splits a place of the PsyQ library wrongly, SPLIT_FIXES lists it, and
the tool stops when a listed place is not as the list says. It lists none now.

The output has counts, sizes and the source commit, and no game data. The
wiki status page reads the YAML form (`_data/status.yml` on the wiki branch).
"""
import argparse
import datetime
import os
import struct
import subprocess
import sys

# Images, by version. `sdk` is the PsyQ library range: it is counted apart
# from the game code (docs/toolchain.md, section 1). The JP range starts at
# the JP twin of the first US SDK function. It ends at the first JP twin of
# the seven US functions after the SDK. The JP exe has three of them before
# the twin of US 0x80051090 (JP matching round 1, function pairing).
SDK = {
    "us": (0x8001E2E0, 0x80051090),  # US disc
    "jp": (0x8001C4B8, 0x8004F598),  # JP disc
}
EXE = {"us": "SLUS_007.34", "jp": "SLPS_015.14"}
# Functions that were written in assembly, by image and address. They use
# `add` and `addi` forms and the `$at` register, which GCC does not write
# (docs/toolchain.md, section 6). The JP addresses are the twins.
HANDWRITTEN = {
    "us": {"JOB/DM.X": (0x800A91AC, 0x800A91DC)},  # US disc
    "jp": {"JOB/DM.X": (0x800A730C, 0x800A733C)},  # JP disc
}
# Places in the PsyQ library where the function symbols of splat are wrong, by
# version. Each row has the function symbols that splat writes there, and the
# functions that are really there, as (address, size) pairs. The lists are
# empty: the symbol files correct each place that was wrong (docs/sdk.md).
# When a config change corrects a place, the tool stops: remove the row then.
SPLIT_FIXES = {
    "us": [],
    "jp": [],
}
JOBS = ("CM", "DM", "O1", "SM", "TM", "VM", "VS")


def images(version):
    """The boot exe, then the JOB overlays (docs/overlays.md)."""
    exe = EXE[version]
    return [
        {
            "name": exe,
            "elf": f"build/{version}/{exe.lower()}.elf",
            "src": f"build/{version}/src",
            "sdk": SDK[version],
            "asm": HANDWRITTEN[version].get(exe, ()),
            "fixes": SPLIT_FIXES[version],
            # C for the overlays is under src/job/ and counts for them.
            "skip": ("job",),
        },
    ] + [
        # The overlays have no SDK range. JOB/DM.X holds PsyQ LIBPRESS code
        # (docs/sdk.md), and it is counted as game code.
        {
            "name": f"JOB/{job}.X",
            "elf": f"build/{version}/job_{job.lower()}.elf",
            "src": f"build/{version}/src/job/{job.lower()}",
            "sdk": None,
            "asm": HANDWRITTEN[version].get(f"JOB/{job}.X", ()),
        }
        for job in JOBS
    ]


IMAGES = {version: images(version) for version in EXE}

STT_FUNC = 2
SHT_SYMTAB = 2


def elf_functions(path):
    """Return {name: (address, size)} for the defined function symbols."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        raise ValueError(f"{path}: not a 32-bit little-endian ELF")
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", data, 0x2E)
    sections = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize)
                for i in range(shnum)]
    funcs = {}
    for sec in sections:
        if sec[1] != SHT_SYMTAB:
            continue
        strtab = sections[sec[6]]
        for off in range(sec[4], sec[4] + sec[5], 16):
            name_off, value, size, info, _other, shndx = struct.unpack_from(
                "<IIIBBH", data, off)
            if info & 0xF != STT_FUNC or shndx == 0:
                continue
            start = strtab[4] + name_off
            name = data[start:data.index(b"\0", start)].decode()
            funcs[name] = (value, size)
    return funcs


def c_functions(src_dir, skip=()):
    """Return the names of the functions defined in the objects built from C.

    Folders named in skip, directly under src_dir, belong to other images."""
    names = set()
    for root, dirs, files in os.walk(src_dir):
        if root == src_dir:
            dirs[:] = [d for d in dirs if d not in skip]
        for file in files:
            if file.endswith(".o"):
                names.update(elf_functions(os.path.join(root, file)))
    return names


def fix_split(funcs, fixes, matched, elf):
    """Return funcs with the wrong splits of SPLIT_FIXES corrected.

    Raise ValueError when a row does not agree with the symbols in the ELF."""
    funcs = dict(funcs)
    for symbols, real in fixes:
        spans = symbols + real
        lo = min(addr for addr, _size in spans)
        hi = max(addr + size for addr, size in spans)
        found = {name: (addr, size) for name, (addr, size) in funcs.items()
                 if size and addr < hi and lo < addr + size}
        if sorted(found.values()) != sorted(symbols):
            def show(pairs):
                return ", ".join(f"0x{a:08X} size 0x{s:X}" for a, s in sorted(pairs)) or "none"
            raise ValueError(
                f"SPLIT_FIXES is not correct for {elf} at 0x{lo:08X}-0x{hi:08X}. "
                f"Function symbols in the list: {show(symbols)}. "
                f"Function symbols in the ELF: {show(found.values())}. "
                f"Correct the row, or remove it if the split is correct now.")
        built = sorted(found.keys() & matched)
        if built:
            raise ValueError(f"{built} is in SPLIT_FIXES and is built from C")
        for name in found:
            del funcs[name]
        for addr, size in real:
            funcs[f"SPLIT_FIXES 0x{addr:08X}"] = (addr, size)
    return funcs


def count(image):
    funcs = elf_functions(image["elf"])
    matched = (c_functions(image["src"], image.get("skip", ()))
               if os.path.isdir(image["src"]) else set())
    unknown = matched - funcs.keys()
    if unknown:
        raise ValueError(f"C functions not in {image['elf']}: {sorted(unknown)}")
    funcs = fix_split(funcs, image.get("fixes", ()), matched, image["elf"])
    lo, hi = image["sdk"] or (0, 0)
    parts = {"game": [0, 0, 0, 0, 0, 0]}
    if image["sdk"]:
        parts["sdk"] = [0, 0, 0, 0, 0, 0]
    for name, (addr, size) in funcs.items():
        if size == 0:
            continue  # a label that splat made a function symbol
        part = parts["sdk" if lo <= addr < hi else "game"]
        if addr in image["asm"]:
            if name in matched:
                raise ValueError(f"{name} is in HANDWRITTEN and is built from C")
            part[4] += 1
            part[5] += size
            continue
        part[0] += 1
        part[2] += size
        if name in matched:
            part[1] += 1
            part[3] += size
    return {
        key: {"functions": f, "functions_matched": fm, "bytes": b, "bytes_matched": bm,
              "functions_asm": fa, "bytes_asm": ba}
        for key, (f, fm, b, bm, fa, ba) in parts.items()
    }


def git_commit():
    try:
        return subprocess.run(["git", "rev-parse", "--short=12", "HEAD"], check=True,
                              capture_output=True, text=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return "unknown"


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--version", default="us", choices=sorted(IMAGES))
    parser.add_argument("--format", default="text", choices=["text", "yaml"])
    args = parser.parse_args()

    results = []
    for image in IMAGES[args.version]:
        if not os.path.isfile(image["elf"]):
            print(f"progress: {image['elf']} is missing. Run `make` first.", file=sys.stderr)
            return 1
        results.append((image["name"], count(image)))

    if args.format == "text":
        for name, parts in results:
            for key, p in parts.items():
                asm = (f", and {p['functions_asm']} hand-written asm functions "
                       f"({p['bytes_asm']} bytes)" if p["functions_asm"] else "")
                print(f"{name} {key}: {p['functions_matched']}/{p['functions']} functions, "
                      f"{p['bytes_matched']}/{p['bytes']} bytes{asm}")
        return 0

    sys.stdout.reconfigure(newline="\n")  # LF on Windows too: the wiki stores LF
    print("# Written by tools/progress.py on the main branch. Do not edit by hand.")
    print(f"updated: {datetime.date.today().isoformat()}")
    print(f"commit: {git_commit()}")
    print(f"version: {args.version}")
    print("images:")
    for name, parts in results:
        print(f"  - name: {name}")
        for key, p in parts.items():
            print(f"    {key}:")
            for field, value in p.items():
                print(f"      {field}: {value}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

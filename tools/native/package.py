#!/usr/bin/env python3
"""Make the .zip file of the native program for Windows, and check it.

    bash tools/native-tests.sh
    python tools/native/package.py
    python tools/native/package.py --disc "inputs/discs/Dragon Seeds (USA).cue"

It takes build/native/ci/dragon-seeds.exe, removes the debug information from a copy, and writes
build/package/dragon-seeds-windows-x64-COMMIT.zip. It publishes nothing. It needs the pinned tools
(sh tools/setup.sh native), for llvm-strip and the license texts.

It stops with no .zip file if a check fails:
  - The program must use only the DLLs of Windows, so a player installs nothing.
  - The program must not hold a path of this computer.
  - The program must start with no other tool in PATH, from a new folder with only its own files.
  - The .zip file must have only the files of FILES below.
  - With --disc, no part of BLOCK bytes of the disc is in the program (hard rule 1 of CLAUDE.md).
    Two things are not game data, so the check ignores them: numbers with one step between them,
    and the reverbs of the sound chip.
    CI has no disc, so it cannot do this check.
"""
import argparse
import os
import re
import struct
import subprocess
import sys
import tempfile
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PROGRAM = "dragon-seeds.exe"
FILES = (PROGRAM, "README.txt", "LICENSE.txt", "NOTICE.txt", "THIRD-PARTY.txt")

# The DLLs that each Windows 10 has. "api-ms-win-crt-" is the C library of Windows.
WINDOWS_DLLS = set("""
    advapi32 gdi32 imm32 kernel32 ole32 oleaut32 setupapi shell32 user32 version winmm
""".split())
CRT = "api-ms-win-crt-"

BLOCK = 32          # bytes in one part of the disc
MOST_COMMON = 8     # a part with fewer different bytes is a simple pattern, and not a proof


class PackageError(Exception):
    """A check failed. There is no .zip file then."""


def imports(data):
    """The names of the DLLs that a 64-bit PE program loads."""
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[:2] != b"MZ" or data[pe:pe + 4] != b"PE\0\0":
        raise PackageError("the program is not a Windows program")
    sections, optional_size = struct.unpack_from("<H12xH", data, pe + 6)
    optional = pe + 24
    if struct.unpack_from("<H", data, optional)[0] != 0x20B:
        raise PackageError("the program is not a 64-bit program")
    table = [struct.unpack_from("<8xIIII", data, optional + optional_size + 40 * i) for i in range(sections)]

    def place(address):
        for size, start, raw_size, raw in table:
            if start <= address < start + max(size, raw_size):
                return address - start + raw
        raise PackageError(f"the address 0x{address:X} is in no section")

    def text(address):
        at = place(address)
        return data[at:data.index(b"\0", at)].decode("ascii")

    names = []
    # Entry 1 is the import table, and entry 13 is the table of the DLLs that load later.
    for entry, size, name_at in ((1, 20, 12), (13, 32, 4)):
        address = struct.unpack_from("<I", data, optional + 112 + 8 * entry)[0]
        while address:
            name = struct.unpack_from("<I", data, place(address) + name_at)[0]
            if name == 0:
                break
            names.append(text(name))
            address += size
    return names


def check_dlls(data):
    names = imports(data)
    if not names:
        raise PackageError("the program loads no DLL. The check cannot be correct")
    for name in names:
        lower = name.lower()
        if not lower.startswith(CRT) and lower.rsplit(".", 1)[0] not in WINDOWS_DLLS:
            raise PackageError(f"the program needs {name}, which is not a DLL of Windows")
    return len(names)


def check_paths(data, folders):
    """No path of the computer that built the program."""
    lower = data.lower()
    for folder in folders:
        for form in (folder.replace("\\", "/"), folder.replace("/", "\\")):
            if form.lower().encode("utf-8") in lower:
                raise PackageError("the program holds a path of this computer")


def is_sequence(part):
    """True for numbers with one step between them, for example 1, 2, 3 or the alphabet."""
    for letter in "BHI":
        values = [value[0] for value in struct.iter_unpack("<" + letter, part)]
        if len({b - a for a, b in zip(values, values[1:])}) == 1:
            return True
    return False


def reverb_table():
    """The registers of each reverb in our LIBSND, as bytes. They are public facts about the sound chip
    (psx-spx), and the library on the disc has the same numbers."""
    source = read(os.path.join(ROOT, "native", "platform", "libsnd.c"))
    table = source[source.index("sReverbs[REVERB_COUNT] = {"):]
    table = table[:table.index("\n};")]
    rows = [[int(word, 16) for word in re.findall(r"0x([0-9A-F]{4})\b", row)] for row in table.split("/* ")[1:]]
    rows = [row[-32:] for row in rows]
    if len(rows) != 10 or any(len(row) != 32 for row in rows):
        raise PackageError("the table of the reverbs in libsnd.c has another form. Correct reverb_table()")
    return [struct.pack("<32H", *row) for row in rows]


def find_parts(data, files):
    """The parts of BLOCK bytes of FILES, pairs of a name and bytes, that are in DATA."""
    for row in reverb_table():
        data = data.replace(row, bytes(len(row)))
    parts = {data[i:i + BLOCK] for i in range(len(data) - BLOCK + 1)}
    found = []
    for name, content in files:
        for at in range(0, len(content) - BLOCK + 1, BLOCK):
            part = content[at:at + BLOCK]
            if part in parts and len(set(part)) >= MOST_COMMON and not is_sequence(part):
                found.append(f"{name} at 0x{at:X}")
    return found


def check_disc(data, cue):
    """No part of the game files of this disc is in the program. The result is the number of files."""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import disc

    image = disc.Disc(cue)
    found = find_parts(data, ((name, image.file(name)) for name in sorted(image.files)))
    if found:
        raise PackageError(f"{len(found)} parts of the disc are in the program. The first: {', '.join(found[:12])}")
    return len(image.files)


def run(*command, **options):
    done = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, **options)
    if done.returncode != 0:
        raise PackageError(f"{os.path.basename(command[0])} gave the exit code {done.returncode}: "
                           f"{done.stderr.decode('utf-8', 'replace').strip()[-500:]}")
    return done.stdout.decode("utf-8", "replace").strip()


def read(path):
    with open(path, encoding="utf-8") as file:
        return file.read()


def third_party(tools):
    """The licenses of the code that is linked into the program."""
    runtime = os.path.join(tools, "llvm-mingw", "x86_64-w64-mingw32", "share", "mingw32")
    parts = (
        ("json-c", "https://github.com/json-c/json-c", os.path.join(tools, "json-c", "COPYING")),
        ("SDL3", "https://www.libsdl.org", os.path.join(tools, "sdl3", "share", "licenses", "SDL3", "LICENSE.txt")),
        ("The runtime of mingw-w64", "https://www.mingw-w64.org",
         os.path.join(runtime, "COPYING.MinGW-w64-runtime.txt")),
        ("winpthreads of mingw-w64", "https://www.mingw-w64.org", os.path.join(runtime, "COPYING.winpthreads.txt")),
        ("compiler-rt of LLVM", "https://llvm.org", os.path.join(tools, "llvm-mingw", "LICENSE.TXT")),
    )
    out = "The program holds code of these projects. Each one has its own license, which follows.\n"
    for name, address, path in parts:
        out += f"\n{'=' * 78}\n{name}\n{address}\n{'=' * 78}\n\n{read(path).strip()}\n"
    return out


def write_zip(folder, name, target, when):
    """Write the .zip file, then read it again and compare."""
    new = target + ".new"
    with zipfile.ZipFile(new, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
        for file in FILES:
            info = zipfile.ZipInfo(f"{name}/{file}", when)
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o644 << 16
            with open(os.path.join(folder, file), "rb") as source:
                archive.writestr(info, source.read())
    with zipfile.ZipFile(new) as archive:
        bad = archive.testzip()
        if bad is not None or sorted(archive.namelist()) != sorted(f"{name}/{file}" for file in FILES):
            raise PackageError("the .zip file does not have the correct files")
    os.replace(new, target)


def package(args):
    tools = args.tools
    git = ("git", "-C", ROOT)
    commit = run(*git, "rev-parse", "--short=12", "HEAD")
    if run(*git, "status", "--porcelain", "--untracked-files=no"):
        commit += "-changed"
    stamp = run(*git, "log", "-1", "--format=%cd", "--date=format:%Y-%m-%d-%H-%M-%S")
    when = tuple(map(int, stamp.split("-")))
    name = f"dragon-seeds-windows-x64-{commit}"

    os.makedirs(args.out, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="dragon-seeds-") as folder:
        program = os.path.join(folder, PROGRAM)
        run(os.path.join(tools, "llvm-mingw", "bin", "llvm-strip.exe"), "--strip-all", "-o", program, args.program)
        with open(program, "rb") as file:
            data = file.read()
        texts = {
            "README.txt": read(os.path.join(ROOT, "native", "package-readme.txt"))
            .replace("@commit@", commit).replace("@date@", stamp[:10]),
            "LICENSE.txt": read(os.path.join(ROOT, "LICENSE")),
            "NOTICE.txt": read(os.path.join(ROOT, "NOTICE")),
            "THIRD-PARTY.txt": third_party(tools),
        }
        for file, text in texts.items():
            with open(os.path.join(folder, file), "w", encoding="utf-8", newline="\r\n") as target:
                target.write(text)

        print(f"package: {check_dlls(data)} DLLs, and all are from Windows")
        check_paths(data, [ROOT, os.path.expanduser("~"), tools])
        print("package: no path of this computer")
        system = os.environ["SystemRoot"]
        run(program, "--help", cwd=folder, env={"SystemRoot": system, "PATH": os.path.join(system, "System32")})
        print("package: the program starts with only its own files")
        for cue in args.disc:
            print(f"package: no part of the {check_disc(data, cue)} files of {os.path.basename(cue)}")

        target = os.path.join(args.out, name + ".zip")
        write_zip(folder, name, target, when)
    print(f"package: {target} ({os.path.getsize(target)} bytes)")


def main():
    tools = os.environ.get("DS_TOOLS") or os.path.join(os.path.expanduser("~"), ".local", "share", "dragonseeds", "tools")
    parser = argparse.ArgumentParser(description="Make the .zip file of the native program for Windows, and check it.")
    parser.add_argument("--program", default=os.path.join(ROOT, "build", "native", "ci", PROGRAM))
    parser.add_argument("--out", default=os.path.join(ROOT, "build", "package"), help="the folder of the .zip file")
    parser.add_argument("--tools", default=tools, help="the folder of tools/setup.sh")
    parser.add_argument("--disc", action="append", default=[], metavar="CUE", help="also compare the program with this disc")
    args = parser.parse_args()
    if os.name != "nt":
        raise SystemExit("package: run this script on Windows")
    try:
        package(args)
    except PackageError as error:
        raise SystemExit(f"package: FAILED. {error}. There is no new .zip file.")


if __name__ == "__main__":
    main()

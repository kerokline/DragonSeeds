#!/usr/bin/env python3
"""Write the rename headers and the file lists of the native build.

    python3 tools/native/names.py --version us --cc gcc --prefix us_ --out build/native/names-us

All overlays of the game load at one address, so two overlays can use one name
for two different things. A native program has all overlays in it. So each name
that an overlay defines gets a prefix there: Card_Draw of JOB/SM.X becomes
sm_Card_Draw. The game C does not change. The native build gives one header to
each C file of an image with the compiler option -include.

For each image the tool writes names_<image>.h:

- It includes psyq_api.h, which renames the functions of the PsyQ library.
- It has one #define for each function and object that the image defines.
- It has one #define for each name with the mark IN_IMAGE(<other image>)
  (include/disc_types.h). The exe uses this mark for the things of an overlay.

A name of the exe has no prefix of its own. --prefix gives one more prefix to
all names, also to those of the exe. The native program has the game of the two
discs, so its build gives us_ and jp_ (native/CMakeLists.txt).

The tool also writes files.cmake, the C files of each image from the splat
configs, and functions.txt, the image and the name of each game function
(nativedata.py makes tables of them). The names come from the C files, through the preprocessor. So the tool
needs no disc and no PS1 build. It does not write a file that has no change.

It leaves out the C files of LIBPRESS in JOB/DM.X (docs/sdk.md). They are code
of the PsyQ library, and the platform layer replaces the library.
"""
import argparse
import concurrent.futures
import os
import re
import shlex
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import spike  # noqa: E402

ROOT = spike.ROOT
# LIBPRESS and VLC. The name of a C file is the US address, on the two discs.
LIBPRESS = (0x800A8B1C, 0x800A954C)
ROW = re.compile(r"^\s*- \[\s*0x[0-9A-Fa-f]+,\s*(c|\.data|\.rodata|\.bss),\s*([\w./]+)\s*\]", re.M)
BSS_ROW = re.compile(r"^\s*- \{[^}]*type:\s*(\.bss|c|\.data|\.rodata),[^}]*name:\s*([\w./]+)\s*\}", re.M)


class Error(Exception):
    pass


def files_of(version, job):
    """The C files of one image, and the C files of LIBPRESS."""
    path = (f"config/{spike.EXE[version]}.yaml" if job == "exe"
            else f"config/job/{job}.{version}.yaml")
    with open(os.path.join(ROOT, path), encoding="utf-8") as f:
        text = re.sub(r"#.*", "", f.read())
    src = re.search(r"^\s*src_path:\s*(\S+)", text, re.M).group(1)
    names = {m.group(2) for m in list(ROW.finditer(text)) + list(BSS_ROW.finditer(text))}
    game, library = [], []
    for name in sorted(names):
        file = f"{src}/{name}.c"
        if not os.path.isfile(os.path.join(ROOT, file)):
            raise Error(f"{path} names the C file {file}, and it is not there.")
        base = name.rsplit("/", 1)[-1]
        in_library = (job == "dm" and re.fullmatch(r"[0-9A-F]{8}", base)
                      and LIBPRESS[0] <= int(base, 16) < LIBPRESS[1])
        (library if in_library else game).append(file)
    return path, game, library


def statements(text):
    """The statements at file scope. A body in braces becomes `{}`."""
    text = re.sub(r"^\s*#.*$", "", text, flags=re.M)
    text = re.sub(r'"(?:\\.|[^"\\])*"' + r"|'(?:\\.|[^'\\])*'",
                  lambda m: m.group() if re.fullmatch(r'"\w*"', m.group()) else "0", text)
    out, depth, parens = [], 0, 0
    for token in re.findall(r"[{}();]|[^{}();]+", text):
        if token == "{":
            if depth == 0:
                out.append("{}")
            depth += 1
        elif token == "}":
            depth -= 1
            if depth == 0 and re.search(r"\)\s*\{\}$", "".join(out)) and "=" not in "".join(out):
                yield "".join(out)      # a function definition
                out = []
        elif depth:
            continue
        elif token == ";" and parens == 0:
            yield "".join(out)
            out = []
        else:
            parens += (token == "(") - (token == ")")
            out.append(token)


def without_marks(text):
    """Remove __attribute__((...)) and gendata_image("..."). Return the image too."""
    image = None
    while True:
        m = re.search(r"\b(__attribute__|gendata_image)\s*\(", text)
        if not m:
            return text, image
        i, depth = m.end(), 1
        while depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        if m.group(1) == "gendata_image":
            image = re.search(r'"(\w+)"', text[m.start():i]).group(1)
        text = text[:m.start()] + " " + text[i:]


def declared(text):
    """The names of the declarators of one statement, and if each is a function."""
    text = re.sub(r"\{\}", " ", text)
    parts, depth, start = [], 0, 0
    for i, c in enumerate(text):
        depth += (c in "([") - (c in ")]")
        if c == "," and depth == 0:
            parts.append(text[start:i])
            start = i + 1
    parts.append(text[start:])
    for part in parts:
        part = part.split("=")[0]
        inner = re.match(r"[^()]*\(\s*\*[\s*]*(?:(?:const|volatile)\s+)*(\w+)", part)   # void (*f[2])(void)
        if inner:
            yield inner.group(1), False
            continue
        plain = re.search(r"(\w+)\s*(\(|\[|$)", part.strip())
        if plain:
            yield plain.group(1), plain.group(2) == "("


def scan(job):
    """The names that one C file defines, its functions, and its names with IN_IMAGE."""
    cc, version, path = job
    cmd = cc + ["-E", "-P", "-std=gnu89", "-DGENDATA_SCAN", f"-DVERSION_{version.upper()}", "-Iinclude", path]
    p = subprocess.run(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if p.returncode:
        raise Error(f"The preprocessor cannot read {path}:\n{p.stderr.decode('utf-8', 'replace')}")
    defined, functions, foreign = set(), set(), {}
    for text in statements(p.stdout.decode("utf-8", "replace")):
        text, image = without_marks(text)
        text = text.strip()
        if not text or text.startswith("typedef"):
            continue
        if image:
            foreign.update((name, image) for name, _function in declared(text))
            continue
        words = re.findall(r"\w+", text)
        if words[0] in ("extern", "static") or "static" in words[:3]:
            continue
        if re.fullmatch(r"(?:struct|union|enum)\s*\w*\s*(?:\{\})?", text):
            continue
        body = text.endswith("{}") and re.search(r"\)\s*\{\}$", text)
        for name, function in declared(text):
            if body or not function:
                defined.add(name)
            if body and function:
                functions.add(name)
    return path, defined, functions, foreign


def write(path, text):
    try:
        with open(path, encoding="utf-8") as f:
            if f.read() == text:
                return
    except FileNotFoundError:
        pass
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def main():
    parser = argparse.ArgumentParser(
        description="Write the rename headers and the file lists of the native build.",
        epilog="CMake runs this tool (native/CMakeLists.txt). It needs no disc.")
    parser.add_argument("--version", choices=("us", "jp"), default="us", help="the disc: us (default) or jp")
    parser.add_argument("--cc", default="cc", help="the C compiler, for its preprocessor (default: cc)")
    parser.add_argument("--prefix", default="", help="one more prefix for all names (default: none)")
    parser.add_argument("--out", required=True, help="the output folder, in build/")
    args = parser.parse_args()
    if not re.fullmatch(r"(?:[A-Za-z_]\w*)?", args.prefix):
        parser.error("the prefix must be a C identifier")
    out = os.path.abspath(args.out)
    if out.startswith(ROOT + os.sep) and not out.startswith(os.path.join(ROOT, "build") + os.sep):
        parser.error("the output folder must be in build/ or outside the repo")
    os.makedirs(out, exist_ok=True)

    cc = [args.cc] if os.path.exists(args.cc) else shlex.split(args.cc)
    images = {job: files_of(args.version, job) for job in ("exe",) + spike.JOBS}
    jobs = [(cc, args.version, f) for _p, files, _l in images.values() for f in files]
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 2) as pool:
        found = {path: (names, foreign, functions) for path, names, functions, foreign in pool.map(scan, jobs)}

    names = {}
    for job, (_path, files, _library) in images.items():
        prefix = args.prefix + ("" if job == "exe" else job + "_")
        names[job] = {name: prefix + name for f in files for name in found[f][0]}
    lists = [f"# tools/native/names.py wrote this file: the C files of the {args.version.upper()} disc.\n"]
    lists.append("set(GAME_IMAGES " + " ".join(images) + ")\n")
    lists.append("set(GAME_CONFIGS\n" + "".join(f"  {p}\n" for p, _f, _l in images.values()) + ")\n")
    for job, (_path, files, library) in images.items():
        both = dict(names["exe"]) if args.prefix else {}
        both.update(names[job])
        for f in files:
            for name, image in found[f][1].items():
                if name not in names[image]:
                    raise Error(f"{f}: {name} has the mark IN_IMAGE({image}), and no C file of {image} defines it.")
                both[name] = names[image][name]
        head = (f"/* tools/native/names.py wrote this file. It is for the C files of the image {job}\n"
                f" * ({args.version.upper()} disc). Do not change it. */\n")
        body = "".join(f"#define {a} {b}\n" for a, b in sorted(both.items()) if a != b)
        write(os.path.join(out, f"names_{job}.h"),
              f"{head}#ifndef NAMES_H\n#define NAMES_H\n#include \"psyq_api.h\"\n{body}#endif\n")
        lists.append(f"set(GAME_FILES_{job}\n" + "".join(f"  {f}\n" for f in files) + ")\n")
        note = f", and {len(library)} files of LIBPRESS left out" if library else ""
        print(f"{job}: {len(files)} C files{note}, {len(names[job])} names")
    write(os.path.join(out, "files.cmake"), "".join(lists))
    write(os.path.join(out, "functions.txt"), "".join(
        f"{job} {name}\n" for job, (_path, files, _library) in images.items()
        for name in sorted(name for f in files for name in found[f][2])))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Error as e:
        print(f"names.py: {e}", file=sys.stderr)
        sys.exit(1)

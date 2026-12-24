#!/usr/bin/env python3
"""Make and check the game data of the native program (docs/native-data.md).

    python3 tools/native/nativedata.py json   --version us [--out FOLDER]
    python3 tools/native/nativedata.py check  --version us --program PROGRAM
    python3 tools/native/nativedata.py tables --version us --cpp "gcc -E" --functions FILE --out FOLDER

json    writes the data files, JSON, from your disc. Run `make extract` first.
        The default folder is build/<version>/native/data. Give this folder to
        the program with --data.
check   tests the loader of the program. The program loads the data files, and
        writes each object from its memory. This tool compares the two, and
        prints one line for each file and a total.
tables  writes the loader tables, C files with no value from the disc. CMake
        runs it (native/CMakeLists.txt). It needs no disc. It also writes a
        table for each BSS file, and one for the functions of each image, from
        the file functions.txt of names.py. --state uses them (state_file.h).

The splat configs of the disc select the data files of the C, as in names.py.
gendata.py does the work for each file. The data files are game data: keep them
in build/. The tool needs Python 3.8 and a C preprocessor (--cpp).
"""
import argparse
import concurrent.futures
import glob
import json
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gendata  # noqa: E402
import names  # noqa: E402
import textcodec  # noqa: E402

ROOT, Error = gendata.ROOT, gendata.Error


def data_files(version):
    """{image: [data file]}: each C file with disc data that the configs name."""
    return {image: [f for f in names.files_of(version, image)[1] if os.path.basename(f).startswith("data")]
            for image in gendata.IMAGES}


def bss_files(version):
    """The BSS files of the exe. They have no data file, only a table."""
    return [f for f in names.files_of(version, "exe")[1] if os.path.basename(f).startswith("bss")]


def stem(path):
    """The name of the data file with no ending: src/job/o1/data.c gives job_o1_data."""
    return re.sub(r"\W", "_", path[4:-2])


def write(path, text):
    """Write a file of the build if it has a change, so that CMake compiles less."""
    try:
        with open(path, encoding="utf-8") as f:
            if f.read() == text:
                return
    except FileNotFoundError:
        pass
    gendata.write_file(path, text)


def remove_other(folder, ending, keep):
    """Remove the files of an older run that no C file gives now."""
    for path in glob.glob(os.path.join(glob.escape(folder), "*" + ending)):
        if os.path.basename(path) not in keep:
            os.remove(path)


def run_all(function, jobs):
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 2) as pool:
        return list(pool.map(lambda job: function(*job), jobs))


# ------------------------------------------------------------------- json

def json_file(path, version, cpp, out):
    # One process for each file: this work is slow Python and not a wait.
    p = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "native", "gendata.py"), "json", path,
                        "--version", version, "--cpp", cpp, "--out", out],
                       cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    message = p.stderr.decode("utf-8", "replace").strip()
    if p.returncode:
        raise Error(message or f"gendata.py stopped for {path}")
    return message


def make_json(version, cpp, folder):
    files = [f for group in data_files(version).values() for f in group]
    folder = os.path.abspath(folder)
    for message in run_all(json_file, [(f, version, cpp, os.path.join(folder, stem(f) + ".json")) for f in files]):
        if message:
            print(message, file=sys.stderr)
    remove_other(folder, ".json", {stem(f) + ".json" for f in files})
    print(f"nativedata: {version}: {len(files)} data files in {folder}")


# ----------------------------------------------------------------- tables

def text_map(version):
    """The code map of textcodec.py as C, for native/platform/text_codes.c."""
    codes = sorted((ord(char), code) for char, code in textcodec._ENCODE[version].items())
    lines = [f"/* tools/native/nativedata.py wrote this file from textcodec.py: the {version.upper()} code map.",
             "   Do not change it. */", '#include "text_codes.h"', "", "const TextMapRow gTextMap[] = {"]
    lines += [f"    {{ 0x{char:04X}, 0x{code:04X} }}," for char, code in codes]
    lines += ["};", "const TextNameRow gTextNames[] = {"]
    lines += [f'    {{ "{name}", 0x{code:04X} }},' for code, name in textcodec.NAMED.items()]
    lines += ["};", "const TextNameRow gTextPauses[] = {"]
    lines += [f'    {{ "{name}", 0x{number << 12:04X} }},' for number, name in textcodec.PAUSED.items()]
    lines += ["};"]
    for count, rows in (("gTextMapCount", "gTextMap"), ("gTextNameCount", "gTextNames"),
                        ("gTextPauseCount", "gTextPauses")):
        lines.append(f"const size_t {count} = sizeof {rows} / sizeof {rows}[0];")
    return "\n".join(lines) + "\n"


def table_file(path, version, cpp):
    source = gendata.Source(path, version, cpp)
    return gendata.write_table(source, gendata.Image(source, read=False))


def function_table(version, image, functions):
    """The table of all functions of one image, with their PS1 addresses."""
    path = f"config/symbol_addrs.{version}.txt" if image == "exe" else \
        f"config/job/{image}.symbol_addrs.{version}.txt"
    # The exe calls some functions of the overlays. This map has their names too.
    known = {} if image == "exe" else gendata.Image.read_map(f"config/overlay_funcs.symbol_addrs.{version}.txt")
    known.update(gendata.Image.read_map(path))
    rows = []
    for name in functions:
        m = re.fullmatch(r"func_([0-9A-F]{8})", name)
        address = known.get(name) or (int(m.group(1), 16) if m and version == "us" else None)
        if address is None:
            raise Error(f"the function {name} has no address in {path}")
        rows.append(f'    {{ "{image}", "{name}", {name}, 0x{address:08X}u }},')
    return "\n".join(
        ["/* tools/native/nativedata.py wrote this file: the functions of one image.",
         "   Do not change it. */", '#include "gendata_table.h"', ""]
        + [f"extern void {name}(void);" for name in functions]
        + ["static const DataFunction functions[] = {"] + rows
        + ["};", f"extern const DataTable gFunctionTable_{image};", f"const DataTable gFunctionTable_{image} = {{",
           f'    {gendata.FORMAT_VERSION}, "{version}", "{image}", "", "{path}", 0, 0, functions, {len(rows)}', "};"]) + "\n"


def make_tables(version, cpp, functions, folder):
    groups = data_files(version)
    files = [f for group in groups.values() for f in group]
    bss = bss_files(version)
    calls = {}
    with open(functions, encoding="utf-8") as f:
        for line in f:
            image, name = line.split()
            calls.setdefault(image, []).append(name)
    for image, group in calls.items():
        write(os.path.join(folder, f"functions_{image}.c"), function_table(version, image, group))
    both = files + bss
    for f, text in zip(both, run_all(table_file, [(os.path.join(ROOT, f), version, cpp) for f in both])):
        write(os.path.join(folder, f"table_{stem(f)}.c"), text)
    write(os.path.join(folder, "text_map.c"), text_map(version))
    idents = [f"gDataTable_{stem(f)}" for f in files]
    images = [image for image, group in groups.items() if group]
    write(os.path.join(folder, "tables.c"), "\n".join(
        ["/* tools/native/nativedata.py wrote this file: the list of the loader tables.",
         "   Do not change it. */", '#include "data_load.h"', "", f'const char gDataDisc[] = "{version}";']
        + [f"extern const DataTable {i};" for i in idents]
        + ["const DataTable *const gDataTables[] = {"] + [f"    &{i}," for i in idents]
        + ["};", f"const size_t gDataTableCount = {len(idents)};",
           "const char *const gDataImages[] = { " + ", ".join(f'"{i}"' for i in images) + " };",
           f"const size_t gDataImageCount = {len(images)};"]
        + [f"extern const DataTable gDataTable_{stem(f)};" for f in bss]
        + ["const DataTable *const gBssTables[] = {"] + [f"    &gDataTable_{stem(f)}," for f in bss]
        + ["};", f"const size_t gBssTableCount = {len(bss)};"]
        + [f"extern const DataTable gFunctionTable_{image};" for image in calls]
        + ["const DataTable *const gFunctionTables[] = {"] + [f"    &gFunctionTable_{image}," for image in calls]
        + ["};", f"const size_t gFunctionTableCount = {len(calls)};"]) + "\n")
    lists = "# tools/native/nativedata.py wrote this file: the data and BSS files of the C, and their tables.\n"
    for image, group in groups.items():
        group = group + (bss if image == "exe" else [])
        lists += f"set(GAME_DATA_FILES_{image}\n" + "".join(f"  {f}\n" for f in group) + ")\n"
        lists += f"set(GAME_TABLES_{image}\n" + "".join(f"  table_{stem(f)}.c\n" for f in group)
        lists += (f"  functions_{image}.c\n" if image in calls else "") + ")\n"
    write(os.path.join(folder, "tables.cmake"), lists)
    remove_other(folder, ".c", {f"table_{stem(f)}.c" for f in both} | {f"functions_{i}.c" for i in calls}
                 | {"text_map.c", "tables.c"})
    print(f"nativedata: {version}: {len(files)} loader tables")


# ------------------------------------------------------------------ check

class Compare:
    """Compare a data file with the file that the program wrote from its memory.

    The program gives glyph text as codes, so this side changes the input text to
    codes with textcodec.py. A reference is equal if it goes to the same object
    and the same PS1 offset: the program writes the smallest part that starts
    there, and gendata.py writes the part that has the type of the pointer."""

    def __init__(self, source):
        self.source = source
        self.counts = dict.fromkeys(("numbers", "texts", "references", "fixed", "nulls"), 0)
        self.differences = []

    def differ(self, where):
        self.differences.append(where)

    def place(self, text):
        m = re.fullmatch(r"(\w+:)?(\w+)((?:\[\d+\]|\.\w+)*)", text)
        kind = self.source.declared.get(m.group(2)) if m else None
        if kind is None:
            return None
        if kind.kind == "func":
            return m.group(1), m.group(2), 0 if not m.group(3) else None
        return m.group(1), m.group(2), gendata.offset_of(kind, m.group(3))

    def value(self, kind, a, b, where):
        if kind.is_text():
            self.counts["texts"] += 1
            codes = textcodec.encode(a, self.source.version, signed=kind.elem.signed, count=kind.count)
            if codes != b:
                self.differ(where)
        elif kind.kind == "array":
            if not isinstance(b, list) or len(a) != kind.count or len(b) != kind.count:
                return self.differ(where)
            for i in range(kind.count):
                self.value(kind.elem, a[i], b[i], f"{where}[{i}]")
        elif kind.kind == "struct":
            members = {n for n, _t in kind.fields}
            if not isinstance(b, dict) or set(a) != members or set(b) != members:
                return self.differ(where)
            for name, field in kind.fields:
                self.value(field, a[name], b[name], f"{where}.{name}")
        elif kind.kind == "ptr":
            self.counts["nulls" if a is None else "fixed" if kind.fixed else "references"] += 1
            if a is None or b is None or kind.fixed:
                same = a == b
            else:
                here, there = self.place(a), self.place(b)
                same = here is not None and here[2] is not None and here == there
            if not same:
                self.differ(where)
        else:
            self.counts["numbers"] += 1
            if type(a) is not type(b):
                self.differ(where)
            elif kind.kind == "float":
                if struct.pack("<f", a) != struct.pack("<f", b):
                    self.differ(where)
            elif a != b:
                self.differ(where)


def read_json(path):
    try:
        with open(path, encoding="utf-8") as f:
            return json.load(f, object_pairs_hook=gendata.unique)
    except (OSError, ValueError, Error) as e:
        raise Error(f"{path}: {e}") from e


def compare_file(path, version, cpp, before, after):
    source = gendata.Source(os.path.join(ROOT, path), version, cpp)
    a, b = read_json(before), read_json(after)
    result = Compare(source)
    for key in ("format", "format_version", "disc", "image", "image_sha1", "source"):
        if a[key] != b[key]:
            result.differ(key)
    for name in sorted(set(a["objects"]) ^ set(b["objects"]) | set(source.defined) ^ set(a["objects"])):
        result.differ(f"{name} (it is not in each file)")
    for name in source.defined:
        if name in a["objects"] and name in b["objects"]:
            x, y = a["objects"][name], b["objects"][name]
            if x["layout"] != y["layout"] or x["tag"] != y["tag"]:
                result.differ(f"{name} (layout or tag)")
            result.value(source.declared[name], x["value"], y["value"], name)
    return len(source.defined), result.counts, result.differences


def check(version, cpp, program, data, out):
    data, out = os.path.abspath(data), os.path.abspath(out)
    if not os.path.isfile(program):
        raise Error(f"the program {program} is not there. Build it first (native/CMakeLists.txt)")
    files = [f for group in data_files(version).values() for f in group]
    gendata.write_file(os.path.join(out, "README"), "Game data from the check of the loader. Do not commit it.\n")
    remove_other(out, ".json", ())
    run = subprocess.run([os.path.abspath(program), "--check-data", data, "--out", out])
    if run.returncode:
        raise Error(f"the program stopped with the exit code {run.returncode}")
    total, objects, bad = {}, 0, 0
    jobs = [(f, version, cpp, os.path.join(data, stem(f) + ".json"), os.path.join(out, stem(f) + ".json"))
            for f in files]
    for path, (count, counts, differences) in zip(files, run_all(compare_file, jobs)):
        text = ", ".join(f"{n} {name}" for name, n in counts.items() if n)
        first = f": the first is {differences[0]}" if differences else ""
        print(f"{'ok  ' if not differences else 'DIFF'} {path}: {count} objects, {text}, "
              f"{len(differences)} differences{first}")
        objects += count
        bad += len(differences)
        total = {name: total.get(name, 0) + n for name, n in counts.items()}
    print(f"nativedata: {version}: {len(files)} files, {objects} objects, "
          + ", ".join(f"{n} {name}" for name, n in total.items()) + f", {bad} differences")
    return 1 if bad else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("json", "check", "tables"))
    parser.add_argument("--version", choices=("us", "jp"), default="us", help="the disc: us (default) or jp")
    parser.add_argument("--cpp", default="cpp", help="the C preprocessor (default: cpp)")
    parser.add_argument("--out", help="the output folder, in build/")
    parser.add_argument("--data", help="check: the folder of the data files")
    parser.add_argument("--functions", help="tables: the file functions.txt of names.py")
    parser.add_argument("--program", help="check: the native program")
    args = parser.parse_args()
    if (args.command == "check") != bool(args.program) or args.data and args.command != "check":
        parser.error("check needs --program. Only check uses --program and --data")
    if args.command == "tables" and not (args.out and args.functions):
        parser.error("tables needs --functions and --out")
    base = os.path.join(ROOT, "build", args.version, "native")
    data = args.data or os.path.join(base, "data")
    try:
        if args.command == "json":
            make_json(args.version, args.cpp, args.out or data)
        elif args.command == "tables":
            make_tables(args.version, args.cpp, args.functions, args.out)
        else:
            return check(args.version, args.cpp, args.program, data, args.out or os.path.join(base, "check"))
    except (Error, names.Error, ValueError) as e:
        print(f"nativedata: {e}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())

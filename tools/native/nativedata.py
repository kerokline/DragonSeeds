#!/usr/bin/env python3
"""Make and check the game data of the native program (docs/native-data.md).

    python3 tools/native/nativedata.py json   --version us [--out FOLDER]
    python3 tools/native/nativedata.py check  --version us --program PROGRAM
    python3 tools/native/nativedata.py tables --version us --cpp "gcc -E" --functions FILE --out FOLDER

json    writes the data files, JSON, from your disc: one file for each group of
        objects, with all images in it. The group is the purpose tag of the C
        (include/disc_tags.h): text.json, stats.json... Run `make extract` first.
        The default folder is build/<version>/native/data. Give this folder to
        the program with --data.
check   tests the loader of the program. The program loads the data files, and
        writes each object from its memory. This tool compares the two, and
        prints one line for each C file and a total.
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
    """The name of the table of a data file: src/job/o1/data.c gives job_o1_data."""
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

def json_part(path, version, cpp):
    read = gendata.Reading(os.path.join(ROOT, path), version, cpp, "decoded")
    return read.part(), read.warnings()[1]


def make_json(version, cpp, folder):
    files = [f for group in data_files(version).values() for f in group]
    folder = os.path.abspath(folder)
    parts = []
    # Processes and not threads: this work is slow Python and not a wait.
    with concurrent.futures.ProcessPoolExecutor(os.cpu_count() or 2) as pool:
        jobs = [(f, pool.submit(json_part, f, version, cpp)) for f in files]
        for path, job in jobs:
            try:
                part, warnings = job.result()
            except Error as e:
                raise Error(f"{path}: {e}") from e
            parts.append(part)
            for line in warnings:
                print(line, file=sys.stderr)
    groups = gendata.group_files(version, "decoded", parts)
    for name, text in groups.items():
        gendata.write_file(os.path.join(folder, name), text)
    remove_other(folder, ".json", groups)
    count = sum(len(rows) for _image, _sha1, rows in parts)
    print(f"nativedata: {version}: {len(groups)} group files with {count} objects in {folder}")


# ----------------------------------------------------------------- tables

def text_map(version):
    """The code map of textcodec.py as C, for native/platform/text_codes.c."""
    codes = sorted((ord(char), code) for char, code in textcodec._ENCODE[version].items())
    lines = [f"/* tools/native/nativedata.py wrote this file from textcodec.py: the {version.upper()} code map.",
             "   Do not change it. */", '#include "text_codes.h"', "", "static const TextMapRow map[] = {"]
    lines += [f"    {{ 0x{char:04X}, 0x{code:04X} }}," for char, code in codes]
    lines += ["};", "static const TextNameRow names[] = {"]
    lines += [f'    {{ "{name}", 0x{code:04X} }},' for code, name in textcodec.NAMED.items()]
    lines += ["};", "static const TextNameRow pauses[] = {"]
    lines += [f'    {{ "{name}", 0x{number << 12:04X} }},' for number, name in textcodec.PAUSED.items()]
    lines += ["};", f"extern const TextMap gTextMap_{version};", f"const TextMap gTextMap_{version} = {{",
              "    " + ", ".join(f"{rows}, sizeof {rows} / sizeof {rows}[0]" for rows in ("map", "names", "pauses")),
              "};"]
    return "\n".join(lines) + "\n"


def table_file(path, version, cpp):
    source = gendata.Source(path, version, cpp)
    return gendata.write_table(source, gendata.Image(source, read=False)), set(source.defined.values())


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
        + ["};", f"extern const DataTable gFunctionTable_{version}_{image};",
           f"const DataTable gFunctionTable_{version}_{image} = {{",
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
    used = set()
    for f, (text, tags) in zip(both, run_all(table_file, [(os.path.join(ROOT, f), version, cpp) for f in both])):
        used |= tags
        write(os.path.join(folder, f"table_{stem(f)}.c"), text)
    write(os.path.join(folder, "text_map.c"), text_map(version))
    images = [image for image, group in groups.items() if group]
    tables = {"tables": [f"gDataTable_{version}_{stem(f)}" for f in files],
              "bss_tables": [f"gDataTable_{version}_{stem(f)}" for f in bss],
              "function_tables": [f"gFunctionTable_{version}_{image}" for image in calls]}
    lines = [f"/* tools/native/nativedata.py wrote this file: the game of the {version.upper()} disc.",
             "   Do not change it. */", '#include "data_load.h"', "", f"extern const TextMap gTextMap_{version};"]
    lines += [f"extern const DataTable {i};" for group in tables.values() for i in group]
    for name, group in tables.items():
        lines += [f"static const DataTable *const {name}[] = {{"] + [f"    &{i}," for i in group] + ["};"]
    lines += ["static const char *const images[] = { " + ", ".join(f'"{i}"' for i in images) + " };",
              "static const char *const groups[] = { "
              + ", ".join(f'"{tag}"' for tag in gendata.read_tags() if tag in used) + " };",
              f"const GameSet gGame_{version} = {{", f'    "{version}",',
              *(f"    {name}, sizeof {name} / sizeof {name}[0]," for name in
                ("tables", "images", "groups", "bss_tables", "function_tables")), f"    &gTextMap_{version}", "};"]
    write(os.path.join(folder, "tables.c"), "\n".join(lines) + "\n")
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


def read_folder(folder, version, mode):
    return gendata.read_groups(sorted(glob.glob(os.path.join(glob.escape(folder), "*.json"))), version, mode)


def compare_file(path, version, cpp, before, after):
    """Compare the objects of one C file. BEFORE and AFTER have all objects of its image."""
    source = gendata.Source(os.path.join(ROOT, path), version, cpp)
    result = Compare(source)
    for name, tag in source.defined.items():
        if name not in before or name not in after:
            result.differ(f"{name} (it is not in each folder)")
            continue
        (_path, *head, x), (_path, *other, y) = before[name], after[name]
        if head != other or head[0] != tag or x["layout"] != y["layout"]:
            result.differ(f"{name} (group, image or layout)")
        result.value(source.declared[name], x["value"], y["value"], name)
    return set(source.defined), result.counts, result.differences


def check(version, cpp, program, data, out):
    data, out = os.path.abspath(data), os.path.abspath(out)
    if not os.path.isfile(program):
        raise Error(f"the program {program} is not there. Build it first (native/CMakeLists.txt)")
    files = [(image, f) for image, group in data_files(version).items() for f in group]
    gendata.write_file(os.path.join(out, "README"), "Game data from the check of the loader. Do not commit it.\n")
    remove_other(out, ".json", ())
    run = subprocess.run([os.path.abspath(program), "--check-data", data, "--check-disc", version, "--out", out])
    if run.returncode:
        raise Error(f"the program stopped with the exit code {run.returncode}")
    before, after = read_folder(data, version, "decoded"), read_folder(out, version, "raw")
    total, objects, bad, left = {}, 0, 0, {(i, name) for part in (before, after) for i in part for name in part[i]}
    jobs = [(f, version, cpp, before.get(image, {}), after.get(image, {})) for image, f in files]
    for (image, path), (names_of_file, counts, differences) in zip(files, run_all(compare_file, jobs)):
        count = len(names_of_file)
        left -= {(image, name) for name in names_of_file}
        text = ", ".join(f"{n} {name}" for name, n in counts.items() if n)
        first = f": the first is {differences[0]}" if differences else ""
        print(f"{'ok  ' if not differences else 'DIFF'} {path}: {count} objects, {text}, "
              f"{len(differences)} differences{first}")
        objects += count
        bad += len(differences)
        total = {name: total.get(name, 0) + n for name, n in counts.items()}
    for image, name in sorted(left):
        print(f"DIFF {image}:{name}: no C file has this object")
        bad += 1
    print(f"nativedata: {version}: {len(files)} C files, {objects} objects, "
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

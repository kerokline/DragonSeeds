#!/usr/bin/env python3
"""Measure how far the game C is from a native x86-64 build.

    python3 tools/native/spike.py [--version us|jp] [--cc gcc|clang]

Run it in WSL or Linux, from any folder. It compiles each C file of one disc
for x86-64, and it counts what goes wrong. It does not link, and it makes no
program that runs. docs/native-spike.md explains each table.

It needs Python 3.8 and the compiler. It does not need a disc, the PS1
compilers or a build. Two parts need more:

- The type tables (declarations, casts, layouts) need clang. They read the
  syntax tree of clang, also when --cc is gcc.
- The check of the addresses needs the ELF files of `make`, build/<version>/.

If something is missing, the tool prints SKIPPED and the reason.

The tool copies src/ and include/ to the output folder first, and it compiles
the copy. The logs of the compiler quote the source, so they stay in the
output folder. The tables have only counts, file names, lines and names.
"""
import argparse
import collections
import concurrent.futures
import json
import os
import re
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
SHIM = os.path.join(HERE, "shim.h")

EXE = {"us": "slus_007.34", "jp": "slps_015.14"}
# The PsyQ library range, the same as SDK in tools/progress.py.
SDK = {
    "us": (0x8001E2E0, 0x80051090),  # US disc
    "jp": (0x8001C4B8, 0x8004F598),  # JP disc
}
JOBS = ("cm", "dm", "o1", "sm", "tm", "vm", "vs")
RAM = (0x80010000, 0x80200000)
SCRATCHPAD = (0x1F800000, 0x1F800400)
HARDWARE = (0x1F801000, 0x1F803000)
MIRROR = (0x80200000, 0x80800000)   # The PS1 shows its 2 MB of RAM four times.

# The first pass uses only the flags that each compiler needs to say yes or no.
BASE = ["-std=gnu89", "-ffreestanding", "-fno-builtin"]
WARN = ["-Wall", "-Wextra", "-Wpointer-to-int-cast", "-Wint-to-pointer-cast",
        "-Wint-conversion", "-Wincompatible-pointer-types",
        "-Wshift-count-overflow", "-Wshift-negative-value", "-Wformat",
        "-Wimplicit-int", "-Wimplicit-function-declaration", "-Wcast-align",
        "-Wstrict-prototypes", "-Wold-style-definition"]
WARN_CC = {
    "gcc": ["-Wshift-overflow=2", "-Wstrict-aliasing=2", "-Warray-bounds=2",
            "-Wmaybe-uninitialized", "-fdiagnostics-color=never"],
    "clang": ["-Wuninitialized", "-Wsometimes-uninitialized",
              "-Wconditional-uninitialized", "-Wshift-sign-overflow",
              "-ferror-limit=0", "-fno-color-diagnostics",
              "-fno-caret-diagnostics"],
}
STANDARDS = ("gnu89", "gnu99", "gnu11", "gnu17", "gnu23")
MSVC = "--target=x86_64-pc-windows-msvc"


# ---------------------------------------------------------------- the images

class Image:
    """One program file of the disc, from its splat config."""

    def __init__(self, tree, version, job):
        self.name = "exe" if job is None else job
        path = (f"config/{EXE[version]}.yaml" if job is None
                else f"config/job/{job}.{version}.yaml")
        with open(os.path.join(tree, path), encoding="utf-8") as f:
            text = f.read()
        src = re.search(r"^\s*src_path:\s*(\S+)", text, re.M).group(1)
        self.maps = re.findall(r"^\s*- (config/\S*symbol_addrs\S*)", text, re.M)
        # The code segment is the last one with a vram line.
        seg = text[text.rindex("type: code"):]
        start = int(re.search(r"^\s*start:\s*(\S+)", seg, re.M).group(1), 0)
        self.vram = int(re.search(r"^\s*vram:\s*(\S+)", seg, re.M).group(1), 0)
        rows = []
        for line in seg.splitlines():
            line = line.split("#")[0]
            m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+)(?:,\s*([.\w]+))?(?:,\s*([\w./]+))?", line)
            b = re.match(r"\s*- \{\s*start:\s*(0x[0-9A-Fa-f]+),\s*type:\s*(\w+)", line)
            if m:
                rows.append((int(m.group(1), 16), m.group(2) or "end", m.group(3)))
            elif b:
                rows.append((int(b.group(1), 16), b.group(2), None))
        rows.sort(key=lambda r: r[0])
        self.sections = []      # (address, end, kind)
        self.files = {}         # C file -> address of its function
        for row, after in zip(rows, rows[1:]):
            addr = self.vram + row[0] - start
            end = self.vram + after[0] - start
            if row[1] != "bss":
                self.sections.append((addr, end, row[1]))
            if row[1] == "c":
                self.files[f"{src}/{row[2]}.c"] = addr
        self.end = self.sections[-1][1]
        bss = re.search(r"^\s*bss_size:\s*(\S+)", seg, re.M)
        if bss:
            size = int(bss.group(1), 0)
            self.sections.append((self.end, self.end + size, "bss"))
            self.end += size

    def section(self, addr):
        for lo, hi, kind in self.sections:
            if lo <= addr < hi:
                return kind
        return None


def read_map(path):
    names = {}
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = re.match(r"\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", line)
            if m:
                names[m.group(1)] = int(m.group(2), 16)
    return names


class Disc:
    def __init__(self, tree, version):
        self.version = version
        self.images = [Image(tree, version, job) for job in (None,) + JOBS]
        self.exe = self.images[0]
        self.by_file = {f: i for i in self.images for f in i.files}
        self.names = {i.name: {} for i in self.images}
        for image in self.images:
            for path in image.maps:
                self.names[image.name].update(read_map(os.path.join(tree, path)))

    def address(self, image, name):
        """The address of a name that a file of this image uses, or None."""
        known = self.names[image.name].get(name)
        if known is not None:
            return known
        m = re.match(r"(?:func|D|jtbl)_([0-9A-F]{8})(?:_jp)?$", name)
        return int(m.group(1), 16) if m else None

    def owner(self, image, addr):
        """Which program holds the address: exe, an overlay, or fixed."""
        if addr is None:
            return "unknown"
        if self.exe.vram <= addr < self.exe.end:
            return "exe"
        if self.exe.end <= addr < RAM[1]:
            if addr >= max(i.end for i in self.images):
                return "ram"
            return image.name if image is not self.exe else "overlay"
        return "fixed"


# ------------------------------------------------------------------ the tree

def strip_asm(text):
    """Put NATIVE_ASM() in place of each asm statement. Keep the lines."""
    out, pos, count = [], 0, 0
    for m in re.finditer(r"\b(?:__asm__|asm)\s*(?:volatile\s*)?\(", text):
        if m.start() < pos:
            continue
        i, depth, quote = m.end(), 1, False
        while depth:
            c = text[i]
            if quote:
                if c == "\\":
                    i += 1
                elif c == '"':
                    quote = False
            elif c == '"':
                quote = True
            elif c in "()":
                depth += 1 if c == "(" else -1
            i += 1
        body = text[m.start():i]
        newline = "\\\n" if "\\\n" in body else "\n"
        out += [text[pos:m.start()], "NATIVE_ASM()", newline * body.count("\n")]
        pos, count = i, count + 1
    return "".join(out) + text[pos:], count


def copy_tree(source, out):
    """Copy the C twice: as it is, and with no asm statement in src/."""
    plain, noasm = os.path.join(out, "tree"), os.path.join(out, "tree-noasm")
    for path in (plain, noasm):
        if os.path.isdir(path):
            shutil.rmtree(path)
        for part in ("src", "include"):
            shutil.copytree(os.path.join(source, part), os.path.join(path, part))
    changed = {}
    for root, _dirs, files in os.walk(os.path.join(noasm, "src")):
        for name in files:
            path = os.path.join(root, name)
            with open(path, encoding="utf-8", newline="") as f:
                text = f.read()
            text, count = strip_asm(text.replace("\r\n", "\n"))
            if count:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
                changed[os.path.relpath(path, noasm).replace(os.sep, "/")] = count
    return plain, noasm, changed


def run(cmd, cwd):
    p = subprocess.run(cmd, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return p.returncode, p.stdout.decode("utf-8", "replace")


DIAG = re.compile(r"^(?P<where>[^\s:][^:]*(?::\d+)*): (?P<kind>fatal error|error|warning|Error|Warning): "
                  r"(?P<text>.*)$")


def normal(text):
    """A diagnostic with its names and numbers taken out, to count it."""
    flag = re.search(r"\[(-W[^\]]+)\]\s*$", text)
    if flag:
        return flag.group(1).split(",")[-1].replace("-Werror=", "-W")
    if re.search(r"no such instruction|invalid instruction mnemonic|too many memory references"
                 r"|unknown token in expression|junk .* after expression|bad register name"
                 r"|unexpected token in argument list|expecting mnemonic|invalid operand for instruction", text):
        return "MIPS instruction in an asm statement"
    if re.search(r"unknown register name|unknown pseudo-op|unknown directive|unknown use of instruction"
                 r"|can't open|Could not find include file", text, re.I):
        return "MIPS register name or MIPS directive in an asm statement"
    return re.sub(r"\d+", "N", re.sub(r"[‘'`][^’']*[’']", "Q", text))[:90]


class Result:
    def __init__(self):
        self.clean = self.warned = self.failed = 0
        self.bad = []
        self.kinds = {"error": collections.defaultdict(lambda: [0, set(), None]),
                      "warning": collections.defaultdict(lambda: [0, set(), None])}


def compile_all(cc, flags, files, cwd, out, label, objdir=None):
    """Compile each file. Write the full log, and return the counts."""
    def one(path):
        cmd = [cc] + flags
        if objdir:
            obj = os.path.join(objdir, path[:-2] + ".o")
            os.makedirs(os.path.dirname(obj), exist_ok=True)
            cmd += ["-c", "-o", obj]
        else:
            cmd += ["-fsyntax-only"]
        return path, run(cmd + [path], cwd)

    result = Result()
    os.makedirs(os.path.join(out, "logs"), exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 2) as pool, \
            open(os.path.join(out, "logs", label + ".log"), "w", encoding="utf-8") as log:
        for path, (code, text) in pool.map(one, files):
            log.write(f"=== {path} exit {code}\n{text}")
            seen = False
            for line in text.splitlines():
                m = DIAG.match(line)
                if not m:
                    continue
                kind = "error" if "error" in m.group("kind").lower() else "warning"
                row = result.kinds[kind][normal(m.group("text"))]
                row[0] += 1
                row[1].add(path)
                where = re.sub(r"^((?:[^:]*):\d+).*", r"\1", m.group("where"))
                if row[2] is None and where.startswith("src/"):
                    row[2] = where
                seen = True
            if code:
                result.failed += 1
                result.bad.append(path)
            elif seen:
                result.warned += 1
            else:
                result.clean += 1
    return result


# --------------------------------------------------------------- the objects

def read_elf(path):
    """Return the symbols and the relocations of a little-endian ELF file."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:4] != b"\x7fELF" or data[5] != 1:
        raise ValueError(f"{path}: not a little-endian ELF")
    wide = data[4] == 2
    if wide:
        shoff, = struct.unpack_from("<Q", data, 0x28)
        size, num = struct.unpack_from("<HH", data, 0x3A)
        head = "<IIQQQQIIQQ"
    else:
        shoff, = struct.unpack_from("<I", data, 0x20)
        size, num = struct.unpack_from("<HH", data, 0x2E)
        head = "<IIIIIIIIII"
    secs = [struct.unpack_from(head, data, shoff + i * size) for i in range(num)]
    symbols, relocs = [], []
    for sec in secs:
        if sec[1] == 2:
            strtab = secs[sec[6]][4]
            for off in range(sec[4], sec[4] + sec[5], 24 if wide else 16):
                if wide:
                    name, info, _o, shndx, value, length = struct.unpack_from("<IBBHQQ", data, off)
                else:
                    name, value, length, info, _o, shndx = struct.unpack_from("<IIIBBH", data, off)
                start = strtab + name
                symbols.append((data[start:data.index(b"\0", start)].decode(),
                                value, length, info & 15, info >> 4, shndx))
    for sec in secs:
        if wide and sec[1] == 4 and secs[sec[7]][2] & 4:    # RELA of a code section
            for off in range(sec[4], sec[4] + sec[5], 24):
                _where, info, _add = struct.unpack_from("<QQq", data, off)
                relocs.append((info >> 32, info & 0xFFFFFFFF))
    return symbols, relocs


R_PLT32 = 4


# ------------------------------------------------------- the types, by clang

TOKEN = re.compile(r"\s*(\.\.\.|\w+|[()\[\],*])")
BUILTIN = {"void", "char", "short", "int", "long", "float", "double", "signed",
           "unsigned", "_Bool", "__int128"}
SIZES = {"char": 1, "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2,
         "int": 4, "unsigned int": 4, "long": 4, "unsigned long": 4, "float": 4,
         "double": 8, "long long": 8, "unsigned long long": 8, "void": 1}


class Types:
    """The types of one file. A type is a tuple, and structs compare by fields:

    ('b', name) ('p', T) ('a', count, T) ('f', T, args or None) ('r', kind, fields)
    ('q', qualifiers, T)"""

    def __init__(self):
        self.typedefs, self.records, self.where = {}, {}, {}
        self.busy = set()

    def parse(self, text):
        # An unnamed record is named by its place in the file.
        text = re.sub(r"(?:struct|union|enum)?\s*\((?:unnamed|anonymous)[^)]*? at [^)]*?([^/)]+:\d+:\d+)\)",
                      lambda m: " at_" + re.sub(r"\W", "_", m.group(1)), text)
        self.toks = TOKEN.findall(text)
        self.i = 0
        kind = self.whole()
        if self.i != len(self.toks):
            raise ValueError(f"type not understood: {text}")
        return kind

    def peek(self):
        return self.toks[self.i] if self.i < len(self.toks) else ""

    def whole(self):
        quals, words, base = set(), [], None
        while re.match(r"\w", self.peek()):
            t = self.peek()
            self.i += 1
            if t in ("const", "volatile", "restrict"):
                quals.add(t)
            elif t in ("struct", "union"):
                base = self.record(self.peek())
                self.i += 1
            elif t == "enum":
                base = ("b", "int")
                self.i += 1
            elif t in BUILTIN:
                words.append(t)
            else:
                base = self.record(t) if t.startswith("at_") else self.named(t)
        if base is None:
            base = ("b", " ".join(words))
        if quals:
            base = ("q", tuple(sorted(quals)), base)
        return self.declarator(base)

    def named(self, name):
        if name in self.typedefs:
            text = self.typedefs[name]
            keep = self.toks, self.i
            kind = self.record(name) if text is None else self.parse(text)
            self.toks, self.i = keep
            return kind
        return self.record(name)

    def record(self, name):
        node = self.records.get(name) or self.where.get(name)
        if node is None or name in self.busy:
            return ("r", "name", name)
        self.busy.add(name)
        keep = self.toks, self.i
        fields = []
        for f in node["inner_fields"]:
            fields.append((self.parse(f[0]), f[1]))
        self.toks, self.i = keep
        self.busy.discard(name)
        return ("r", node["tagUsed"], tuple(fields))

    def declarator(self, base):
        while self.peek() == "*":
            self.i += 1
            quals = []
            while self.peek() in ("const", "volatile", "restrict"):
                quals.append(self.peek())
                self.i += 1
            base = ("p", base)
            if quals:
                base = ("q", tuple(sorted(quals)), base)
        inner = None
        if self.peek() == "(" and self.toks[self.i + 1:self.i + 2] in (["*"], ["("], ["["]):
            start = self.i + 1
            depth = 0
            while True:
                depth += {"(": 1, ")": -1}.get(self.toks[self.i], 0)
                self.i += 1
                if depth == 0:
                    break
            inner = (start, self.i - 1)
        base = self.suffix(base)
        if inner:
            keep_toks, keep_i = self.toks, self.i
            self.toks, self.i = keep_toks[inner[0]:inner[1]], 0
            base = self.declarator(base)
            self.toks, self.i = keep_toks, keep_i
        return base

    def suffix(self, base):
        if self.peek() == "[":
            self.i += 1
            count = None
            if self.peek() != "]":
                count = int(self.peek())
                self.i += 1
            self.i += 1
            return ("a", count, self.suffix(base))
        if self.peek() == "(":
            self.i += 1
            args = []
            while self.peek() != ")":
                if self.peek() == "...":
                    args.append(("b", "..."))
                    self.i += 1
                else:
                    args.append(self.whole())
                if self.peek() == ",":
                    self.i += 1
            self.i += 1
            args = None if not args else () if args == [("b", "void")] else tuple(args)
            return ("f", self.suffix(base), args)
        return base


def plain(kind):
    """The type with no const and no volatile."""
    if kind[0] == "q":
        return plain(kind[2])
    if kind[0] == "p":
        return ("p", plain(kind[1]))
    if kind[0] == "a":
        return ("a", kind[1], plain(kind[2]))
    if kind[0] == "f":
        return ("f", plain(kind[1]), None if kind[2] is None else tuple(map(plain, kind[2])))
    if kind[0] == "r" and kind[1] != "name":
        return ("r", kind[1], tuple((plain(t), w) for t, w in kind[2]))
    return kind


def layout(kind, pointer):
    """(size, alignment) with pointers of 4 or 8 bytes. An open array is 0."""
    if kind[0] == "q":
        return layout(kind[2], pointer)
    if kind[0] == "p":
        return pointer, pointer
    if kind[0] == "b":
        size = SIZES[kind[1]]
        return size, size
    if kind[0] == "a":
        size, align = layout(kind[2], pointer)
        return size * (kind[1] or 0), align
    if kind[0] == "f" or kind[1] == "name":
        return 0, 1
    bits, align, most = 0, 1, 0
    for field, width in kind[2]:
        size, a = layout(field, pointer)
        align = max(align, a)
        if kind[1] == "union":
            most = max(most, size)
            continue
        if width is not None:
            if width == 0 or bits // (size * 8) != (bits + width - 1) // (size * 8):
                bits = -(-bits // (a * 8)) * a * 8
            bits += width
        else:
            bits = -(-bits // (a * 8)) * a * 8 + size * 8
    size = most if kind[1] == "union" else -(-bits // 8)
    return -(-size // align) * align, align


def has_pointer(kind):
    if kind[0] == "p":
        return True
    if kind[0] in "qa":
        return has_pointer(kind[2])
    if kind[0] == "r" and kind[1] != "name":
        return any(has_pointer(t) for t, _w in kind[2])
    return False


def constant(node):
    """The value of an expression that has only numbers, or None."""
    kind, inner = node.get("kind"), node.get("inner", [])
    if kind == "IntegerLiteral":
        return int(node["value"])
    if kind in ("ParenExpr", "ImplicitCastExpr", "CStyleCastExpr", "ConstantExpr") and inner:
        return constant(inner[-1])
    if kind == "BinaryOperator":
        a, b = constant(inner[0]), constant(inner[1])
        if a is None or b is None:
            return None
        return {"+": a + b, "-": a - b, "|": a | b, "*": a * b}.get(node["opcode"])
    return None


def varies(node):
    """True if the value of an expression is not known at compile time."""
    if node.get("kind") in ("DeclRefExpr", "CallExpr", "MemberExpr"):
        return node.get("referencedDecl", {}).get("kind") != "EnumConstantDecl"
    if node.get("kind") == "UnaryExprOrTypeTraitExpr":
        return False
    return any(varies(c) for c in node.get("inner", ()))


def mapped(up):
    """True if the nearest call above a node is a call of Ps1_MapAddress.

    That is the host form of PS1_ADDR (include/ps1_addr.h).
    """
    for above in reversed(up[-4:]):
        if above.get("kind") == "CallExpr":
            callee = above["inner"][0]
            while callee.get("kind") in ("ImplicitCastExpr", "ParenExpr"):
                callee = callee["inner"][0]
            return callee.get("referencedDecl", {}).get("name") == "Ps1_MapAddress"
    return False


def area(value):
    value &= 0xFFFFFFFF
    if SCRATCHPAD[0] <= value < SCRATCHPAD[1]:
        return "scratchpad"
    if HARDWARE[0] <= value < HARDWARE[1]:
        return "hardware register"
    if RAM[0] <= value < RAM[1]:
        return "RAM"
    if MIRROR[0] <= value < MIRROR[1]:
        return "RAM, by an address above 2 MB"
    return None


def holds(node, cast):
    if node.get("castKind") == cast:
        return True
    return any(holds(c, cast) for c in node.get("inner", ()))


def read_tree(job):
    """Read the syntax tree of one file. It runs in its own process."""
    path, flags, cwd = job
    p = subprocess.run(["clang"] + flags + ["-w", "-fsyntax-only", "-Xclang", "-ast-dump=json", path],
                       cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    if p.returncode:
        return path, None
    top = json.loads(p.stdout)
    types = Types()
    decls, facts, records = [], [], []
    bitfields = set()
    place = {"file": path, "line": 0}

    place_of, file_of = {}, {}

    def loc(d):
        # clang leaves out a file or a line that is the same as the one before.
        for key in ("spellingLoc", "expansionLoc"):
            if key in d:
                loc(d[key])
        if "file" in d:
            place["file"] = d["file"]
        if "line" in d:
            place["line"] = d["line"]

    def walk(node, up):
        begin = None
        for key, value in node.items():
            if key == "loc":
                loc(value)
                if value:
                    begin = place["line"]
            elif key == "range":
                loc(value.get("begin", {}))
                begin = begin or place["line"]
                loc(value.get("end", {}))
        place_of[id(node)] = begin
        file_of[id(node)] = place["file"]
        kind = node.get("kind")
        for child in node.get("inner", ()):
            walk(child, up + [node])
        if kind == "FieldDecl" and node.get("isBitfield"):
            bitfields.add(node["id"])
        if kind == "RecordDecl" and node.get("completeDefinition"):
            fields = []
            for f in node.get("inner", ()):
                if f.get("kind") == "FieldDecl":
                    width = constant(f["inner"][0]) if f.get("isBitfield") else None
                    fields.append((f["type"]["qualType"], width))
            node["inner_fields"] = fields
            node["place"] = "{}:{}:{}".format(os.path.basename(file_of[id(node)]),
                                              place_of[id(node)], node["loc"].get("col"))
            types.where["at_" + re.sub(r"\W", "_", node["place"])] = node
            types.records["#" + node["id"]] = node
            if node.get("name"):
                types.records[node["name"]] = node
        elif kind == "TypedefDecl":
            tag = (node.get("inner") or [{}])[0].get("ownedTagDecl")
            if tag and tag["kind"] == "RecordDecl" and "#" + tag["id"] in types.records:
                types.records[node["name"]] = types.records["#" + tag["id"]]
                types.typedefs[node["name"]] = None
                records.append((node["name"], begin, types.records[node["name"]]["place"]))
            else:
                types.typedefs[node["name"]] = node["type"]["qualType"]
        elif kind in ("VarDecl", "FunctionDecl") and place["file"] is not None:
            file_scope = len(up) == 1
            if node.get("storageClass") != "static" and (file_scope or node.get("storageClass") == "extern"):
                defined = any(c.get("kind") == "CompoundStmt" for c in node.get("inner", ()))
                try:
                    decls.append((node["name"], kind == "FunctionDecl", defined,
                                  types.parse(node["type"]["qualType"]), begin))
                except (ValueError, KeyError) as e:
                    facts.append(("type not read", str(e), begin))
        cast = node.get("castKind")
        if cast == "PointerToIntegral":
            chain = list(reversed(up))
            use = "in other arithmetic or a compare"
            for above in chain:
                k = above.get("kind")
                if above.get("castKind") == "IntegralToPointer":
                    use = "back to a pointer in the same expression"
                elif k == "BinaryOperator" and above.get("opcode") == "=":
                    use = ("into the 24-bit address of a GPU packet"
                           if above["inner"][0].get("referencedMemberDecl") in bitfields
                           else "stored in a 32-bit variable or field")
                elif k == "VarDecl":
                    use = "stored in a 32-bit variable or field"
                elif k == "CallExpr":
                    use = "passed as a 32-bit argument"
                elif k in ("ParenExpr", "ImplicitCastExpr", "CStyleCastExpr", "ConditionalOperator") or (
                        k == "BinaryOperator" and above.get("opcode") in "+-|&^"):
                    continue
                break
            facts.append(("pointer to integer", use, begin))
        elif cast == "IntegralToPointer":
            value = constant(node["inner"][0])
            if value is not None:
                facts.append(("integer to pointer", "constant: " + (area(value) or "other"), begin))
            elif holds(node["inner"][0], "PointerToIntegral"):
                facts.append(("integer to pointer", "a pointer that was cast in the same expression", begin))
            else:
                facts.append(("integer to pointer", "the value of an integer variable, field or call", begin))
        elif kind in ("BinaryOperator", "CompoundAssignOperator") and node["type"]["qualType"] not in (
                "float", "double") and varies(node["inner"][1]):
            op = node["opcode"].rstrip("=")
            if op in ("/", "%"):
                facts.append(("integer division", "the divisor is a variable", begin))
            elif op in ("<<", ">>"):
                facts.append(("shift", "the count is a variable", begin))
        elif kind == "IntegerLiteral":
            where = area(int(node["value"]))
            if where and mapped(up):
                # The argument of PS1_ADDR: the platform layer gives the memory.
                facts.append(("address constant, behind PS1_ADDR", where, begin))
            elif where and not any(a.get("castKind") == "IntegralToPointer" for a in up[-6:]):
                facts.append(("address constant, no cast", where, begin))
        if kind == "CStyleCastExpr" and cast in ("BitCast", "IntegralToPointer"):
            try:
                to = plain(types.parse(node["type"].get("desugaredQualType", node["type"]["qualType"])))
                src = node["inner"][-1]["type"]
                frm = plain(types.parse(src.get("desugaredQualType", src["qualType"])))
            except (ValueError, KeyError):
                return
            if to[0] == "p" and to[1][0] == "p" and not (frm[0] == "p" and frm[1][0] == "p"):
                facts.append(("a pointer read or written through raw bytes", to_text(to), begin))
        if kind in ("WhileStmt", "DoStmt", "ForStmt"):
            body = node["inner"][-1] if kind != "DoStmt" else node["inner"][0]
            if kind == "WhileStmt" and body.get("kind") == "NullStmt" and not calls_or_volatile(node["inner"][0]):
                facts.append(("wait loop on memory that is not volatile", "", begin))

    def calls_or_volatile(node):
        text = node.get("type", {}).get("qualType", "")
        if node.get("kind") in ("CallExpr", "UnaryOperator") and node.get("opcode") in (None, "++", "--"):
            return True
        return "volatile" in text or any(calls_or_volatile(c) for c in node.get("inner", ()))

    walk(top, [])
    named = []
    for name, line, where in records:
        kind = types.record(name)
        named.append((name, line, layout(kind, 4)[0], layout(kind, 8)[0], has_pointer(kind), where))
    return path, (decls, facts, named)


def to_text(kind):
    if kind[0] == "p":
        return to_text(kind[1]) + "*"
    return {"b": kind[1], "r": "struct", "f": "function", "a": "array"}.get(kind[0], "?")


# ------------------------------------------------- one truth for each symbol

def element(kind):
    while kind[0] == "a":
        kind = kind[2]
    return kind


def open_bound(kind):
    """Leave out the first bound: C lets one declaration leave it open."""
    return ("a", None, kind[2]) if kind[0] == "a" else kind


def data_conflicts(kinds):
    """The ways in which the declarations of one object disagree."""
    found = set()
    if len({open_bound(k) for k in kinds}) < 2:
        return found
    elems = {element(k) for k in kinds}
    if len(elems) == 1:
        return {"array against one object, or other array bounds"}
    tags = {e[0] for e in elems}
    ints = {e[1] for e in elems if e[0] == "b"}
    if "r" in tags:
        found.add("struct against another struct" if tags == {"r"} else "struct against a plain type")
    if "p" in tags and "b" in tags:
        found.add("pointer against integer")
    if len({e for e in elems if e[0] == "p"}) > 1:
        found.add("pointer to another type")
    if len({SIZES[i] for i in ints}) > 1:
        found.add("integer of another width")
    if len(ints) > len({SIZES[i] for i in ints}):
        found.add("signed against unsigned")
    return found or {"other"}


def function_conflicts(kinds):
    found = set()
    full = {k for k in kinds if k[2] is not None}
    if len(full) < len(kinds) and full:
        found.add("one declaration has no argument list")
    returns = {k[1] for k in kinds}
    if len(returns) > 1:
        found.add("return type: void against a value" if ("b", "void") in returns
                  else "return type: pointer against integer" if len({r[0] for r in returns}) > 1
                  else "return type: other")
    counts = {len(k[2]) for k in full}
    if len(counts) > 1:
        found.add("argument count")
    for args in zip(*(k[2] for k in full)):
        args = set(args)
        if len(args) < 2:
            continue
        tags = {a[0] for a in args}
        found.add("argument type: pointer against integer" if "p" in tags and "b" in tags
                  else "argument type: pointer to another type" if tags == {"p"}
                  else "argument type: integer width or sign")
    return found


# ---------------------------------------------------------------- the report

def table(title, head, rows):
    print(f"\n## {title}\n")
    print("| " + " | ".join(head) + " |")
    print("|" + "---|" * len(head))
    for row in rows:
        print("| " + " | ".join(str(c) for c in row) + " |")


def kind_rows(result, kind):
    rows = sorted(result.kinds[kind].items(), key=lambda kv: (-len(kv[1][1]), kv[0]))
    return [(k.replace("|", "\\|"), len(v[1]), v[0], v[2] or "") for k, v in rows]


def git(root, *args):
    try:
        return subprocess.run(["git", "-C", root] + list(args), check=True, stdout=subprocess.PIPE,
                              stderr=subprocess.DEVNULL).stdout.decode().strip()
    except (OSError, subprocess.CalledProcessError):
        return None


def part_compile(args, disc, plain_tree, noasm, changed, out):
    files = sorted(disc.by_file)
    define = [f"-DVERSION_{args.version.upper()}"]
    flags = BASE + ["-Iinclude"] + define
    warn = WARN + WARN_CC[args.cc]
    shim = ["-include", SHIM]
    objs = os.path.join(out, "obj")
    if os.path.isdir(objs):
        shutil.rmtree(objs)
    runs = [
        ("syntax only, no shim", flags, plain_tree, None),
        ("syntax only, shim", flags + shim, plain_tree, None),
        ("object at -O2, no shim", flags + ["-O2"], plain_tree, "o2-plain"),
        ("object at -O2, shim", flags + ["-O2"] + shim, plain_tree, "o2-shim"),
        ("object at -O2, shim, asm out", flags + ["-O2"] + shim, noasm, "o2-noasm"),
    ]
    results, rows = {}, []
    for name, fl, cwd, obj in runs:
        label = f"{args.cc}-" + re.sub(r"\W+", "-", name)
        r = compile_all(args.cc, fl + warn, files, cwd, out, label, obj and os.path.join(objs, obj))
        results[name] = r
        rows.append((name, r.clean, r.warned, r.failed))
    if args.cc == "clang":
        for name, fl, cwd in (("Windows target, syntax only, no shim", flags, plain_tree),
                              ("Windows target, syntax only, shim, asm out", flags + shim, noasm)):
            r = compile_all("clang", [MSVC] + fl + warn, files, cwd, out,
                            "clang-" + re.sub(r"\W+", "-", name))
            results[name] = r
            rows.append((name, r.clean, r.warned, r.failed))
    table(f"Files by result ({args.cc}, {len(files)} files)",
          ("Run", "Clean", "Warnings only", "Errors"), rows)
    for name in results:
        if results[name].kinds["error"]:
            table(f"Errors: {name}", ("Cause", "Files", "Count", "Example"), kind_rows(results[name], "error"))
    print(f"\nasm statements that the \"asm out\" run removes from src/: {sum(changed.values())} "
          f"in {len(changed)} files: {', '.join(sorted(changed))}")
    last = "object at -O2, shim, asm out"
    table(f"Warnings: {last}", ("Warning", "Files", "Count", "Example"), kind_rows(results[last], "warning"))

    rows = []
    for std in STANDARDS:
        fl = [f"-std={std}"] + flags[1:] + shim + ["-w"]
        r = compile_all(args.cc, fl, files, noasm, out, f"{args.cc}-{std}")
        rows.append((std, len(files) - r.failed, r.failed,
                     "; ".join(f"{k} ({len(v[1])} files)" for k, v in r.kinds["error"].items())))
    table("C standard (syntax only, shim, asm out)", ("Standard", "Pass", "Fail", "Errors"), rows)

    r = compile_all(args.cc, flags + ["-O0", "-w", "-fno-pic"] + shim, files, noasm, out,
                    f"{args.cc}-link", os.path.join(objs, "link"))
    if r.failed:
        print(f"\nFiles with no object for the link tables: {', '.join(r.bad)}")
    return os.path.join(objs, "link")


GROUPS = ("game C, the same program", "game C, the exe, used by an overlay",
          "PsyQ library function", "hand-written asm function",
          "asm data", "bss", "overlay memory, used by the exe", "RAM outside every file",
          "GTE operation", "asm statement of a C file", "memcpy, with no address in config/", "not known")


def part_link(args, disc, linkdir):
    calls = {g: collections.Counter() for g in GROUPS}
    refs = {g: collections.Counter() for g in GROUPS}
    users = {g: collections.defaultdict(set) for g in GROUPS}
    defined = collections.defaultdict(dict)     # image -> name -> address
    data_in_c = collections.defaultdict(int)
    uses = {}                                   # (owner, address) -> names
    in_overlay = collections.defaultdict(lambda: collections.defaultdict(set))
    objects = {}
    for path, image in sorted(disc.by_file.items()):
        obj = os.path.join(linkdir, path[:-2] + ".o")
        if not os.path.isfile(obj):
            continue
        objects[path] = read_elf(obj)
        for name, _v, size, kind, bind, shndx in objects[path][0]:
            if shndx and bind and kind == 2:
                defined[image.name][name] = image.files[path]
            elif shndx and kind == 1:
                data_in_c[path] += size
    for image in disc.images:
        disc.names[image.name].update(defined[image.name])
        for name, addr in defined["exe"].items():
            disc.names[image.name].setdefault(name, addr)
    lo, hi = SDK[disc.version]
    exe_c = set(disc.exe.files.values())
    back = collections.Counter()
    groups_of = {}
    for path, (symbols, relocs) in objects.items():
        image = disc.by_file[path]
        for index, rtype in relocs:
            name, _v, _s, _k, bind, shndx = symbols[index]
            if not name or bind == 0:
                continue
            addr = disc.address(image, name)
            owner = disc.owner(image, addr)
            if shndx or name in defined[image.name]:
                group = GROUPS[0]
            elif name.startswith("native_gte_"):
                group = GROUPS[8]
            elif name == "native_asm_statement":
                group = GROUPS[9]
            elif addr is None:
                group = GROUPS[10] if name in ("memcpy", "memset", "memmove", "memcmp") else GROUPS[11]
            elif owner == "exe" and lo <= addr < hi and disc.exe.section(addr) == "asm":
                group = GROUPS[2]
            elif addr in exe_c:
                group = GROUPS[1]
            elif owner == "overlay":
                back[name] += 1
                group = GROUPS[6]
            elif owner in ("fixed", "ram"):
                group = GROUPS[7]
            else:
                kind = (disc.exe if owner == "exe" else image).section(addr)
                group = {"asm": GROUPS[3], "bss": GROUPS[5], None: GROUPS[7]}.get(kind, GROUPS[4])
            key = (owner, addr if addr is not None else name)
            (calls if rtype == R_PLT32 else refs)[group][key] += 1
            users[group][key].add(path)
            uses.setdefault(key, set()).add(name)
            groups_of[key] = group
            if owner in JOBS:
                in_overlay[name][owner].add(addr)
    for image in JOBS:
        for name, addr in defined[image].items():
            in_overlay[name][image].add(addr)

    rows = []
    for g in GROUPS:
        keys = set(calls[g]) | set(refs[g])
        files = set().union(*users[g].values()) if keys else set()
        rows.append((g, len(keys), sum(calls[g].values()), sum(refs[g].values()), len(files)))
    table("What the objects refer to (one row for each address)",
          ("Group", "Distinct", "Calls", "Other references", "Files"), rows)
    lib = GROUPS[2]
    keys = set(calls[lib]) | set(refs[lib])
    from_image = collections.defaultdict(set)
    for key in keys:
        for path in users[lib][key]:
            from_image[disc.by_file[path].name].add(key)
    table("Library functions that each program calls", ("Program", "Distinct functions"),
          [(i.name, len(from_image[i.name])) for i in disc.images])
    top = (calls[lib] + refs[lib]).most_common(12)
    table("Library functions with the most references", ("Address", "References"),
          [(f"`0x{k[1]:08X}`", n) for k, n in top])
    with open(os.path.join(args.out, "link-surface.txt"), "w", encoding="utf-8") as f:
        for g in GROUPS:
            for key in sorted(set(calls[g]) | set(refs[g]), key=str):
                where = f"0x{key[1]:08X}" if isinstance(key[1], int) else "-"
                f.write(f"{g}\t{key[0]}\t{where}\t{calls[g][key]}\t{refs[g][key]}\t{' '.join(sorted(uses[key]))}\n")
    print(f"\nThe full list is in {os.path.join(args.out, 'link-surface.txt')}.")
    print(f"References from the exe to overlay memory: {sum(back.values())} to {len(back)} names.")
    print(f"Files with data of their own in C: {len(data_in_c)}, {sum(data_in_c.values())} bytes.")
    fixed = [min(uses[k]) for k in set(calls[GROUPS[7]]) | set(refs[GROUPS[7]])]
    if fixed:
        print(f"Names of RAM outside every file: {', '.join(sorted(fixed))}")
    unknown = [k[1] for k in set(calls[GROUPS[11]]) | set(refs[GROUPS[11]])]
    if unknown:
        print(f"Names with no address in config/: {', '.join(sorted(unknown))}")
    two = {k: v for k, v in uses.items() if len(v) > 1}
    print(f"Addresses with two names in the C: {len(two)}.")

    kinds = (("rodata", "asm .rodata"), ("data", "asm .data"), ("bss", "bss"),
             (".rodata", ".rodata from C"), ("asm", "asm .text"), ("c", ".text from C"))
    rows = []
    for image in disc.images:
        size = collections.Counter()
        for a, b, kind in image.sections:
            size[kind] += b - a
        rows.append([image.name] + [size[k] for k, _t in kinds])
    rows.append(["total"] + [sum(r[i] for r in rows) for i in range(1, len(kinds) + 1)])
    table("Bytes of each program, from the splat configs", ["Program"] + [t for _k, t in kinds], rows)

    clash = {n: o for n, o in in_overlay.items() if len(o) > 1}
    funcs = {n for n in clash if sum(n in defined[j] for j in JOBS) > 1}
    print(f"\n## Names in two or more overlays\n\n"
          f"Names of overlay functions and objects in the C: {len(in_overlay)}.\n"
          f"Names that two or more overlays use for their own thing: {len(clash)}.\n"
          f"Of these, functions with C in two or more overlays: {len(funcs)}. {', '.join(sorted(funcs))}")
    addrs = collections.defaultdict(set)
    for image in disc.images[1:]:
        for addr in image.files.values():
            addrs[addr].add(image.name)
    print(f"Function addresses that two or more overlays share: {sum(len(v) > 1 for v in addrs.values())}.")
    exe_names = set(defined["exe"])
    print(f"Overlay functions with the name of an exe function: "
          f"{sum(n in exe_names for j in JOBS for n in defined[j])}.")
    return uses, groups_of


def part_elf(args, disc, uses):
    base = os.path.join(args.tree, "build", args.version)
    paths = {i.name: os.path.join(base, (EXE[args.version] if i is disc.exe else "job_" + i.name) + ".elf")
             for i in disc.images}
    print("\n## Check against the built ELF files\n")
    missing = [p for p in paths.values() if not os.path.isfile(p)]
    if missing:
        print(f"SKIPPED: {missing[0]} is missing. Run `make` first.")
        return
    tables = {}
    for name, path in paths.items():
        tables[name] = {s[0]: s[1] for s in read_elf(path)[0] if s[0] and s[4] and s[5]}
    good, bad, absent = 0, [], []
    for (owner, addr), names in uses.items():
        if not isinstance(addr, int):
            continue
        for name in names:
            # An overlay ELF has the exe names that only that overlay uses.
            homes = [tables[owner]] if owner in JOBS else list(tables.values())
            found = {t[name] for t in homes if name in t}
            if not found:
                absent.append(name)
            elif addr in found:
                good += 1
            else:
                bad.append(name)
    print(f"Names with the same address in the ELF: {good}. With another address: {len(bad)}. "
          f"Not in the ELF: {len(absent)}.")
    if absent:
        print("Not in the ELF: " + ", ".join(sorted(absent)[:20]) + (" ..." if len(absent) > 20 else ""))
    if bad:
        print("Another address: " + ", ".join(sorted(bad)[:20]))
    count = collections.Counter()
    base_addr = disc.images[1].vram
    for job in JOBS:
        count.update({n for n, a in tables[job].items() if a >= base_addr and a < RAM[1]
                      and not n.startswith((".", "L", "_"))})
    print(f"Overlay names in all seven ELF files (with asm): {len(count)}. "
          f"In two or more overlays: {sum(c > 1 for c in count.values())}.")


def part_asm(args):
    print("\n## Pointers and strings in the asm data\n")
    top = os.path.join(args.tree, "asm", args.version)
    rows = collections.defaultdict(collections.Counter)
    for root, _dirs, files in os.walk(top):
        for name in files:
            m = re.search(r"\.(rodata|data)\.s$", name)
            if not m:
                continue
            rel = os.path.relpath(root, top).replace(os.sep, "/")
            job = re.match(r"job/(\w+)", rel)
            home = job.group(1) if job else "exe"
            with open(os.path.join(root, name), encoding="utf-8", errors="replace") as f:
                for line in f:
                    word = re.search(r"\.word\s+(\w+)", line)
                    if word and re.match(r"[A-Za-z_.]", word.group(1)):
                        rows[home]["pointer"] += 1
                    elif word and word.group(1).startswith("0x"):
                        rows[home]["number"] += RAM[0] <= int(word.group(1), 16) < RAM[1]
                    elif re.search(r"\.(?:asciz|ascii|string)\b", line):
                        rows[home]["string"] += 1
    if not rows:
        print(f"SKIPPED: {top} has no data files. Run `make split` first.")
        return
    print("| Program | Words that hold an address | Words with a plain number in the RAM range | Strings |\n|---|---|---|---|")
    for home, c in sorted(rows.items()):
        print(f"| {home} | {c['pointer']} | {c['number']} | {c['string']} |")


def part_types(args, disc, noasm, out, groups_of):
    if not shutil.which("clang"):
        print("\nSKIPPED: the type tables need clang, and it is not installed.")
        return
    files = sorted(disc.by_file)
    flags = BASE + ["-Iinclude", f"-DVERSION_{args.version.upper()}", "-include", SHIM]
    with concurrent.futures.ProcessPoolExecutor(max(1, (os.cpu_count() or 2) // 2)) as pool:
        trees = dict(pool.map(read_tree, [(f, flags, noasm) for f in files], chunksize=4))
    failed = [f for f, t in trees.items() if t is None]
    if failed:
        print(f"\nFiles with no syntax tree: {', '.join(failed)}")
        trees = {f: t for f, t in trees.items() if t}

    # Casts and addresses.
    facts = collections.defaultdict(lambda: [0, set(), None])
    for path, (_d, found, _n) in trees.items():
        for what, detail, line in found:
            row = facts[(what, detail)]
            row[0] += 1
            row[1].add(path)
            row[2] = row[2] or f"{path}:{line}"
    order = sorted(facts.items(), key=lambda kv: (kv[0][0], -len(kv[1][1])))
    table("Pointers and addresses in the C (syntax tree of clang)",
          ("What", "Detail", "Files", "Count", "Example"),
          [(k[0], k[1].replace("*", "\\*"), len(v[1]), v[0], v[2]) for k, v in order])
    for what in ("a pointer read or written through raw bytes", "wait loop on memory that is not volatile",
                 "type not read"):
        if not any(k[0] == what for k in facts):
            print(f"\nNot found in any file: {what}.")
    with open(os.path.join(out, "facts.txt"), "w", encoding="utf-8") as f:
        for path, (_d, found, _n) in trees.items():
            for what, detail, line in found:
                f.write(f"{what}\t{detail}\t{path}:{line}\n")

    # Structs whose size changes with an 8-byte pointer.
    total, changed = 0, []
    for path, (_d, _f, named) in trees.items():
        for name, line, small, large, pointer, _where in named:
            total += 1
            if pointer:
                changed.append((name, path, line, small, large))
    grown = [c for c in changed if c[3] != c[4]]
    print(f"\n## Struct layouts\n\nStruct and union types, counted in each file: {total}.\n"
          f"With a pointer in them: {len(changed)}, {len({c[0] for c in changed})} names, "
          f"in {len({c[1] for c in changed})} files. With another size in 64-bit: {len(grown)}.")
    with open(os.path.join(out, "structs.txt"), "w", encoding="utf-8") as f:
        for c in changed:
            f.write("\t".join(map(str, c)) + "\n")

    # One truth for each symbol.
    seen = {True: collections.defaultdict(list), False: collections.defaultdict(list)}
    for path, (decls, _f, _n) in trees.items():
        image = disc.by_file[path]
        for name, function, _defined, kind, line in decls:
            if name.startswith("native_"):
                continue
            addr = disc.address(image, name)
            key = (disc.owner(image, addr), addr if addr is not None else name)
            seen[function][key].append((kind, path, line, name))
    with open(os.path.join(out, "conflicts.txt"), "w", encoding="utf-8") as log:
        for function, title in ((True, "Functions"), (False, "Data objects")):
            why = collections.defaultdict(lambda: [0, None])
            many = bad = quals = 0
            homes = collections.Counter()
            for key, rows in sorted(seen[function].items(), key=str):
                many += len({r[1] for r in rows}) > 1
                full = {r[0] for r in rows}
                kinds = {plain(k) for k in full}
                if len(full) > len(kinds):
                    quals += 1
                found = (function_conflicts if function else data_conflicts)(kinds) if len(kinds) > 1 else set()
                if found:
                    bad += 1
                    homes[groups_of.get(key, "not used")] += 1
                    log.write(f"{title}\t{rows[0][3]}\t{'; '.join(sorted(found))}\t"
                              f"{' '.join(sorted({f'{r[1]}:{r[2]}' for r in rows}))}\n")
                for reason in found:
                    why[reason][0] += 1
                    why[reason][1] = why[reason][1] or rows[0][3]
            print(f"\n## {title}: declarations\n\nDistinct: {len(seen[function])}. "
                  f"Declared in two or more files: {many}. With declarations that disagree: {bad}. "
                  f"With const or volatile in some files only: {quals}.\n"
                  f"Disagree, by group: " + ", ".join(f"{g} {homes[g]}" for g in sorted(homes)) + ".")
            table(f"{title}: how the declarations disagree (one can be in many rows)",
                  ("Reason", "Symbols", "Example"),
                  [(r, n, f"`{e}`") for r, (n, e) in sorted(why.items(), key=lambda kv: -kv[1][0])])

    # Objects that hold pointers, and objects that lie in another object.
    holders = collections.defaultdict(lambda: collections.Counter())
    spans = collections.defaultdict(list)
    for key, rows in seen[False].items():
        owner, addr = key
        if not isinstance(addr, int):
            continue
        group = groups_of.get(key)
        kinds = [plain(r[0]) for r in rows]
        if group and any(has_pointer(k) for k in kinds):
            what = ("array of function pointers" if any(k[0] == "a" and element(k)[0] == "p"
                                                        and element(k)[1][0] == "f" for k in kinds)
                    else "array of pointers" if any(k[0] == "a" and element(k)[0] == "p" for k in kinds)
                    else "struct with pointers" if any(element(k)[0] == "r" and has_pointer(k) for k in kinds)
                    else "one pointer")
            holders[group][what] += 1
        if group:
            spans[owner].append((addr, max(layout(k, 4)[0] for k in kinds), rows[0][3]))
    heads = ("array of function pointers", "array of pointers", "struct with pointers", "one pointer")
    table("Objects outside the C that hold pointers", ("Where",) + heads,
          [(g,) + tuple(holders[g][h] for h in heads) for g in GROUPS if holders[g]])
    inside = []
    for owner, rows in spans.items():
        rows.sort()
        end, head = 0, None
        for addr, size, name in rows:
            if addr < end:
                inside.append((name, head))
            if addr + size > end:
                end, head = addr + size, name
    print(f"\nObjects that start inside another declared object: {len(inside)} of "
          f"{sum(map(len, spans.values()))}, in {len({h for _n, h in inside})} objects.")
    with open(os.path.join(out, "inside.txt"), "w", encoding="utf-8") as f:
        f.writelines(f"{n}\t{h}\n" for n, h in inside)

    # The layouts again, from clang itself.
    sizes = {}
    for target in ("mipsel-none-elf", "x86_64-pc-linux-gnu", "x86_64-pc-windows-msvc"):
        def dump(path, target=target):
            cmd = ["clang", f"--target={target}"] + flags + [
                "-w", "-fsyntax-only", "-Xclang", "-fdump-record-layouts-complete", path]
            text = run(cmd, noasm)[1]
            names = [m.group(1) for m in re.finditer(r"Dumping AST Record Layout\n\s*0 \| (.*)", text)]
            got = [int(n) for n in re.findall(r"^\s*\| \[sizeof=(\d+)", text, re.M)]
            if len(names) != len(got):
                return None
            # Leave out the types that clang makes for itself.
            return [(n, s) for n, s in zip(names, got) if not re.match(r"(?:struct )?__", n)]
        with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 2) as pool:
            sizes[target] = dict(zip(files, pool.map(dump, files)))
    mips, linux, windows = sizes.values()
    ok, wrong = 0, []
    for path, (_d, _f, named) in trees.items():
        a, b = dict(mips[path] or ()), dict(linux[path] or ())
        a, b = ({re.sub(r".* at (?:.*/)?([^/]+:\d+:\d+)\)$", r"\1", n): s for n, s in d.items()} for d in (a, b))
        for name, _line, small, large, _p, where in named:
            tag = next((t for t in (where, "struct " + name, "union " + name) if t in a), None)
            if tag:
                ok += (a[tag], b[tag]) == (small, large)
                if (a[tag], b[tag]) != (small, large):
                    wrong.append(f"{path} {where} {name}")
    grew = sum(x != y for f in files for x, y in zip(mips[f] or (), linux[f] or ()))
    other = [f"{f} {re.sub(r'.* at (?:.*/)?', '', x[0]).strip(')')}"
             for f in files for x, y in zip(linux[f] or (), windows[f] or ()) if x != y]
    print(f"\nLayouts that clang writes: {sum(len(v or ()) for v in mips.values())}. "
          f"With another size on x86-64 than on MIPS: {grew}. "
          f"With another size on Windows than on Linux: {len(other)}. {', '.join(other)}\n"
          f"Sizes of this tool that agree with clang: {ok}. That do not agree: {len(wrong)}. {', '.join(wrong)}")


def part_text(args, disc, plain_tree):
    tags = collections.defaultdict(lambda: [0, set()])
    for path in sorted(disc.by_file):
        with open(os.path.join(plain_tree, path), encoding="utf-8") as f:
            text = f.read()
        code = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group()), text, flags=re.S)
        for name, pattern, where in (
                ("tag REFACTOR(weight)", r"REFACTOR\(weight\)", text),
                ("tag REFACTOR(count)", r"REFACTOR\(count\)", text),
                ("tag REFACTOR(volatile)", r"REFACTOR\(volatile\)", text),
                ("tag REFACTOR(layout)", r"REFACTOR\(layout\)", text),
                ("`while (0)`", r"\bwhile\s*\(0\)", code),
                ("statement expression `({`", r"\(\{", code),
                ("`__attribute__`", r"__attribute__", code),
                ("`volatile`", r"\bvolatile\b(?!\s*\()", re.sub(r"__asm__ volatile", "", code)),
                ("plain `char`", r"(?<!signed )\bchar\b", code),
                ("`long`", r"\blong\b", code),
                ("`float` or `double`", r"\b(?:float|double)\b", code),
                ("bitfield", r"\b[su](?:8|16|32)\s+\w+\s*:\s*\d+\s*;", code)):
            n = len(re.findall(pattern, where))
            if n:
                tags[name][0] += n
                tags[name][1].add(path)
    table("Forms in the source text (both discs' arms)", ("Form", "Files", "Count"),
          [(k, len(v[1]), v[0]) for k, v in tags.items()])
    make = os.path.join(args.tree, "Makefile")
    if not os.path.isfile(make):
        return
    with open(make, encoding="utf-8") as f:
        text = f.read().replace("\\\n", " ")
    arm = text.split(f"ifeq ($(VERSION),{args.version})")[-1].split("VERSION_DEFINE", 1)[1].split("VERSION_DEFINE")[0] \
        if args.version == "us" else text.split("ifeq ($(VERSION),jp)")[1].split("$(error")[0]
    lists = collections.defaultdict(set)
    for m in re.finditer(r"^\s*(\w+_FILES)\s*\+?:=\s*(.*)$|^\s*(\w+_FILES)\s*\+=\s*(.*)$", arm, re.M):
        lists[m.group(1) or m.group(3)].update(re.findall(r"[0-9A-F]{8}\.c", m.group(2) or m.group(4)))
    table("Files with their own settings in the Makefile", ("List", "Files"),
          [(k, len(v)) for k, v in sorted(lists.items())])


def main():
    parser = argparse.ArgumentParser(
        description="Compile the game C for x86-64 and count what a native build needs. "
                    "Run it in WSL or Linux.",
        epilog="The tool writes only to the output folder. It needs no disc.")
    parser.add_argument("--version", choices=("us", "jp"), default="us",
                        help="the disc: us (default) or jp")
    parser.add_argument("--cc", choices=("gcc", "clang"), default="gcc",
                        help="the compiler (default: gcc)")
    parser.add_argument("--out", help="the output folder (default: build/native-spike/VERSION-CC)")
    parser.add_argument("--tree", default=ROOT,
                        help="the source tree to measure (default: this repo)")
    args = parser.parse_args()
    args.tree = os.path.abspath(args.tree)
    args.out = os.path.abspath(args.out or os.path.join(
        ROOT, "build", "native-spike", f"{args.version}-{args.cc}"))
    build = os.path.join(ROOT, "build") + os.sep
    if args.out.startswith(ROOT + os.sep) and not args.out.startswith(build):
        parser.error("the output folder must be in build/ or outside the repo")
    if not shutil.which(args.cc):
        print(f"spike: {args.cc} is not installed.", file=sys.stderr)
        return 1
    os.makedirs(args.out, exist_ok=True)

    disc = Disc(args.tree, args.version)
    plain_tree, noasm, changed = copy_tree(args.tree, args.out)
    print(f"# Native compile spike: {args.version}, {args.cc}\n")
    print(run([args.cc, "--version"], ROOT)[1].splitlines()[0])
    if os.path.exists(os.path.join(args.tree, ".git")):
        dirty = git(args.tree, "status", "--porcelain", "--", "src", "include", "config")
        print(f"Commit {git(args.tree, 'rev-parse', 'HEAD')}, "
              f"src/, include/ and config/ {'have changes' if dirty else 'have no changes'}.")
    missing = [f for f in disc.by_file if not os.path.isfile(os.path.join(plain_tree, f))]
    if missing:
        print(f"spike: config/ names a C file that is not there: {missing[0]}", file=sys.stderr)
        return 1

    linkdir = part_compile(args, disc, plain_tree, noasm, changed, args.out)
    uses, groups_of = part_link(args, disc, linkdir)
    part_elf(args, disc, uses)
    part_asm(args)
    part_types(args, disc, noasm, args.out, groups_of)
    part_text(args, disc, plain_tree)
    return 0


if __name__ == "__main__":
    sys.exit(main())

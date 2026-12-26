#!/usr/bin/env python3
"""Take the values of the game's data objects from the disc image.

    python3 tools/native/gendata.py values FILE.c --version us --out OUT.h
    python3 tools/native/gendata.py json   FILE.c --version us --out FOLDER
    python3 tools/native/gendata.py table  FILE.c --version us --out OUT.c
    python3 tools/native/gendata.py check  FILE.c --version us [--data FILE.json ...]

FILE.c is a data file, for example src/job/o1/data.c. It defines each object
with DISC_INIT and holds no value (docs/native-data.md). The tool reads the
types, the names and the purpose tags from this C file, so there is no second
description.

    values  writes the C initializers for the PS1 build. `make` runs it.
    json    writes the group files for a native build: one JSON file for each
            purpose tag, with the objects of this C file only. nativedata.py
            writes the full groups, with the objects of all images.
    table   writes the C table that a native loader needs. It needs no disc.
    check   reads the image, writes nothing, and tests each object. With
            --data it also changes the JSON files back to PS1 bytes and
            compares them with the image. Give all group files together. They
            can also have the objects of other C files.

`check` and `json` also print a warning for each number that looks like an
address. The image of the other disc gives the evidence, if it is there. A
warning does not stop the tool.

An object with a Glyph element is glyph text. The JSON file has it as decoded
text, and tools/native/textcodec.py does the change. `--text raw` keeps the
codes as numbers, for a file that is not the final form.

`values` and `json` write game data. Keep the output in build/. The tool does
not write it to a folder that git can hold. It needs Python 3.8, a C
preprocessor (--cpp), and for all commands but `table` the extracted image in
build/<version>/baserom/.
"""
import argparse
import bisect
import decimal
import glob
import hashlib
import importlib.util
import json
import os
import re
import shlex
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE_CONFIG = {"us": "config/slus_007.34.yaml", "jp": "config/slps_015.14.yaml"}
FORMAT, FORMAT_VERSION = "dragon-seeds-data", 4     # DATA_FORMAT_VERSION in gendata_table.h
IMAGES = ("exe", "cm", "dm", "o1", "sm", "tm", "vm", "vs")
TAG_LIST = "include/disc_tags.h"


class Error(Exception):
    pass


# ----------------------------------------------------------------- the types

class Type:
    """kind: int, float, bits, ptr, array, struct, func, void, or opaque: a type
    that has a union, an enum, a double or a bit field with no name. A header can
    have an opaque type, but an object with DISC_INIT cannot. size and align are
    for PS1.

    bits is a bit field: a member of WIDTH bits that starts at the bit BIT of its
    structure, counted from the low end. Its size is the number of bytes that it
    touches. UNIT is the size of the declared type.

    const is None, "bare" or "seam" (DISC_CONST). fixed is a PS1_FIXED pointer.
    glyph is a Glyph or a GlyphS (include/disc_types.h)."""

    def __init__(self, kind, size=0, align=1, signed=False, elem=None, count=None,
                 fields=None, name=None, const=None, fixed=False, glyph=False, why=None):
        self.why = why          # what makes the type opaque
        self.width = self.bit = self.unit = None
        self.kind, self.size, self.align, self.signed = kind, size, align, signed
        self.elem, self.count, self.fields = elem, count, fields
        self.name, self.const, self.fixed, self.glyph = name, const, fixed, glyph

    def copy(self, **changes):
        new = Type(None)
        new.__dict__.update(self.__dict__)
        new.__dict__.update(changes)
        return new

    def text(self, marks=False):
        """The type with its member names, the same on each machine. With MARKS
        it also has the marks that change the data file."""
        if self.kind == "int":
            glyph = "glyph " if marks and self.glyph else ""
            return glyph + ("s" if self.signed else "u") + str(self.size * 8)
        if self.kind == "bits":
            return f"{'s' if self.signed else 'u'}{self.unit * 8}:{self.width}"
        if self.kind == "float":
            return f"f{self.size * 8}"
        if self.kind == "array":
            return f"{self.elem.text(marks)}[{'' if self.count is None else self.count}]"
        if self.kind == "struct":
            return "{" + ",".join(f"{t.text(marks)} {n}" for n, t in self.fields) + "}"
        if self.kind == "ptr" and marks and self.fixed:
            return "fixed *"
        if self.kind == "ptr":
            # A pointer to a struct names it: a struct can point to itself.
            to = self.elem
            return "*" + (to.name or "struct" if to.kind == "struct" else to.text())
        return f"opaque {self.name or ''}{self.size}" if self.kind == "opaque" else self.kind

    def label(self):
        """The short name of the type for a reader."""
        if self.kind == "array":
            dims, t = "", self
            while t.kind == "array":
                dims, t = f"{dims}[{'' if t.count is None else t.count}]", t.elem
            return t.label() + dims
        if self.kind == "struct":
            return self.name or "struct"
        if self.kind == "ptr":
            return self.elem.label() + " *"
        if self.kind == "opaque":
            return self.name or "opaque"
        return "function" if self.kind == "func" else self.text()

    def leaves(self):
        """Each number, bit field and pointer type in this type."""
        if self.kind == "array":
            yield from self.elem.leaves()
        elif self.kind == "struct":
            for _name, field in self.fields:
                yield from field.leaves()
        else:
            yield self

    def has(self, kind):
        """ptr: a pointer that a loader must resolve. funcptr: to a function."""
        return any(t.kind == "ptr" and not t.fixed and (kind == "ptr" or t.elem.kind == "func")
                   for t in self.leaves())

    def is_text(self):
        """An array of glyph codes: a string in the data file."""
        return self.kind == "array" and self.elem.kind == "int" and self.elem.glyph


def array_of(elem, count):
    return Type("array", elem.size * (count or 0), elem.align, elem=elem, count=count,
                const=elem.const)


def pointer_to(elem, const=None, fixed=False):
    return Type("ptr", 4, 4, elem=elem, const=const, fixed=fixed)


def opaque(size, align, why):
    return Type("opaque", size, align, why=why)


def align_up(value, align):
    return -(-value // align) * align


VOID = Type("void")
INTS = {"char": 1, "short": 2, "int": 4, "long": 4}
WORDS = set(INTS) | {"signed", "unsigned", "void", "const", "volatile", "struct", "union",
                     "enum", "float", "double", "typedef", "extern", "static", "register",
                     "inline", "__inline__", "gendata_const", "gendata_fixed", "gendata_image"}
GLYPHS = {"Glyph": "u16", "GlyphS": "s16"}
TOKEN = re.compile(r'\s*("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\w+|\.\.\.|<<|>>|[^\s\w])')


class Parser:
    """Read the declarations of a preprocessed data file.

    It knows the C that a data file needs, and it stops at anything else."""

    def __init__(self, text, tag_list, version):
        self.tag_list = tag_list
        # A bit field that does not fit in the rest of its unit: GCC 2.8.0 (US)
        # starts a new unit, and the Cygnus compiler (JP) goes on at the next bit.
        self.new_unit = version == "us"
        self.toks = TOKEN.findall(text)
        self.i = 0
        self.types, self.tags = {}, {}
        self.declared = {}      # name -> Type
        self.defined = {}       # name with DISC_INIT -> its purpose tag, in order
        self.bss = []           # names with BSS or BSS8 (include/bss.h), in order
        self.images = {}        # name -> the image of IN_IMAGE

    def error(self, what):
        near = " ".join(self.toks[max(0, self.i - 6):self.i + 6])
        raise Error(f"{what}, near: {near}")

    def peek(self):
        return self.toks[self.i] if self.i < len(self.toks) else ""

    def take(self, want=None):
        tok = self.peek()
        if want is not None and tok != want:
            self.error(f"expected {want!r}")
        self.i += 1
        return tok

    def skip_group(self, start, end):
        self.take(start)
        depth = 1
        while depth:
            tok = self.take()
            if not tok:
                self.error("the file ends too early")
            depth += (tok == start) - (tok == end)

    def file(self):
        while self.peek():
            if self.peek() == ";":
                self.take()
            elif self.peek() in ("__asm__", "asm"):
                self.take()
                self.skip_group("(", ")")
            else:
                self.declaration()

    def declaration(self):
        base, storage = self.specifiers()
        if self.peek() == ";":
            self.take()
            return
        while True:
            name, kind = self.declarator(base)
            if name is None:
                self.error("expected a name")
            if self.peek() == "__attribute__":
                kind = self.attribute(kind)
            if self.peek() == ":" or (kind.kind == "func" and self.peek() == "{"):
                self.error("a data file holds only declarations and data")
            if storage == "typedef":
                if kind.kind in ("struct", "opaque") and kind.name is None:
                    kind.name = name
                if name in GLYPHS:
                    if kind.text() != GLYPHS[name]:
                        self.error(f"{name} must be a {GLYPHS[name]} (include/disc_types.h)")
                    kind = kind.copy(glyph=True)
                self.types[name] = kind
            else:
                self.declare(name, kind)
                if self.peek() == "gendata_image":
                    self.in_image(name)
                if self.peek() == "=":
                    self.definition(name, storage)
                elif storage != "extern" and kind.kind != "func":
                    self.error(f"{name} has no DISC_INIT")
            if self.take() == ",":
                continue
            self.i -= 1
            self.take(";")
            return

    def attribute(self, kind):
        """Only __attribute__((aligned(N))) on an object."""
        start = self.i
        self.take()
        self.skip_group("(", ")")
        m = re.fullmatch(r"__attribute__\(\(aligned\((\d+)\)\)\)", "".join(self.toks[start:self.i]))
        if not m:
            self.error("this attribute is not supported")
        return kind.copy(align=max(kind.align, int(m.group(1))))

    def declare(self, name, kind):
        old = self.declared.get(name)
        if old and old.text(True) != kind.text(True):
            opened = (old.kind == kind.kind == "array" and None in (old.count, kind.count)
                      and old.elem.text(True) == kind.elem.text(True))
            if not opened:
                self.error(f"{name} has two types" if old.text() != kind.text() else
                           f"{name} has a Glyph or PS1_FIXED mark in one declaration only")
            if kind.count is None:
                return
        self.declared[name] = kind

    def in_image(self, name):
        self.take("gendata_image")
        self.take("(")
        image = self.take().strip('"').strip().lower()
        self.take(")")
        if image not in IMAGES:
            self.error(f"IN_IMAGE of {name} has {image!r}. The images are {', '.join(IMAGES)}")
        if self.images.setdefault(name, image) != image:
            self.error(f"{name} has two images")

    def definition(self, name, storage):
        self.take("=")
        if self.peek() == "GENDATA_BSS":
            self.take()
            self.bss.append(name)
            return
        self.take("GENDATA_VALUE")
        self.take("(")
        args = [a.strip() for a in self.take().strip('"').split(",")]
        self.take(")")
        if args[0] != name:
            self.error(f"DISC_INIT of {name} has another name")
        if len(args) != 2 or not args[1]:
            self.error(f"{name} has no purpose tag. Write DISC_INIT({name}, TAG) with a tag of "
                       f"{TAG_LIST}, or with UNKNOWN")
        if args[1] not in self.tag_list:
            self.error(f"{args[1]!r}, the tag of {name}, is not in {TAG_LIST}. Correct it, or add "
                       f"it to that list")
        if storage:
            self.error(f"{name} must not be {storage}: a loader and other files need it")
        if name in self.defined:
            self.error(f"{name} is defined two times")
        if name in self.images:
            self.error(f"{name} is defined here, so it cannot be in another image")
        kind = self.declared[name]
        for leaf in kind.leaves():
            if leaf.kind == "opaque":
                self.error(f"{name} has {leaf.why}. That is not supported yet (docs/native-data.md)")
        self.check_const(name, kind)
        if args[1] == "TEXT" and not any(t.glyph or t.kind == "ptr" and t.elem.glyph
                                         for t in kind.leaves()):
            self.error(f"{name} has the tag TEXT, and its type has no Glyph or GlyphS element "
                       f"(include/disc_types.h)")
        self.defined[name] = args[1]

    def check_const(self, name, kind, top=True):
        """A loader fills the object, so a host must not see it as const."""
        while kind.kind == "array":
            kind = kind.elem
        if kind.const and not (top and kind.const == "seam"):
            self.error(f"{name} is const, and a loader cannot fill a const object. Write DISC_CONST "
                       f"(include/disc_types.h)" if top else
                       f"{name} is a const member. That is not supported: remove the const")
        for member, field in kind.fields or []:
            self.check_const(f"{name}.{member}", field, False)

    def specifiers(self):
        words, base, storage, const = [], None, None, None
        while True:
            tok = self.peek()
            if tok in ("typedef", "extern", "static"):
                storage = self.take()
            elif tok in ("const", "gendata_const"):
                const = self.const_word(const)
            elif tok == "volatile":
                self.take()
            elif tok in ("struct", "union"):
                base = self.struct()
            elif tok == "enum":
                base = self.enum()
            elif tok == "float":
                self.take()
                base = Type("float", 4, 4, signed=True)
            elif tok == "double":
                self.take()
                base = opaque(8, 8, "a double")
            elif tok in WORDS:
                words.append(self.take())
            elif base is None and not words and tok in self.types:
                base = self.types[self.take()]
            else:
                break
        if base is None:
            if not words:
                self.error("a type is not known")
            if words == ["void"]:
                base = VOID
            else:
                sizes = [w for w in words if w in INTS]
                if sizes.count("long") > 1:
                    self.error("long long is not supported")
                size = min((INTS[w] for w in sizes), default=4)
                base = Type("int", size, size, signed="unsigned" not in words)
        return (base.copy(const=const) if const else base), storage

    def const_word(self, old):
        return "bare" if self.take() == "const" else old or "seam"

    def struct(self):
        """A struct or a union. One with a union, an enum, a double or a bit
        field with no name in it is opaque: the tool knows its size only."""
        union = self.take() == "union"
        tag = self.take() if self.peek() != "{" else None
        if self.peek() != "{":
            return self.tags.setdefault(tag, Type("struct", fields=[], name=tag))
        self.take("{")
        fields, end, align, size, why = [], 0, 1, 0, "a union" if union else None
        new = self.tags.setdefault(tag, Type("struct", fields=[], name=tag)) if tag else \
            Type("struct")
        while self.peek() != "}":       # end is in bits, for the bit fields
            base, _storage = self.specifiers()
            while True:
                name, kind = (None, base) if self.peek() == ";" else self.declarator(base)
                own = kind.align
                if self.peek() == ":":
                    width, unit = self.bit_width(name, kind), kind.size * 8
                    if name is None and (width != unit or end % unit):
                        own = 1         # it does not align the structure
                    if not width or self.new_unit and end // unit != (end + width - 1) // unit:
                        end = align_up(end, unit)
                    if name is None or kind.kind == "opaque":
                        why = why or kind.why or "a bit field with no name"
                    fields.append((name, kind.copy(
                        kind="bits", glyph=False, width=width, bit=end, unit=kind.size,
                        size=-(-(end % 8 + width) // 8))))
                    end += width
                else:
                    if name is None and base.kind != "opaque" or kind.kind in ("func", "void") \
                            or not kind.size:
                        self.error("a member with no name or no size")
                    end = (align_up(-(-end // 8), kind.align) + kind.size) * 8
                    why = why or next((t.why for t in kind.leaves() if t.kind == "opaque"), None)
                    fields.append((name, kind))
                align, size = max(align, own), max(size, -(-end // 8))
                end = 0 if union else end
                if self.take() != ",":
                    self.i -= 1
                    break
            self.take(";")
        self.take("}")
        new.fields, new.size, new.align = fields, align_up(size, align), align
        if why:
            new.kind, new.fields, new.why = "opaque", None, why
        return new

    def bit_width(self, name, kind):
        self.take(":")
        tok = self.take()
        if not re.fullmatch(r"0|[1-9]\d*|0[xX][0-9A-Fa-f]+", tok):
            self.error("the width of a bit field is not a number")
        width = int(tok, 0)
        if kind.kind != "int" and kind.why != "an enum":
            self.error("a bit field must have an integer type")
        if width > kind.size * 8:
            self.error("a bit field is wider than its type")
        if not width and name is not None:
            self.error("a bit field with a name has no width")
        return width

    def enum(self):
        self.take("enum")
        if self.peek() != "{":
            self.take()
        if self.peek() == "{":
            self.skip_group("{", "}")
        return opaque(4, 4, "an enum")

    def declarator(self, base):
        while self.peek() == "*":
            self.take()
            const, fixed = None, False
            while self.peek() in ("const", "volatile", "gendata_const", "gendata_fixed"):
                if self.peek() in ("volatile", "gendata_fixed"):
                    fixed |= self.take() == "gendata_fixed"
                else:
                    const = self.const_word(const)
            base = pointer_to(base, const, fixed)
        name = inner = None
        if self.peek() == "(" and self.toks[self.i + 1:self.i + 2] in (["*"], ["("]):
            start = self.i
            self.skip_group("(", ")")
            inner = (start + 1, self.i)
        elif re.match(r"[A-Za-z_]\w*$", self.peek()) and self.peek() not in WORDS:
            name = self.take()
        base = self.suffix(base)
        if inner:
            after, self.i = self.i, inner[0]
            name, base = self.declarator(base)
            if self.i != inner[1] - 1:
                self.error("a declarator is not understood")
            self.i = after
        return name, base

    def suffix(self, base):
        if self.peek() == "[":
            self.take()
            text = ""
            while self.peek() != "]":
                text += self.take() + " "
            self.take()
            count = self.number(text) if text else None
            return array_of(self.suffix(base), count)
        if self.peek() == "(":
            self.skip_group("(", ")")
            return Type("func", elem=self.suffix(base))
        return base

    def number(self, text):
        plain = re.sub(r"\b(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\b", r"\1", text)
        if not re.fullmatch(r"(?:0[xX][0-9A-Fa-f]+|[1-9]\d*|0|<<|>>|[-+*/() ])+", plain):
            self.error(f"the array length {text.strip()!r} is not a number")
        value = eval(plain.replace("/", "//"), {"__builtins__": {}})  # digits and operators only
        if value <= 0:
            self.error(f"the array length {text.strip()!r} is not positive")
        return value


# --------------------------------------------------------------- the C file

class Source:
    """The objects of one data file."""

    def __init__(self, path, version, cpp):
        self.path = os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, "/")
        self.version = version
        cmd = shlex.split(cpp) + ["-P", "-undef", "-nostdinc", "-Iinclude"]
        cmd += [f"-DVERSION_{version.upper()}", "-D_LANGUAGE_C", "-DPSX", "-DGENDATA_SCAN", self.path]
        try:
            p = subprocess.run(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        except OSError as e:
            raise Error(f"cannot run the preprocessor {cpp!r}: {e}. Give --cpp.") from e
        if p.returncode:
            raise Error(f"the preprocessor stopped:\n{p.stderr.decode('utf-8', 'replace')}")
        parser = Parser(p.stdout.decode("utf-8"), read_tags(), version)
        parser.file()
        self.declared, self.defined, self.images = parser.declared, parser.defined, parser.images
        self.bss = parser.bss
        if bool(self.defined) == bool(self.bss):
            raise Error(f"{self.path} must define objects with DISC_INIT, or BSS objects")

    def section(self, name):
        kind = self.declared[name]
        while kind.kind == "array":
            kind = kind.elem
        return ".rodata" if kind.const else ".data"


def read_tags():
    """The purpose tags of include/disc_tags.h: {name: text}."""
    with open(os.path.join(ROOT, TAG_LIST), encoding="utf-8") as f:
        text = re.sub(r"/\*.*?\*/", "", f.read(), flags=re.S)
    tags = {}
    for line in filter(None, map(str.strip, text.splitlines())):
        m = re.fullmatch(r'DISC_TAG\(\s*([A-Z][A-Z0-9_]*)\s*,\s*"([^"]+)"\s*\)', line)
        if not m or m.group(1) in tags:
            raise Error(f"{TAG_LIST}: this line is not a new tag: {line}")
        tags[m.group(1)] = m.group(2)
    return tags


def layout_id(kind):
    """A short hash of the type. The data file and the loader table have it."""
    return hashlib.sha256(kind.text(True).encode()).hexdigest()[:12]


def type_id(kind):
    """The type for the loader table: two types with one id are the same type."""
    text = kind.text()
    return text if len(text) <= 24 else hashlib.sha256(text.encode()).hexdigest()[:12]


# ---------------------------------------------------------------- the image

class Image:
    """The retail image that holds the objects of a data file.

    With no READ it uses only the config and the symbol maps, and no disc."""

    def __init__(self, source, read=True):
        self.version = version = source.version
        m = re.match(r"src/job/(\w+)/", source.path)
        self.key = m.group(1) if m else "exe"
        self.config = config = f"config/job/{self.key}.{version}.yaml" if m else EXE_CONFIG[version]
        with open(os.path.join(ROOT, config), encoding="utf-8") as f:
            text = f.read()

        def option(key):
            return re.search(rf"^\s*{key}:\s*(\S+)", text, re.M).group(1)

        self.name = option("target_path").split("/", 2)[2]
        self.sha1 = option("sha1")
        if read:
            self.read(option("target_path"))

        code = text[text.rindex("type: code"):]
        start, self.vram = (int(re.search(rf"^\s*{k}:\s*(\S+)", code, re.M).group(1), 0)
                            for k in ("start", "vram"))
        self.delta = self.vram - start
        base = source.path[len(option("src_path")) + 1:-2]
        rows = []
        for line in code.splitlines():
            m = re.match(r"\s*- (?:\[|\{\s*start:\s*)(0x[0-9A-Fa-f]+)(?:,\s*(?:type:\s*)?([.\w]+))?"
                         r"(?:,\s*([\w./]+))?", line.split("#")[0])
            if m:
                # `# objects: NAME`: the data file NAME defines the objects of this line, and the
                # values are initializers of local variables in the C file of the line.
                owner = re.search(r"#\s*objects:\s*([\w./]+)", line)
                rows.append((int(m.group(1), 16), m.group(2), owner.group(1) if owner else m.group(3)))
        self.parts = {}         # section -> (address, end)
        for row, after in zip(rows, rows[1:]):
            if row[1] in (".data", ".rodata") and row[2] == base:
                start = row[0] + self.delta
                if row[1] in self.parts:
                    start, end = self.parts[row[1]]
                    if end != row[0] + self.delta:
                        raise Error(f"{config} has two {row[1]} lines for {base}")
                self.parts[row[1]] = (start, after[0] + self.delta)

        # All overlays load at one address, the end of the exe.
        self.overlay = self.vram if self.key != "exe" else self.overlay_base()
        self.end = self.overlay if self.key == "exe" else rows[-1][0] + self.delta

        maps = re.findall(r"^\s*- (config/\S*symbol_addrs\S*)", text, re.M)
        self.map, self.names, self.others = maps[-1], {}, {}
        for path in maps:
            self.names.update(self.read_map(path))

        # The image and the address of each object and function that the file declares.
        self.where = {}
        for name in source.declared:
            other = source.images.get(name)
            if other in (None, self.key):
                addr = self.address(name)
                if addr is not None:
                    self.where[name] = ("exe" if addr < self.overlay else self.key, addr)
                continue
            if self.key != "exe" and other != "exe":
                raise Error(f"{name} is in {other}, and this file is in {self.key}. All overlays "
                            f"load at one address, so one cannot use another.")
            addr = self.address(name, other)
            if addr is None:
                raise Error(f"{name} is not in the symbol map of {other} ({version.upper()})")
            if (addr < self.overlay) != (other == "exe"):
                raise Error(f"{name} is at 0x{addr:08X}, and that is not in {other}")
            self.where[name] = (other, addr)

    def read(self, target):
        path = os.path.join(ROOT, target.replace(
            f"build/{self.version}/", f"build/{self.version}/baserom/", 1))
        if not os.path.isfile(path):
            raise Error(f"{path} is missing. Put your disc in inputs/discs/ and run "
                        f"`make extract VERSION={self.version}`.")
        with open(path, "rb") as f:
            self.data = f.read()
        found = hashlib.sha1(self.data).hexdigest()
        if found != self.sha1:
            raise Error(f"{path} is not the retail image: its SHA-1 is {found}, "
                        f"and {self.config} has {self.sha1}")

    def overlay_base(self):
        found = set()
        for path in glob.glob(os.path.join(ROOT, "config", "job", f"*.{self.version}.yaml")):
            with open(path, encoding="utf-8") as f:
                found.add(int(re.search(r"^\s*vram:\s*(\S+)", f.read(), re.M).group(1), 0))
        if len(found) != 1:
            raise Error("the overlays do not have one load address in config/job/")
        return found.pop()

    @staticmethod
    def read_map(path):
        names = {}
        with open(os.path.join(ROOT, path), encoding="utf-8") as f:
            for line in f:
                m = re.match(r"\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", line)
                if m:
                    names[m.group(1)] = int(m.group(2), 16)
        return names

    def address(self, name, other=None):
        """The address of a name in this image, or in the image OTHER."""
        names = self.names
        if other:
            if other not in self.others:
                self.others[other] = self.read_map(
                    f"config/symbol_addrs.{self.version}.txt" if other == "exe" else
                    f"config/job/{other}.symbol_addrs.{self.version}.txt")
            names = self.others[other]
        if name in names:
            return names[name]
        # A filler object of the BSS has its address in its name (include/bss.h).
        m = re.fullmatch(r"gUnused_([0-9A-F]{8})(_jp)?", name)
        if m and (m.group(2) is not None) == (self.version == "jp"):
            return int(m.group(1), 16)
        # A name like D_8009E6AC has the US address in it.
        m = re.fullmatch(r"(?:D|func)_([0-9A-F]{8})", name)
        if m and self.version == "us":
            return int(m.group(1), 16)
        return None

    def bytes(self, addr, size):
        return self.data[addr - self.delta:addr - self.delta + size]


def place(source, image):
    """Give each object its address. Return [(name, type, address)].

    The order of the C file, the alignment rule of the compiler and the map
    must agree, and each byte of the section must belong to an object."""
    placed = []
    for section in (".rodata", ".data"):
        names = [n for n in source.defined if source.section(n) == section]
        if not names:
            if section in image.parts:
                raise Error(f"{image.config} has a {section} line for {source.path}, and the "
                            f"file defines no {'const ' if section == '.rodata' else ''}object")
            continue
        if section not in image.parts:
            raise Error(f"{image.config} has no {section} line for {source.path}")
        here, end = image.parts[section]
        for i, name in enumerate(names):
            kind = source.declared[name]
            known = image.address(name)
            if known is None:
                raise Error(f"{name} has no address on the {source.version.upper()} disc. "
                            f"Add it to {image.map}.")
            # GCC aligns each array and struct to 4 bytes (DATA_ALIGNMENT).
            align = max(kind.align, 4) if kind.kind in ("array", "struct") else kind.align
            start = align_up(here, align)
            if known != start:
                raise Error(f"{name} is at 0x{known:08X} in the map, and the C puts it at "
                            f"0x{start:08X}. Bytes with no object are not permitted: define "
                            f"them, or correct the type before {name}.")
            zero_gap(image, here, start, name)
            if kind.kind == "array" and kind.count is None:
                after = image.address(names[i + 1]) if i + 1 < len(names) else end
                if after is None:
                    raise Error(f"{name} has no length, and {names[i + 1]} has no address")
                kind = array_of(kind.elem, (after - start) // kind.elem.size)
            if not kind.size:
                raise Error(f"{name} has no size")
            here = start + kind.size
            if here > end:
                raise Error(f"{name} ends at 0x{here:08X}, after the end of the section "
                            f"(0x{end:08X})")
            placed.append((name, kind, start))
        if end - here >= 4:
            raise Error(f"no object has the bytes 0x{here:08X}-0x{end:08X}. Define them.")
        zero_gap(image, here, end, "the end of the section")
    return placed


def zero_gap(image, start, end, where):
    if any(image.bytes(start, end - start)):
        raise Error(f"the padding 0x{start:08X}-0x{end:08X} before {where} is not zero")


# --------------------------------------------------------------- the values

class Reference:
    """A pointer to an object, a part of one, or a function. The text form is
    `name[1].member`, or `image:name` when the name is in another image."""

    def __init__(self, path, cast=None, image=None):
        self.path, self.cast, self.image = path, cast, image

    def __str__(self):
        return f"{self.image}:{self.path}" if self.image else self.path


class Fixed:
    """A fixed PS1 address (include/ps1_addr.h)."""

    def __init__(self, address):
        self.address = address

    def __str__(self):
        return f"PS1_ADDR(0x{self.address:08X})"


C_INT = {1: "char", 2: "short", 4: "int"}


class Resolver:
    """Change an address to the name of what is there."""

    def __init__(self, source, image, placed):
        self.image, self.version = image, source.version
        self.objects, self.functions = {}, {}       # name -> (type, address, image)
        for name, kind, addr in placed:
            self.objects[name] = (kind, addr, image.key)
        for name, kind in source.declared.items():
            if name in self.objects or name not in image.where:
                continue
            key, addr = image.where[name]
            (self.functions if kind.kind == "func" else self.objects)[name] = (kind, addr, key)
        self.function_at = {}
        for name, (_kind, addr, key) in self.functions.items():
            self.function_at.setdefault(addr, []).append((name, key))
        # Every known name of this image and of the exe, for a message.
        near = dict(image.names)
        near.update((name, addr) for name, (_k, addr, _i) in self.objects.items())
        self.near = sorted((addr, name) for name, addr in near.items())

    def reference(self, path, key, cast=None):
        return Reference(path, cast, None if key == self.image.key else key)

    def find(self, addr, target, where):
        if target.kind == "func":
            found = self.function_at.get(addr, [])
            if len(found) > 1:
                raise Error(f"{where} points to 0x{addr:08X}, and these functions are all there: "
                            f"{', '.join(f'{k}:{n}' for n, k in found)}. Declare only the correct one.")
            if found:
                return self.reference(*found[0])
            raise Error(f"{where} points to 0x{addr:08X}, and no function that the file "
                        f"declares is there.{self.hint(addr)}")
        found, wrong = [], None
        for name, (kind, start, key) in self.objects.items():
            if not start <= addr < start + max(kind.size, 1):
                continue
            part = self.descend(name, kind, addr - start, target)
            if part is None:
                wrong = wrong or (name, kind, addr - start)
                continue
            path, there = part
            cast = None
            if target.kind == "void":
                cast = "void"
            elif target.kind == "int" and (target.size == 1 or there.signed != target.signed):
                cast = f"{'signed' if target.signed else 'unsigned'} {C_INT[target.size]}"
            found.append(self.reference(path, key, cast))
        if len({r.image for r in found}) > 1:
            raise Error(f"{where} points to 0x{addr:08X}, and objects of more than one image are "
                        f"there: {', '.join(map(str, found))}. Declare only the correct one.")
        if found:
            return found[0]
        if wrong:
            name, kind, offset = wrong
            path, rest = part_at(kind, offset)
            raise Error(f"{where} points to 0x{addr:08X}. That is {name}{path}"
                        f"{f' and {rest} bytes' if rest else ''}, and no part of the type "
                        f"{target.label()} starts there. Correct the type of {name} or of the pointer.")
        raise Error(f"{where} points to 0x{addr:08X}, and no object that the file declares is "
                    f"there.{self.hint(addr)}")

    def hint(self, addr):
        image = self.image
        if not 0x80010000 <= addr < image.overlay and not (
                image.key != "exe" and image.overlay <= addr < image.end):
            if image.key == "exe" and image.overlay <= addr < 0x80200000:
                return (" It is in the memory of the overlays: declare the target with IN_IMAGE, or "
                        "mark the pointer with PS1_FIXED if the game loads a file there.")
            return (" It is not in the exe or in this image. If it is a fixed address, mark the "
                    "pointer with PS1_FIXED. If not, the type is wrong.")
        near = [n for a, n in self.near if a == addr]
        if near:
            return f" The map has {near[0]}: declare it in the header."
        before = self.symbol(addr)
        return (f" The nearest name before it is {before[0]}, {before[1]} bytes before. Declare that "
                f"object with its length, or give the target its own name." if before else "")

    def symbol(self, addr):
        """The nearest name at or before an address: (name, offset)."""
        i = bisect.bisect_right(self.near, (addr, "~"))
        return (self.near[i - 1][1], addr - self.near[i - 1][0]) if i else None

    def fixed(self, addr, where):
        if 0x80010000 <= addr < self.image.overlay or (
                self.image.key != "exe" and self.image.overlay <= addr < self.image.end):
            raise Error(f"{where} has the mark PS1_FIXED, and 0x{addr:08X} is in the exe or in this "
                        f"image. Remove the mark, and declare the target.")
        return Fixed(addr)

    def descend(self, path, kind, offset, target):
        """The part at OFFSET with the type TARGET: (path, type), or None. A
        pointer to void takes the largest part that starts there. A pointer to
        a byte takes a byte, or the smallest part that starts there. A pointer
        to a number takes a number of the same size."""
        if offset == 0 and (target.kind == "void" or kind.text() == target.text()):
            return path, kind
        found = None
        if kind.kind == "array":
            index, rest = divmod(offset, kind.elem.size)
            found = self.descend(f"{path}[{index}]", kind.elem, rest, target)
        elif kind.kind == "struct":
            for name, field, at in members(kind):       # a bit field has no address
                if at <= offset < at + field.size and field.kind != "bits":
                    found = self.descend(f"{path}.{name}", field, offset - at, target)
        if found is None and offset == 0 and target.kind == "int" and (
                target.size == 1 or kind.kind == "int" and kind.size == target.size):
            return path, kind
        return found

    def address(self, text):
        """The PS1 address of a reference, the opposite of find()."""
        m = re.fullmatch(r"(?:(\w+):)?(\w+)((?:\[\d+\]|\.\w+)*)", text)
        name = m and m.group(2)
        entry = self.functions.get(name) if m and not m.group(3) else None
        entry = entry or self.objects.get(name)
        if not entry or (m.group(1) or self.image.key) != entry[2]:
            raise Error(f"the reference {text!r} goes to no object")
        offset = offset_of(entry[0], m.group(3))
        if offset is None:
            raise Error(f"the reference {text!r} goes to no part of {name}")
        return entry[1] + offset


def offset_of(kind, path):
    """The offset of a path like `[3].x` in a type, or None. A bit field has no
    address, so its path gives None."""
    found = part_of(kind, path)
    return found[1] if found and found[0].kind != "bits" else None


def part_of(kind, path):
    """The type and the offset of a path, or None. For a bit field it is the
    offset of its first byte."""
    offset = 0
    for index, member in re.findall(r"\[(\d+)\]|\.(\w+)", path):
        if member:
            found = [(f, o) for n, f, o in members(kind) if n == member] if kind.fields else []
            if not found:
                return None
            kind, at = found[0]
            offset += at
        else:
            if kind.kind != "array" or kind.count and int(index) >= kind.count:
                return None
            kind = kind.elem
            offset += int(index) * kind.size
    return kind, offset


def part_at(kind, offset):
    """The smallest part that holds an offset: (path, bytes after its start)."""
    if kind.kind == "array" and kind.elem.size:
        index, rest = divmod(offset, kind.elem.size)
        path, rest = part_at(kind.elem, rest)
        return f"[{index}]{path}", rest
    if kind.kind == "struct":
        for name, field, at in members(kind):
            if at <= offset < at + field.size:
                path, rest = part_at(field, offset - at)
                return f".{name}{path}", rest
    return "", offset


def members(kind):
    """Each member with its offset. A bit field has the offset of its first byte,
    and that byte can have bits of other members too."""
    offset = 0
    for name, field in kind.fields:
        if field.kind == "bits":
            yield name, field, field.bit // 8
            offset = -(-(field.bit + field.width) // 8)
            continue
        offset = align_up(offset, field.align)
        yield name, field, offset
        offset += field.size


def is_link(name, kind):
    """A member with the link of a GPU packet in its low 24 bits: the tag of a packet."""
    if kind.kind == "bits":
        return name in ("p", "addr") and kind.width == 24 and kind.bit % 32 == 0
    return name == "tag" and kind.kind == "int" and kind.size == 4


def bit_mask(field):
    """The bits of a bit field in the bytes that it touches."""
    return ((1 << field.width) - 1) << field.bit % 8


def raw_bits(field, data):
    """The bits of a bit field as a number with no sign. DATA starts at its first byte."""
    return (int.from_bytes(data[:field.size], "little") & bit_mask(field)) >> field.bit % 8


FLOAT_MAX = (2 - 2 ** -23) * 2.0 ** 127


def short_float(data, where):
    """The number with the fewest decimal digits that gives these 4 bytes again,
    when a reader makes a double and then a float from it. It is never larger
    than the largest float, so a reader can check the range first."""
    value, = struct.unpack("<f", data)
    if not abs(value) <= FLOAT_MAX:
        raise Error(f"{where} is an infinity or not a number (NaN). JSON has no form for it.")
    if not value:
        return value            # 0.0, or -0.0 with its sign
    exact = decimal.Decimal(value)
    for digits in range(1, 10):     # 9 digits are sufficient for each float
        found = []
        for rounding in (decimal.ROUND_FLOOR, decimal.ROUND_CEILING):
            near = decimal.Context(prec=digits, rounding=rounding).plus(exact)
            if abs(near) <= FLOAT_MAX and struct.pack("<f", float(near)) == data:
                found.append(near)
        if found:
            return float(min(found, key=lambda near: abs(near - exact)))
    raise Error(f"{where}: no decimal number gives the bits of this float again")


def decode(kind, data, resolver, where):
    """Change PS1 bytes to a tree of lists, dictionaries, numbers and references."""
    if kind.kind == "int":
        return int.from_bytes(data[:kind.size], "little", signed=kind.signed)
    if kind.kind == "float":
        return short_float(data[:kind.size], where)
    if kind.kind == "bits":
        value = raw_bits(kind, data)
        return value - (1 << kind.width) if kind.signed and value >> kind.width - 1 else value
    if kind.kind == "ptr":
        value = int.from_bytes(data[:4], "little")
        if not value:
            return None
        return resolver.fixed(value, where) if kind.fixed else resolver.find(value, kind.elem, where)
    if kind.kind == "array":
        size = kind.elem.size
        return [decode(kind.elem, data[i * size:(i + 1) * size], resolver, f"{where}[{i}]")
                for i in range(kind.count)]
    tree, rest = {}, bytearray(data[:kind.size])
    for name, field, offset in members(kind):
        end = offset + field.size
        tree[name] = decode(field, data[offset:end], resolver, f"{where}.{name}")
        left = int.from_bytes(rest[offset:end], "little") & ~bit_mask(field) if field.kind == "bits" else 0
        rest[offset:end] = left.to_bytes(field.size, "little")
    if any(rest):
        at = next(i for i, byte in enumerate(rest) if byte)
        raise Error(f"the padding of {where} is not zero: byte {at} has bits that no member has")
    return tree


def encode(kind, value, resolver, where, text):
    """Change a value of a JSON file back to PS1 bytes."""
    if kind.kind == "int":
        if type(value) is not int:
            raise Error(f"{where} is not a number")
        try:
            return value.to_bytes(kind.size, "little", signed=kind.signed)
        except OverflowError as e:
            raise Error(f"{where} does not fit its type") from e
    if kind.kind == "float":
        # JSON has -0.0, and the integer -0 has no sign. So a float has a point or an exponent.
        if type(value) is not float:
            raise Error(f"{where} is not a number with a decimal point or an exponent")
        if not abs(value) <= FLOAT_MAX:         # a NaN stops here too
            raise Error(f"{where} does not fit its type")
        return struct.pack("<f", value)
    if kind.kind == "bits":
        if type(value) is not int:
            raise Error(f"{where} is not a number")
        low = -(1 << kind.width - 1) if kind.signed else 0
        if not low <= value < low + (1 << kind.width):
            raise Error(f"{where} does not fit its {kind.width} bits")
        return (value << kind.bit % 8 & bit_mask(kind)).to_bytes(kind.size, "little")
    if kind.kind == "ptr":
        if value is not None and not isinstance(value, str):
            raise Error(f"{where} is not a reference")
        if value is None:
            return bytes(4)
        m = re.fullmatch(r"PS1_ADDR\(0x([0-9A-F]{8})\)", value)
        if bool(m) != kind.fixed:
            raise Error(f"{where} is {value!r}: a PS1_FIXED pointer has PS1_ADDR(0x...), and no "
                        f"other pointer has it")
        return struct.pack("<I", int(m.group(1), 16) if m else resolver.address(value))
    if kind.is_text():
        value = text.codes(value, kind, where)
    if kind.kind == "array":
        if not isinstance(value, list) or len(value) != kind.count:
            raise Error(f"{where} does not have {kind.count} elements")
        return b"".join(encode(kind.elem, v, resolver, f"{where}[{i}]", text)
                        for i, v in enumerate(value))
    if not isinstance(value, dict) or set(value) != {n for n, _t in kind.fields}:
        raise Error(f"{where} does not have the members of its type")
    out = 0             # bit fields share bytes, so this is one number
    for name, field, offset in members(kind):
        part = encode(field, value[name], resolver, f"{where}.{name}", text)
        out |= int.from_bytes(part, "little") << offset * 8
    return out.to_bytes(kind.size, "little")


class Text:
    """The glyph text of a data file: decoded text, or raw codes.

    tools/native/textcodec.py has the code maps: decode(codes, disc) and
    encode(text, disc, signed=, count=). A TextError of it is a ValueError.
    MODE is "decoded" or "raw"."""

    def __init__(self, mode, version):
        self.mode, self.version, self.codec = mode, version, None

    def load(self, where):
        if self.codec is None:
            path = os.path.join(ROOT, "tools", "native", "textcodec.py")
            if not os.path.isfile(path):
                raise Error(f"{where} is glyph text, and the module tools/native/textcodec.py is "
                            f"missing. It changes the codes to text. `--text raw` keeps the codes.")
            spec = importlib.util.spec_from_file_location("textcodec", path)
            self.codec = importlib.util.module_from_spec(spec)
            sys.modules["textcodec"] = self.codec
            spec.loader.exec_module(self.codec)
        return self.codec

    def string(self, codes, kind, where):
        """The form of an array of codes in the data file."""
        if self.mode == "raw":
            return codes
        codec = self.load(where)
        if not codec.is_codec_shaped(kind.elem.size):
            raise Error(f"{where} has a Glyph mark, and an element of {kind.elem.size} bytes cannot "
                        f"hold a glyph code")
        try:
            text = codec.decode(codes, self.version)
            again = codec.encode(text, self.version, signed=kind.elem.signed)
        except ValueError as e:
            raise Error(f"tools/native/textcodec.py cannot change {where} to text: {e}") from e
        if again != codes:
            at = next((i for i, (a, b) in enumerate(zip(again, codes)) if a != b),
                      min(len(again), len(codes)))
            raise Error(f"tools/native/textcodec.py does not give the codes of {where} again: the "
                        f"first difference is at code {at}")
        return text

    def codes(self, value, kind, where):
        """The codes of a value of the data file, the opposite of string()."""
        if self.mode == "raw":
            return value
        if not isinstance(value, str):
            raise Error(f"{where} is not text")
        try:
            return self.load(where).encode(value, self.version, signed=kind.elem.signed,
                                           count=kind.count)
        except ValueError as e:
            raise Error(f"tools/native/textcodec.py cannot change {where} to codes: {e}") from e


# ------------------------------------------------- numbers that look like addresses

class Twin:
    """The same data file on the other disc. It is evidence, and not a need."""

    def __init__(self, source, resolver, cpp):
        version = "jp" if source.version == "us" else "us"
        self.disc, self.why, self.objects, self.pairs = version.upper(), None, {}, []
        try:
            other = Source(source.path, version, cpp)
            self.image = Image(other)
            placed = place(other, self.image)
            self.objects = {name: (kind, addr) for name, kind, addr in placed}
        except Error as e:
            self.why = str(e)
            return
        # (address here, address on the other disc, name) of each name with both.
        for name in {n for _a, n in resolver.near} | set(self.image.names):
            here = resolver.objects[name][1] if name in resolver.objects else \
                resolver.image.address(name)
            there = self.objects[name][1] if name in self.objects else self.image.address(name)
            if here is not None and there is not None:
                self.pairs.append((here, there, name))
        self.pairs.sort()

    def word(self, name, path, bits=False):
        """The word at the same place of the same object, or None. With BITS the
        path goes to a bit field, and the word is only the bits of that field."""
        if name not in self.objects:
            return None
        kind, addr = self.objects[name]
        found = part_of(kind, path)
        if found is None:
            return None
        part, offset = found
        if bits:
            return raw_bits(part, self.image.bytes(addr + offset, part.size)) if part.kind == "bits" else None
        if offset + 4 > kind.size:
            return None
        return struct.unpack("<I", self.image.bytes(addr + offset, 4))[0]


def is_ram(word):
    return 0x80010000 <= word < 0x80800000


def is_io(word):
    """The scratchpad and the hardware registers."""
    return 0x1F800000 <= word < 0x1F803000 or 0xBF801000 <= word < 0xBF803000


def address_warnings(placed, image, twin):
    """Each word of a number type that looks like an address, with the evidence
    of the other disc. A number of 1 or 2 bytes needs that evidence, and so does
    a bit field of less than 24 bits. A wider one can hold an address alone.

    Return {(object, class of the evidence): [warning]}."""
    out = {}

    def warn(group, warning):
        out.setdefault((name, group), []).append(warning)

    for name, kind, start in placed:
        data = image.bytes(start, kind.size)
        first = -start % 4
        for i, (word,) in enumerate(struct.iter_unpack("<I", data[first:first + (kind.size - first) // 4 * 4])):
            if not is_ram(word) and not is_io(word):
                continue
            offset = first + i * 4
            path, rest = part_at(kind, offset)
            leaf = leaf_at(kind, offset)
            if leaf is None or leaf.kind == "ptr" and not leaf.fixed:
                continue
            other = twin.word(name, path) if not rest else None
            if leaf.kind == "ptr":
                if other is not None and other != word:
                    warn("mark", f"{name}{path} has the mark PS1_FIXED, and the {twin.disc} disc has "
                               f"0x{other:08X} in place of 0x{word:08X}. Is it the address of an object?")
                continue
            proof = pointer_proof(word, other, image, twin)
            where = f"{name}{path} ({leaf.text()}) holds 0x{word:08X}"
            if (word, other) == (image.overlay, twin.image.overlay if other is not None else None):
                warn("base", f"{where}, the load address of the overlays on each disc.")
            elif proof:
                warn("address", f"{where}. It is an address: {proof}. Give it a pointer type.")
            elif leaf.size == 4 and leaf.kind != "bits" and other == word:
                warn("same", f"{where}, the same on the two discs. It is a number or a fixed address. "
                           f"For a fixed address, use a pointer with PS1_FIXED.")
            elif leaf.size == 4 and leaf.kind != "bits":
                why = (f"the {twin.disc} disc has 0x{other:08X} there" if other is not None else
                       f"there is no evidence from the {twin.disc} disc")
                warn("no proof", f"{where}. It looks like an address, and {why}.")
        # The tag word of a PS1 primitive has the low 24 bits of an address.
        for path, field, offset in wide_bits(kind):
            bits = raw_bits(field, data[offset:offset + field.size])
            word, other = bits | 0x80000000, twin.word(name, path, True)
            if not is_ram(word):
                continue
            proof = pointer_proof(word, None if other is None else other | 0x80000000, image, twin)
            where = f"{name}{path} ({field.text()}) holds 0x{bits:X}, the low bits of 0x{word:08X}"
            if proof:
                warn("address", f"{where}. It is an address: {proof}. A bit field cannot be a "
                                f"reference, so this number is wrong on a host.")
            elif other == bits:
                warn("same", f"{where}, the same on the two discs. It is a number or a fixed address.")
            else:
                why = (f"the {twin.disc} disc has 0x{other:X} there" if other is not None else
                       f"there is no evidence from the {twin.disc} disc")
                warn("no proof", f"{where}. It looks like an address, and {why}.")
    return out


def wide_bits(kind, path="", offset=0):
    """Each bit field of 24 bits or more: (path, type, offset of its first byte)."""
    if not any(t.kind == "bits" and t.width >= 24 for t in kind.leaves()):
        return
    if kind.kind == "bits":
        yield path, kind, offset
    elif kind.kind == "array":
        for i in range(kind.count):
            yield from wide_bits(kind.elem, f"{path}[{i}]", offset + i * kind.elem.size)
    else:
        for name, field, at in members(kind):
            yield from wide_bits(field, f"{path}.{name}", offset + at)


def leaf_at(kind, offset):
    """The number or pointer type that holds an offset. None: padding."""
    while kind.kind in ("array", "struct"):
        if kind.kind == "array":
            offset, kind = offset % kind.elem.size, kind.elem
            continue
        for _name, field, at in members(kind):
            if at <= offset < at + field.size:
                offset, kind = offset - at, field
                break
        else:
            return None
    return kind


def pointer_proof(word, other, image, twin):
    if other is None or other == word or not is_ram(word) or not is_ram(other):
        return None
    i = bisect.bisect_right(twin.pairs, (word, 1 << 32))
    if i:
        here, there, name = twin.pairs[i - 1]
        if word - here == other - there < 0x2000:
            plus = f" and {word - here} bytes" if word != here else ""
            return f"on each disc it is the place of {name}{plus}"
    if image.vram <= word < image.end and twin.image.vram <= other < twin.image.end:
        return f"on each disc it goes into {image.key}, and the {twin.disc} disc has 0x{other:08X}"
    return None


# --------------------------------------------------------------- the outputs

def c_text(kind, value, depth=1):
    if kind.kind == "float":
        return f"{value!r}f"
    if kind.kind in ("int", "bits"):
        if kind.signed and value == -0x80000000:
            return "(-0x7FFFFFFF - 1)"
        return f"0x{value:X}" + ("U" if (kind.unit or kind.size) == 4 else "") if not kind.signed else str(value)
    if kind.kind == "ptr":
        if value is None:
            return "0"
        if isinstance(value, Fixed) or kind.elem.kind == "func":
            return str(value) if isinstance(value, Fixed) else value.path
        return (f"({value.cast} *)" if value.cast else "") + "&" + value.path
    parts = ([c_text(kind.elem, v, depth + 1) for v in value] if kind.kind == "array" else
             [c_text(field, value[name], depth + 1) for name, field in kind.fields])
    pad = "    " * depth
    simple = kind.kind == "struct" or kind.elem.kind in ("int", "float", "ptr")
    step = 8 if simple else 1
    if len(parts) <= step:
        return "{ " + ", ".join(parts) + " }"
    lines = [pad + ", ".join(parts[i:i + step]) for i in range(0, len(parts), step)]
    return "{ \\\n" + ", \\\n".join(lines) + " }"


def write_values(source, image, objects):
    out = [f"/* Values of {source.path} from {image.name} ({source.version.upper()} disc).",
           "   This is game data. tools/native/gendata.py wrote it. Never commit it. */"]
    for name, kind, value in objects:
        out.append(f"#define {name}_VALUE {c_text(kind, value)}")
    return "\n".join(out) + "\n"


def json_value(kind, value, text, where):
    if isinstance(value, (Reference, Fixed)):
        return str(value)
    if kind.is_text():
        return text.string(value, kind, where)
    if kind.kind == "array":
        return [json_value(kind.elem, v, text, f"{where}[{i}]") for i, v in enumerate(value)]
    if kind.kind == "struct":
        return {n: json_value(t, value[n], text, f"{where}.{n}") for n, t in kind.fields}
    return value


def json_text(kind, value):
    """Compact JSON with short lines, so that a diff shows the element."""
    def one(v):
        return json.dumps(v, separators=(", ", ": "), ensure_ascii=False, allow_nan=False)
    if not isinstance(value, list):
        return one(value)
    step = 16 if kind.elem.kind in ("int", "float") else 1
    if len(value) <= step:
        return one(value)
    lines = [", ".join(one(v) for v in value[i:i + step]) for i in range(0, len(value), step)]
    return "[\n      " + ",\n      ".join(lines) + "\n    ]"


def json_rows(source, rows):
    """ROWS are the (name, type, value in JSON form) of the objects. Return [(tag, text of the row)]."""
    return [(source.defined[name], f'      {json.dumps(name)}: {{\n      "type": {json.dumps(kind.label())}, '
             f'"layout": "{layout_id(kind)}",\n      "value": {json_text(kind, value)}\n      }}')
            for name, kind, value in rows]


def json_head(version, tag, mode):
    """The members at the start of each group file."""
    return {"format": FORMAT, "format_version": FORMAT_VERSION, "disc": version, "group": tag, "text": mode}


def group_file(tag):
    return tag.lower() + ".json"


def group_files(version, mode, parts):
    """The group files, {name: text}. A group has the objects with one tag, of all images.

    PARTS has (image, SHA-1 of the image, json_rows()) for each C file, in the order of the output."""
    files = {}
    for tag in read_tags():
        images = {}
        for image, sha1, rows in parts:
            found = [row for its_tag, row in rows if its_tag == tag]
            if found:
                images.setdefault(image, (sha1, []))[1].extend(found)
        if not images:
            continue
        lines = [f"  {json.dumps(k)}: {json.dumps(v)}," for k, v in json_head(version, tag, mode).items()]
        blocks = [f'    "{image}": {{\n    "image_sha1": "{sha1}",\n    "objects": {{\n' + ",\n".join(rows) + "\n    }\n    }"
                  for image, (sha1, rows) in images.items()]
        files[group_file(tag)] = "\n".join(["{"] + lines + ['  "images": {']) + "\n" + ",\n".join(blocks) + "\n  }\n}\n"
    return files


def unique(pairs):
    """An object of a JSON file. JSON permits a name two times, and we do not."""
    tree = dict(pairs)
    if len(tree) != len(pairs):
        names = [k for k, _v in pairs]
        raise Error(f"the name {next(k for k in names if names.count(k) > 1)!r} is there two times")
    return tree


def read_groups(paths, version, mode):
    """Read group files. Return {image: {object: (path, tag, SHA-1 of the image, row)}}."""
    images = {}
    for path in paths:
        try:
            with open(path, encoding="utf-8") as f:
                tree = json.load(f, object_pairs_hook=unique)
        except (OSError, ValueError, Error) as e:
            raise Error(f"{path}: {e}") from e
        tag = tree.get("group")
        if tag not in read_tags():
            raise Error(f"{path}: the group {tag!r} is not a tag of {TAG_LIST}")
        for key, value in json_head(version, tag, mode).items():
            if tree.get(key) != value:
                hint = " (--text)" if key == "text" else ""
                raise Error(f"{path}: {key} is {tree.get(key)!r}, not {value!r}{hint}")
        for image, part in tree["images"].items():
            for name, row in part["objects"].items():
                if name in images.setdefault(image, {}):
                    raise Error(f"{path}: {image}:{name} is in two files")
                images[image][name] = path, tag, part["image_sha1"], row
    return images


def check_json(paths, source, image, placed, resolver, text):
    """All files together must have each object of the C file one time."""
    rows = read_groups(paths, source.version, text.mode).get(image.key, {})
    for name, kind, addr in placed:
        if name not in rows:
            raise Error(f"{', '.join(paths)}: {name} has no value")
        path, tag, sha1, row = rows[name]
        if tag != source.defined[name]:
            raise Error(f"{path}: the tag of {name} is not {source.defined[name]}")
        if sha1 != image.sha1:
            raise Error(f"{path}: the SHA-1 of the image {image.key} is {sha1}, not {image.sha1}")
        if row["layout"] != layout_id(kind):
            raise Error(f"{path}: the type of {name} is not the type in the C. Write the file again.")
        if encode(kind, row["value"], resolver, name, text) != image.bytes(addr, kind.size):
            raise Error(f"{path}: {name} does not have the bytes of the disc")


def write_table(source, image):
    """The table for the loader. The host compiler gives each size and offset.

    A BSS file gives a table with the same form, and the loader does not use it.
    state_file.c reads the PS1 sizes, offsets and addresses of the two."""
    out = [f"/* The table of {source.path}. tools/native/gendata.py wrote it.",
           "   It has no value from the disc. It includes the C file, so do not",
           "   compile that file a second time. */",
           '#include "gendata_table.h"', "#define DISC_DATA_LOADER",
           f'#include "{source.path}"', ""]
    seen = {}

    def type_row(kind, expr):
        # A pointer keeps the type of its target: data_make.c finds the part with that type.
        key = f"*{kind.fixed} {kind.elem.text()}" if kind.kind == "ptr" else kind.text(True)
        if key in seen:
            return seen[key]
        size, count, elem, fields, target = f"sizeof({expr})", 0, "0", "0", "0"
        if kind.kind == "int":
            code = "DATA_INT" if kind.signed else "DATA_UINT"
        elif kind.kind == "float":
            code = "DATA_FLOAT"
        elif kind.kind == "bits":       # sizeof cannot read a bit field
            code, size, count = "DATA_INT_BITS" if kind.signed else "DATA_UINT_BITS", "0", kind.width
        elif kind.kind == "ptr":
            code = "DATA_PS1_ADDR" if kind.fixed else \
                "DATA_FUNC" if kind.elem.kind == "func" else "DATA_PTR"
            if code == "DATA_PTR":
                target = f'"{type_id(kind.elem)}"'
        elif kind.kind == "array":
            code = "DATA_TEXT" if kind.is_text() else "DATA_ARRAY"
            elem = "&" + type_row(kind.elem, f"({expr})[0]")
            count = kind.count or 0
            size = size if kind.count else "0"
        elif kind.kind == "opaque":
            code = "DATA_OPAQUE"
        else:
            code = "DATA_STRUCT"
            rows = [(n, type_row(t, f"({expr}).{n}"), at, t.bit % 8 if t.kind == "bits" else 0, int(is_link(n, t)))
                    for n, t, at in members(kind)]
            count, fields = len(rows), f"fields_{len(seen)}"
            setters = {}        # a bit field has no address, so C code must write and read it
            for n, t in kind.fields:
                if t.kind == "bits":
                    setters[n] = f"set_{len(seen)}_{n}, get_{len(seen)}_{n}"
                    out.append(f"static int set_{len(seen)}_{n}(void *at, long long value) "
                               f"{{ __typeof__({expr}) *to = at; to->{n} = value; return to->{n} == value; }}")
                    out.append(f"static long long get_{len(seen)}_{n}(const void *at) "
                               f"{{ const __typeof__({expr}) *from = at; return from->{n}; }}")
            out.append(f"static const DataField {fields}[] = {{")
            out.extend(f'    {{ "{n}", 0, &{t}, {setters[n]}, {at}, {bit}, {link} }},' if n in setters else
                       f'    {{ "{n}", __builtin_offsetof(__typeof__({expr}), {n}), &{t}, 0, 0, {at}, {bit}, {link} }},'
                       for n, t, at, bit, link in rows)
            out.append("};")
        name = seen[key] = f"type_{len(seen)}"
        out.append(f"static const DataType {name} = {{ {code}, {size}, {count}, {elem}, {fields}, {kind.size}, "
                   f'"{type_id(kind)}", {target} }};')
        return name

    pointers = any(source.declared[n].has("ptr") for n in source.defined)
    calls = any(source.declared[n].has("funcptr") for n in source.defined)
    objects, functions = [], []
    for name, kind in source.declared.items():
        fill = name in source.defined
        own = fill or name in source.bss
        if source.bss and not own:
            continue
        if own and name not in image.where:
            raise Error(f"{name} has no address on the {source.version.upper()} disc. Add it to {image.map}.")
        if name not in image.where:
            continue            # it has no address, so no value can go to it
        key = image.key if own else image.where[name][0]
        address = f"0x{image.where[name][1]:08X}u"
        if kind.kind == "func":
            if calls:
                functions.append(f'    {{ "{key}", "{name}", (void (*)(void)){name}, {address} }},')
        elif own or pointers:
            if own and kind.kind == "array" and kind.count is None:
                raise Error(f"{name} has no length in the C, so the host cannot give it memory. "
                            f"Write the length.")
            row = type_row(kind, name)
            # A host can have another layout for a pointer and for a bit field.
            if own and not any(t.kind in ("ptr", "bits") for t in kind.leaves()):
                out.append(f"extern char layout_check[(sizeof({name}) == {kind.size}) ? 1 : -1];")
            tag = f'"{source.defined[name]}"' if fill else "0"
            objects.append(f'    {{ "{key}", "{name}", {tag}, "{layout_id(kind)}", (void *)&{name}, '
                           f'&{row}, {int(fill)}, {address}, "{kind.label()}" }},')
    # A native program has the tables of the two discs.
    ident = f"{source.version}_" + re.sub(r"\W", "_", source.path[4:-2])
    out += ["static const DataObject objects[] = {"] + objects + ["};"]
    if functions:
        out += ["static const DataFunction functions[] = {"] + functions + ["};"]
    out += [f"extern const DataTable gDataTable_{ident};",
            f"const DataTable gDataTable_{ident} = {{",
            f'    {FORMAT_VERSION}, "{source.version}", "{image.key}",',
            f'    "{image.sha1}",', f'    "{source.path}",',
            f"    objects, {len(objects)}, {'functions' if functions else '0'}, {len(functions)}", "};"]
    return "\n".join(out) + "\n"


# ----------------------------------------------------------------- commands

def write_file(path, text):
    full, root = os.path.realpath(path), os.path.realpath(ROOT)
    if full.startswith(root + os.sep) and not full.startswith(os.path.join(root, "build", "")):
        raise Error(f"{path} is in the repo and not in build/. Game data must not go there.")
    os.makedirs(os.path.dirname(full), exist_ok=True)
    with open(full, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


class Reading:
    """The objects of one C file, with their values from the image of the disc."""

    def __init__(self, path, version, cpp, mode):
        self.source = source = Source(path, version, cpp)
        self.image = image = Image(source)
        self.placed = place(source, image)
        self.resolver = Resolver(source, image, self.placed)
        self.text = Text(mode, version)
        self.cpp = cpp
        self.objects, self.rows = [], []
        for name, kind, addr in self.placed:
            data = image.bytes(addr, kind.size)
            value = decode(kind, data, self.resolver, name)
            row = json_value(kind, value, self.text, name)
            if encode(kind, row, self.resolver, name, self.text) != data:
                raise Error(f"{name} does not give its own bytes again")
            self.objects.append((name, kind, value))
            self.rows.append((name, kind, row))

    def warnings(self):
        """The number of words that look like addresses, and the messages about them."""
        twin = Twin(self.source, self.resolver, self.cpp)
        warnings = address_warnings(self.placed, self.image, twin)
        lines = []
        for (name, _group), found in warnings.items():
            more = f" More words of {name} like this: {len(found) - 1}." * (len(found) > 1)
            lines.append(f"gendata: warning: {found[0]}{more}")
        if warnings and twin.why:
            lines.append(f"gendata: warning: the {twin.disc} disc gives no evidence: {twin.why}")
        return sum(map(len, warnings.values())), lines

    def part(self):
        """The part of this C file for group_files()."""
        return self.image.key, self.image.sha1, json_rows(self.source, self.rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("values", "json", "table", "check"))
    parser.add_argument("file", help="the data file, for example src/job/o1/data.c")
    parser.add_argument("--version", choices=("us", "jp"), default="us", help="the disc")
    parser.add_argument("--out", help="the output file. For json: a folder. Not for check")
    parser.add_argument("--data", nargs="+", help="check: also check these group files")
    parser.add_argument("--text", choices=("decoded", "raw"), default="decoded",
                        help="json and check: glyph text as decoded text (default), or as raw codes")
    parser.add_argument("--cpp", default="cpp", help="the C preprocessor (default: cpp)")
    args = parser.parse_args()
    if (args.command == "check") == bool(args.out):
        parser.error("give --out for values, json and table, and not for check")
    if args.data and args.command != "check":
        parser.error("--data is for check only")
    try:
        if args.command == "table":
            source = Source(args.file, args.version, args.cpp)
            write_file(args.out, write_table(source, Image(source, read=False)))
            return 0
        # The PS1 build needs no code map, so `values` does not change the text.
        read = Reading(args.file, args.version, args.cpp, "raw" if args.command == "values" else args.text)
        if args.command == "values":
            write_file(args.out, write_values(read.source, read.image, read.objects))
            return 0
        count, warnings = read.warnings()
        for line in warnings:
            print(line, file=sys.stderr)
        if args.command == "json":
            files = group_files(args.version, args.text, [read.part()])
            old = {os.path.basename(p) for p in glob.glob(os.path.join(glob.escape(args.out), "*.json"))} - set(files)
            if old:
                raise Error(f"{min(old)} in {args.out} is from another run. Use an empty folder.")
            for name, text in files.items():
                write_file(os.path.join(args.out, name), text)
            return 0
        if args.data:
            check_json(args.data, read.source, read.image, read.placed, read.resolver, read.text)
        size = sum(kind.size for _n, kind, _a in read.placed)
        print(f"ok: {read.source.path} ({args.version}): {len(read.placed)} objects, {size} bytes, "
              f"{count} words that look like addresses")
        return 0
    except Error as e:
        print(f"gendata: {args.file}: {e}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())

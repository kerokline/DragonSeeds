#!/usr/bin/env python3
"""Take the values of the game's data objects from the disc image.

    python3 tools/native/gendata.py values FILE.c --version us --out OUT.h
    python3 tools/native/gendata.py json   FILE.c --version us --out OUT.json
    python3 tools/native/gendata.py table  FILE.c --version us --out OUT.c
    python3 tools/native/gendata.py check  FILE.c --version us [--data FILE.json]

FILE.c is a data file, for example src/job/o1/data.c. It defines each object
with DISC_INIT and holds no value (docs/native-data.md). The tool reads the
types and the names from this C file, so there is no second description.

    values  writes the C initializers for the PS1 build. `make` runs it.
    json    writes the normalized data file for a native build.
    table   writes the C table that a native loader needs. It needs no disc.
    check   reads the image, writes nothing, and tests each object. With
            --data it also changes the JSON file back to PS1 bytes and
            compares them with the image.

`values` and `json` write game data. Keep the output in build/. The tool does
not write it to a folder that git can hold. It needs Python 3.8, a C
preprocessor (--cpp), and for all commands but `table` the extracted image in
build/<version>/baserom/.
"""
import argparse
import hashlib
import json
import os
import re
import shlex
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE_CONFIG = {"us": "config/slus_007.34.yaml", "jp": "config/slps_015.14.yaml"}
FORMAT, FORMAT_VERSION = "dragon-seeds-data", 1


class Error(Exception):
    pass


# ----------------------------------------------------------------- the types

class Type:
    """kind: int, ptr, array, struct, func, void. size and align are for PS1."""

    def __init__(self, kind, size=0, align=1, signed=False, elem=None, count=None,
                 fields=None, name=None, const=False):
        self.kind, self.size, self.align, self.signed = kind, size, align, signed
        self.elem, self.count, self.fields = elem, count, fields
        self.name, self.const = name, const

    def copy(self, **changes):
        new = Type(None)
        new.__dict__.update(self.__dict__)
        new.__dict__.update(changes)
        return new

    def text(self):
        """The type with its member names, the same on each machine."""
        if self.kind == "int":
            return ("s" if self.signed else "u") + str(self.size * 8)
        if self.kind == "array":
            return f"{self.elem.text()}[{'' if self.count is None else self.count}]"
        if self.kind == "struct":
            return "{" + ",".join(f"{t.text()} {n}" for n, t in self.fields) + "}"
        if self.kind == "ptr":
            # A pointer to a struct names it: a struct can point to itself.
            to = self.elem
            return "*" + (to.name or "struct" if to.kind == "struct" else to.text())
        return self.kind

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
        return "function" if self.kind == "func" else self.text()

    def has(self, kind):
        if self.kind == kind:
            return True
        if self.kind == "ptr":
            return kind == "funcptr" and self.elem.kind == "func"
        if self.kind == "array":
            return self.elem.has(kind)
        return self.kind == "struct" and any(t.has(kind) for _n, t in self.fields)


def array_of(elem, count):
    return Type("array", elem.size * (count or 0), elem.align, elem=elem, count=count,
                const=elem.const)


def pointer_to(elem, const=False):
    return Type("ptr", 4, 4, elem=elem, const=const)


def align_up(value, align):
    return -(-value // align) * align


VOID = Type("void")
INTS = {"char": 1, "short": 2, "int": 4, "long": 4}
WORDS = set(INTS) | {"signed", "unsigned", "void", "const", "volatile", "struct", "union",
                     "enum", "float", "double", "typedef", "extern", "static", "register",
                     "inline", "__inline__"}
TOKEN = re.compile(r'\s*("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\w+|\.\.\.|<<|>>|[^\s\w])')


class Parser:
    """Read the declarations of a preprocessed data file.

    It knows the C that a data file needs, and it stops at anything else."""

    def __init__(self, text):
        self.toks = TOKEN.findall(text)
        self.i = 0
        self.types, self.tags = {}, {}
        self.declared = {}      # name -> Type
        self.defined = []       # names with DISC_INIT, in order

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
            if self.peek() == ":" or (kind.kind == "func" and self.peek() == "{"):
                self.error("a data file holds only declarations and data")
            if storage == "typedef":
                if kind.kind == "struct" and kind.name is None:
                    kind.name = name
                self.types[name] = kind
            else:
                self.declare(name, kind)
                if self.peek() == "=":
                    self.definition(name, storage)
                elif storage != "extern" and kind.kind != "func":
                    self.error(f"{name} has no DISC_INIT")
            if self.take() == ",":
                continue
            self.i -= 1
            self.take(";")
            return

    def declare(self, name, kind):
        old = self.declared.get(name)
        if old and old.text() != kind.text():
            opened = (old.kind == kind.kind == "array" and None in (old.count, kind.count)
                      and old.elem.text() == kind.elem.text())
            if not opened:
                self.error(f"{name} has two types")
            if kind.count is None:
                return
        self.declared[name] = kind

    def definition(self, name, storage):
        self.take("=")
        self.take("GENDATA_VALUE")
        self.take("(")
        if self.take() != name:
            self.error(f"DISC_INIT of {name} has another name")
        self.take(")")
        if storage:
            self.error(f"{name} must not be {storage}: a loader and other files need it")
        if name in self.defined:
            self.error(f"{name} is defined two times")
        self.defined.append(name)

    def specifiers(self):
        words, base, storage, const = [], None, None, False
        while True:
            tok = self.peek()
            if tok in ("typedef", "extern", "static"):
                storage = self.take()
            elif tok == "const":
                const = bool(self.take())
            elif tok == "volatile":
                self.take()
            elif tok == "struct":
                base = self.struct()
            elif tok in ("union", "enum", "float", "double"):
                self.error(f"{tok} is not supported yet (docs/native-data.md)")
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
        return (base.copy(const=True) if const else base), storage

    def struct(self):
        self.take("struct")
        tag = self.take() if self.peek() != "{" else None
        if self.peek() != "{":
            return self.tags.setdefault(tag, Type("struct", fields=[], name=tag))
        self.take("{")
        fields, offset, align = [], 0, 1
        new = self.tags.setdefault(tag, Type("struct", fields=[], name=tag)) if tag else \
            Type("struct")
        while self.peek() != "}":
            base, _storage = self.specifiers()
            while True:
                name, kind = self.declarator(base)
                if self.peek() == ":":
                    self.error("a bit field is not supported yet (docs/native-data.md)")
                if name is None or kind.kind in ("func", "void") or not kind.size:
                    self.error("a member with no name or no size")
                offset = align_up(offset, kind.align) + kind.size
                align = max(align, kind.align)
                fields.append((name, kind))
                if self.take() != ",":
                    self.i -= 1
                    break
            self.take(";")
        self.take("}")
        new.fields, new.size, new.align = fields, align_up(offset, align), align
        return new

    def declarator(self, base):
        while self.peek() == "*":
            self.take()
            const = False
            while self.peek() in ("const", "volatile"):
                const |= self.take() == "const"
            base = pointer_to(base, const)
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
        parser = Parser(p.stdout.decode("utf-8"))
        parser.file()
        self.declared, self.defined = parser.declared, parser.defined
        if not self.defined:
            raise Error(f"{self.path} defines no object with DISC_INIT")

    def section(self, name):
        kind = self.declared[name]
        while kind.kind == "array":
            kind = kind.elem
        return ".rodata" if kind.const else ".data"


def layout_id(kind):
    """A short hash of the type. The data file and the loader table have it."""
    return hashlib.sha256(kind.text().encode()).hexdigest()[:12]


# ---------------------------------------------------------------- the image

class Image:
    """The retail image that holds the objects of a data file."""

    def __init__(self, source):
        version = source.version
        m = re.match(r"src/job/(\w+)/", source.path)
        config = f"config/job/{m.group(1)}.{version}.yaml" if m else EXE_CONFIG[version]
        with open(os.path.join(ROOT, config), encoding="utf-8") as f:
            text = f.read()

        def option(key):
            return re.search(rf"^\s*{key}:\s*(\S+)", text, re.M).group(1)

        self.config = config
        self.name = option("target_path").split("/", 2)[2]
        self.sha1 = option("sha1")
        path = os.path.join(ROOT, option("target_path").replace(
            f"build/{version}/", f"build/{version}/baserom/", 1))
        if not os.path.isfile(path):
            raise Error(f"{path} is missing. Put your disc in inputs/discs/ and run "
                        f"`make extract VERSION={version}`.")
        with open(path, "rb") as f:
            self.data = f.read()
        found = hashlib.sha1(self.data).hexdigest()
        if found != self.sha1:
            raise Error(f"{path} is not the retail image: its SHA-1 is {found}, "
                        f"and {config} has {self.sha1}")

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
                rows.append((int(m.group(1), 16), m.group(2), m.group(3)))
        self.parts = {}         # section -> (address, end)
        for row, after in zip(rows, rows[1:]):
            if row[1] in (".data", ".rodata") and row[2] == base:
                if row[1] in self.parts:
                    raise Error(f"{config} has two {row[1]} lines for {base}")
                self.parts[row[1]] = (row[0] + self.delta, after[0] + self.delta)

        self.names = {}
        maps = re.findall(r"^\s*- (config/\S*symbol_addrs\S*)", text, re.M)
        for path in maps:
            with open(os.path.join(ROOT, path), encoding="utf-8") as f:
                for line in f:
                    m = re.match(r"\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", line)
                    if m:
                        self.names[m.group(1)] = int(m.group(2), 16)
        self.map = maps[-1]
        self.version = version

    def address(self, name):
        if name in self.names:
            return self.names[name]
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
    """A pointer to an object, a part of one, or a function."""

    def __init__(self, path, cast=None):
        self.path, self.cast = path, cast


class Resolver:
    """Change an address to the name of what is there."""

    def __init__(self, source, image, placed):
        self.image, self.version = image, source.version
        self.objects = {name: (kind, addr) for name, kind, addr in placed}
        self.functions = {}
        for name, kind in source.declared.items():
            addr = image.address(name)
            if name in self.objects or addr is None:
                continue
            if kind.kind == "func":
                self.functions[addr] = name
            else:
                self.objects[name] = (kind, addr)

    def find(self, addr, target, where):
        if target.kind == "func":
            if addr in self.functions:
                return Reference(self.functions[addr])
            raise Error(f"{where} points to 0x{addr:08X}, and no function that the file "
                        f"declares is there.{self.hint(addr)}")
        wrong = None
        for name, (kind, start) in self.objects.items():
            if not start <= addr < start + max(kind.size, 1):
                continue
            path = self.descend(name, kind, addr - start, target)
            if path is None:
                wrong = name
            elif target.kind == "void" or (target.kind == "int" and target.size == 1):
                return Reference(path, "void" if target.kind == "void" else
                                 "signed char" if target.signed else "unsigned char")
            else:
                return Reference(path)
        if wrong:
            raise Error(f"{where} points into {wrong} (0x{addr:08X}), and no part of the type "
                        f"{target.label()} starts there")
        raise Error(f"{where} points to 0x{addr:08X}, and no object that the file declares is "
                    f"there.{self.hint(addr)}")

    def hint(self, addr):
        near = [n for n, a in self.image.names.items() if a == addr]
        return f" The map has {near[0]}: declare it in the header." if near else ""

    def descend(self, path, kind, offset, target):
        """The path of the part at OFFSET with the type TARGET, or None. A
        pointer to void takes the largest part that starts there. A pointer to
        a byte takes a byte, or the smallest part that starts there."""
        if offset == 0 and (target.kind == "void" or kind.text() == target.text()):
            return path
        if kind.kind == "array":
            index, rest = divmod(offset, kind.elem.size)
            found = self.descend(f"{path}[{index}]", kind.elem, rest, target)
        elif kind.kind == "struct":
            found = None
            for name, field, at in members(kind):
                if at <= offset < at + field.size:
                    found = self.descend(f"{path}.{name}", field, offset - at, target)
        else:
            found = None
        if found is None and offset == 0 and target.kind == "int" and target.size == 1:
            return path
        return found

    def address(self, path):
        """The PS1 address of a path, the opposite of find()."""
        name = re.match(r"\w+", path).group(0)
        for addr, function in self.functions.items():
            if function == path:
                return addr
        if name not in self.objects:
            raise Error(f"the reference {path!r} goes to no object")
        kind, addr = self.objects[name]
        for index, member in re.findall(r"\[(\d+)\]|\.(\w+)", path[len(name):]):
            if member:
                kind, at = next((f, o) for n, f, o in members(kind) if n == member)
                addr += at
            else:
                kind = kind.elem
                addr += int(index) * kind.size
        return addr


def members(kind):
    offset = 0
    for name, field in kind.fields:
        offset = align_up(offset, field.align)
        yield name, field, offset
        offset += field.size


def decode(kind, data, resolver, where, notes):
    """Change PS1 bytes to a tree of lists, dictionaries, numbers and references."""
    if kind.kind == "int":
        value = int.from_bytes(data[:kind.size], "little", signed=kind.signed)
        if kind.size == 4 and 0x80010000 <= value & 0xFFFFFFFF < 0x80200000:
            notes.append(f"{where} is a number in the RAM range. Is it a pointer?")
        return value
    if kind.kind == "ptr":
        value = int.from_bytes(data[:4], "little")
        return resolver.find(value, kind.elem, where) if value else None
    if kind.kind == "array":
        size = kind.elem.size
        return [decode(kind.elem, data[i * size:(i + 1) * size], resolver, f"{where}[{i}]", notes)
                for i in range(kind.count)]
    tree, here = {}, 0
    for name, field, offset in members(kind):
        if any(data[here:offset]):
            raise Error(f"the padding before {where}.{name} is not zero")
        tree[name] = decode(field, data[offset:offset + field.size], resolver,
                            f"{where}.{name}", notes)
        here = offset + field.size
    if any(data[here:kind.size]):
        raise Error(f"the padding at the end of {where} is not zero")
    return tree


def encode(kind, value, resolver, where):
    """Change a value of a JSON file back to PS1 bytes."""
    if kind.kind == "int":
        if type(value) is not int:
            raise Error(f"{where} is not a number")
        try:
            return value.to_bytes(kind.size, "little", signed=kind.signed)
        except OverflowError as e:
            raise Error(f"{where} does not fit its type") from e
    if kind.kind == "ptr":
        if value is not None and not isinstance(value, str):
            raise Error(f"{where} is not a reference")
        return struct.pack("<I", 0 if value is None else resolver.address(value))
    if kind.kind == "array":
        if not isinstance(value, list) or len(value) != kind.count:
            raise Error(f"{where} does not have {kind.count} elements")
        return b"".join(encode(kind.elem, v, resolver, f"{where}[{i}]")
                        for i, v in enumerate(value))
    if not isinstance(value, dict) or list(value) != [n for n, _t in kind.fields]:
        raise Error(f"{where} does not have the members of its type")
    out = b""
    for name, field, offset in members(kind):
        out += bytes(offset - len(out))
        out += encode(field, value[name], resolver, f"{where}.{name}")
    return out + bytes(kind.size - len(out))


# --------------------------------------------------------------- the outputs

def c_text(kind, value, depth=1):
    if kind.kind == "int":
        if kind.signed and kind.size == 4 and value == -0x80000000:
            return "(-0x7FFFFFFF - 1)"
        return f"0x{value:X}" + ("U" if kind.size == 4 else "") if not kind.signed else str(value)
    if kind.kind == "ptr":
        if value is None:
            return "0"
        if kind.elem.kind == "func":
            return value.path
        return (f"({value.cast} *)" if value.cast else "") + "&" + value.path
    parts = ([c_text(kind.elem, v, depth + 1) for v in value] if kind.kind == "array" else
             [c_text(field, value[name], depth + 1) for name, field in kind.fields])
    pad = "    " * depth
    simple = kind.kind == "struct" or kind.elem.kind in ("int", "ptr")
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


def json_value(kind, value):
    if isinstance(value, Reference):
        return value.path
    if kind.kind == "array":
        return [json_value(kind.elem, v) for v in value]
    if kind.kind == "struct":
        return {n: json_value(t, value[n]) for n, t in kind.fields}
    return value


def json_text(kind, value):
    """Compact JSON with short lines, so that a diff shows the element."""
    def one(v):
        return json.dumps(v, separators=(", ", ": "))
    if kind.kind != "array":
        return one(value)
    step = 16 if kind.elem.kind == "int" else 1
    if len(value) <= step:
        return one(value)
    lines = [", ".join(one(v) for v in value[i:i + step]) for i in range(0, len(value), step)]
    return "[\n      " + ",\n      ".join(lines) + "\n    ]"


def write_json(source, image, objects):
    head = {"format": FORMAT, "format_version": FORMAT_VERSION, "disc": source.version,
            "image": image.name, "image_sha1": image.sha1, "source": source.path}
    out = ["{"] + [f"  {json.dumps(k)}: {json.dumps(v)}," for k, v in head.items()]
    out.append('  "objects": {')
    rows = [f'    {json.dumps(name)}: {{\n    "type": {json.dumps(kind.label())}, '
            f'"layout": "{layout_id(kind)}",\n    "value": '
            f"{json_text(kind, json_value(kind, value))}\n    }}" for name, kind, value in objects]
    return "\n".join(out) + "\n" + ",\n".join(rows) + "\n  }\n}\n"


def write_table(source):
    """The table for the loader. The host compiler gives each size and offset."""
    out = [f"/* The table of {source.path}. tools/native/gendata.py wrote it.",
           "   It has no value from the disc. It includes the C file, so do not",
           "   compile that file a second time. */",
           '#include "gendata_table.h"', "#define DISC_DATA_LOADER",
           f'#include "{source.path}"', ""]
    seen = {}

    def type_row(kind, expr):
        key = kind.text() if kind.kind != "ptr" else ("func*" if kind.elem.kind == "func" else "*")
        if key in seen:
            return seen[key]
        size, count, elem, fields = f"sizeof({expr})", 0, "0", "0"
        if kind.kind == "int":
            code = "DATA_INT" if kind.signed else "DATA_UINT"
        elif kind.kind == "ptr":
            code = "DATA_FUNC" if kind.elem.kind == "func" else "DATA_PTR"
        elif kind.kind == "array":
            code, elem = "DATA_ARRAY", "&" + type_row(kind.elem, f"({expr})[0]")
            count = kind.count or 0
            size = size if kind.count else "0"
        else:
            code = "DATA_STRUCT"
            rows = [(n, type_row(t, f"({expr}).{n}")) for n, t in kind.fields]
            count, fields = len(rows), f"fields_{len(seen)}"
            out.append(f"static const DataField {fields}[] = {{")
            out.extend(f'    {{ "{n}", __builtin_offsetof(__typeof__({expr}), {n}), &{t} }},'
                       for n, t in rows)
            out.append("};")
        name = seen[key] = f"type_{len(seen)}"
        out.append(f"static const DataType {name} = {{ {code}, {size}, {count}, {elem}, {fields} }};")
        return name

    pointers = any(source.declared[n].has("ptr") for n in source.defined)
    calls = any(source.declared[n].has("funcptr") for n in source.defined)
    objects, functions = [], []
    for name, kind in source.declared.items():
        fill = name in source.defined
        if kind.kind == "func":
            if calls:
                functions.append(f'    {{ "{name}", (void (*)(void)){name} }},')
        elif fill or pointers:
            if fill and source.section(name) == ".rodata":
                raise Error(f"{name} is const. A loader cannot fill a const object: decide the "
                            f"seam first (docs/native-data.md).")
            if fill and kind.kind == "array" and kind.count is None:
                raise Error(f"{name} has no length in the C, so the host cannot give it memory. "
                            f"Write the length.")
            row = type_row(kind, name)
            if fill and not kind.has("ptr"):
                out.append(f"extern char layout_check[(sizeof({name}) == {kind.size}) ? 1 : -1];")
            objects.append(f'    {{ "{name}", "{layout_id(kind)}", (void *)&{name}, &{row}, {int(fill)} }},')
    ident = re.sub(r"\W", "_", source.path[4:-2])
    out += ["static const DataObject objects[] = {"] + objects + ["};"]
    if functions:
        out += ["static const DataFunction functions[] = {"] + functions + ["};"]
    out.append(f'const DataTable gDataTable_{ident} = {{ "{source.path}", objects, {len(objects)}, '
               f"{'functions' if functions else '0'}, {len(functions)} }};")
    return "\n".join(out) + "\n"


# ----------------------------------------------------------------- commands

def check_json(path, source, image, placed, resolver):
    with open(path, encoding="utf-8") as f:
        tree = json.load(f)
    want = {"format": FORMAT, "format_version": FORMAT_VERSION, "disc": source.version,
            "image_sha1": image.sha1, "source": source.path}
    for key, value in want.items():
        if tree.get(key) != value:
            raise Error(f"{path}: {key} is {tree.get(key)!r}, not {value!r}")
    if list(tree["objects"]) != [name for name, _k, _a in placed]:
        raise Error(f"{path}: the objects are not the objects of {source.path}")
    for name, kind, addr in placed:
        row = tree["objects"][name]
        if row["layout"] != layout_id(kind):
            raise Error(f"{path}: the type of {name} is not the type in the C. Write the file again.")
        if encode(kind, row["value"], resolver, name) != image.bytes(addr, kind.size):
            raise Error(f"{path}: {name} does not have the bytes of the disc")


def write_file(path, text):
    full, root = os.path.realpath(path), os.path.realpath(ROOT)
    if full.startswith(root + os.sep) and not full.startswith(os.path.join(root, "build", "")):
        raise Error(f"{path} is in the repo and not in build/. Game data must not go there.")
    os.makedirs(os.path.dirname(full), exist_ok=True)
    with open(full, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("values", "json", "table", "check"))
    parser.add_argument("file", help="the data file, for example src/job/o1/data.c")
    parser.add_argument("--version", choices=("us", "jp"), default="us", help="the disc")
    parser.add_argument("--out", help="the output file (not for check)")
    parser.add_argument("--data", help="check: also check this JSON file")
    parser.add_argument("--cpp", default="cpp", help="the C preprocessor (default: cpp)")
    args = parser.parse_args()
    if (args.command == "check") == bool(args.out):
        parser.error("give --out for values, json and table, and not for check")
    try:
        source = Source(args.file, args.version, args.cpp)
        if args.command == "table":
            write_file(args.out, write_table(source))
            return 0
        image = Image(source)
        placed = place(source, image)
        resolver = Resolver(source, image, placed)
        notes, objects = [], []
        for name, kind, addr in placed:
            data = image.bytes(addr, kind.size)
            value = decode(kind, data, resolver, name, notes)
            if encode(kind, json_value(kind, value), resolver, name) != data:
                raise Error(f"{name} does not give its own bytes again")
            objects.append((name, kind, value))
        for note in notes:
            print(f"gendata: note: {note}", file=sys.stderr)
        if args.command == "values":
            write_file(args.out, write_values(source, image, objects))
        elif args.command == "json":
            write_file(args.out, write_json(source, image, objects))
        else:
            if args.data:
                check_json(args.data, source, image, placed, resolver)
            size = sum(kind.size for _n, kind, _a in placed)
            print(f"ok: {source.path} ({source.version}): {len(placed)} objects, {size} bytes")
        return 0
    except Error as e:
        print(f"gendata: {args.file}: {e}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())

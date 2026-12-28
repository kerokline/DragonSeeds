#!/usr/bin/env python3
"""Make the headers with the shaders of native/shaders/: crt_shaders.h and fine_shaders.h.

    python3 tools/native/shaders.py            write the headers (it needs the two compilers)
    python3 tools/native/shaders.py --check    are the headers from the shaders of today?

Each shader is there two times: as SPIR-V for Vulkan, and as DXIL for Direct3D 12. The headers are in git, so the
build and the game need no compiler for shaders. Each block has the SHA-256 of its source, and --check compares them.
--check needs no compiler.

- SPIR-V needs glslangValidator. On Ubuntu, it is in the package glslang-tools. On Windows, the program also finds the
  one of WSL.
- DXIL needs dxcompiler.dll and dxil.dll, the DirectX Shader Compiler, on Windows. The Windows SDK has them. Give their
  folder with --dxc if the program does not find them.

If a compiler is not there, the blocks of its format stay, but only if they are from the source of today.
"""
import argparse
import ctypes
import glob
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import uuid

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SHADERS = os.path.join("native", "shaders")
# For each header: the name of the shader in C, its source, its stage, and the word that selects a part of the source.
HEADERS = {
    "crt_shaders.h": [
        ("Accumulate", "crt_accumulate.hlsl", "frag", "FRAGMENT"),
        ("Blur", "crt_blur.hlsl", "frag", "FRAGMENT"),
        ("Picture", "crt_picture.hlsl", "frag", "FRAGMENT"),
    ],
    "fine_shaders.h": [
        ("FineVertex", "fine.hlsl", "vert", "VERTEX"),
        ("FineFragment", "fine.hlsl", "frag", "FRAGMENT"),
        ("ScreenVertex", "fine_screen.hlsl", "vert", "VERTEX"),
        ("ShrinkFragment", "fine_screen.hlsl", "frag", "SHRINK"),
        ("MixFragment", "fine_screen.hlsl", "frag", "MIX"),
    ],
}
FORMATS = ("Spirv", "Dxil")
WORDS_IN_LINE = 10


def read(name):
    with open(os.path.join(ROOT, SHADERS, name), "rb") as f:
        return f.read().replace(b"\r\n", b"\n")


def mark(source, part, form):
    return f"/* {source} {part} as {form.upper()}, SHA-256 {hashlib.sha256(read(source)).hexdigest()} */"


def fail(source, text):
    sys.exit(f"shaders: {source} has an error.\n{text}")


# ---- SPIR-V ----

def find_glslang():
    """The start of the command, or None."""
    if shutil.which("glslangValidator"):
        return ["glslangValidator"]
    if os.name == "nt" and shutil.which("wsl"):
        if subprocess.run(["wsl", "--", "which", "glslangValidator"], capture_output=True).returncode == 0:
            return ["wsl", "--", "glslangValidator"]
    return None


def make_spirv(compiler, source, stage, part):
    with tempfile.TemporaryDirectory() as folder:
        into, out = os.path.join(folder, "in.hlsl"), os.path.join(folder, "out.spv")
        names = [into, out]
        if compiler[0] == "wsl":
            names = [f"/mnt/{name[0].lower()}{name[2:]}".replace("\\", "/") for name in names]
        with open(into, "wb") as f:
            f.write(read(source))
        result = subprocess.run([*compiler, "-D", "-V", "--target-env", "vulkan1.0", "--quiet", "-g0", "-e", "main", "-S", stage,
                                 f"-D{part}=1", "-o", names[1], names[0]], capture_output=True, text=True)
        if result.returncode != 0:
            fail(source, result.stdout + result.stderr)
        with open(out, "rb") as f:
            return f.read()


# ---- DXIL ----

class Buffer(ctypes.Structure):
    _fields_ = [("place", ctypes.c_char_p), ("size", ctypes.c_size_t), ("encoding", ctypes.c_uint32)]


def guid(text):
    return (ctypes.c_byte * 16).from_buffer_copy(uuid.UUID(text).bytes_le)


def call(thing, number, *values, result=ctypes.c_long):
    """Call the function NUMBER in the table of a COM object."""
    table = ctypes.cast(thing, ctypes.POINTER(ctypes.POINTER(ctypes.c_void_p))).contents
    kinds = [ctypes.c_void_p] + [type(value) if isinstance(value, ctypes._SimpleCData) else ctypes.c_void_p for value in values]
    return ctypes.WINFUNCTYPE(result, *kinds)(table[number])(thing, *values)


def find_dxc(folder):
    if os.name != "nt":
        return None
    places = [folder] if folder else sorted(glob.glob(r"C:\Program Files (x86)\Windows Kits\10\bin\*\x64"), reverse=True)
    for place in places:
        if os.path.exists(os.path.join(place, "dxcompiler.dll")) and os.path.exists(os.path.join(place, "dxil.dll")):
            os.add_dll_directory(place)
            ctypes.WinDLL(os.path.join(place, "dxil.dll"))  # it signs the shader. Without it, Windows does not take the shader
            return ctypes.WinDLL(os.path.join(place, "dxcompiler.dll"))
    if folder:
        sys.exit(f"shaders: {folder} does not have dxcompiler.dll and dxil.dll.")
    return None


def blob_bytes(blob):
    place = call(blob, 3, result=ctypes.c_void_p)
    size = call(blob, 4, result=ctypes.c_size_t)
    return ctypes.string_at(place, size) if size else b""


def make_dxil(library, source, stage, part):
    compiler, answer, blob = ctypes.c_void_p(), ctypes.c_void_p(), ctypes.c_void_p()
    text = read(source)
    options = ["-E", "main", "-T", {"vert": "vs_6_0", "frag": "ps_6_0"}[stage], "-D", f"{part}=1", "-O3", "-Qstrip_reflect", "-Qstrip_debug"]
    status = library.DxcCreateInstance(guid("73e22d93-e6ce-47f3-b5bf-f0664f39c1b0"), guid("228B4687-5A6A-4730-900C-9702B2203F54"),
                                       ctypes.byref(compiler))
    if status != 0:
        sys.exit("shaders: dxcompiler.dll is too old.")
    call(compiler, 3, ctypes.byref(Buffer(text, len(text), 65001)), (ctypes.c_wchar_p * len(options))(*options),
         ctypes.c_uint32(len(options)), None, guid("58346CDA-DDE7-4497-9461-6F87AF5E0659"), ctypes.byref(answer))
    status = ctypes.c_long()
    call(answer, 3, ctypes.byref(status))
    call(answer, 5 if status.value else 4, ctypes.byref(blob))
    data = blob_bytes(blob)
    if status.value:
        fail(source, data.decode(errors="replace"))
    if data[:4] != b"DXBC" or data[4:20] == bytes(16):
        sys.exit("shaders: the DXIL has no signature. dxil.dll is missing or too old.")
    return data


# ---- The headers ----

def block_of(text, line):
    """The lines of an old block: its mark LINE, and all until its end."""
    start = text.find(line)
    return None if start < 0 else text[start:text.index("};", start) + 2].split("\n")


def write(header, shaders, compilers):
    path = os.path.join(ROOT, "native", "platform", header)
    guard = header.upper().replace(".", "_")
    old = ""
    if os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            old = f.read()
    out = [f"#ifndef {guard}", f"#define {guard}",
           "/* The shaders of native/shaders/ for Vulkan (SPIR-V) and for Direct3D 12 (DXIL). tools/native/shaders.py makes this",
           "   file. Do not change it. */"]
    for name, source, stage, part in shaders:
        for form in FORMATS:
            line = mark(source, part, form)
            if compilers[form] is None:
                block = block_of(old, line)
                if block is None:
                    sys.exit(f"shaders: {source} is new, and the compiler for {form.upper()} is not here. The top of shaders.py names it.")
                out += ["", *block]
                continue
            data = (make_spirv if form == "Spirv" else make_dxil)(compilers[form], source, stage, part)
            data += bytes(-len(data) % 4)
            words = struct.unpack(f"<{len(data) // 4}I", data)
            out += ["", line, f"static const Uint32 s{name}{form}[{len(words)}] = {{"]
            for i in range(0, len(words), WORDS_IN_LINE):
                out.append("    " + ", ".join(f"0x{word:08X}" for word in words[i:i + WORDS_IN_LINE]) + ",")
            out.append("};")
    out += ["", "#endif", ""]
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out))
    lines = sum(bool(re.match(r"    0x", line)) for line in out)
    print(f"wrote {header}: {lines} lines of numbers (KNOWN_TABLES in tools/check_game_data.py)")


def check():
    bad = []
    for header, shaders in HEADERS.items():
        with open(os.path.join(ROOT, "native", "platform", header), encoding="utf-8") as f:
            text = f.read()
        bad += [f"{source} {part} ({form.upper()})" for _, source, _, part in shaders for form in FORMATS
                if mark(source, part, form) not in text]
    if bad:
        sys.exit(f"shaders: the headers are not from the shaders of today: {', '.join(bad)}. Run tools/native/shaders.py.")
    print("ok: the headers are from the shaders of today")


def main():
    parser = argparse.ArgumentParser(description="Make the headers with the shaders.")
    parser.add_argument("--check", action="store_true", help="only compare the headers with the shaders")
    parser.add_argument("--dxc", metavar="FOLDER", help="the folder with dxcompiler.dll and dxil.dll")
    options = parser.parse_args()
    if options.check:
        check()
        return
    compilers = {"Spirv": find_glslang(), "Dxil": find_dxc(options.dxc)}
    for header, shaders in HEADERS.items():
        write(header, shaders, compilers)


if __name__ == "__main__":
    main()

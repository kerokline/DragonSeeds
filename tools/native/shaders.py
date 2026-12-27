#!/usr/bin/env python3
"""Make native/platform/crt_shaders.h: the shaders of native/shaders/ as SPIR-V.

    python3 tools/native/shaders.py            write the header (it needs glslangValidator)
    python3 tools/native/shaders.py --check    is the header from the shaders of today?

The header is in git, so the build and the game need no compiler for shaders. It has the SHA-256
of each shader, and --check compares them. --check needs no compiler. On Ubuntu, the package
glslang-tools has glslangValidator.
"""
import argparse
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HEADER = os.path.join(ROOT, "native", "platform", "crt_shaders.h")
SHADERS = {"sAccumulate": "crt_accumulate.frag", "sBlur": "crt_blur.frag", "sPicture": "crt_picture.frag"}
OPTIONS = ["-V", "--target-env", "vulkan1.0", "--quiet"]
WORDS_IN_LINE = 10


def read(name):
    with open(os.path.join(ROOT, "native", "shaders", name), "rb") as f:
        return f.read().replace(b"\r\n", b"\n")


def mark(name):
    return f"/* {name}, SHA-256 {hashlib.sha256(read(name)).hexdigest()} */"


def compile_shader(compiler, name):
    with tempfile.TemporaryDirectory() as folder:
        source, out = os.path.join(folder, name), os.path.join(folder, "out.spv")
        with open(source, "wb") as f:
            f.write(read(name))
        result = subprocess.run([compiler, *OPTIONS, "-o", out, source], capture_output=True, text=True)
        if result.returncode != 0:
            sys.exit(f"shaders: {name} has an error.\n{result.stdout}{result.stderr}")
        with open(out, "rb") as f:
            data = f.read()
    return struct.unpack(f"<{len(data) // 4}I", data)


def main():
    parser = argparse.ArgumentParser(description="Make the header with the shaders.")
    parser.add_argument("--check", action="store_true", help="only compare the header with the shaders")
    if parser.parse_args().check:
        with open(HEADER, encoding="utf-8") as f:
            text = f.read()
        old = [name for name in SHADERS.values() if mark(name) not in text]
        if old:
            sys.exit(f"shaders: crt_shaders.h is not from {', '.join(old)} of today. Run tools/native/shaders.py.")
        print("ok: crt_shaders.h is from the shaders of today")
        return
    compiler = shutil.which("glslangValidator")
    if compiler is None:
        sys.exit("shaders: install glslangValidator first (the package glslang-tools).")
    out = ["#ifndef CRT_SHADERS_H", "#define CRT_SHADERS_H",
           "/* The shaders of native/shaders/ as SPIR-V. tools/native/shaders.py makes this file. Do not change it. */"]
    for array, name in SHADERS.items():
        words = compile_shader(compiler, name)
        out += ["", mark(name), f"static const Uint32 {array}[{len(words)}] = {{"]
        for i in range(0, len(words), WORDS_IN_LINE):
            out.append("    " + ", ".join(f"0x{word:08X}" for word in words[i:i + WORDS_IN_LINE]) + ",")
        out.append("};")
    out += ["", "#endif", ""]
    with open(HEADER, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out))
    lines = sum(bool(re.match(r"    0x", line)) for line in out)
    print(f"wrote {HEADER}: {lines} lines of numbers (KNOWN_TABLES in tools/check_game_data.py)")


if __name__ == "__main__":
    main()

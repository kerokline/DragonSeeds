#!/usr/bin/env python3
"""Correct one compiler fault in the pinned cc1 of GCC 2.8.0 and GCC 2.8.1.

    python3 tools/fix_cc1.py TOOLS            correct TOOLS/gcc-2.8.0/cc1 and TOOLS/gcc-2.8.1/cc1
    python3 tools/fix_cc1.py --check TOOLS    change nothing; fail if one is not corrected

tools/setup.sh runs the first form, and the Makefile runs the second one.

The reason: fold_rtx in cse.c changes `x + C` to `x - (-C)` for a negative
constant C, but only if `- INTVAL (C) >= 0`. That test excludes 0x80000000,
because its negative is the same number. In the old-gcc files, the compiled test
is `INTVAL (C) <= 0`, so the constant passes. They then give `subu` for
`x + 0x80000000`, and the retail US code has `addu` (US 0x800CC338 in JOB/SM.X).

    before:  85 C0  test eax, eax    0F 8F  jg  (go past the change)
    after:   F7 D8  neg  eax         0F 88  js  (go past the change)

The code after the jump loads eax again, so the new value of eax has no other
effect. docs/toolchain.md, section 9, has the evidence.

Each file is identified by its SHA-256, before and after the change. The tool
stops at any other file. It writes a temporary file in the same folder and moves
it into place, so an interrupted run leaves the old file or the new one.
"""
import hashlib
import os
import sys
import tempfile

OLD = bytes.fromhex('85C00F8F')
NEW = bytes.fromhex('F7D80F88')

# folder: (file offset, SHA-256 in the old-gcc 0.17 archive, SHA-256 after the change)
FILES = {
    'gcc-2.8.0': (861178,
                  'f752a0865ae4b9e7570c2f245e6562c7eb7c4349e553265c99d7f6dc8dfc97c6',
                  '0267d66fbc99cbd980fb7dab414ffe7b55e3ba1baa71193ba34ff94c32d63d55'),
    'gcc-2.8.1': (864595,
                  '1a48ec5ac87a146a074a9d66d7a67734a4d1ad56553d02d91e8b71c7fecc2d52',
                  'bae32a66a51f24650db47f3bca1871b78f1fe7a9a2f9345d3d3fb7eef05d3125'),
}


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def replace_file(path, data):
    """Write data to a temporary file with the mode of path, and move it to path."""
    fd, tmp = tempfile.mkstemp(prefix='cc1.', suffix='.part', dir=os.path.dirname(path))
    try:
        with os.fdopen(fd, 'wb') as f:
            f.write(data)
            f.flush()
            os.fsync(f.fileno())
        os.chmod(tmp, os.stat(path).st_mode & 0o7777)
        os.replace(tmp, path)
    except BaseException:
        os.unlink(tmp)
        raise


def handle(path, offset, before, after, check):
    """Return None if path is correct at the end, or the text of the error."""
    try:
        with open(path, 'rb') as f:
            data = f.read()
    except OSError as e:
        return f'cannot read {path} ({e.strerror}). Run `make setup`.'
    got = sha256(data)
    if got == after:
        return None
    if got != before:
        return (f'{path} is not a known file (SHA-256 {got}).\n'
                f'Remove the folder {os.path.dirname(path)}, then run `make setup`.')
    if check:
        return (f'{path} has a known fault, and it does not give the retail code.\n'
                'Run `make setup` to correct it (docs/toolchain.md, section 9).')
    if data[offset:offset + len(OLD)] != OLD:
        return f'{path} does not have the expected bytes at offset {offset}.'
    data = data[:offset] + NEW + data[offset + len(OLD):]
    if sha256(data) != after:
        return f'{path} does not have the expected SHA-256 after the change. It was not changed.'
    replace_file(path, data)
    print(f'fix_cc1: corrected {path}')
    return None


def main(argv):
    check = argv[:1] == ['--check']
    rest = argv[1:] if check else argv
    if len(rest) != 1 or rest[0].startswith('-'):
        print(__doc__, file=sys.stderr)
        return 2
    errors = [e for name, spec in FILES.items()
              if (e := handle(os.path.join(rest[0], name, 'cc1'), *spec, check))]
    for e in errors:
        print(f'fix_cc1: {e}', file=sys.stderr)
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))

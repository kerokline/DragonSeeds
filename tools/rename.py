#!/usr/bin/env python3
"""Give a name to a function or an object, on both discs.

    python3 tools/rename.py LIST

LIST is a text file. Each line is `WHERE OLD NEW`. WHERE is `exe` or the
name of an overlay (`sm`). OLD is the splat name on the US disc
(`func_800CD6C4`, `D_80100BE6`). Lines that start with `#` are comments.

For each line the tool:
- adds `NEW = 0xADDRESS;` to the US symbol file of WHERE (or renames the
  line there if OLD has one),
- renames the line of OLD in the JP region map of WHERE, and
- replaces OLD with NEW in the C: all of src/ for an exe name, and
  src/job/WHERE/ for an overlay name. All overlays load at one address,
  so an overlay name means something only in its own overlay.

Run `make` and `make VERSION=jp` after it. Only `make` proves that the
build still matches.
"""
import os
import re
import sys


def symfile(where, version):
    if where == 'exe':
        return 'config/symbol_addrs.%s.txt' % version
    return 'config/job/%s.symbol_addrs.%s.txt' % (where, version)


def rename_key(path, old, new):
    """Rename `old = ...;` to `new = ...;`. Return True if a line changed."""
    if not os.path.exists(path):
        return False
    text = open(path, encoding='utf-8').read()
    out, n = re.subn(r'(?m)^%s(\s*=)' % re.escape(old), new + r'\1', text)
    if n:
        open(path, 'w', encoding='utf-8', newline='\n').write(out)
    return bool(n)


def c_files(where):
    root = 'src' if where == 'exe' else 'src/job/' + where
    for d, _, names in os.walk(root):
        for name in names:
            if name.endswith(('.c', '.h')):
                yield os.path.join(d, name)
    if where == 'exe':
        for d, _, names in os.walk('include'):
            for name in names:
                if name.endswith('.h'):
                    yield os.path.join(d, name)


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    jobs = []
    for line in open(sys.argv[1], encoding='utf-8'):
        line = line.split('#')[0].split()
        if line:
            if len(line) != 3:
                sys.exit('bad line: %r' % line)
            jobs.append(line)
    news = [j[2] for j in jobs]
    if len(set(news)) != len(news):
        sys.exit('a new name is in the list two times')
    for where, old, new in jobs:
        m = re.match(r'(?:func|D)_([0-9A-F]{8})$', old)
        if not m:
            sys.exit('%s: not a splat name' % old)
        addr = int(m.group(1), 16)
        us = symfile(where, 'us')
        have = os.path.exists(us) and re.search(
            r'(?m)^%s\s*=' % re.escape(new), open(us, encoding='utf-8').read())
        if have:
            pass                                 # a second run: no new line
        elif not rename_key(us, old, new):
            kind = ' // type:func' if old.startswith('func_') else ''
            with open(us, 'a', encoding='utf-8', newline='\n') as f:
                f.write('%s = 0x%08X;%s\n' % (new, addr, kind))
        in_jp = rename_key(symfile(where, 'jp'), old, new)
        pat = re.compile(r'\b%s\b' % re.escape(old))
        used = 0
        for path in c_files(where):
            text = open(path, encoding='utf-8').read()
            out, n = pat.subn(new, text)
            if n:
                used += 1
                open(path, 'w', encoding='utf-8', newline='\n').write(out)
        note = '' if in_jp or not used else '  (no JP map line: check JP)'
        print('%-4s %s -> %s: %d files%s' % (where, old, new, used, note))


if __name__ == '__main__':
    main()

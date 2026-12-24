#!/usr/bin/env python3
"""Give a name to a function or an object, on both discs.

    python3 tools/rename.py LIST

LIST is a text file. Each line is `WHERE OLD NEW`. WHERE is `exe` or the
name of an overlay (`sm`). OLD is the splat name on the US disc
(`func_800CD6C4`, `D_80100BE6`). Lines that start with `#` are comments.

For each line the tool:
- adds `NEW = 0xADDRESS;` to the US symbol file of WHERE (or renames the
  line there if OLD has one),
- renames the line of OLD in the JP region map of WHERE,
- for an overlay name that exe code uses (the exe C declares it with
  IN_IMAGE(WHERE)), renames it in those exe files, and in
  config/overlay_funcs.symbol_addrs.<version>.txt, and
- replaces OLD with NEW in the C: all of src/ for an exe name, and
  src/job/WHERE/ for an overlay name. All overlays load at one address,
  so an overlay name means something only in its own overlay, and
- replaces OLD with NEW in the native build and its tools: all of native/
  and tools/native/ for an exe name, and only the rows of WHERE in
  tools/native/state_expected.txt for an overlay name.

It does not change docs/. config/data-map.txt is made from the build: run
`tools/native/datamap.py --write` after `make`.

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


def exe_use(where, old, new, line):
    """Rename an overlay name in the exe C that uses it.

    Only a file that declares OLD with IN_IMAGE(WHERE) changes: all overlays
    load at one address, so OLD in another exe file can be a different thing.
    Return the count of files that changed.
    """
    mark = re.compile(r'\b%s\b[^;{}]*\bIN_IMAGE\(%s\)'
                      % (re.escape(old), re.escape(where)))
    used = 0
    for path in c_files('exe'):
        if '/job/' in path.replace(os.sep, '/'):
            continue
        text = open(path, encoding='utf-8').read()
        if mark.search(text):
            used += 1
            text = re.sub(r'\b%s\b' % re.escape(old), new, text)
            open(path, 'w', encoding='utf-8', newline='\n').write(text)
    path = 'config/overlay_funcs.symbol_addrs.%s.txt'
    in_jp = rename_key(path % 'jp', old, new)
    if used and not in_jp:
        print('     %s: no line in %s: add one' % (new, path % 'jp'))
    if used and not rename_key(path % 'us', old, new):
        text = open(path % 'us', encoding='utf-8').read()
        if not re.search(r'(?m)^%s\s*=' % re.escape(new), text):
            # The exe split needs the name: splat knows only the address.
            head = '// JOB/%s.X' % where.upper()
            at = re.search(r'(?m)^%s.*\n' % re.escape(head), text)
            text = (text[:at.end()] + line + text[at.end():] if at else
                    text + head + ': exe code uses it.\n' + line)
            open(path % 'us', 'w', encoding='utf-8', newline='\n').write(text)
    return used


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


def native_use(where, old, new):
    """Rename OLD in the native build and its tools. Return the file count.

    The native build has the C of all images, so a splat name there can be of
    another overlay. An overlay name changes only in the table of the known
    differences, where each row gives its image.
    """
    pat = re.compile(r'\b%s\b' % re.escape(old))
    if where == 'exe':
        paths = [os.path.join(d, name) for root in ('native', 'tools/native')
                 for d, _, names in os.walk(root) for name in names
                 if name.endswith(('.c', '.h', '.py', '.lua', '.txt'))]
    else:
        paths = ['tools/native/state_expected.txt']
    used = 0
    for path in paths:
        text = open(path, encoding='utf-8', newline='').read()
        if where == 'exe':
            out = pat.sub(new, text)
        else:
            out = ''.join(
                pat.sub(new, line) if line.split()[1:2] == [where] else line
                for line in text.splitlines(True))
        if out != text:
            used += 1
            open(path, 'w', encoding='utf-8', newline='').write(out)
    return used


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
        kind = ' // type:func' if old.startswith('func_') else ''
        line = '%s = 0x%08X;%s\n' % (new, addr, kind)
        if have:
            pass                                 # a second run: no new line
        elif not rename_key(us, old, new):
            with open(us, 'a', encoding='utf-8', newline='\n') as f:
                f.write(line)
        in_jp = rename_key(symfile(where, 'jp'), old, new)
        pat = re.compile(r'\b%s\b' % re.escape(old))
        used = 0 if where == 'exe' else exe_use(where, old, new, line)
        for path in c_files(where):
            text = open(path, encoding='utf-8').read()
            out, n = pat.subn(new, text)
            if n:
                used += 1
                open(path, 'w', encoding='utf-8', newline='\n').write(out)
        used += native_use(where, old, new)
        note = '' if in_jp or not used else '  (no JP map line: check JP)'
        print('%-4s %s -> %s: %d files%s' % (where, old, new, used, note))


if __name__ == '__main__':
    main()

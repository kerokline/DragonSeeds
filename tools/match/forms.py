#!/usr/bin/env python3
"""Try other forms of some texts of a C file, in all combinations.

    python3 tools/match/forms.py FILE.c PAIRS [--func NAME] [--aligned]
                                 [--limit N] [common options of try.py]

PAIRS is a file with one or more texts of FILE.c and the forms to try in
their place. It is JSON, a list of [old text, [form, form, ...]]:

    [["i++;", ["i++;", "i += 1;"]],
     ["p = &a[i];", ["p = &a[i];", "p = a + i;"]]]

or plain text, one text on each line, with the forms after `=>` and
separated by `||`. A `\\n` in a form is a new line:

    i++; => i++; || i += 1;

Put the old text in the forms too if you want to keep it as a choice.
Each old text must be in FILE.c. The tool replaces each occurrence of it.
Each combination is compiled and compared as try.py does. The tool prints
the count for each combination, best first, and writes the best one to
build/match/<version>/var-<pid>/best.c. The original file does not change.
"""
import argparse
import itertools
import json
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import common as c  # noqa: E402


def read_pairs(path):
    text = open(path, encoding='utf-8').read()
    try:
        return [(old, list(forms)) for old, forms in json.loads(text)]
    except ValueError:
        pairs = []
        for line in text.split('\n'):
            if '=>' in line:
                old, forms = line.split('=>', 1)
                forms = [f.strip().replace('\\n', '\n') for f in forms.split('||')]
                pairs.append((old.strip().replace('\\n', '\n'), forms))
        return pairs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('file')
    ap.add_argument('pairs')
    ap.add_argument('--func')
    ap.add_argument('--addr')
    ap.add_argument('--aligned', action='store_true')
    ap.add_argument('--limit', type=int, default=2000, help='most combinations to try')
    c.add_common_args(ap)
    args = ap.parse_args()
    src = open(args.file, encoding='utf-8').read()
    pairs = read_pairs(args.pairs)
    if not pairs:
        c.die('no pairs in %s' % args.pairs)
    for old, _ in pairs:
        if old not in src:
            c.die('not in the file: %r' % old)
    c.pin(args)
    out = c.variant_dir(args)
    path = os.path.join(out, os.path.basename(args.file))
    results = []
    for k, combo in enumerate(itertools.product(*[forms for _, forms in pairs])):
        if k >= args.limit:
            print('stopped after %d combinations (--limit)' % k)
            break
        s = src
        for (old, _), new in zip(pairs, combo):
            s = s.replace(old, new)
        open(path, 'w', encoding='utf-8', newline='\n').write(s)
        results.append((c.score(path, args, outdir=out), combo, s))
    results.sort(key=lambda r: (r[0] is None, r[0] or 0))
    if results[0][0] is None:
        c.die('no variant compiles')
    for d, combo, _ in results:
        print('%5s  %s' % ('error' if d is None else d, ' || '.join(f.replace('\n', '\\n') for f in combo)))
    best = os.path.join(out, 'best.c')
    open(best, 'w', encoding='utf-8', newline='\n').write(results[0][2])
    print('best: %s' % os.path.relpath(best, c.ROOT))


if __name__ == '__main__':
    c.main_guard(main)

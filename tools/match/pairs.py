#!/usr/bin/env python3
"""Pair the functions of the US disc with the functions of the JP disc.

    python3 tools/match/pairs.py NAME_OR_US_ADDRESS... [--image NAME]
    python3 tools/match/pairs.py --jp NAME_OR_JP_ADDRESS... [--image NAME]
    python3 tools/match/pairs.py --counts
    python3 tools/match/pairs.py --check
    python3 tools/match/pairs.py --write

The table is config/pairs.txt. Only this tool writes it. A lookup and
--counts read the table, so they need no build. --check and --write read
build/us and build/jp: run `make` and `make VERSION=jp` first.

  NAME_OR_ADDRESS  prints the pair of a function. An address can be inside
                   the function. It is a US address, or a JP address with
                   --jp.
  --image NAME     looks in one image only: exe, or an overlay (sm)
  --counts         prints the number of rows for each image and evidence
  --check          builds the table again and compares it with the file.
                   The exit code is 1 if they are different.
  --write          builds the table again and writes the file

Evidence, from strong to weak:
  c-file          One C file makes the function on both discs, and `make`
                  proves each image. The ratio is empty.
  opcodes-exact   All words of the two functions are the same.
  opcodes-masked  All words are the same, but not the addresses in them.
  call            The bodies are different. The same call, in C code or in
                  a paired library function, goes to the two functions.
  order           The bodies are different but almost the same (ratio), and
                  the two functions are at the same place between two pairs.
  none            No pair: the function is on one disc only, or the
                  evidence is weak.

Flags:
  size   The two bodies do not have the same length.
  dup    The body occurs more than one time, so the order selects the pair.
  call   A call confirms an opcodes or order pair.
  moved  The pair is not in the same order as the other pairs.

Other tools can use load(): it returns the rows of the table.
"""
import argparse
import bisect
import collections
import difflib
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(1, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import common as c  # noqa: E402
import progress  # noqa: E402

TABLE = os.path.join(c.ROOT, 'config', 'pairs.txt')
EVIDENCE = ['c-file', 'opcodes-exact', 'opcodes-masked', 'call', 'order', 'none']
PARTS = ['game', 'asm', 'sdk']
MIN_RATIO = 0.8    # smallest opcode ratio of an `order` pair
MIN_WORDS = 8      # smallest body, in words, of an `order` or `moved` pair
HEADER = """\
# The US and JP function pairs of Dragon Seeds.
# tools/match/pairs.py writes this file. Do not edit it by hand.
#
#   python3 tools/match/pairs.py --check   compares it with the two builds
#   python3 tools/match/pairs.py --write   writes it again
#
# us_ columns: the US disc, SLUS_007.34 and its JOB/*.X.
# jp_ columns: the JP disc, SLPS_015.14 and its JOB/*.X.
# Sizes are in bytes. `-` is an empty field. A tab divides the fields.
# part: game is C code, asm is hand-written assembly, sdk is the PsyQ library.
# SPLIT_FIXES in tools/progress.py corrects the functions of the library. A
# library function with no symbol in the ELF has no name here.
# ratio: how much the opcodes of the two bodies agree (1.000 is the same).
# The help of the tool explains each evidence and each flag.
"""

Row = collections.namedtuple(
    'Row', 'image part us_addr jp_addr us_size jp_size evidence ratio flags us_name jp_name')


# --- The table --------------------------------------------------------------

def text_of(rows):
    out = [HEADER, '\t'.join(Row._fields), '\n']
    for r in rows:
        f = [r.image, r.part]
        f += ['0x%08X' % a if a else '-' for a in (r.us_addr, r.jp_addr)]
        f += [str(s) if s else '-' for s in (r.us_size, r.jp_size)]
        f += [r.evidence, '%.3f' % r.ratio if r.ratio is not None else '-',
              ','.join(r.flags) or '-', r.us_name or '-', r.jp_name or '-']
        out.append('\t'.join(f) + '\n')
    return ''.join(out)


def load(path=TABLE):
    """The rows of the table. An empty field is None, and flags is a tuple."""
    if not os.path.exists(path):
        c.die('%s is missing: run pairs.py --write' % os.path.relpath(path, c.ROOT))
    rows = []
    with open(path, encoding='utf-8') as f:
        for line in f:
            p = line.rstrip('\n').split('\t')
            if line.startswith('#') or p[0] == 'image':
                continue
            p = [None if x == '-' else x for x in p]
            rows.append(Row(p[0], p[1], p[2] and int(p[2], 16), p[3] and int(p[3], 16),
                            p[4] and int(p[4]), p[5] and int(p[5]), p[6],
                            p[7] and float(p[7]), tuple(p[8].split(',')) if p[8] else (),
                            p[9], p[10]))
    return rows


# --- The bodies -------------------------------------------------------------

Func = collections.namedtuple('Func', 'addr size name words key')


def mask_addresses(words):
    """The words with the addresses masked: the target of `j` and `jal`, the
    `lui` of a RAM address, and the low half that goes with that `lui`. A
    constant or a stack offset stays."""
    out, high = [], set()   # high: registers that hold the `lui` of an address
    for w in words:
        op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        if op in (2, 3):
            out.append(w & 0xFC000000)
        elif op == 0x0F:
            address = 0x8001 <= (w & 0xFFFF) < 0x8020
            out.append(w & 0xFFFF0000 if address else w)
            (high.add if address else high.discard)(rt)
        elif op == 0:
            out.append(w)
            if w & 0x3F == 0x21 and (rs in high or rt in high):
                high.add(rd)     # addu: base + index
            else:
                high.discard(rd)
        elif op >= 8:
            out.append(w & 0xFFFF0000 if rs in high and op != 0x10 and op != 0x12 else w)
            if op < 0x10 or 0x20 <= op < 0x28:
                high.discard(rt)     # the instruction writes rt
        else:
            out.append(w)
    return tuple(out)


def ratio(a, b):
    return difflib.SequenceMatcher(None, [c.opkey(w) for w in a.words],
                                   [c.opkey(w) for w in b.words], autojunk=False).ratio()


# --- Pairs of functions that are not C ----------------------------------------

class Matcher:
    """Pair two lists of functions, sorted by address. VOTES has the calls
    of the C code: {(US address, JP address): count}."""

    def __init__(self, us, jp, votes):
        self.us, self.jp, self.c_votes = us, jp, votes
        self.pair, self.back = {}, {}       # US index: JP index, and back
        self.evidence, self.moved = {}, set()
        self.n_us = collections.Counter(f.key for f in us)
        self.n_jp = collections.Counter(f.key for f in jp)
        self.at_us = {f.addr: i for i, f in enumerate(us)}
        self.at_jp = {f.addr: j for j, f in enumerate(jp)}

    def add(self, i, j, evidence=None):
        a, b = self.us[i], self.jp[j]
        assert i not in self.pair and j not in self.back
        self.pair[i], self.back[j] = j, i
        self.evidence[i] = evidence or ('opcodes-exact' if a.words == b.words else 'opcodes-masked')

    def gaps(self):
        """The unpaired parts between two pairs that are in order."""
        last_i = last_j = -1
        for i, j in [p for p in sorted(self.pair.items()) if p[0] not in self.moved] + \
                [(len(self.us), len(self.jp))]:
            gu = [k for k in range(last_i + 1, i) if k not in self.pair]
            gj = [k for k in range(last_j + 1, j) if k not in self.back]
            if gu and gj:
                yield gu, gj
            last_i, last_j = i, j

    def fits(self, i, j):
        """The pair is in order with the pairs that are in order now."""
        return all((i < k) == (j < m) for k, m in self.pair.items() if k not in self.moved)

    def votes(self):
        """The calls that go to a function on each disc: from the C code, and
        from each pair with the same body."""
        v = collections.Counter(self.c_votes)
        for i, j in self.pair.items():
            if self.us[i].key != self.jp[j].key:
                continue
            for a, b in zip(self.us[i].words, self.jp[j].words):
                if a >> 26 == 3:
                    v[tuple(0x80000000 | (w & 0x3FFFFFF) << 2 for w in (a, b))] += 1
        return v

    def called(self):
        """{US index: JP index} for calls that do not disagree."""
        to_us, to_jp = collections.defaultdict(set), collections.defaultdict(set)
        for a, b in self.votes():
            to_jp[a].add(b)
            to_us[b].add(a)
        return {self.at_us[a]: self.at_jp[min(s)] for a, s in to_jp.items()
                if len(s) == 1 and len(to_us[min(s)]) == 1
                and a in self.at_us and min(s) in self.at_jp}

    def unique_bodies(self):
        """Pair the bodies that occur one time on each disc. Keep the longest
        set that is in order as the anchors, and flag the others."""
        find = {f.key: j for j, f in enumerate(self.jp)}
        cand = [(i, find[f.key]) for i, f in enumerate(self.us)
                if self.n_us[f.key] == 1 == self.n_jp[f.key]]
        tails, ends, prev = [], [], {}      # longest increasing subsequence
        for i, j in cand:
            k = bisect.bisect_left(tails, j)
            tails[k:k + 1] = [j]
            ends[k:k + 1] = [i]
            prev[i] = ends[k - 1] if k else None
        chain, i = set(), ends[-1] if ends else None
        while i is not None:
            chain.add(i)
            i = prev[i]
        for i, j in cand:
            if i in chain:
                self.add(i, j)
            elif len(self.us[i].words) >= MIN_WORDS:
                self.moved.add(i)
                self.add(i, j)

    def same_bodies(self):
        """Pair equal bodies in each gap, if the gap has the same number of
        them on each disc."""
        new = 0
        for gu, gj in list(self.gaps()):
            bodies_us, bodies_jp = collections.defaultdict(list), collections.defaultdict(list)
            for i in gu:
                bodies_us[self.us[i].key].append(i)
            for j in gj:
                bodies_jp[self.jp[j].key].append(j)
            for key, a in bodies_us.items():
                b = bodies_jp.get(key, [])
                if len(a) == len(b) and all(self.fits(i, j) for i, j in zip(a, b)):
                    for i, j in zip(a, b):
                        self.add(i, j)
                        new += 1
        return new

    def by_call(self):
        """Pair two unpaired functions that the same calls go to."""
        new = 0
        for i, j in sorted(self.called().items()):
            if i in self.pair or j in self.back:
                continue
            if not self.fits(i, j):
                self.moved.add(i)
            same = self.us[i].key == self.jp[j].key
            self.add(i, j, None if same else 'call')
            new += 1
        return new

    def left_bodies(self):
        """Pair a long body that is left one time on each disc, in any place."""
        left_us = [i for i in range(len(self.us)) if i not in self.pair]
        left_jp = [j for j in range(len(self.jp)) if j not in self.back]
        n_us = collections.Counter(self.us[i].key for i in left_us)
        find = collections.defaultdict(list)
        for j in left_jp:
            find[self.jp[j].key].append(j)
        for i in left_us:
            f = self.us[i]
            if n_us[f.key] == 1 == len(find[f.key]) and len(f.words) >= MIN_WORDS:
                j = find[f.key][0]
                if not self.fits(i, j):
                    self.moved.add(i)
                self.add(i, j)

    def by_order(self):
        """Pair changed bodies in each gap. The pairs stay in order, the
        ratio is high, and each is the best for the other in the gap."""
        for gu, gj in list(self.gaps()):
            r = {(i, j): ratio(self.us[i], self.jp[j]) for i in gu for j in gj}
            good = []
            for (i, j), x in r.items():
                if x < MIN_RATIO or min(len(self.us[i].words), len(self.jp[j].words)) < MIN_WORDS:
                    continue
                if any(y >= x and (k == i) != (m == j) for (k, m), y in r.items()):
                    continue
                good.append((x, i, j))
            for x, i, j in sorted(good, reverse=True):
                if self.fits(i, j):
                    self.add(i, j, 'order')

    def run(self):
        self.unique_bodies()
        while self.same_bodies() or self.by_call():
            pass
        self.left_bodies()
        while self.by_call():
            pass
        self.by_order()
        return self

    def rows(self, image, part):
        called = self.called()
        for i, f in enumerate(self.us):
            if i not in self.pair:
                yield Row(image, part, f.addr, None, f.size, None, 'none', None, (), f.name, None)
                continue
            j = self.pair[i]
            g, ev = self.jp[j], self.evidence[i]
            flags = []
            if f.size != g.size:
                flags.append('size')
            if ev.startswith('opcodes') and (self.n_us[f.key] > 1 or self.n_jp[g.key] > 1):
                flags.append('dup')
            if ev != 'call' and called.get(i) == j:
                flags.append('call')
            if i in self.moved:
                flags.append('moved')
            yield Row(image, part, f.addr, g.addr, f.size, g.size, ev, ratio(f, g), tuple(flags),
                      f.name, g.name)
        for j, g in enumerate(self.jp):
            if j not in self.back:
                yield Row(image, part, None, g.addr, None, g.size, 'none', None, (), None, g.name)

    def disagree(self):
        """Calls that go to other functions than the pair."""
        for (a, b), n in sorted(self.votes().items()):
            i, j = self.at_us.get(a), self.at_jp.get(b)
            if (i is None) != (j is None) or i is not None and (
                    self.pair.get(i, j) != j or self.back.get(j, i) != i):
                yield a, b, n


# --- The builds -------------------------------------------------------------

def symbols(version, paths):
    """{path: ({defined name: address}, {undefined name})} of ELF files."""
    out = {p: ({}, set()) for p in paths}
    nm = c.Make(version).tool('nm')
    for k in range(0, len(paths), 200):
        r = c.run([nm, '-A'] + paths[k:k + 200])
        if r.returncode:
            c.die('nm failed: %s' % r.stderr.strip())
        for line in r.stdout.split('\n'):
            m = re.match(r'(\S+?):\s*([0-9a-f]+)?\s+(\w) (\S+)$', line)
            if m and m.group(3) == 'U':
                out[m.group(1)][1].add(m.group(4))
            elif m:
                out[m.group(1)][0][m.group(4)] = int(m.group(2), 16) & 0xFFFFFFFF
    return out


class Side:
    """One image of one disc: the functions, and the C object of each."""

    def __init__(self, version, name):
        self.version, self.image = version, c.Image(version, name)
        self.funcs = dict(self.image.funcs())   # {name: (address, size)}
        if name == 'exe':
            self.fix_split(progress.SPLIT_FIXES[version])
        script = os.path.join(c.ROOT, self.image.elf[:-4] + '.ld')
        with open(script, encoding='utf-8') as f:
            # Only the linked objects: build/ can hold old ones.
            objs = sorted(set(re.findall(r'(build/%s/src/[^ )]*\.o)' % version, f.read())))
        syms = symbols(version, objs + [self.image.elf])
        self.address = syms[self.image.elf][0]
        self.files, self.uses = {}, {}
        for o in objs:
            src = o[len('build/%s/' % version):-2] + '.c'
            self.files[src] = [n for n in syms[o][0] if n in self.funcs]
            self.uses[src] = syms[o][1]
        self.in_c = {n for names in self.files.values() for n in names}

    def fix_split(self, fixes):
        """Correct the wrong splits of the SDK, as tools/progress.py does. A
        function that has no symbol gets the key `?XXXXXXXX`."""
        for symbols, real in fixes:
            names = {}
            for name, span in list(self.funcs.items()):
                if span in symbols:
                    names[span[0]] = name
                    del self.funcs[name]
            if len(names) != len(symbols):
                c.die('SPLIT_FIXES in tools/progress.py does not agree with %s' % self.image.elf)
            for addr, size in real:
                self.funcs[names.get(addr, '?%08X' % addr)] = (addr, size)

    def func(self, name):
        addr, size = self.funcs[name]
        words = self.image.words(addr, size)
        return Func(addr, size, '-' if name[0] == '?' else name, words, mask_addresses(words))


def c_rows(us, jp):
    """The pairs of the C functions: the same file and the same name."""
    image = us.image.name
    pairs, left_us, left_jp = [], [], []
    for src in sorted(set(us.files) | set(jp.files)):
        a, b = us.files.get(src, []), jp.files.get(src, [])
        both = [n for n in a if n in b]
        only_us, only_jp = [n for n in a if n not in b], [n for n in b if n not in a]
        if len(only_us) == 1 == len(only_jp):
            pairs.append((only_us[0], only_jp[0]))      # another name on each disc
        else:
            left_us += only_us
            left_jp += only_jp
        pairs += [(n, n) for n in both]
    for a, b in pairs:
        (ua, us_size), (ja, js) = us.funcs[a], jp.funcs[b]
        yield Row(image, 'game', ua, ja, us_size, js, 'c-file', None,
                  ('size',) if us_size != js else (), a, b)
    for n in left_us:
        yield Row(image, 'game', us.funcs[n][0], None, us.funcs[n][1], None, 'none', None, (), n, None)
    for n in left_jp:
        yield Row(image, 'game', None, jp.funcs[n][0], None, jp.funcs[n][1], 'none', None, (), None, n)


def build():
    """Return (rows, notes) from the two builds."""
    rows, notes = [], []
    sides = [(Side('us', n), Side('jp', n)) for n in ['exe'] + c.JOBS]
    votes = collections.Counter()   # C code that uses one name on both discs
    for us, jp in sides:
        for src in set(us.uses) & set(jp.uses):
            for n in us.uses[src] & jp.uses[src]:
                if n in us.address and n in jp.address:
                    votes[us.address[n], jp.address[n]] += 1
    for us, jp in sides:
        image = us.image.name
        part_rows = list(c_rows(us, jp))
        rest = {'asm': ([], []), 'sdk': ([], [])}
        for k, side in enumerate((us, jp)):
            lo, hi = progress.SDK[side.version] if image == 'exe' else (0, 0)
            for name, (addr, _) in side.funcs.items():
                sdk = lo <= addr < hi
                if name in side.in_c:
                    if sdk:
                        c.die('%s (%s) is C in the SDK range' % (name, side.version))
                    continue
                rest['sdk' if sdk else 'asm'][k].append(side.func(name))
        for part, (a, b) in rest.items():
            a.sort()
            b.sort()
            m = Matcher(a, b, votes if part == 'sdk' else {}).run()
            part_rows += m.rows(image, part)
            if part == 'sdk':
                notes += ['%s: a call goes to US 0x%08X and JP 0x%08X (%d), but the table does '
                          'not pair them' % ((image,) + x) for x in m.disagree()]
        # US address order. The rows of JP only are at the end of the image.
        part_rows.sort(key=lambda r: (r.us_addr is None, r.us_addr or r.jp_addr))
        for col in ('us_addr', 'jp_addr'):
            n = collections.Counter(getattr(r, col) for r in part_rows)
            twice = [a for a, k in n.items() if a and k > 1]
            if twice:
                c.die('%s %s is in two rows: 0x%08X' % (image, col, twice[0]))
        for side, col in ((us, 'us_addr'), (jp, 'jp_addr')):
            if {a for a, _ in side.funcs.values()} != {getattr(r, col) for r in part_rows} - {None}:
                c.die('%s: the table and the %s build do not have the same functions' % (
                    image, side.version))
        rows += part_rows
    return rows, notes


# --- Commands ---------------------------------------------------------------

def show(r):
    def side(disc, addr, size, name):
        return '%s 0x%08X %s (%d bytes)' % (disc, addr, name or '(no name)', size) if addr else '%s: no pair' % disc
    print('%s %s: %s = %s' % (r.image, r.part, side('US', r.us_addr, r.us_size, r.us_name),
                              side('JP', r.jp_addr, r.jp_size, r.jp_name)))
    print('  evidence %s%s%s' % (r.evidence, ', ratio %.3f' % r.ratio if r.ratio is not None else '',
                                 ', flags ' + ' '.join(r.flags) if r.flags else ''))


def find(rows, spec, jp):
    """The rows of one name or address. A name goes first."""
    pick = (lambda r: (r.jp_addr, r.jp_size, r.jp_name)) if jp else \
        (lambda r: (r.us_addr, r.us_size, r.us_name))
    hits = [r for r in rows if pick(r)[2] == spec]
    m = re.fullmatch(r'(?:func_|0[xX])?([0-9A-Fa-f]{8})', spec)
    if hits or not m:
        return hits
    a = int(m.group(1), 16)
    return [r for r in rows if pick(r)[0] and pick(r)[0] <= a < pick(r)[0] + pick(r)[1]]


def counts(rows):
    print('%-5s %-5s %6s %6s' % ('image', 'part', 'US', 'JP') +
          ''.join(' %14s' % e for e in EVIDENCE[:-1]) + ' %8s %8s' % ('US only', 'JP only'))
    for image in ['exe'] + c.JOBS:
        for part in PARTS:
            sel = [r for r in rows if r.image == image and r.part == part]
            if sel:
                n = collections.Counter(r.evidence for r in sel)
                print('%-5s %-5s %6d %6d' % (image, part, sum(1 for r in sel if r.us_addr),
                                             sum(1 for r in sel if r.jp_addr)) +
                      ''.join(' %14d' % n[e] for e in EVIDENCE[:-1]) +
                      ' %8d %8d' % (sum(1 for r in sel if not r.jp_addr),
                                    sum(1 for r in sel if not r.us_addr)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('names', nargs='*', metavar='NAME_OR_ADDRESS')
    ap.add_argument('--jp', action='store_true', help='the names and addresses are of the JP disc')
    ap.add_argument('--image', choices=['exe'] + c.JOBS)
    ap.add_argument('--counts', action='store_true')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--write', action='store_true')
    args = ap.parse_args()
    if bool(args.names) + args.counts + args.check + args.write != 1:
        ap.error('give NAME_OR_ADDRESS..., or one of --counts, --check and --write')
    path = os.path.relpath(TABLE, c.ROOT).replace(os.sep, '/')
    if args.write or args.check:
        rows, notes = build()
        for n in notes:
            print('note: ' + n)
        new = text_of(rows)
        if args.write:
            with open(TABLE, 'w', encoding='utf-8', newline='\n') as f:
                f.write(new)
            print('wrote %s: %d rows' % (path, len(rows)))
            return
        old = ''
        if os.path.exists(TABLE):
            with open(TABLE, encoding='utf-8') as f:
                old = f.read()
        if old == new:
            print('ok: %s agrees with the two builds (%d rows)' % (path, len(rows)))
            return
        diff = [d for d in difflib.unified_diff(old.split('\n'), new.split('\n'), 'file', 'builds',
                                                lineterm='', n=0) if d[:1] in '+-'][2:]
        print('\n'.join(diff[:20]))
        c.die('%s does not agree with the two builds (%d changed lines). '
              'Run pairs.py --write.' % (path, len(diff)))
    rows = load()
    if args.counts:
        counts(rows)
        return
    missing = False
    for spec in args.names:
        hits = [r for r in find(rows, spec, args.jp) if args.image in (None, r.image)]
        for r in hits:
            show(r)
        if not hits:
            missing = True
            print('%s: no %s function has this name or address' % (spec, 'JP' if args.jp else 'US'))
    if missing:
        sys.exit(1)


if __name__ == '__main__':
    c.main_guard(main)

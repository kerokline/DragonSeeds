"""Exact alignment and the four counts for try.py (README.md here).

Shared code for `--window`, `--blocks` and `--counts`. Do not run it.

The alignment is an edit distance: the smallest number of rows that differ,
where a row is a changed word, a word only in ours or a word only in retail.
It uses the bit-parallel method of Myers and Hyyro on Python integers, so the
time does not depend on how far the draft is. No C helper is necessary.

Relocated fields of our words are masked, as in common.py. Branch offsets are
always masked, because one insert changes them all.
"""
import re
from array import array

import common as c

KINDS = ('loose', 'map', 'nospill', 'strict')
SAVED = list(range(16, 24)) + [30]              # s0-s7, s8
TEMPS = list(range(2, 16)) + [24, 25]           # v0-v1, a0-a3, t0-t9
SP = 29


# --- Edit distance ----------------------------------------------------------

def _tables(ours, retail, key):
    """For each of our words, an integer with bit J set where the word is the
    same as retail word J."""
    index, eq = {}, []
    for word, _, reloc in ours:
        m = c.mask(reloc)
        if m not in index:
            pos = {}
            for j, w in enumerate(retail):
                pos.setdefault(key(w & m), []).append(j)
            bits = {}
            for k, js in pos.items():
                buf = bytearray(len(retail) // 8 + 1)
                for j in js:
                    buf[j >> 3] |= 1 << (j & 7)
                bits[k] = int.from_bytes(buf, 'little')
            index[m] = bits
        eq.append(index[m].get(key(word & m), 0))
    return eq


def _columns(eq, m, keep):
    """The distance matrix, one column for each of our words. Return the
    distance, and with KEEP the bit vectors that the way back needs."""
    full = (1 << m) - 1
    top = m - 1
    vp, vn, dist = full, 0, m
    cols = []
    for e in eq:
        d0 = ((((e & vp) + vp) ^ vp) | e | vn) & full
        hp = vn | (full & ~(d0 | vp))
        hn = d0 & vp
        if hp >> top & 1:
            dist += 1
        elif hn >> top & 1:
            dist -= 1
        hp = ((hp << 1) | 1) & full
        hn = (hn << 1) & full
        vp = hn | (full & ~(d0 | hp))
        vn = hp & d0
        if keep:
            cols.append((d0, vp))
    return dist, cols


def distance(ours, retail, key):
    """The smallest number of rows that differ."""
    if not ours or not retail:
        return len(ours) + len(retail)
    return _columns(_tables(ours, retail, key), len(retail), False)[0]


def rows_of(ours, retail, key, base=0, ours_base=0):
    """The rows of one alignment with the smallest count, as compare() of
    common.py gives them: (mark, retail index, ours index)."""
    n, m = len(ours), len(retail)
    eq = _tables(ours, retail, key) if n and m else []
    cols = _columns(eq, m, True)[1] if n and m else []
    back, i, j = [], n, m
    while i and j:
        d0, vp = cols[i - 1]
        if eq[i - 1] >> (j - 1) & 1:
            i, j = i - 1, j - 1
            back.append((' ', j, i))
        elif not d0 >> (j - 1) & 1:
            i, j = i - 1, j - 1
            back.append(('*', j, i))
        elif vp >> (j - 1) & 1:
            j -= 1
            back.append(('+', j, None))
        else:
            i -= 1
            back.append(('-', None, i))
    back += [('+', y, None) for y in range(j - 1, -1, -1)]
    back += [('-', None, x) for x in range(i - 1, -1, -1)]
    back.reverse()
    out, k = [], 0
    while k < len(back):
        if back[k][0] == ' ':
            out.append(back[k])
            k += 1
            continue
        e = k
        while e < len(back) and back[e][0] != ' ':
            e += 1
        out += _pair(back[k:e], ours, retail)
        k = e
    return [(mark, y if y is None else y + base, x if x is None else x + ours_base)
            for mark, y, x in out]


def _pair(rows, ours, retail):
    """Pair the words of one run of changed rows again, so that words with
    the same opcode are on one row. The count of the run does not change."""
    js = [j for _, j, _ in rows if j is not None]
    xs = [i for _, _, i in rows if i is not None]
    p, q = len(xs), len(js)
    if not p or not q or p * q > 250000:
        return rows
    ok, rk = [c.opkey(ours[i][0]) for i in xs], [c.opkey(retail[j]) for j in js]
    # best[a][b]: the most equal opcodes with the last p-a and q-b words,
    # when the shorter side has no word that is alone.
    low = -1 << 20
    best = [array('i', [0] * (q + 1)) for _ in range(p + 1)]
    for a in range(p, -1, -1):
        for b in range(q, -1, -1):
            if a == p and b == q:
                continue
            v = low
            if a < p and b < q:
                v = best[a + 1][b + 1] + (ok[a] == rk[b])
            if a < p and p > q:
                v = max(v, best[a + 1][b])
            if b < q and q > p:
                v = max(v, best[a][b + 1])
            best[a][b] = v
    out, a, b = [], 0, 0
    while a < p or b < q:
        v = best[a][b]
        if a < p and b < q and v == best[a + 1][b + 1] + (ok[a] == rk[b]):
            out.append(('*', js[b], xs[a]))
            a, b = a + 1, b + 1
        elif a < p and p > q and v == best[a + 1][b]:
            out.append(('-', None, xs[a]))
            a += 1
        else:
            out.append(('+', js[b], None))
            b += 1
    return out


# --- Keys -------------------------------------------------------------------

def nobranch(w):
    """The word with a branch offset masked."""
    op = w >> 26
    if op in (1, 4, 5, 6, 7) or (0x10 <= op <= 0x13 and (w >> 21) & 0x1F == 8):
        return w & 0xFFFF0000
    return w


def loose(w):
    """The word with each register field masked, but not a base $sp. The
    loosekey() of common.py also keeps the other register of a word with a
    base $sp, so its count can be higher."""
    w, op = nobranch(w), w >> 26
    if (w >> 21) & 0x1F == SP and (8 <= op <= 0x0F or 0x20 <= op <= 0x2E):
        return w & 0xFFE0FFFF
    return c.loosekey(w)


def nospill(area=None):
    """A key that masks the offset of each load and store with base $sp. With
    AREA (low, high), it masks only an offset from low to high-1."""
    lo, hi = area or (0, 0x8000)

    def key(w):
        if w >> 26 >= 0x20 and (w >> 21) & 0x1F == SP and lo <= (w & 0xFFFF) < hi:
            return w & 0xFFFF0000 | lo
        return nobranch(w)
    return key


# --- The register map -------------------------------------------------------

def fields(w):
    """The shifts of the fields of a word that name a CPU register."""
    op = w >> 26
    if op == 0:
        return () if w & 0x3F in (0x0C, 0x0D) else (21, 16, 11)
    if op == 1 or 0x30 <= op <= 0x33 or 0x38 <= op <= 0x3B:
        return (21,)
    if op in (2, 3):
        return ()
    if 0x10 <= op <= 0x13:
        return (16,) if (w >> 21) & 0x1F < 8 else ()
    return (21, 16)


def rename(w, regs):
    for s in fields(w):
        w = w & ~(0x1F << s) | regs[(w >> s) & 0x1F] << s
    return w


def _writes(w):
    """The CPU register that a word writes, or 0."""
    op = w >> 26
    if op == 0:
        return (w >> 11) & 0x1F if 11 in fields(w) else 0
    if 8 <= op <= 0x0F or 0x20 <= op <= 0x26:
        return (w >> 16) & 0x1F
    if 0x10 <= op <= 0x13 and (w >> 21) & 0x1F in (0, 2):
        return (w >> 16) & 0x1F
    return 0


def save_rows(words):
    """The indexes of the words that save and restore the saved registers.
    A save is a `sw` to the frame before the first write of the register. A
    restore is a `lw` of the same register from the same offset."""
    out, slots, written = set(), set(), set()
    for i, w in enumerate(words):
        op, rs, rt = w >> 26, (w >> 21) & 0x1F, (w >> 16) & 0x1F
        if rs == SP and rt in SAVED:
            if op == 0x2B and rt not in written:
                slots.add((rt, w & 0xFFFF))
                written.add(rt)
                out.add(i)
            elif op == 0x23 and (rt, w & 0xFFFF) in slots:
                out.add(i)
        written.add(_writes(w))
    return out


def _assign(gain):
    """The one-to-one choice of a column for each row with the most gain
    (the Hungarian method)."""
    n = len(gain)
    inf = float('inf')
    u, v, match, way = [0] * (n + 1), [0] * (n + 1), [0] * (n + 1), [0] * (n + 1)
    for r in range(1, n + 1):
        match[0], col = r, 0
        least, used = [inf] * (n + 1), [False] * (n + 1)
        while True:
            used[col] = True
            row, delta, nxt = match[col], inf, 0
            for k in range(1, n + 1):
                if not used[k]:
                    cost = -gain[row - 1][k - 1] - u[row] - v[k]
                    if cost < least[k]:
                        least[k], way[k] = cost, col
                    if least[k] < delta:
                        delta, nxt = least[k], k
            for k in range(n + 1):
                if used[k]:
                    u[match[k]] += delta
                    v[k] -= delta
                else:
                    least[k] -= delta
            col = nxt
            if match[col] == 0:
                break
        while col:
            match[col] = match[way[col]]
            col = way[col]
    out = [0] * n
    for k in range(1, n + 1):
        out[match[k] - 1] = k - 1
    return out


def register_map(ours, retail, saves, base):
    """The list {our register: retail register} that agrees with the most
    register fields of the rows that are the same in the loose alignment.
    It is one-to-one. A saved register becomes a saved register, a temporary
    a temporary, and the other registers do not change."""
    votes = [[0] * 32 for _ in range(32)]
    for mark, j, i in rows_of(ours, retail, loose):
        if mark == ' ' and i + base not in saves:
            for s in fields(ours[i][0]):
                votes[(ours[i][0] >> s) & 0x1F][(retail[j] >> s) & 0x1F] += 1
    regs = list(range(32))
    for group in (SAVED, TEMPS):
        # On equal votes, a register keeps its name.
        gain = [[votes[a][b] * 64 + (a == b) for b in group] for a in group]
        for a, k in zip(group, _assign(gain)):
            regs[a] = group[k]
    return regs


class Window:
    """Retail words A to B-1 against our words C to D-1."""

    def __init__(self, ours, retail, a, b, x, y, area=None, saves=None):
        self.a, self.b, self.x, self.y = a, b, x, y
        self.ours, self.retail = ours[x:y], retail[a:b]
        self.area = area
        saves = save_rows([o[0] for o in ours]) if saves is None else saves
        same = list(range(32))
        self.regs = register_map(self.ours, self.retail, saves, x)
        self.renamed = self._rename(saves)
        n = {'loose': distance(self.ours, self.retail, loose),
             'nospill': distance(self.ours, self.retail, nospill(area)),
             'strict': distance(self.ours, self.retail, nobranch)}
        n['map'] = distance(self.renamed, self.retail, nobranch) if self.regs != same else n['strict']
        if n['map'] >= n['strict']:
            n['map'], self.regs, self.renamed = n['strict'], same, self.ours
        self.counts = [n[k] for k in KINDS]

    def _rename(self, saves):
        return [o if i + self.x in saves else (rename(o[0], self.regs),) + tuple(o[1:])
                for i, o in enumerate(self.ours)]

    def rows(self, kind):
        """The rows for one of KINDS, with indexes of the full functions."""
        key = {'loose': loose, 'nospill': nospill(self.area)}.get(kind, nobranch)
        return rows_of(self.renamed if kind == 'map' else self.ours, self.retail, key,
                       self.a, self.x)

    def moved(self):
        """The registers that the map changes, ours first."""
        return ' '.join('%s>%s' % (c.GPR[a], c.GPR[b]) for a, b in enumerate(self.regs) if a != b)


# --- Block edges ------------------------------------------------------------

def _cuts(jumps, n):
    """The indexes 0 to N that no jump crosses. JUMPS holds (index, target).
    The delay slot belongs to its jump."""
    cover = [0] * (n + 2)
    for i, t in jumps:
        lo, hi = min(i, t), max(i + 2, t)
        cover[max(lo, 0) + 1] += 1
        cover[min(hi, n + 1)] -= 1
    out, s = [], 0
    for p in range(n + 1):
        s += cover[p]
        if s == 0:
            out.append(p)
    return out


def _branch(w, i):
    if nobranch(w) != w or w >> 26 in (1, 4, 5, 6, 7):
        d = w & 0xFFFF
        return i + 1 + (d - 0x10000 if d & 0x8000 else d)
    return None


def retail_cuts(retail, addr):
    jumps = []
    for i, w in enumerate(retail):
        t = _branch(w, i)
        if w >> 26 == 2:
            t = ((w & 0x3FFFFFF) * 4 - (addr & 0x0FFFFFFF)) // 4
        if t is not None and 0 <= t <= len(retail):
            jumps.append((i, t))
    return _cuts(jumps, len(retail))


def our_cuts(ours):
    jumps = []
    for i, (w, text, _) in enumerate(ours):
        t = _branch(w, i)
        if w >> 26 == 2:                        # objdump: j 1c <name+0x1c>
            m = re.search(r'<[^>+]+(?:\+0x([0-9a-f]+))?>', text)
            t = int(m.group(1) or '0', 16) // 4 if m else None
        if t is not None and 0 <= t <= len(ours):
            jumps.append((i, t))
    return _cuts(jumps, len(ours))


def our_edges(ours, retail, addr, edges):
    """Our index for each retail index of EDGES, from one loose alignment of
    the full functions. If no jump crosses the retail edge, our edge moves to
    the nearest index that no jump crosses. Return (index, moved by) pairs."""
    at, last = {}, len(ours)
    for _, j, i in reversed(rows_of(ours, retail, loose)):
        if i is not None and j is not None:
            last = i
        if j is not None:
            at[j] = last
    clean, cuts, out = set(retail_cuts(retail, addr)), our_cuts(ours), []
    for e in edges:
        if e in (0, len(retail)):
            out.append((len(ours) if e else 0, 0))
            continue
        p = at[e]
        q = min(cuts, key=lambda k: abs(k - p)) if e in clean else p
        q = max(q, out[-1][0]) if out else q
        out.append((q, q - p))
    return out

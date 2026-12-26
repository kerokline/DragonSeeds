"""Shared code for the matching tools in tools/match/ (README.md there).

The tools run in WSL or Linux, from the repo root, after `make` (and
`make VERSION=jp` for JP) has built the images. They read:

- the Makefile, for the tool paths, the flags and the per-file settings
  (CDK_FILES, NOSPLIT_FILES, REORDER_FILES and the others), so a file is
  compiled the way `make` compiles it;
- the splat configs, for the address and file offset of each image;
- the linked ELF of each image (build/<version>/<basename>.elf), for the
  address and size of each function by name;
- the retail image (build/<version>/baserom/...), for the retail words.

The retail words come from the baserom, not from asm/, because splat writes
no asm for a function in a `c` segment. Scratch output goes to
build/match/<version>/ only. Standard library only.
"""
import difflib
import glob
import hashlib
import os
import re
import shlex
import struct
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
JOBS = ['cm', 'dm', 'o1', 'sm', 'tm', 'vm', 'vs']
EXE_CONFIG = {'us': 'config/slus_007.34.yaml', 'jp': 'config/slps_015.14.yaml'}

SHT_NOBITS = 8
STT_FUNC, STT_SECTION = 2, 3

GPR = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3',
       't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
       's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7',
       't8', 't9', 'k0', 'k1', 'gp', 'sp', 's8', 'ra']


class CompileError(Exception):
    pass


def die(msg):
    sys.exit('error: ' + msg)


def main_guard(main):
    """Run MAIN, and print a compile error without a traceback."""
    try:
        main()
    except CompileError as e:
        die(str(e))


def norm(text):
    """One name for register 30: `fp` and `s8` are the same register."""
    return re.sub(r'\bfp\b', 's8', re.sub(r'\s+', ' ', text.strip()))


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


# --- Makefile ---------------------------------------------------------------

def _expand(s, var):
    """Expand $(NAME) and $(addprefix P,LIST). Other functions give ''."""
    out, i = '', 0
    while i < len(s):
        if s.startswith('$(', i):
            depth, j = 1, i + 2
            while j < len(s) and depth:
                depth += {'(': 1, ')': -1}.get(s[j], 0)
                j += 1
            inner = s[i + 2:j - 1]
            if inner.startswith('addprefix '):
                pre, lst = inner[10:].split(',', 1)
                pre = _expand(pre, var)
                out += ' '.join(pre + w for w in _expand(lst, var).split())
            elif re.fullmatch(r'\w+', inner):
                out += _expand(var.get(inner, ''), var)
            i = j
        elif s.startswith('$$', i):
            out += '$'
            i += 2
        else:
            out += s[i]
            i += 1
    return out


class Make:
    """The variables and per-file settings of the Makefile for one version."""

    def __init__(self, version):
        self.version = version
        var = {'VERSION': version, 'HOME': os.path.expanduser('~')}
        rules = []  # (list variable, variable, op, value), in file order
        text = open(os.path.join(ROOT, 'Makefile'), encoding='utf-8').read()
        text = text.replace('\\\n', ' ')
        stack = []  # [this branch is on, a branch was taken] for each ifeq
        in_define = False
        for line in text.split('\n'):
            if line.startswith('\t'):
                continue
            line = line.split('#')[0].rstrip()
            if line.startswith('define '):
                in_define = True
            if in_define:
                in_define = not line.startswith('endef')
                continue
            m = re.match(r'\s*(else\s+)?ifeq\s*\(\$\(VERSION\),(\w+)\)', line)
            if m:
                cond = m.group(2) == version
                if m.group(1):
                    taken = stack[-1][1]
                    stack[-1] = [cond and not taken, taken or cond]
                else:
                    stack.append([cond, cond])
                continue
            if line.strip() == 'else':
                stack[-1] = [not stack[-1][1], True]
                continue
            if line.strip() == 'endif':
                stack.pop()
                continue
            if not all(on for on, _ in stack):
                continue
            m = re.match(r'\$\(patsubst src/%\.c,\$\(BUILD\)/src/%\.o,\$\((\w+)\)\):'
                         r'\s*(\w+)\s*(:=|\+=)\s*(.*)$', line)
            if m:
                rules.append(m.groups())
                continue
            m = re.match(r'\s*([A-Za-z_]\w*)\s*(\?=|:=|\+=|=)\s*(.*)$', line)
            if m:
                name, op, val = m.groups()
                if op == '?=':
                    var[name] = os.environ.get(name, val) if name not in var else var[name]
                elif op == '+=':
                    var[name] = var.get(name, '') + ' ' + val
                else:
                    var[name] = val
        self.var = var
        self.rules = rules

    def get(self, name, var=None):
        return _expand((var or self.var).get(name, ''), var or self.var)

    def settings(self, key):
        """The variables for src file KEY (repo-relative), as `make` sets them."""
        var = dict(self.var)
        for lst, name, op, val in self.rules:
            if key in self.get(lst).split():
                if op == ':=':
                    var[name] = _expand(val, var)
                else:
                    var[name] = var.get(name, '') + ' ' + val
        return var

    def tool(self, name):
        return self.get('CROSS') + name


# --- Images -----------------------------------------------------------------

class Image:
    """The exe or one overlay of one version: config, ELF, baserom, address."""

    def __init__(self, version, name):
        self.version, self.name = version, name
        self.config = EXE_CONFIG[version] if name == 'exe' else \
            'config/job/%s.%s.yaml' % (name, version)
        text = open(os.path.join(ROOT, self.config), encoding='utf-8').read()
        opt = lambda k: re.search(r'(?m)^\s+%s:\s*(\S+)' % k, text).group(1)
        self.src = opt('src_path')
        self.asm = opt('asm_path')
        self.elf = opt('elf_path')
        target = opt('target_path')
        self.baserom = target.replace('build/%s/' % version, 'build/%s/baserom/' % version, 1)
        m = re.search(r'type:\s*code\s+start:\s*(0x[0-9A-Fa-f]+)\s+vram:\s*(0x[0-9A-Fa-f]+)', text)
        self.start, self.vram = int(m.group(1), 16), int(m.group(2), 16)
        self._funcs = None
        self._rom = None

    def funcs(self):
        """{name: (address, size)} of each function in the linked ELF."""
        if self._funcs is None:
            path = os.path.join(ROOT, self.elf)
            if not os.path.exists(path):
                die('%s is missing: run `make%s` first' % (
                    self.elf, '' if self.version == 'us' else ' VERSION=jp'))
            out = run([Make(self.version).tool('readelf'), '-sW', self.elf]).stdout
            self._funcs = {}
            for line in out.split('\n'):
                p = line.split()
                if len(p) == 8 and p[3] == 'FUNC' and int(p[2]) > 0:
                    self._funcs[p[7]] = (int(p[1], 16) & 0xFFFFFFFF, int(p[2]))
        return self._funcs

    def rom(self):
        if self._rom is None:
            self._rom = open(os.path.join(ROOT, self.baserom), 'rb').read()
        return self._rom

    def offset(self, addr):
        return addr - self.vram + self.start

    def words(self, addr, size):
        o = self.offset(addr)
        data = self.rom()[o:o + size]
        return [w for (w,) in struct.iter_unpack('<I', data[:len(data) & ~3])]

    def find(self, name):
        """(address, size) of a function by name, or None. On US, a
        `func_XXXXXXXX` name also finds the function at that address (it may
        have a new name now). On JP the address in a name is a US address,
        so the name must be in the JP map."""
        f = self.funcs()
        if name in f:
            return f[name]
        m = re.fullmatch(r'func_([0-9A-Fa-f]{8})', name)
        if m and self.version == 'us':
            a = int(m.group(1), 16)
            for addr, size in f.values():
                if addr == a:
                    return addr, size
        return None


def images(version):
    return [Image(version, n) for n in ['exe'] + JOBS]


def image_of(path, version):
    """The image a C path belongs to, from its folder, or None."""
    rel = os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, '/')
    m = re.match(r'src/job/(\w+)/', rel)
    if m:
        return Image(version, m.group(1))
    if rel.startswith('src/'):
        return Image(version, 'exe')
    m = re.match(r'drafts/\w+/(\w+)/', rel)       # drafts/<disc>/<image>/
    if m:
        return Image(version, 'exe' if m.group(1) == 'main' else m.group(1))
    return None


def locate(name, version, image=None):
    """(Image, address, size) of a function. Search all images if none given."""
    found = []
    for im in [image] if image else images(version):
        r = im.find(name)
        if r:
            found.append((im, r[0], r[1]))
    if not found:
        die('no function %s in the %s ELFs; give --addr' % (name, version))
    if len(found) > 1:
        die('%s is in %s; give --image' % (name, ', '.join(f[0].name for f in found)))
    return found[0]


# --- Compile ----------------------------------------------------------------

def scratch(version, *parts):
    d = os.path.join(ROOT, 'build', 'match', version, *parts)
    os.makedirs(d, exist_ok=True)
    return d


def object_dir(version, image, cfile, *parts):
    """The folder for the object of CFILE. It has the image name, because two
    images can have a file with the same name (data.c). A file outside src/
    also gets a hash of its folder, because each lane can have a copy of one
    file."""
    path = os.path.abspath(cfile)
    name = os.path.splitext(os.path.basename(path))[0]
    folder = os.path.dirname(os.path.relpath(path, ROOT)).replace(os.sep, '/')
    if not (folder + '/').startswith('src/'):
        name += '-' + hashlib.sha256(folder.encode()).hexdigest()[:8]
    return scratch(version, *parts, image.name if image else 'no-image', name)


def src_twin(image, base):
    """The src path of BASE.c in IMAGE (src/main/X.c for the exe), or None."""
    for path in sorted(glob.glob(os.path.join(ROOT, image.src, '**', base + '.c'), recursive=True)):
        rel = os.path.relpath(path, ROOT).replace(os.sep, '/')
        if image.name != 'exe' or not rel.startswith('src/job/'):
            return rel
    return None


def compile_c(cfile, version, image=None, extra_cc1=(), outdir=None, key=None, dumps=False,
              includes=()):
    """Compile CFILE as `make` would, into OUTDIR. Return the object path.

    KEY is the src path whose Makefile settings apply. By default it is the
    file itself, or for a file outside src/ the file of the same name in
    the src folder of IMAGE. A file outside src/ also gets -I for those
    folders, so that a quoted #include of the overlay header works."""
    mk = Make(version)
    cfile = os.path.abspath(cfile)
    base = os.path.splitext(os.path.basename(cfile))[0]
    rel = os.path.relpath(cfile, ROOT).replace(os.sep, '/')
    inc = []
    if key is None:
        if rel.startswith('src/'):
            key = rel
        elif image:
            key = src_twin(image, base) or '%s/%s.c' % (image.src, base)
    if not rel.startswith('src/') and image:
        inc = ['-I' + image.src]
        if key and os.path.dirname(key) != image.src:
            inc.append('-I' + os.path.dirname(key))
    inc = ['-I' + d for d in includes] + inc
    var = mk.settings(key or '')
    outdir = outdir or object_dir(version, image, cfile)
    out = os.path.join(outdir, base)
    cpp = [mk.tool('cpp')] + shlex.split(_expand(var['CPPFLAGS'], var)) + inc + [cfile]
    cc1 = shlex.split(_expand(var['CC1'], var)) + shlex.split(_expand(var['CC1FLAGS'], var))
    cc1 += list(extra_cc1)
    if dumps:
        cc1 += ['-dl', '-dg', '-dS', '-dc', '-ds', '-dL', '-dumpbase', out + '.c']
    cc1 += ['-o', out + '.s0']
    p1 = subprocess.Popen(cpp, cwd=ROOT, stdout=subprocess.PIPE)
    p2 = subprocess.run(cc1, cwd=ROOT, stdin=p1.stdout, capture_output=True, text=True)
    p1.stdout.close()
    if p1.wait() or p2.returncode:
        raise CompileError('compile failed: %s\n%s' % (rel, p2.stderr))
    maspsx = shlex.split(_expand(var['MASPSX'], var)) + shlex.split(_expand(var['MASPSXFLAGS'], var))
    with open(out + '.s0') as fi, open(out + '.s', 'w') as fo:
        r = subprocess.run(maspsx, cwd=ROOT, stdin=fi, stdout=fo, stderr=subprocess.PIPE, text=True)
    if r.returncode:
        raise CompileError('maspsx failed: %s\n%s' % (rel, r.stderr))
    prelude = shlex.split(_expand(var.get('AS_PRELUDE', ''), var))
    r = run([mk.tool('as')] + shlex.split(_expand(var['ASFLAGS'], var)) +
            ['-o', out + '.o'] + prelude + [out + '.s'])
    if r.returncode:
        raise CompileError('as failed: %s\n%s' % (rel, r.stderr))
    return out + '.o'


# --- Objects ----------------------------------------------------------------

class Elf:
    """The sections, symbols and relocations of a 32-bit little-endian ELF."""

    def __init__(self, path):
        data = open(path, 'rb').read()
        if data[:6] != b'\x7fELF\x01\x01':
            die('%s is not a 32-bit little-endian ELF' % path)
        shoff, = struct.unpack_from('<I', data, 32)
        shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 46)
        raw = [struct.unpack_from('<10I', data, shoff + i * shentsize) for i in range(shnum)]

        def text(table, off):
            start = raw[table][4] + off
            return data[start:data.index(b'\0', start)].decode('latin-1')

        self.names = [text(shstrndx, s[0]) for s in raw]
        self.flags = [s[2] for s in raw]
        self.types = [s[1] for s in raw]
        self.sizes = [s[5] for s in raw]
        self.data = [b'' if s[1] == SHT_NOBITS else data[s[4]:s[4] + s[5]] for s in raw]
        self.syms = []      # (name, value, binding, type, section index)
        self.relocs = {}    # {section index: [(offset, type, symbol index)]}
        for s in raw:
            if s[1] == 2:
                for off in range(s[4], s[4] + s[5], 16):
                    n, value, _, info, _, shndx = struct.unpack_from('<IIIBBH', data, off)
                    typ = info & 15
                    name = self.names[shndx] if typ == STT_SECTION else text(s[6], n)
                    self.syms.append((name, value, info >> 4, typ, shndx))
            elif s[1] == 9:
                self.relocs[s[7]] = [
                    (o, info & 0xFF, info >> 8)
                    for o, info in struct.iter_unpack('<II', data[s[4]:s[4] + s[5]])]
            elif s[1] == 4:
                die('%s has RELA relocations. This tool reads REL only.' % path)

    def globals(self):
        """{name: address} of each symbol that a link can use."""
        return {n: v for n, v, bind, _, shndx in self.syms if bind and shndx and n and
                not n.endswith('.NON_MATCHING')}     # a second splat name


def load_elf(im):
    path = os.path.join(ROOT, im.elf)
    if not os.path.exists(path):
        die('%s is missing: run `make%s` first' % (
            im.elf, '' if im.version == 'us' else ' VERSION=jp'))
    return Elf(path)


def not_in_link(obj, image):
    """The symbols that the object OBJ needs and the last link of IMAGE does
    not have. The link of an image has its own symbols, and only those other
    symbols that its retail code refers to (HANDOFF, "Traps")."""
    have = load_elf(image).globals()
    return sorted({n for n, _, bind, _, shndx in Elf(obj).syms
                   if bind and n and shndx == 0 and n not in have})


def warn_link(obj, image):
    """Print a warning for each name that not_in_link() gives."""
    for name in not_in_link(obj, image):
        print('warning: %s is not in the last link of %s (%s), so `make` can fail with this '
              'object. Use a symbol that the retail code of the image refers to. If the name '
              'is new in a symbol file, run `make` first.' % (name, image.name, image.version),
              file=sys.stderr)


def obj_funcs(obj, version):
    """{name: [(word, text, reloc)]} of each function in the .text of OBJ.
    reloc is (type, symbol) or None."""
    out = run([Make(version).tool('objdump'), '-d', '-z', '-r', '-j', '.text', obj]).stdout
    funcs, cur = {}, None
    for line in out.split('\n'):
        m = re.match(r'^[0-9a-f]+ <(\S+)>:', line)
        if m:
            cur = funcs.setdefault(m.group(1), [])
            continue
        if cur is None:
            continue
        m = re.match(r'^\s+[0-9a-f]+:\s+(R_MIPS_\w+)\s+(\S+)', line)
        if m and cur:
            cur[-1] = (cur[-1][0], cur[-1][1], (m.group(1), m.group(2)))
            continue
        m = re.match(r'^\s+[0-9a-f]+:\s+([0-9a-f]{8})\s+(.*)$', line)
        if m:
            cur.append((int(m.group(1), 16), norm(m.group(2)), None))
    return {k: v for k, v in funcs.items() if v}


def disasm(words, addr, version):
    """objdump text of retail WORDS that start at ADDR."""
    path = os.path.join(scratch(version), 'retail-%d.bin' % os.getpid())
    open(path, 'wb').write(b''.join(struct.pack('<I', w) for w in words))
    out = run([Make(version).tool('objdump'), '-D', '-z', '-b', 'binary', '-m', 'mips:3000',
               '-EL', '--adjust-vma=0x%X' % addr, path]).stdout
    os.remove(path)
    text = []
    for line in out.split('\n'):
        m = re.match(r'^\s*[0-9a-f]+:\s+[0-9a-f]{8}\s+(.*)$', line)
        if m:
            text.append(norm(m.group(1)))
    return text


def mask(reloc):
    if reloc is None:
        return 0xFFFFFFFF
    return 0xFC000000 if reloc[0] == 'R_MIPS_26' else 0xFFFF0000


def opkey(w):
    """The opcode of a word, for an aligned compare or a twin search."""
    op = w >> 26
    if op == 0:
        return ('R', w & 0x3F)
    if op == 1:
        return ('RI', (w >> 16) & 0x1F)
    return op


def alikey(w):
    """The aligned-compare key: the word with its immediate or target masked."""
    op = w >> 26
    if op == 0:
        return w
    if op in (2, 3):
        return w & 0xFC000000
    return w & 0xFFFF0000


def nobranch(w):
    """The word with a branch offset masked."""
    op = w >> 26
    if op in (1, 4, 5, 6, 7) or (0x10 <= op <= 0x13 and (w >> 21) & 0x1F == 8):
        return w & 0xFFFF0000
    return w


def loosekey(w):
    """The word with its register fields masked, for a compare of the shape
    only. A base register `$sp` stays, so a frame access stays visible, but
    the register that it loads or stores is masked. A branch offset is
    masked, because one insert changes them all. The sub-opcode of a REGIMM
    word and the coprocessor register of an `lwc2`, `swc2` or `mfc2` word
    stay. All loose counts use this key."""
    w, op = nobranch(w), w >> 26
    rs = (w >> 21) & 0x1F
    if op == 0:
        return w & 0xFC0007FF
    if op in (2, 3):
        return w
    if op == 1:
        return w & 0xFC1FFFFF
    if op == 0x12:
        return w & 0xFFE0FFFF if rs < 0x10 else w
    if op in (0x32, 0x3A):
        return w if rs == 29 else w & 0xFC1FFFFF
    return w & 0xFFE0FFFF if rs == 29 else w & 0xFC00FFFF


def compare(ours, retail, aligned=False, loose=False):
    """Compare our instructions with the retail words.

    Return rows (mark, retail index, ours index), where mark is ' ' for a
    match, '*' for a different word, '-' for a word only in ours and '+'
    for a word only in retail. Relocated fields are masked. With LOOSE, the
    register fields are masked too (loosekey)."""
    rows = []
    key = loosekey if loose else (lambda w: w)
    if not aligned:
        for k in range(max(len(ours), len(retail))):
            i = k if k < len(ours) else None
            j = k if k < len(retail) else None
            same = i is not None and j is not None and \
                key(ours[i][0] & mask(ours[i][2])) == key(retail[j] & mask(ours[i][2]))
            rows.append((' ' if same else '*', j, i))
        return rows
    return _aligned_rows(ours, retail, 0, key)


def compare_block(ours, retail, lo, hi, loose=False):
    """Compare a part of a function: retail words LO to HI-1 only, aligned
    with all of our words. Our words before the first aligned row and after
    the last aligned row are other parts of our function, so the rows drop
    them. Return rows as compare() does, with retail indexes of the whole
    function."""
    key = loosekey if loose else (lambda w: w)
    part = retail[lo:hi]
    # Find the window with the full words and with the loose words. With
    # LOOSE, more words look the same, so a short part can find the wrong
    # window; without it, other registers can hide the right one. Keep the
    # window that gives fewer differences.
    best = None
    for wkey in (lambda w: w, loosekey):
        s, e = _window(ours, part, wkey)
        rows = [(m, j, i + s if i is not None else None)
                for m, j, i in _aligned_rows(ours[s:e], part, lo, key)]
        keep = [k for k, r in enumerate(rows) if r[1] is not None and r[2] is not None]
        if keep:
            a, b = keep[0], keep[-1]
            rows = [r for k, r in enumerate(rows) if a <= k <= b or r[2] is None]
        else:
            rows = [r for r in rows if r[1] is not None]
        if best is None or count(rows) < count(best):
            best = rows
    return best


def _window(ours, part, key):
    """The slice [s, e) of OURS that holds the code of PART. A short part
    has matches all over a large function (a `nop`, a `lui`), so take the
    window of about the part's length with the most matched words."""
    sm = difflib.SequenceMatcher(None, [alikey(key(o[0])) for o in ours],
                                 [alikey(key(w)) for w in part], autojunk=False)
    blocks = [b for b in sm.get_matching_blocks() if b.size]
    if not blocks:
        return 0, len(ours)
    width = len(part) * 3 // 2 + 16
    best, ba, bb, b = -1, 0, 0, 0
    for a in range(len(blocks)):
        b = max(b, a)
        while b + 1 < len(blocks) and \
                blocks[b + 1].a + blocks[b + 1].size - blocks[a].a <= width:
            b += 1
        n = sum(x.size for x in blocks[a:b + 1])
        if n > best:
            best, ba, bb = n, a, b
    first, last = blocks[ba], blocks[bb]
    s = max(0, first.a - first.b - 8)
    e = min(len(ours), last.a + last.size + len(part) - (last.b + last.size) + 8)
    return s, e


def _aligned_rows(ours, retail, base, key):
    """Rows of a difflib alignment. BASE is added to each retail index."""
    rows = []
    sm = difflib.SequenceMatcher(None, [alikey(key(o[0])) for o in ours],
                                 [alikey(key(w)) for w in retail], autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            for i, j in zip(range(i1, i2), range(j1, j2)):
                m = mask(ours[i][2])
                rows.append((' ' if key(ours[i][0] & m) == key(retail[j] & m) else '*', base + j, i))
            continue
        n = max(i2 - i1, j2 - j1)
        for k in range(n):
            i = i1 + k if i1 + k < i2 else None
            j = base + j1 + k if j1 + k < j2 else None
            rows.append(('*' if i is not None and j is not None else
                         '-' if i is not None else '+', j, i))
    return rows


def count(rows, lo=None, hi=None):
    """Rows that differ. With LO and HI, only rows at retail index LO..HI-1;
    a row only in ours counts at the retail index before it."""
    n, last = 0, -1
    for mark, j, _ in rows:
        pos = j if j is not None else last
        if j is not None:
            last = j
        if mark != ' ' and (lo is None or lo <= pos < hi):
            n += 1
    return n


def add_common_args(ap):
    ap.add_argument('--version', default='us', choices=['us', 'jp'])
    ap.add_argument('--image', help='exe or an overlay (sm); found from the path or the ELFs if not given')
    ap.add_argument('--cc1-flags', default='', help='extra cc1 flags in one string; write --cc1-flags="-O3 ..."')
    ap.add_argument('--as-file', help='the src path whose Makefile settings apply (default: from the path)')
    ap.add_argument('-I', dest='include', action='append', default=[], help='one more include folder')


def resolve_image(args, cfile=None):
    if args.image:
        return Image(args.version, args.image)
    return image_of(cfile, args.version) if cfile else None


def target_funcs(obj_f, args, image):
    """[(name, image, address, size)] of the functions to compare."""
    names = [args.func] if getattr(args, 'func', None) else list(obj_f)
    out = []
    for name in names:
        if name not in obj_f:
            die('no function %s in the object (it has %s)' % (name, ', '.join(obj_f)))
        if getattr(args, 'addr', None):
            im = image or die('--addr needs --image')
            addr = int(args.addr, 16)
            size = next((s for a, s in im.funcs().values() if a == addr), len(obj_f[name]) * 4)
            out.append((name, im, addr, size))
        else:
            im, addr, size = locate(name, args.version, image)
            out.append((name, im, addr, size))
    return out


def build_image(args, cfile=None):
    """The image of --func, or of func_<file name>, from the ELFs."""
    if getattr(args, 'func', None):
        return locate(args.func, args.version)[0]
    base = os.path.splitext(os.path.basename(cfile or args.file))[0]
    r = [im for im in images(args.version) if im.find('func_' + base)]
    return r[0] if len(r) == 1 else None


def build(cfile, args, dumps=False, outdir=None):
    """Compile CFILE with the common arguments. Return (object, image)."""
    image = resolve_image(args, cfile) or build_image(args, cfile)
    if image is None:
        die('cannot tell the image of %s: give --image' % cfile)
    return compile_c(cfile, args.version, image, shlex.split(args.cc1_flags), outdir=outdir,
                     key=args.as_file, dumps=dumps, includes=args.include), image


def pin(args):
    """Fix the image, the settings and the include folder of args.file, so
    that a variant of it in a scratch folder compiles the same way."""
    image = resolve_image(args, args.file)
    if image is None:
        image = build_image(args)
    args.image = image.name if image else None
    rel = os.path.relpath(os.path.abspath(args.file), ROOT).replace(os.sep, '/')
    if args.as_file is None and rel.startswith('src/'):
        args.as_file = rel
    args.include = [os.path.dirname(os.path.abspath(args.file))] + args.include


def variant_dir(args):
    """A new scratch folder for the variants of one run."""
    return scratch(args.version, 'var-%d' % os.getpid())


def score(cfile, args, outdir=None):
    """Compile and compare. Return the total count of rows that differ, or
    None if the file does not compile."""
    try:
        obj, image = build(cfile, args, outdir=outdir)
    except CompileError:
        return None
    of = obj_funcs(obj, args.version)
    total = 0
    for name, im, addr, size in target_funcs(of, args, image):
        total += count(compare(of[name], im.words(addr, size), getattr(args, 'aligned', False)))
    return total

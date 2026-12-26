#!/usr/bin/env python3
"""The tests of the matching tools. They need no disc, no build and no compiler:
all code words and addresses here are invented.

    python3 tools/match/match_test.py
"""
import argparse
import contextlib
import io
import os
import struct
import sys
import tempfile
import types
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import align  # noqa: E402
import common as c  # noqa: E402
import jpport  # noqa: E402
import reloc  # noqa: E402

V0, A0, S0, S1, SP, RA = 2, 4, 16, 17, 29, 31
NOP = 0
BASE = 0x80100000


def imm(op, rs, rt, value):
    return op << 26 | rs << 21 | rt << 16 | value & 0xFFFF


def addiu(rt, rs, v): return imm(0x09, rs, rt, v)
def lw(rt, v, rs): return imm(0x23, rs, rt, v)
def sw(rt, v, rs): return imm(0x2B, rs, rt, v)
def beq(rs, rt, v): return imm(0x04, rs, rt, v)
def lui(rt, v): return imm(0x0F, 0, rt, v)
def jal(addr=0): return 3 << 26 | addr >> 2 & 0x3FFFFFF


JR_RA = RA << 21 | 8


def make_elf(text, relocs, symbols):
    """A relocatable ELF with a .text. RELOCS: (offset, type, symbol name).
    SYMBOLS: (name, value, type), where the type None is an undefined name."""
    names = [''] + [s[0] for s in symbols]
    strtab = b''.join(n.encode() + b'\0' for n in names)
    at = lambda n: strtab.index(b'\0' + n.encode() + b'\0') + 1
    symtab = bytes(16) + b''.join(
        struct.pack('<IIIBBH', at(n), v, 0, 1 << 4 | (t or 0), 0, 0 if t is None else 1)
        for n, v, t in symbols)
    rel = b''.join(struct.pack('<II', o, names.index(n) << 8 | t) for o, t, n in relocs)
    shstr = b'\0.text\0.rel.text\0.symtab\0.strtab\0.shstrtab\0'
    code = struct.pack('<%dI' % len(text), *text)
    parts = [('', 0, 0, b'', 0, 0), ('.text', 1, 6, code, 0, 0), ('.rel.text', 9, 0, rel, 3, 1),
             ('.symtab', 2, 0, symtab, 4, 0), ('.strtab', 3, 0, strtab, 0, 0),
             ('.shstrtab', 3, 0, shstr, 0, 0)]
    body, heads = b'', b''
    for name, typ, flags, data, link, info in parts:
        heads += struct.pack('<10I', shstr.index(name.encode() + b'\0'), typ, flags, 0,
                             52 + len(body), len(data), link, info, 4, 0)
        body += data + bytes(-len(data) % 4)
    head = b'\x7fELF\x01\x01\x01' + bytes(9) + struct.pack(
        '<HHIIIIIHHHHHH', 1, 8, 1, 0, 0, 52 + len(body), 0, 52, 0, 0, 40, len(parts), 5)
    return head + body + heads


class Loose(unittest.TestCase):
    def test_frame_word(self):
        self.assertEqual(c.loosekey(sw(S0, 0x10, SP)), c.loosekey(sw(S1, 0x10, SP)))
        self.assertEqual(c.loosekey(addiu(A0, SP, 0x10)), c.loosekey(addiu(V0, SP, 0x10)))
        self.assertNotEqual(c.loosekey(sw(S0, 0x10, SP)), c.loosekey(sw(S0, 0x14, SP)))
        self.assertNotEqual(c.loosekey(sw(S0, 0x10, SP)), c.loosekey(sw(S0, 0x10, A0)))
        self.assertNotEqual(c.loosekey(sw(S0, 0x10, SP)), c.loosekey(lw(S0, 0x10, SP)))

    def test_coprocessor_register_stays(self):
        for rs in (SP, A0):         # lwc2
            self.assertNotEqual(c.loosekey(imm(0x32, rs, 1, 0)), c.loosekey(imm(0x32, rs, 2, 0)))

    def test_same_count(self):
        ours = [(w, '', None) for w in (sw(S0, 0x10, SP), beq(A0, 0, 1), NOP, JR_RA, NOP)]
        retail = [sw(S1, 0x10, SP), beq(V0, 0, 2), NOP, addiu(V0, 0, 1), JR_RA, NOP]
        window = align.Window(ours, retail, 0, len(retail), 0, len(ours))
        self.assertEqual(window.counts[0], 1)
        self.assertEqual(c.count(align.rows_of(ours, retail, c.loosekey)), 1)
        self.assertEqual(c.count(c.compare(ours, retail, True, True)), 1)


class Folders(unittest.TestCase):
    def test_image_name(self):
        with tempfile.TemporaryDirectory() as root, mock.patch.object(c, 'ROOT', root):
            image = types.SimpleNamespace(name='sm')
            dirs = {c.object_dir(v, types.SimpleNamespace(name=n), root + '/src/data.c')
                    for v in ('us', 'jp') for n in ['exe'] + c.JOBS}
            self.assertEqual(len(dirs), 16)
            src = c.object_dir('us', image, root + '/src/job/sm/a.c')
            self.assertEqual(src, os.path.join(root, 'build', 'match', 'us', 'sm', 'a'))
            drafts = {c.object_dir('us', image, '%s/%s/a.c' % (root, d)) for d in ('lane1', 'lane2')}
            self.assertEqual(len(drafts | {src}), 3)


class Reloc(unittest.TestCase):
    """func: a call, a branch over one word, and a load of a global."""
    SYMS = {'callee': 0x80012340, 'gValue': 0x80098000}
    CODE = [jal(), NOP, beq(V0, 0, 2), NOP, addiu(S0, 0, 1), lui(V0, 0), lw(V0, 0, V0), JR_RA, NOP]
    RETAIL = [jal(0x80012340), NOP, beq(V0, 0, 2), NOP, addiu(S0, 0, 1), lui(V0, 0x800A),
              lw(V0, 0x8000, V0), JR_RA, NOP]

    def count(self, code, retail, syms=None, call=None):
        """(count, text) of the aligned compare. The relocations are at the
        jal, the lui and the lw of CODE."""
        at = {w >> 26: 4 * i for i, w in enumerate(code)}
        relocs = sorted([(at[3], 4, call or 'callee'), (at[0x0F], 5, 'gValue'), (at[0x23], 6, 'gValue')])
        names = sorted({n for _, _, n in relocs})
        data = make_elf(code, relocs, [('func', 0, c.STT_FUNC)] + [(n, 0, None) for n in names])
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, 'x.o')
            with open(path, 'wb') as f:
                f.write(data)
            maps = types.SimpleNamespace(addrs=syms or self.SYMS, name=lambda a: '')
            obj = reloc.Object(path, None, maps)
        obj.func_addr['func'] = BASE
        rel = obj.relocs(obj.text)
        obj.align('func', retail, rel)
        report = reloc.Report(obj, argparse.Namespace(q=False, all=False))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            report.part(obj.text, 0, BASE, obj.words['func'], retail, rel, obj.rows['func'])
            report.finish()
        return report.count, out.getvalue()

    def test_match(self):
        self.assertEqual(self.count(self.CODE, self.RETAIL), (0, ''))

    def test_wrong_symbol(self):
        syms = dict(self.SYMS, callee=0x80012344)
        self.assertEqual(self.count(self.CODE, self.RETAIL, syms)[0], 1)

    def test_unknown_symbol(self):
        n, text = self.count(self.CODE, self.RETAIL, call='nobody')
        self.assertEqual(n, 1)
        self.assertIn('nobody is in no symbol file', text)
        self.assertIn('0x80012340', text)

    def test_wrong_branch(self):
        code = self.CODE[:2] + [beq(V0, 0, 3)] + self.CODE[3:]
        self.assertEqual(self.count(code, self.RETAIL)[0], 1)

    def test_other_length_is_never_0(self):
        for i in range(len(self.CODE) + 1):
            for word in (NOP, addiu(A0, 0, 7)):
                longer = self.CODE[:i] + [word] + self.CODE[i:]
                self.assertGreater(self.count(longer, self.RETAIL)[0], 0, (i, word))
                more = self.RETAIL[:i] + [word] + self.RETAIL[i:]
                self.assertGreater(self.count(self.CODE, more)[0], 0, (i, word))

    def test_shifted_rows_agree(self):
        # One more word at the start: only that word counts.
        self.assertEqual(self.count([addiu(A0, 0, 7)] + self.CODE, self.RETAIL)[0], 1)
        # One more word in the branch: the offset changes, the target does not.
        code = self.CODE[:2] + [beq(V0, 0, 3), NOP, addiu(A0, 0, 7)] + self.CODE[4:]
        self.assertEqual(self.count(code, self.RETAIL)[0], 1)

    def test_shifted_wrong_symbol(self):
        syms = dict(self.SYMS, gValue=0x80098004)
        n, text = self.count([addiu(A0, 0, 7)] + self.CODE, self.RETAIL, syms)
        self.assertEqual(n, 2)          # the word, and the LO16
        self.assertIn('gValue = 0x80098004 | retail 0x80098000', text)


class Link(unittest.TestCase):
    def test_missing_name(self):
        data = make_elf([jal(), NOP, jal(), NOP], [(0, 4, 'known'), (8, 4, 'parent')],
                        [('func', 0, c.STT_FUNC), ('known', 0, None), ('parent', 0, None)])
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, 'x.o')
            with open(path, 'wb') as f:
                f.write(data)
            linked = types.SimpleNamespace(globals=lambda: {'known': 1, 'other': 2})
            with mock.patch.object(c, 'load_elf', return_value=linked):
                self.assertEqual(c.not_in_link(path, None), ['parent'])


CONFIG = """segments:
  - name: tm
    type: code
    start: 0x0
    vram: 0x80100000
    subsegments:
      - [0x0, rodata, tm_rodata_0]
      - [0x100, asm]
      - [0x800, data, tm_data]
"""


class Config(unittest.TestCase):
    SEG = (0x200, 0x300, 'c', '80100200', lambda s, e: 'asm')
    RODATA = (0x20, 0x40, 'rodata', '80100200', jpport.rodata_name)

    def insert(self, *steps):
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, 'tm.yaml')
            with open(path, 'w', encoding='utf-8') as f:
                f.write(CONFIG)
            with contextlib.redirect_stdout(io.StringIO()):
                for start, end, kind, name, after in steps:
                    jpport.insert(path, hex(start), hex(end), kind, name, after)
            with open(path, encoding='utf-8') as f:
                return f.read()

    def test_both_orders(self):
        text = self.insert(self.SEG, self.RODATA)
        self.assertEqual(text, self.insert(self.RODATA, self.SEG))
        self.assertIn('- [0x20, .rodata, 80100200]\n      - [0x40, rodata, tm_rodata_40]\n', text)
        self.assertIn('- [0x200, c, 80100200]\n      - [0x300, asm]\n', text)

    def test_twice(self):
        for step, start in ((self.SEG, 0x400), (self.RODATA, 0x60)):
            with self.assertRaises(SystemExit):
                self.insert(step, (start, start + 0x20) + step[2:])


class Syms(unittest.TestCase):
    """jpport.py syms: a call of `callee`, and the retail code of it."""

    def run_syms(self, retail, write):
        ours = [(jal(), 'jal', ('R_MIPS_26', 'callee')), (NOP, 'nop', None),
                (addiu(V0, 0, 1), 'li', None), (JR_RA, 'jr', None), (NOP, 'nop', None)]
        image = types.SimpleNamespace(vram=BASE, funcs=lambda: {'x': (BASE, 4 * len(retail))},
                                      words=lambda a, n: retail)
        out, status = io.StringIO(), 0
        with tempfile.TemporaryDirectory() as d:
            exe, job = os.path.join(d, 'exe.txt'), os.path.join(d, 'job.txt')
            args = argparse.Namespace(file='x.c', image='tm', func='func', addr=hex(BASE),
                                      write=write, exe_map=exe, map=job)
            for path in (exe, job):
                open(path, 'w').close()
            with mock.patch.object(c, 'Image', return_value=image), \
                    mock.patch.object(c, 'build', return_value=('x.o', image)), \
                    mock.patch.object(c, 'obj_funcs', return_value={'func': ours}), \
                    contextlib.redirect_stdout(out):
                try:
                    jpport.cmd_syms(args)
                except SystemExit as e:
                    status = e.code
            with open(exe) as f, open(job) as g:
                return out.getvalue(), status, f.read() + g.read()

    def test_match(self):
        retail = [jal(0x80012340), NOP, addiu(V0, 0, 1), JR_RA, NOP]
        text, status, maps = self.run_syms(retail, True)
        self.assertRegex(text, r'add +callee +0x80012340')
        self.assertEqual((status, maps), (0, 'callee = 0x80012340;\nfunc = 0x80100000;\n'))

    def test_no_match(self):
        retail = [jal(0x80012340), NOP, addiu(V0, 0, 2), JR_RA, NOP]
        for write in (False, True):
            text, status, maps = self.run_syms(retail, write)
            self.assertRegex(text, r'UNPROVEN +callee +0x80012340')
            self.assertNotRegex(text, r'(?m)^add ')
            self.assertTrue(status)
            self.assertEqual(maps, '')


if __name__ == '__main__':
    unittest.main(warnings='ignore')     # the tools leave files for Python to close

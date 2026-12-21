# Round 14, lane jp-vs (JP disc, 2026-12-21)

Overlay `JOB/VS.X`. Counts from `tools/match/try.py --version jp --aligned -q`,
with the Cygnus compiler. The US count is 0 for each file after its change.
All nine functions have a JP twin, in the same order as on US.

## func_800C3608, US 0x800C3608, JP 0x800C1B5C: ported

- Twin: the US C at JP is 0, and each known relocation points to the
  mapped JP address of its name.
- No JP difference. No rodata. Segment `[0x26024, c, 800C3608]`.
- New JP names: 2.

## func_800B9F70, US 0x800B9F70, JP 0x800B8068: ported

- Twin and count: as above, 0. No JP difference.
- Rodata `[0xBF8, .rodata, 800B9F70]` and `[0xC0C, rodata, vs_rodata_C0C]`.
  Segment `[0x1C530, c, 800B9F70]`, after `[0x1BE20, asm]`.
- New JP names: 2.

## func_800BAF20, US 0x800BAF20, JP 0x800B9114: ported

- Twin: the name was already in the map. The US C at JP: 7.
- Changed for both discs (US stays 0): `D_8008D610.unk3C` in place of
  `D_8008D64C`. The address is the same.
- No rodata. Segment `[0x1D5DC, c, 800BAF20]`. New JP names: 5.

## func_800C0508, US 0x800C0508, JP 0x800BE878: ported

- Twin: the name was already in the map. The US C at JP: 0.
- Rodata `[0xD38, .rodata, 800C0508]` (0x60 bytes, up to the rodata of
  `800C1184`). Segment `[0x22D40, c, 800C0508]`. New JP names: 6.

## func_800B7264, US 0x800B7264, JP 0x800B570C: ported

- Twin: the same GTE code and the same callees. The US C at JP: 11.
- JP does not test the pause `D_800EDAD0`. One `#ifndef VERSION_JP`.
- No rodata. Segment `[0x19BD4, c, 800B7264]`. New JP names: 2.

## func_800B278C (effect 12), US 0x800B278C, JP 0x800B0D10: ported

- Twin: the same GTE code, tables and callees. The US C at JP: 112.
- JP differences: JP moves the age `D_800ECF78` and tests its end at the
  start of the function (US: at the end). JP has no pause test, and it does
  not use the last-frame array `D_800C6E50`.
- Changed for both discs (US stays 0), 13 to 0:
  - the age is read in the test of the found loop, with no variable `tt`,
  - `ku` is set before `kk`.
- No rodata. Segments `[0x151D8, c, 800B278C]` and `[0x15B88, asm]`. New JP
  names: 5.

## func_800B98B4 (phase 0), US 0x800B98B4, JP 0x800B7958: ported

- Twin: the same file loads and callees. The US C at JP: 59.
- JP differences: records of 0x72 bytes at 0x310, record fields after the
  name 0x10 lower, save block 0xD80. Four macros. The count is then 17.
- Changed for both discs (US stays 0), 17 to 0: the `CD\WP.DAT` loop
  starts with `p = BUF; n = *p; p++;`, as the other file blocks do.
- Cause: `loop.c` compares the value of the giv of `gBattleSetup.unk8[i]`
  (62) with the number of insns of the loop (61). Retail does not reduce
  this giv, so its loop has two or more insns that go away later. The count
  `n` is not used here, but `n` has other uses, so cse keeps the read and
  flow deletes it.
- No rodata. Segment `[0x1BE20, c, 800B98B4]`. New JP names: 9.

## func_800B31A0 (effect 13), US 0x800B31A0, JP 0x800B16C0: ported

- Twin: the same GTE code, tables and callees. The US C at JP: 108.
- JP differences: as in effect 12 (the age moves at the start, no pause, no
  last-frame array `D_800C70EC`). The count is then 17.
- Changed for both discs (US stays 0), 17 to 0: in the last loop the
  constant is `len = 0x13;`. The variables `n` and `total` are gone.
- Cause: `loop.c` (`combine_movables`) joins two moves of one constant,
  but not when the register has uses out of the loop. `len` is also the
  length in loop 1. The two moves then count, the threshold falls by 3 more,
  and `arg0 * 8` stays in the loop, as in retail. The review item on `n` and
  `total` in `r14-v2.md` is closed.
- No rodata. Segments `[0x15B88, c, 800B31A0]` and `[0x16D00, asm]`. New JP
  names: 10.

## func_800B4364, US 0x800B4364, JP 0x800B2838: count 0, NOT landed

- Twin: the same tables and callees. The US C at JP: 36.
- One JP difference: no test of the pause `D_800EDAD0`. Count 0, US still 0.
- It needs three names in the exe map `config/symbol_addrs.jp.txt`, which
  this lane does not edit:
  - `func_80034350 = 0x80032948;`
  - `func_800349D8 = 0x80032FD0;`
  - `func_80034B40 = 0x80033138;`
- A test build with these names in the VS map for a short time, and the
  segment below, gave `build/jp/JOB/VS.X: OK`. The names and the segment are
  out again.
- To land it: add the three lines, and change `[0x16D00, asm]` to
  `[0x16D00, c, 800B4364]` in `config/job/vs.jp.yaml`.
- The 29 data names and the function name are in the VS map now. Also new:
  `D_800C4A6C_jp` 0x800C4A6C, the JP object that has the address of the US
  name.

## func_800C276C, US 0x800C276C, JP 0x800C0BA8: NOT ported, 289 to 33

- Draft: `drafts/jp/vs/800C276C.c`. All rows out of the strip loop match, and
  the frame is now `0x110`, as in retail.
- What closed the rows: the two cell pointers are set at the top of the
  inner loop, `r1` first with `(*(D_800EE660 + j + 1))[i]`, then `r0` with
  the flat index `j * 22 + i`.
- Cause: `loop.c` lowers its threshold by 3 for each move. Retail keeps
  `&col`, `&out` and the address of `D_800EF0F8` in the inner loop, so nine
  or more moves come before them. `D_800EE660[j]` with `[j + 1]` gives five
  moves, and the form above gives ten.
- The open rows: retail makes the sum of `D_800EE660` and `j * 88` one
  value for `r0`, and then adds `i * 4`. Ours adds `j * 22` and `i` first.
  The slots of retail are `r1`, `r0`, `j * 88` at `0xD0`, `0xD4`, `0xD8`.
- Lead: the 2D form of `r0` gives the correct sum, but the life of the
  address of `D_800EE660` is then 4 or 5 insns. It must be 7 or more to
  move after the five moves of `j * 88`.
- Tried by script, no gain: row and cell pointers in each order, separate
  row variables, `r1` set in the second test, `r0 = r1 - 22`, and flat
  indexes with no pointer.
- The rodata object at JP `0x8009CA78` needs a `.rodata` split at the landing.

## Lessons

- A count that stops at some rows around one hoisted value is often the
  threshold in `loop.c`. Read the `.loop` dump, count the moves before the
  value, and find the source form that makes more or fewer moves.
- A constant in a variable that also has a use out of the loop is a
  separate move. A variable that only this loop uses is joined.
- A dead read into a variable with other uses stays in the insn count of
  `loop.c`, and it leaves no code.

## Builds

After the last change, `make VERSION=jp check-job_vs` and `make check-job_vs`
both print `build/<version>/JOB/VS.X: OK`. The full `make` was not run.

# Round 14, lane jp-ov (JP disc, 2026-12-21)

Counts from `tools/match/try.py --version jp --aligned -q`, with the
Cygnus compiler unless a line says other. US is 0 for each file after the
change (`try.py -q`).

## func_800C1594 (VS HUD), US 0x800C1594, JP 0x800BFA04: ported

- Twin: the name was already in `config/job/vs.symbol_addrs.jp.txt`. It
  writes the same sprites, and it calls the same functions.
- The US C at JP: 36. JP differences:
  - the sprite set of the gauges is 7 (US 6): macro `SPR_GAUGE`,
  - no test of `D_800FBA08`,
  - no test of flag `0x100000` before the count-down of `D_800EDB38`.
- `D_8008D654` is `D_8008D610[17]`. The C now reads the array element on
  both discs (0 on both), so no new exe name is necessary.
- No rodata. Segment `[0x23ECC, c, 800C1594]`. New JP names: 5 (VS file).

## func_800BC248 (battle phase 5), US 0x800BC248, JP 0x800BA450: ported (Cygnus)

- Twin: `twins.py` 0.964. It calls the same five functions and writes the
  same battle arrays.
- The US C at JP: 82. JP differences:
  - the first loop does not move the name of player 1 to the left by its
    width, and the second x is 0x64 (US 0x94): macro `NAME_X2`.
- Three forms changed for both discs (US stays 0):
  - `D_800EDBA8[1][0]` in place of `D_800EDBB0`. JP needs it.
  - The old HP is in `b`, and the index of the third loop has its own
    variable `n`. With the index in `b`, JP has 7 differences
    (`a0` and `a1` swapped).
  - `D_8008A9B8` and `D_8008A9BC` are now `gBattleCtx[8]` and
    `gBattleCtx[9]`. The addresses are the same, and `gBattleCtx` is in the
    two exe maps, so no new exe name is necessary.
- No rodata. Segment `[0x1E918, c, 800BC248]`. New JP names: 11 (VS file).

## func_800B1B58 (battle effect 11), US 0x800B1B58, JP 0x800B00DC: ported

- Twin: `twins.py` 0.981. The same GTE code and the same two primitive
  tables.
- The US C at JP: 52. JP does not test the pause `D_800EDAD0`, and it does
  not use the last-frame array `D_800C6DEC`. Four `#ifndef VERSION_JP`.
- No rodata. Segment `[0x145A4, c, 800B1B58]`, then `[0x151D8, asm]`. New
  JP names: 6 (VS file). The dead branch of the US match stays.

## func_800A0E18, US 0x800A0E18 (TM), JP 0x8009F1AC: ported

- Twin: the name was already in `config/job/tm.symbol_addrs.jp.txt`. The
  same 10 states and the same callees.
- The US C at JP: 322. JP differences:
  - the save: money 0x214, records of 0x72 bytes at 0x310, size 0xD80,
  - names of 6 glyphs 16 pixels wide, lines of 10 and 7 glyphs 12 pixels
    wide, labels of 6 glyphs, table rows of 8 and 2 glyphs,
  - pad masks 0x20 and 0x40 (US 0x40 and 0x10),
  - the line of the dragon kind has fixed places and 5 glyphs, with one
    glyph for the colour and an end glyph 0x4AB.
- Form changed for both discs: `rows` is an `if`/`else`, not `rows = 4`
  and then an `if`. With the old form JP has 43 differences. The cause is
  `cse.c`, `cse_around_loop`: it puts a copy of `arg1 * 8` before the
  loop only if cse1 does not follow the path around the `if`. The
  `if`/`else` stops that path, and jump2 then makes the same branch.
- Rodata `[0x178, .rodata, 800A0E18]`, `[0x1A0, rodata, tm_rodata_1A0]`.
  Segment `[0x3674, c, 800A0E18]`, then `[0x491C, asm]`. New JP names: 7
  (TM file).

## func_800A45D0, US 0x800A45D0 (VM), JP 0x800A2AE0: ported

- Twin: `twins.py` 0.958. The same battle record counters, wager
  transfer and result screen.
- The US C at JP: 224. JP differences: the save layout (as above; the
  counters are at 0x1C of the record), pad mask 0x20, text rows of 13
  glyphs 12 pixels wide, and no `gPadPaused` test (2 places).
- Rodata `[0x1B0, .rodata, 800A45D0]` (two jump tables, to 0x1E8).
  Segment `[0x6FA8, c, 800A45D0]`. New JP names: 5 (VM file).

## func_800A195C, US 0x800A195C (VM), JP 0x8009FE04: ported

- Twin: the name was already in `config/job/vm.symbol_addrs.jp.txt`. The
  same 14 states.
- The US C at JP: 689. JP differences: those of TM `0x800A0E18`, and
  - labels of 6 glyphs 16 pixels wide, item names of 8 glyphs 12 pixels
    wide, other x places in states 7 and 9,
  - the "no item" text of state 9 has two rows of 11 glyphs,
  - record bytes 0x5F and 0x65 (US 0x6F and 0x75).
- Changed for both discs (US stays 0):
  - the order of the locals is `rows`, `pad`, `ret`. The spill slots are
    given in the order of the declarations. JP spills `rows`, `pad` and
    `ret`, and US spills `ret` and `sel`.
  - `&D_80092170[3]` in place of `D_800921DC`, so no new exe name is
    necessary.
- Rodata `[0x178, .rodata, 800A195C]` (to 0x1B0). Segment
  `[0x42CC, c, 800A195C]`. New JP names: 16 (VM file).

## func_800A20F8, US 0x800A20F8 (TM), JP 0x800A0454: ported (Cygnus)

- Twin: `twins.py` 0.969. The same trade scene: 19 states, and the same
  three record copies in state 12.
- The US C at JP: 181 with Cygnus, 284 with 2.8.1, 282 with 2.8.0. The
  record copy (0x72 bytes on JP) matches with Cygnus as it is.
- JP differences: save layout (record fields after the name are 0x10
  lower: `NAME_CUT`), pad mask 0x20, rows of 13 glyphs 12 pixels wide,
  and no `gPadPaused` test (5 places).
- Changed for both discs (US stays 0 with GCC 2.8.0):
  - `D_800A817C` is `u8 [][6]`. JP adds the base before the second index
    (14 to 8).
  - `t = D_800A8B50[i].unk1C;` before the sum of `r` in the second loop
    (8 to 0). `t` also holds the shifted value of states 3 and 9.
  - `D_80091DF8[0].unk18` and `[1].unk18` in place of `D_80091E10` and
    `D_80091E60`, so no new exe names are necessary.
- Rodata `[0x1A0, .rodata, 800A20F8]` and `[0x1EC, pad]`. Segment
  `[0x491C, c, 800A20F8]`. New JP names: 5 (TM file).

## func_8009DF18, US 0x8009DF18 (CM), JP 0x8009C37C: ported (Cygnus)

- The US C at JP: 394 with Cygnus, 458 with 2.8.x. The logic is the same.
  The states, the pads and the draw order do not change.
- JP differences, all in macros at the top of the file: glyphs 16 pixels
  wide (12 in the menu rows), shorter rows, other positions, and pad masks
  0x20 (OK) and 0x40 (back). The strip is 0x80 wide, not 0x60.
- JP has one more call, `func_8004A140(D_8009BB6C_jp, p)`, after
  `func_8009F43C` in state 2 (a debug print).
- JP draws the kind row with a fixed length of 5 and reads one glyph of the
  type table (2 per type, not 7). US measures the row with `D_800A8244`.
  This block has an `#ifdef` body of its own (394 to 8).
- `D_800A8028` is a 2D array on JP and a flat array on US (8 to 0). With
  the 2D form the US count is 669 (not aligned). No common form was found,
  so `WAIT_UV` selects the form.
- Rodata `[0x40, .rodata, 8009DF18]`. Segment `[0x844, c, 8009DF18]`. New JP
  names: 12 (CM file). `func_8009DF18` was in the map.

## func_800A35B4, US 0x800A35B4 (DM), JP 0x800A18CC: ported (Cygnus)

- The US C at JP: 204 with Cygnus, 288 with 2.8.x. 1,975 instructions.
- JP differences, all in macros: save size 0xD80 with the fields after the
  name 0x10 or 0x20 lower, names of 8 glyphs, text copies of 0x11 and 4
  bytes, pad masks 0x20 and 0x40, and no `gPadPaused` test.
- The fade limit in state 3 is an unsigned test on JP (`r < 0x80`) and a
  signed test on US (`(s8)r >= 0`).
- State 15 on JP does not wait for `D_800C2708[6] == 0`.
- US has two copies of the blank text (`D_8009D9BC` and `D_8009DCAC`). JP
  has one, at 0x8009C044, with the name `D_8009DCAC`.
- Changed for both discs (US stays 0): `D_80086360[0x11]` and `[0x12]` are
  now `q[0x11]` and `q[0x12]` with `q = &D_800863A0 - 0x10`. Thus the exe map
  needs no new name. Forms that did not work: `D_800863A0[1]` (2 on both
  discs) and a cast in each statement (JP 9, US 8).
- Rodata `[0x738, .rodata, 800A35B4]` and `[0x7DC, rodata, dm_rodata_7DC]`.
  Segment `[0x5D94, c, 800A35B4]`. New JP names: 14 (DM file).

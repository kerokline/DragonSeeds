# Round 14, lane jp-cd (JP disc, 2026-12-21)

Counts from `tools/match/try.py --version jp --aligned -q`, with the
Cygnus compiler unless a line says other. US is 0 for each file after the
change (`try.py -q`).

## func_800A9128, US 0x800A9128 (DM), JP 0x800A7288: ported

- Twin: the name was already in `config/job/dm.symbol_addrs.jp.txt`.
- The US C at JP: 9 with the default settings, 0 with `REORDER_FILES`. No
  change of the C. The file is now in `REORDER_FILES` in the JP block of the
  `Makefile`.
- No rodata. Segments `[0xB750, c, 800A9128]`, `[0xB7CC, pad]` and
  `[0xB7D4, asm]`. The pad is two zero words, as on US. New JP names: 1 (DM
  file, `D_8009DD70`).

## func_800A03D8, US 0x800A03D8 (CM), JP 0x8009E7C8: count 0, waits for one exe name

- Twin: `twins.py` 0.996. The same states, pads and draw order.
- The US C at JP: 19. JP differences, all in macros: pad mask 0x20, names of
  6 glyphs 16 pixels wide at x 8, a strip 0x80 wide, and an end text of 6
  glyphs at x 0x20.
- The C calls `func_800351E0`. This exe name has no JP address. The lane
  must not edit the exe map, so the JP segment is still asm. Two lines are
  necessary:
  - `config/symbol_addrs.jp.txt`: `func_800351E0 = 0x800337D8;`
  - `config/job/cm.jp.yaml`: `[0x2C90, asm]` becomes
    `[0x2C90, c, 800A03D8]`.
- Tested in a private copy of the repo in WSL with these lines: JP
  `check` (the exe) and JP `check-job_cm` print `OK`.
- No rodata. New JP names: 3 (CM file).

## func_8009F830, US 0x8009F830 (CM), JP 0x8009DC30: ported

- Twin: `twins.py` 0.990. The same 10 states and the same table copies.
- The US C at JP: 87. JP differences:
  - the save: size 0xD80, the fields after the name are 0x10 lower, and the
    fields from `unk348` are 0x20 lower,
  - rows of 7 glyphs 16 pixels wide, with other glyph codes and places,
  - the frame counter `D_800A8458` does not test `gPadPaused`. The counter
    itself stays.
- Changed for both discs (US stays 0):
  - `D_800A81FC` is `u8 [][6]`. JP adds the base before the second index
    (3 rows).
  - `gBattleCtx[8]` in place of `D_8008A9B8`, so no new exe name is
    necessary.
- Rodata `[0x70, .rodata, 8009F830]`. Segment `[0x20F8, c, 8009F830]`, then
  `[0x2C90, asm]`. New JP names: 6 (CM file).

## func_800A0D18, US 0x800A0D18 (CM), JP 0x8009F104: ported

- Twin: `twins.py` 0.994.
- The US C at JP: 13. JP differences: pad mask 0x20, a row of 7 glyphs 16
  pixels wide, another glyph code, and no `gPadPaused` test.
- Rodata `[0x98, .rodata, 800A0D18]` and `[0xB0, rodata, cm_rodata_B0]`.
  Segment `[0x35CC, c, 800A0D18]`. New JP names: 1 (CM file), and
  `D_800A8430` from the function above.

## func_800A1624, US 0x800A1624 (DM), JP 0x8009FA54: ported

- Twin: `twins.py` 0.743, the best score. It has the same 102-entry jump
  table and the same states, and it calls the same card functions. The low
  score comes from the draw code, which is in another place.
- The US C at JP: 987. JP differences:
  - the save: size 0xD80, the two strings at 0xD73 and 0xD77 (4 bytes each),
    and the text copy 0x11 bytes with 16 name bytes from 0x28,
  - pad masks 0x20 and 0x40, and no `gPadPaused` test,
  - text rows of 15, 15 and 18 glyphs, 12 pixels wide,
  - `D_800C2558` has two words on JP. US has two more words, which select
    the panels. JP draws the panels in the states 10, 12, 14 and 16, and US
    draws them after the switch,
  - the panel colour is 0x40 in state 10 and `0x96, 0x32, 0` in state 12.
- Two forms closed the last rows (17 to 0), in the JP code only:
  - `i = 2;` and `&D_800931F8[i]`, not `&D_800931F8[2]`. The base and the
    offset then stay separate.
  - `D_800922F0[0][port * 15 + j][i]`, not `D_800922F0[port][j][i]`. The sum
    of the two row indexes comes first.
- JP has one copy of the blank text, `D_8009DCAC`, as in `800A35B4.c`.
- Rodata `[0x598, .rodata, 800A1624]` and `[0x730, rodata, dm_rodata_730]`.
  Segment `[0x3F1C, c, 800A1624]`. New JP names: 17 (DM file).

## func_800A35E8, US 0x800A35E8 (TM), JP 0x800A190C: ported (was open, 157)

- The JP body is the draft of `drafts/jp/tm/`, with the present names.
- Cause of the old rows. `loop.c` moved the `add` of `player * 160` out of
  the row loop, and retail keeps it in the loop. The add in the loop also
  gives `player` more references, and it then gets `s4`. Thus the
  register swap (0.8789 against 0.8889 in `pri.py`) and the moved add are one
  problem.
- From the `.loop` dump: the threshold falls by 3 for each moved insn. One
  more moved set in the row loop stops the move of the add.
- The form that gives 0: `s32 font = 3;` in the body of the row loop, and
  `font` in the call, in the four loops of 8 glyphs. The loop pass moves the
  set. The object has the constant at the call, as in retail. Reload probably
  puts it there, because `font` gets no register. The dumps were not read for
  this.
- With this form US has 76, so it is under JP macros (`TM_ROW_FONT`,
  `TM_FONT`), with the tag `REFACTOR(count)`. In the loop of 11 glyphs the
  form gives 5 on JP, so that loop does not have it.
- Rodata `[0x258, .rodata, 800A35E8]`. Segment `[0x5DD4, c, 800A35E8]`. New
  JP names: 11 (TM file).

## func_800A5FB4, US 0x800A5FB4 (VM), JP 0x800A4584: ported (was open, 171)

- The same body and the same form as TM `0x800A35E8` (171 to 2).
- The last 2 rows: retail computes `player * 4` before the base of
  `D_800AB290`. The form of `8009E290.c`, `(o = player * 4, q = D_800AB290,
  ...)`, gives 0. Tag `REFACTOR(count)`, JP only.
- Rodata `[0x250, .rodata, 800A5FB4]`. Segment `[0x8A4C, c, 800A5FB4]`. New
  JP names: 11 (VM file).

## func_800A5B94, US 0x800A5B94 (TM), JP 0x800A3D88: ported (was open, 12)

- The JP body is the draft of `drafts/jp/tm/`, with the present names.
- The table index has its own variable `n` (retail has it in `a0`), and `i`
  counts the first three glyph loops. `i` then has 29 references and priority
  1.76. It needs a priority between 2.36 and 2.54 to get `s2`.
- `floor_log2` goes from 4 to 5 at 32 references. A block that runs one time,
  around the index and the second loop, gives `i` the 4 more references
  (0 differences). It must also hold the index lines. If it holds the loop
  only, 6 rows stay (`s0` and `s1`).
- This is a weight block, tag `REFACTOR(weight)`, JP only. Forms with an
  extra loop or an extra use of `i` in the source did not close the rows.
- No rodata. Segment `[0x8250, c, 800A5B94]`. New JP names: 3 (TM file).

## Builds and open items

- `check-job_cm`, `check-job_dm`, `check-job_tm` and `check-job_vm` print
  `OK` for JP and for US.
- TM, VM and DM have no compiled function in asm on JP after this lane. CM
  has one, `0x8009E7C8`, and it waits for the exe name above. The
  hand-written functions at the end of DM stay asm.
- All ports match with the Cygnus compiler, so 2.8.0 and 2.8.1 were not
  counted.

# Round 12, lane jp (JP disc, 2026-12-21)

Counts from `tools/match/try.py --version jp --aligned -q`. Training_Run
counts use the scratch wrapper `build/scratch/r12/jp/trytr.py` (see there).

## func_800D9EA4, US 0x800D9EA4, JP 0x800D6F38: ported

- Twin: the name was already in `config/job/sm.symbol_addrs.jp.txt`.
  Checked by what it writes: the same D_8010DF18 entries and the same
  place fields.
- The US C at JP: 6. One JP difference: the three colour bytes of
  `D_8010DF18[1]` (unk16, unk15, unk14 = 0x80) are set after the place
  fields (US sets them first). Small `#ifdef VERSION_JP` block.
- No rodata. c segment `[0x3B400, c, 800D9EA4]` after `[0x3ABD4, asm]`.
- New JP names: 0 (all 21 symbols were already mapped).
- Commit 1bf92d2.

## Wager_Run, US 0x800AAFC0, JP 0x800A945C: ported

- Twin: `twins.py --c src/job/sm/800AAFC0.c --version jp` gave JP
  0x800A945C (0.961). Same calls in each state, same three jump tables
  (28, 6 and 12 entries).
- The US C at JP: 414. Small conditionals, no whole JP body:
  - `WG_UNPAUSED`: `gPadPaused == 0` on US, 1 on JP,
  - the frame counter is `D_8010D230[4]` on JP (US `D_8010D240`), and
    the second bet is `D_8010D230[n + 11]` with the tested index (US
    `D_8010D230[13]`); JP reads these as array elements (cross jump and CSE),
  - the save struct: money 0x214 (US 0x224), the dragon record 0x310
    (US 0x320), record pad4 0x14 (US 0x24), 0xB1C (US 0xC4C), size 0xD80,
  - state 7 and state 21: no panel `func_8001AE4C(1, ...)` +
    `func_80035610(..., 2)` and no `PANEL_DLG()`/`func_800BFAE4(4)` on JP,
  - state 17 and 21 glyphs: JP names are 6 glyphs with other tables
    (`D_800E494C[][6]`, `D_800E49EC[][2]`, `D_800DFA00[][8]`,
    `D_800DDBA8[][2]`, `D_800EA8C0[][4]`, `D_800E4680[]`) and other x/y,
  - the opponent-name loop uses no pointer temp on JP.
- Count 0. US still 0. No weight block.
- Rodata: `[0x738, .rodata, 800AAFC0]` and `[0x7F0, rodata, sm_rodata_7F0]`
  after `[0x520, rodata, sm_rodata_520]`. The string D_8009DBEC (JP
  0x8009C264) stays in sm_rodata_520. Text `[0xD924, c, 800AAFC0]` by hand
  (`jpport.py seg` refuses after `rodata`).
- New JP names: 26. Exe file: D_800856D2 0x800906E2, D_8008A9A4
  0x8009BA7C, D_8008A9A8 0x8009BA80, D_80092200 0x80095A88. SM file: 21
  data objects and Wager_Run 0x800A945C.
- Commit 9e7beae.

## Training_Run, US 0x800B8EF0, JP 0x800B6C74: not ported (4)

- Twin: JP 0x800B6C74, the whole asm file 0x1B13C-0x1DD5C (2824 insns,
  to 0x800B9890). try.py sees only 743 insns: the exe name
  `func_800B9644 = 0x800B7810` (config/symbol_addrs.jp.txt) lands inside
  this function. `trytr.py` drops that name for try and forms.
- The US C at JP: 507. Small conditionals got it to 4:
  - `TR_UNPAUSED` 1 on JP, `TR_COUNT` = `W[3]` on JP (US `D_8010D23C`),
  - pad masks with SM_PAD_CLOSE/OK/BACK,
  - the save struct as in Wager_Run (0x214, 0x310, pad4 0x14, 0xB20),
  - `D_800F66DC[4][13]` and result rows of 13 glyphs (US 19), number at
    glyph 6 (US 9), blank 0x2710 (US 0xFA0), digits from 0x21 (US 0x5B6),
  - the closing line colour: 0 for line 5 and 15 for line 7 (US 0x26 for 7),
  - text 2 of some tables has another colour (0x10 or 0) on JP,
  - no panel `func_8001AE4C(1, ...)`/`func_80035610` in cases 7, 17, 21,
    and no `func_800BFAE4(4)` after two of the text draws,
  - the colour sites read `D_8010D204`/`D_8010D234` directly, not `S[3]`/`W[1]`.
- The last 4 rows: case 3, state 5 (`D_800F4C68[D_8010D234]` text, JP
  0x800B73A4). Retail loads byte 0, then the text pointer, then byte 1;
  ours loads the text pointer first. Same registers. About 120 forms
  (statement orders, temps, pointer temp, declaration orders, weight
  blocks) did not move it.
- Draft: `build/scratch/r12/jp/800B8EF0.c` (first line gives the count).
  src/job/sm/800B8EF0.c is unchanged (US form, count 0 on US).
- To land it later: the four jump tables need a rodata split
  (`jpport.py rodata` first), then `[0x1B13C, c, 800B8EF0]` by hand.

## Save_Run, US 0x800A82FC, JP 0x800A68EC: not ported (1009)

- Twin: `twins.py` gave JP 0x800A68EC (0.832; JP 2594 insns, ours 2650),
  asm file at 0xADB4.
- The US C at JP: 1009 (962 without --aligned). JP is an older screen:
  no `gPadPaused`, other pad masks, no `D_8010D100[2]`/`[3]` stores in
  many places, save size 0xD80, the gSave unkFE7/unkFE3 copies are 4 + 4
  bytes, JP calls `func_80048558` and `Fade_Start`, the draw code of
  states 37 and 39 is inside the cases, the tail only draws the message
  and makes two calls; its jump table has 101 entries.
- It needs a whole JP body. Not started for lack of time after
  Training_Run; no draft.

## Other

- The make results (both 8/8 OK) are from the Wager_Run commit. src and
  config did not change after it.
- Training_Run: the TR_COL2 to TR_TEXT2 change was made with a Python
  re.sub in Bash, not with the Edit tool. The file is reverted now.

# Round 14, lane jp-sm (JP disc, 2026-12-21)

Overlay `JOB/SM.X`. Counts from `tools/match/try.py --version jp --aligned -q`.
Compiler: Cygnus GCC, the JP default, unless a section says otherwise.

## MuscleGame_Init, US 0x800D9680, JP 0x800D670C: ported

- Twin: the name was already in `config/job/sm.symbol_addrs.jp.txt`. Checked
  by what it writes: the same sprite records in the same order.
- The US C at JP: 20. One JP difference: the places of the two marker
  sprites `D_8010DE18[0..1]` (x, y) and the `unkF` byte of `[1]`. Four
  macros (`MG_X0`, `MG_Y0`, `MG_V1`, `MG_Y1`).
- Count 0. US still 0. No rodata. c segment `[0x3ABD4, c, 800D9680]`.
- New JP names: 0.

## SpecialGame_Init, US 0x800DAE4C, JP 0x800D7EE0: ported

- Twin: the name was already in the map. It writes the same records.
- The US C at JP: 99. The same difference: the places and the `unkF` bytes
  of `D_8010DE18[0..1]`. Six macros (`SG_*`). The other rows were register
  changes that came from these values.
- Count 0. US still 0. No rodata. c segment `[0x3C3A8, c, 800DAE4C]`.
- New JP names: `D_8010D00C` 0x800FB7F4.

## Forest_Run, US 0x800B5EDC, JP 0x800B3EAC: ported

- Twin: `twins.py --c src/job/sm/800B5EDC.c --version jp` gave JP
  0x800B3EAC (0.956). Same calls in each state, same two jump tables (24
  and 16 entries).
- The US C at JP: 352. Small conditionals, no whole JP body:
  - `FR_UNPAUSED`: `gPadPaused == 0` on US, 1 on JP,
  - state 1: JP does not test `D_8010D230[0] != 0` before it goes on,
  - states 7 and 13: no panel `func_8001AE4C(1, ...)` + `func_80035610`,
  - the save struct: record 0 at 0x310, record size 0x72, names of 6,
    fields after the name 0x10 lower, 0xB1A and 0xB1E (US 0xC4A, 0xC4E),
  - state 23, sub-states 3 and 5: names have rows of 8 and 5 glyphs, 16
    apart. The type is one glyph and then the glyph 0x4AB,
  - sub-state 11: JP writes `unk2A = 5` only (US `unk2A = 3`, `unk2B = 5`).
- Form that closed the last 31 rows (31 to 0): a swap of `s3` and `s4`.
  `n` had priority 0.649 and the shifted y of sub-state 5 had 0.667
  (`pri.py`). In the pulse of sub-state 3, `c = n = 0x11F - n;` and
  `c = n = n + 0x20;` give `n` more references, and combine removes the
  extra insn. US is also 0 with this form, so it has no conditional.
- `D_80084F9E` is `gSave.unkC4E`. The C now uses the field (0 on both
  discs), so the exe map needs no new line.
- Count 0. US still 0. No new weight block. The US weight form of the name
  loops is not in the JP body.
- Rodata: `[0x9C0, .rodata, 800B5EDC]` after `[0x7F0, rodata, sm_rodata_7F0]`
  (0xA0 bytes, up to 0xA60). c segment `[0x18374, c, 800B5EDC]`.
- New JP names: 19 (`Forest_Run`, 17 data objects and `gWildDragonStats`), and
  `D_800F32C4_jp` 0x800F32C4 for the JP object that has the address of the
  US name.

## Biobank_Cells, US 0x800CFCA4, JP 0x800CD62C: ported

- Twin: `twins.py --c` gave JP 0x800CD62C (0.928). Same calls, same story
  of the step and the same three record copies in the exchange case.
- The US C at JP: 406. Small conditionals, no whole JP body:
  - no skip button: no use of `D_8010D3DA`, `D_8010D3DB` and `D_8010D144`,
  - the two help sprites at the first text depend on
    `gDlgTextState.unk0[4]` and `unk18`, and have other places,
  - other places in the grid, 6-glyph names 12 apart, other number glyphs
    (`BC_*` macros), help rows of 13 (US 10) with 8 used,
  - pad masks: `SM_PAD_OK`, `SM_PAD_BACK`, status 0x10 (US 0x20),
  - case 1: `gBiobankLastCell` is set after the copy, with no test,
  - the end of state 4: the close button is OK or BACK, with no sound,
  - the save struct: record 0 at 0x310, record size 0x72.
- Count 0 with Cygnus (GCC 2.8.1: 308, GCC 2.8.0: 267). US still 0 with 2.8.0.
- No rodata. c segment `[0x31AF4, c, 800CFCA4]`.
- New JP names: 17 (`Biobank_Cells`, 15 data objects, `func_800D6158`
  0x800D3840).

## Tournament_Run, US 0x800ADF18, JP 0x800AC284: ported

- Twin: `twins.py --c src/job/sm/800ADF18.c --version jp` gave JP
  0x800AC284 (0.986). Same 40 states, same order of calls, same eight jump
  tables.
- The US C at JP: 915. After the usual JP changes (pause, pad masks, save
  struct): 327. Small conditionals, no whole JP body:
  - `TN_UNPAUSED`: `gPadPaused == 0` on US, 1 on JP,
  - pad masks `SM_PAD_OK`, `SM_PAD_BACK`, `SM_PAD_CLOSE` (US 0x50 is OK or
    BACK),
  - the save struct as in Wager_Run. Champion entries have 0x24 bytes (US
    0x38) at 0xB24, and the trophies are at 0xD64. Save size 0xD80,
  - the first argument of `func_800193DC` is -8 (US 4),
  - the last two arguments of `Dlg_DrawText`: 13 (US 0x13) in state 5, 0
    for text 3 in state 15, 1 (US 0x26) in state 17, 13 in state 29,
  - state 33, sub-states 1 and 3: JP reads the two arguments from a JP-only
    table, `D_800E9CD8_jp` (US: -1),
  - state 9: no panel `func_8001AE4C(1, ...)` + `func_80035610`,
  - state 17: one sprite of the class label less, other x places, another
    texture place for the frame,
  - state 21: the panel value is always 8 (US 4 when `D_8010D230[5]` is 1),
  - state 22: one loss branch gives text 0x35, with no random value,
  - state 33: JP writes 0x22 to `D_8010D1F8[1]` after the battle set-up.
- Form that closed the last 24 rows: a variable of its own for the species
  in `LOAD_OPPONENT` (`foeSpecies`). `species` stays in `SAME_MODEL` and in
  the pulse of state 17. Retail has the first in `v1` and the second in
  `a3`. US is also 0 with this form, so it has no conditional.
- `D_80084346` is `gBattleSetup.unk6`. The C now uses the field in both
  branches of state 21 (0 on both discs), so the exe map needs no new line.
- Count 0. US still 0. No weight block.
- Rodata: `[0x818, .rodata, 800ADF18]` and `[0x9A4, rodata, sm_rodata_9A4]`
  after `[0x7F0, rodata, sm_rodata_7F0]` (0x18C bytes). c segment
  `[0x1074C, c, 800ADF18]`.
- New JP names: 35 (`Tournament_Run` and 34 data objects, one JP-only).

## Builds

After the last change, `make VERSION=jp check-job_sm` and
`make check-job_sm` both print `build/<version>/JOB/SM.X: OK`. The full
`make` was not run. No draft was saved: no function of this lane is open.

## Lesson

A swap of two registers that is left on JP can show that the source has one
more variable, or one more reference, than the C. Both last blockers closed
with a form that is also 0 on US. Try such a form before a JP conditional.

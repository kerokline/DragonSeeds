# Round 14, lane jp-sm2 (JP disc, second pass, 2026-12-21)

Overlay `JOB/SM.X`. Counts from `tools/match/try.py --version jp --aligned -q`.
Compiler: Cygnus GCC, the JP default, for all ports. For each port, the JP
name was in `config/job/sm.symbol_addrs.jp.txt` before this lane, unless the
section says otherwise. The lane read the calls and stores of the JP
function to confirm the twin. No port has a new weight block.

## MuscleGame_ResetRound, US 0x800D9344, JP 0x800D6394: ported

- The US C at JP: 0. No conditional.
- No rodata. c segment `[0x3A85C, c, 800D9344]`. New JP names: 0.

## Breed_Menu, US 0x800CCD78, JP 0x800CA590: ported

- Twin: found by position, between two C segments. It has the same tests,
  the same three choices and the same writes to `gBreedStep`, `gLabRoom` and
  `gReceptionStep`.
- The US C at JP: 59. JP differences:
  - no `gPadPaused` test (`BM_UNPAUSED`), and no `func_800D70C4(3)`,
  - pad masks `SM_PAD_OK` and `SM_PAD_BACK`. JP has no close button: OK and
    BACK leave when the last text shows (`BM_LEAVE`),
  - up and down do not test `D_8010D38C` (`BM_CAN_MOVE`).
- Count 0. US still 0. No rodata. c segment `[0x2EA58, c, 800CCD78]`.
- New JP names: 5 (`Breed_Menu`, `D_80100BFC`, `D_801025A0`, `D_80102638`,
  `D_8010D38C`).

## func_800D49EC, US 0x800D49EC, JP 0x800D21EC: ported

- The US C at JP: 283. One JP difference: no `gPadPaused` test
  (`BF_UNPAUSED`). Then 5.
- Form that closed the last 5: `D_8010D878.unk14 < 0x80`, not
  `(s8)D_8010D878.unk14 >= 0`. US is also 0 with this form, so it has no
  conditional.
- Count 0. US still 0. No rodata. c segment `[0x366B4, c, 800D49EC]`.
- New JP names: 18 data objects.

## func_800D6158, US 0x800D6158, JP 0x800D3840: ported

- The US C at JP: 28. No JP difference in the source.
- Forms that closed the rows, both also 0 on US, so no conditional:
  - `j` and `side` are declared before `col` (28 to 2),
  - the weight test `if (j != 0) { j = 0; }` is inside the first block,
    before `D_8010DA78[0] = 0` (2 to 0). It replaces the test that was after
    the block. It keeps its `REFACTOR(weight)` tag.
- Count 0. US still 0. Rodata `[0x2F28, .rodata, 800D6158]` and
  `[0x2F34, rodata, sm_rodata_2F34]`. c segment `[0x37D08, c, 800D6158]`
  (by hand: `jpport.py seg` refuses after `rodata`).
- New JP names: 4 (`D_8010D978`, `D_8010DA68`, `D_8010DA78`, `D_8010DA8C`).

## WeaponShop_DrawStock, US 0x800C4228, JP 0x800C1B20: ported

- The US C at JP: 220. JP differences: names of 8 glyphs, 12 apart (US 12,
  8 apart), and the glyph loop stops at the first zero glyph (`WS_*`).
- Count 0. US still 0. No rodata. c segment `[0x25FE8, c, 800C4228]`.
- New JP names: 2 (`D_800F6E2C`, `D_800F778C`).

## JunkShop_DrawItems, US 0x800CAC94, JP 0x800C8524: ported

- The US C at JP: 193. JP differences:
  - names of 5 glyphs, 12 apart (US 10, 8 apart), with a stop at the first
    zero glyph, and the price at x + 0x100 (US 0x110) (`JS_*`),
  - no `unk4 -= 8`, and `unk8` of the frame stays 0x68 in the two rows,
  - in the second colour switch, `(i + 1) << 6` (US `i * 64 + 0x40`),
  - in case 1 of the last switch, `v = 1 - i` (US `v = i; v = 1 - v;`).
- Case 2 of the last switch uses `i` and not `v`. This is 0 on both discs.
- 12 combinations of the last two conditionals gave no form that is 0 on
  both discs.
- Count 0. US still 0. No rodata. c segment `[0x2C9EC, c, 800CAC94]`.
- New JP names: 1 (`D_800FCEA8` 0x800F2248).

## Dlg_DrawText, US 0x800BC434, JP 0x800BA0D4: ported

- The US C at JP: 56. JP differences (`DT_*`): no `gPadPaused` test, names of
  6 glyphs (US 10), rows of 13 glyphs 12 apart (US 19, 8 apart), the blank
  glyph is 10000 (US 4000), `SM_PAD_CLOSE`, and the save struct (record 0 at
  0x310, record size 0x72). Then 12.
- Form that closed the last 12: a variable of its own, `drawn`, for the
  "glyph is drawn" flag. The US C used `j` for the flag and for the loops. US
  is also 0 with this form, so it has no conditional.
- Count 0. US still 0. No rodata. c segment `[0x1E59C, c, 800BC434]`.
- New JP names: 0.

## Breed_PhraseSelect, US 0x800CD6C4, JP 0x800CAE80: ported (old open port)

- Start: 3, the draft `drafts/jp/sm/800CD6C4.c` (old US name
  `func_800CD6C4`). With GCC 2.8.0 and 2.8.1 the draft gives 75.
- Form that closed the last 3: `v = i * 64;` in an `s32` local before the
  sum, then `(s16)(i % 2) * 16 + v - 0x90`. Retail makes `i * 64` first but
  adds it second. 18 orders without the local did not give 0. The same form
  with `- 0x90` in another place gives 2.
- The draft is now in the source as conditionals, with the current names.
  JP differences:
  - other word places, words of 5 glyphs, a link word for each value of the
    middle nibble of the phrase, and two more text rows with a sprite,
  - the frame places are a formula (US: a `switch`),
  - the cursor stops at three places (US: two),
  - at OK, JP looks for the phrase in a list of 0x16D values. If it is
    there, JP plays sound 4, clears the cursor and shows the text
    `D_80103600`. If not, JP goes on, as US does for each phrase,
  - no `gPadPaused` test, no `func_800D70C4(3)` and no next icon.
- Count 0. US still 0. No rodata. c segment `[0x2F348, c, 800CD6C4]`.
- New JP names: 14. Four are JP-only: `D_8009C924_jp`, `D_800F6094_jp`,
  `D_800F9EE0_jp`, `D_800F9F62_jp`. `gBreedWordLink` is JP 0x8009C878, which
  the draft called `D_8009C878_jp`. It has the same role.
- The draft can be removed, with its row in `drafts/README.md`.

## Training_Run, US 0x800B8EF0, JP 0x800B6C74: ported (old open port)

- Start: 4, the draft `drafts/jp/sm/800B8EF0.c` (`r12-jp.md` lists the JP
  differences). The count needs the wrapper
  `build/scratch/r12/jp/trytr.py`, because the exe name `func_800B9644`
  (JP 0x800B7810) is inside this function.
- Forms that closed the last 4 (both necessary):
  - the colour of the closing line (states 7 and 9 of the last screen) uses
    the variable `col`, not a block local. Retail has it in `t0`, the
    register of `col` in the other texts. This use keeps `col` out of `v0`,
  - state 5 then has the same statement order as US: `ta`, `col`, `tx`. The
    draft had `col` first, and only the wrong register made that order look
    better.
- US is also 0 with `col` there, so only the value has a conditional
  (`TR_LAST_COLOR`).
- Count 0. US still 0. No new weight block.
- Rodata: `[0xAB0, .rodata, 800B8EF0]` and `[0xB90, rodata, sm_rodata_B90]`
  (0xE0 bytes, four jump tables). c segment `[0x1B13C, c, 800B8EF0]` by hand.
- New JP names: 26 (`Training_Run`, `gTrainingFees` and 24 data objects).
- The draft can be removed, with its row in `drafts/README.md`.

## Left

`Save_Run` (US 0x800A82FC, JP 0x800A68EC) is the only `asm` segment left in
`config/job/sm.jp.yaml`. The lane did not start it: it needs a whole JP body.

## Lesson

A register that is wrong in one place can come from a variable that is
missing in another place. In `Training_Run`, about 120 forms of the bad
statement did not help. A search of the retail asm for each use of the same
register (`t0`) showed two more places that use the variable.
In `Breed_PhraseSelect`, a value that retail computes first and adds second
needed a local of its own.

## Trap

An edit of `config/symbol_addrs.jp.txt` splits the exe again, and that split
deletes all of `asm/jp/`. The overlay stamps stay, so an overlay build that
runs at that time stops with a missing `.s` file. Delete
`build/jp/.split-job_sm` and build again.

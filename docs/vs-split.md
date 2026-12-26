# JOB/VS.X: the block at 0x8009FCE0

Status: **measured** 2026-12-20 on the US disc, from the splat
disassembly (`asm/us/job/vs/vs_text_25C8.s`) and the matched C of VS.
The function is matched since round 14 (2026-12-21):
`src/job/vs/8009FCE0.c`, on both discs (JP `0x8009E11C`). The config
lines below are those of 2026-12-20. Where this doc and the C differ,
the C is correct.
The scans were small Python scripts over the asm (scratchpad, not kept).
What each part draws is **inferred** where a line says so. All addresses
are US, in `JOB/VS.X`, which loads at `0x8009D718`.

## Result

`Fx_DrawFighterEffects` is **one function**. Do not split it. The splat config
(`config/job/vs.us.yaml`, subsegment `[0x25C8, asm, vs_text_25C8]`) is
correct as it is.

It is 12,386 instructions (`0x8009FCE0` to `0x800ABE68`, 0xC188 bytes).
It is not an interpreter and it has no `switch`. It is a chain of 27
`if` blocks. Each block draws one visual effect for one fighter. Block
`k` runs when the per-fighter flag `gFxOn[k][i]` is not 0 (see
"The effect flags").

## Evidence that it is one function

| Test | Result |
|---|---|
| Prologues (`addiu $sp, $sp, -N`) in the range | 1, at `0x8009FCE0` (frame `0x310`) |
| `jr $ra` in the range | 1, at `0x800ABE60`, the last but one word. The epilogue before it restores all ten saved registers |
| Other `jr` (jump tables) | 0. No `jtbl_` label in VS rodata points into the range |
| Branch and `j` targets | All targets are inside the range (569 labels) |
| `jal` targets inside the range | 0, from VS and from the exe. The other six overlays have their own code at these addresses, so their references do not count |
| Data words with an address inside the range | 0 in VS `.rodata` and `.data` |
| Callers | 1: `Fighter_DrawBoth` (`0x800BFFF4`, matched C, `src/job/vs/800BFFF4.c`) calls it with `i` = 0 and 1 |

GCC 2.8.1 makes no tail calls, so a second function would end with its
own `jr $ra`. There is only one.

spimdisasm marks the function "Handwritten function". The cause is the
22 `mfc2` words, which it marks as handwritten instructions (round 8).
The code has the normal GCC shape: a frame, saved `$s0`-`$s7`,
`$fp` and `$ra`, and `lwl`/`lwr` struct copies.

## The top-level parts

No branch crosses the addresses below, so each one is the start of a
top-level statement. "Flag" is the offset of the flag in `gFxOn` (`0x800ED6A0`)
(`k * 4`, then `+ i * 2`). Counts are approximate (the edge can move by
one delay slot).

| Part | US range | Instr. | Flag (k) | What it does |
|---|---|---|---|---|
| Setup | `0x8009FCE0`-`0x8009FF24` | 146 | | Copies two `0x30`-byte local tables from `.rodata` (`0x8009D718`, `0x8009D748`) to `sp+0x58` and `sp+0x88`. Calls `memset(sp+0x50, 0, 4)` (`0x80049D40`) on a local `s16[2]`. Sets `gFxPaused` (`0x800EDAD0`) to `gBattleFlags & 0x100000`. Picks the fighter model `gFighterModels` (`0x800EEE50`) or `D_800EEF90`, and the opponent index (`sp+0x1F8`). Sets a depth `0x8FC`, `0xAF0` or `0xCE4` from the distance `D_8008D618` (0, 1, 2) |
| Effect 1 | `0x8009FF24`-`0x800A195C` | 1,679 | `0x04` (1) | For size classes 2, 3 and 4 (`gFxSizeClass[i]` (`gFxSizeClass` is `0x800ECF30`)), it passes the effect to effect 21, 18 or 24 and draws nothing. For the other classes it draws a scaled model (`RotMatrixZYX` (`0x80034DD0`), `ScaleMatrix` (`0x80034460`), then the matrix calls and `GsSortObject4` (`0x80039020`)) and GTE triangles |
| Effect 2 | `0x800A1960`-`0x800A30EC` | 1,508 | `0x08` (2) | GTE triangles from the tables `0x800C4B1C`-`0x800C4BBC` |
| Effect 3 | `0x800A30F0`-`0x800A3B4C` | 664 | `0x0C` (3) | Reads exe words `0x8008C7E0`, `0x8008D030`, `0x8008D210`, `0x8008D3F0`, `0x8008D5E8` |
| Effect 4 | `0x800A3B50`-`0x800A536C` | 1,544 | `0x10` (4) | Same shape as effect 1 (scaled model and triangles) |
| Effect 5 | `0x800A5370`-`0x800A7464` | 2,110 | `0x14` (5) | Same shape as effect 1. Uses the two local tables at `0x800A716C` |
| Effect 6 | `0x800A7468`-`0x800A7C0C` | 490 | `0x18` (6) | Triangles. Timer `gHitBurstFrame[i]` |
| Effect 7 | `0x800A7C10`-`0x800A8050` | 272 | `0x1C` (7) | Quads (`POLY_FT4`): four projected points and `addPrim` |
| Effect 8 | `0x800A8050`-`0x800A843C` | 251 | `0x20` (8) | Quads (`POLY_FT4`): four projected points and `addPrim` |
| Effect 9 | `0x800A843C`-`0x800A8A18` | 376 | `0x24` (9) | Triangles. Tables `0x800C4DDC`-`0x800C5034` |
| Effect 10 | `0x800A8A1C`-`0x800A9F0C` | 1,340 | `0x28` (10) | Triangles. Timer `gStrikeFrame[i]`, length in `gStrikeLength` |
| Effects 11-13 | `0x800A9F0C`-`0x800A9F70` | 25 | `0x2C`, `0x30`, `0x34` | Calls `Fx_DrawChargeFire10(i)`, `Fx_DrawChargeAqua10(i)`, `Fx_DrawChargeStorm10(i)` |
| Effect 14 | `0x800A9F70`-`0x800AA7C0` | 533 | `0x38` (14) | Two rotated objects, two `GsSortPoly` (`0x80035440`) sorts, and a ring (`Fx_DrawRing8` (`0x800B06F4`)) |
| Effect 15 | `0x800AA7C4`-`0x800AAE00` | 400 | `0x3C` (15) | One `rtps` per point. A negative flag value selects a second branch |
| Effect 16 | `0x800AAE04`-`0x800AB4A8` | 425 | `0x40` (16) | The same shape as effect 15 |
| Effect 17 | `0x800AB4A8`-`0x800ABCBC` | 518 | `0x44` (17) | The same shape as effect 15 |
| Effects 18-26 | `0x800ABCC0`-`0x800ABDD4` | 69 | `0x48`-`0x68` | Calls `Fx_DrawShotLarge(i, k, k - 18)` for each flag that is set |
| Tail | `0x800ABDD4`-`0x800ABE68` | 36 | `0x6C` (27) | Calls `Fx_DrawAuraMotes(i)` when `gFxAuraType[i]` (`gFxAuraType` is `0x800C474C`) is not 0, `Fx_DrawCriticalArcs(i)` for effect 27, and `Fx_DrawVirtualRing()` for fighter 1 when `gVirtualBattle` (`0x800EC05E`) is not 0 |

Flags 0, 28 and 29 are not read here.

## The effect flags

`Fx_Init` (`0x800B9308`, matched) clears 30 pairs of `gFxOn` and sets 30
pairs of `gFxDone` (`0x800EB878`) to 1. So both are `s16 [30][2]`, indexed
`[effect][fighter]`.

Each effect block, and each of the called effect functions, ends in the same
way: when its timer passes the length, it writes 0 to `gFxOn[k][i]` and 1 to
`gFxDone[k][i]`. Examples: `0x800A9EF0` (effect 10), `0x800B2744` (effect
11), `0x800B3158` (effect 12), `0x800B431C` (effect 13). Effects 11, 12 and
13 share the timer `gFxChargeTimer[i]` (`gFxChargeTimer` is `0x800ECF78`)
and stop at 37 frames (`slti 0x25`).

**inferred**: `gFxOn` is "effect is on" and `gFxDone` is "effect is free".
`Fx_StartEffects` (`0x8009E698`) sets the flags (see
[`battle.md`](battle.md)).

A timer does not advance when `gFxPaused` is not 0. The function sets
`gFxPaused` from bit 20 of `gBattleFlags` (`0x800EDC00`). The frame function
`Battle_RunFrame` (`0x800B9644`) sets that bit while `gPadPaused` is not 0,
and then runs phase 8 in place of the current phase. `gPadPaused` is 1 while
a controller is disconnected (`Pad_DisconnectPause`,
[`modes.md`](modes.md)).

## For a matching try

- Size and frame: 12,386 instructions, frame `0x310`. It saves `$ra`,
  `$fp`, `$s0`-`$s7` at `sp+0x2E8`-`0x30C`.
- Argument: `s16` (the caller passes an `s16` loop index). The
  function stores it at `sp+0x1F0` with `sh` and reads it again with
  `lhu` and a shift pair before each block. So the C keeps the argument
  in memory, not in a register. **guess**: the argument is taken as
  `s16` and its address is taken, or the C is too large for GCC to keep
  it in a register.
- No jump tables. No rodata other than the two `0x30`-byte tables at
  `0x8009D718` and `0x8009D748`. For a C match these two tables must move
  into the C file's `.rodata`. Today they are the first 0x60 bytes of
  `vs_rodata` (`[0x0, rodata, vs_rodata]`). A config change for that:
  a `[0x0, .rodata, 8009FCE0]` subsegment before `[0x60, rodata,
  vs_rodata_60]`. This is a proposal only. Check it with a rebuild.
  Round 14 did not do this: the matched C copies the two tables from
  `extern` names (`gStormArcShapesMedium`, `gStormArcShapesSmall`), which gives the same
  code, and the tables stay in the asm data
  ([`refactor-targets.md`](refactor-targets.md)).
- Callees, exe: `memset` (1), `RotMatrixZYX` (6), `ScaleMatrix` (5), `GsGetLw`
  (`0x800385E0`, 8), `GsSetLightMatrix` (`0x80036858`, 3), `GsGetLs`
  (`0x800388A0`, 8), `GsSetLsMatrix` (`0x8003682C`, 8), `GsSortObject4` (3),
  `Model_SetObjPos` (`0x80017E1C`, 11), `GsSortPoly` (2). The prototypes are in
  `src/main/80017E1C.c` and `src/job/vs/800B6B44.c`.
- Callees, VS: `Fx_DrawRing8`, `Fx_DrawChargeFire10` (`0x800B1B58`),
  `Fx_DrawChargeAqua10` (`0x800B278C`), `Fx_DrawChargeStorm10`
  (`0x800B31A0`), `Fx_DrawShotLarge` (`0x800B4364`, 9 calls),
  `Fx_DrawAuraMotes` (`0x800B6B44`), `Fx_DrawCriticalArcs` (`0x800B7264`),
  `Fx_DrawVirtualRing` (`0x800B7C54`).
- Globals with the most uses: `gFxBufferSet` (73, an `s16`, set to
  `gActiveBuffer + 2 * i` at the start), `gFxOn` (48), `gFxDone`
  (53), `gFxVerts` (57), `gFxPaused` (46), `gActiveBuffer` (`0x800972FC`) (36, the exe
  buffer index), `gOt1` (`0x8005AC80`, 30, the exe ordering-table array),
  `gFxCurPrim` (`0x800EC6F0`) (26). Most per-fighter values are `s16 [2]` arrays,
  read as `base + i * 2`.
- Siblings to start from: `Fx_DrawAuraMotes` and `Fx_DrawVirtualRing`
  (matched) have the same matrix sequence and the same sort call
  (`GsSortPoly(p, &gOt1[gActiveBuffer], z)`). `Model_SetObjPos` (matched, exe)
  is the call that starts most blocks.
- A good first step: write the C of one small block (effect 7 or 8,
  about 260 instructions each) as a separate test function, match it,
  then paste it into the large function.
- There are 869 `nop` words. Most are load delay slots after `lh`. This
  is normal for this compiler.

## Not done

- What each effect looks like on screen. The table above gives the
  shape of the code only. A screen capture at each flag would name them.
- The two local tables at `sp+0x58` and `sp+0x88` are not decoded.
- No JP compare was made for this doc. Round 14 ported the function to
  JP `0x8009E11C` (12,011 instructions, frame `0x2E0`). The JP
  differences are in `drafts/notes/r14-jp-v0.md`.

## Corrections and additions of round 8 (US)

The VS lane of round 8 wrote a skeleton draft of the function and measured
these facts. The matched C is
[`src/job/vs/8009FCE0.c`](../src/job/vs/8009FCE0.c). Its notes are in
[`drafts/notes/r8-vs.md`](../drafts/notes/r8-vs.md).

- `sp+0x1F0` is the first reload spill slot. It is not a home of the
  argument whose address the C takes. The argument is a pseudo that the
  compiler spills, with 129 reloads. The locals end at `sp+0x1EC`, and
  the spill slots are `sp+0x1F0` to `sp+0x2E4`.
- No `$s` register carries a value from one block into the next, with
  two exceptions: the flag base that effects 11 to 14 share, and effects
  18 to 26 with the tail. Values that cross blocks are in spill slots.
- So a block can not match alone. Registers and spill offsets are right
  only when all blocks are written. Compare the shape of one block with
  `tools/match/try.py --block A:B --loose`.
- The setup sets ten `s16` locals to 0.
- All 22 `mfc2` reads have one form: the PsyQ `gte_stszotz(&otz)`, then
  `otz >>= 4` and a range test. `otz` is an `s32` at `sp+0x1E8`.
- Six GTE macros that the function needs are not in `include/gte.h`:
  `gte_ldv1`, `gte_ldv2`, `gte_ldv3`, `gte_stsxy0`, `gte_stsxy3_ft4` and
  `gte_stszotz`. The draft defines them for now.
- In the table of parts, some ranges give an inclusive end and some an
  exclusive end. Effect 1 ends at `0x800A195C` (inclusive), and effect 7
  at `0x800A8050` (exclusive).
- Near copies, by shape: effects 1, 4 and 5 (5,333 instructions),
  effects 7 and 8 (523), and effects 15, 16 and 17 in part (1,343).
  Effects 2, 3, 6, 9, 10 and 14 have no copy (4,911 instructions).
- The lane's estimate for the whole function is 13 to 16 lane-runs:
  about 10 for the shape of each block, then 3 to 6 for registers and
  spill slots. The second number is a guess.

## Corrections of round 13 (US)

The block lanes of round 13 wrote each effect block from the asm
([`drafts/notes/r13-round.md`](../drafts/notes/r13-round.md)). They
measured these differences from the table of parts above. The table is
not changed.

- Effects 6 and 10 draw `POLY_FT4` quads, not triangles. Effect 2 also
  draws a sprite quad and two loops of 16 quads.
- Effect 15 has no second drawing branch. A positive flag value runs the
  start code and sets the flag to -1. A negative value only skips the
  start code.
- Effect 3 also reads the exe word `0x8008D68C`.
- Effects 16 and 17 are like effect 15 only in part. Effect 16 places
  the model again for each of its 20 parts. Effect 17 has 8 slots that
  it fills from a table of 24 parts.
- Effect 4 passes to effects 22, 19 and 25 for size classes 2, 3 and 4,
  and effect 5 passes to effects 23, 20 and 26. Those paths clear
  `gShotFrame` (`0x800ED67C`), the counter of effect 1, not the counter of the effect
  itself.
- Effects 4 and 5 have no `POLY_GT4`. Effect 5 has one more part: a
  counter `gStormArcPicture`, 10 quads, and 4 quads from the two local tables.
- In the class-0 loop of effect 4, retail tests a value that only the
  class-1 loop sets. Two lanes measured this. **guess**: it is an error
  in the original source.
- The two locals of effect 14 at `sp+0xB8` and `sp+0x140` are `0x88`
  bytes each. The first holds the screen x and y of each ring point (4
  bytes for each point), and the second holds the depth values.

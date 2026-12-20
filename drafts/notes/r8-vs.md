# Round 8, lane `vs` (US, 2026-12-20)

Target: US `JOB/VS.X` `0x8009FCE0`, the effect function of one fighter.
12,386 instructions, frame `0x310` ([`docs/vs-split.md`](../../docs/vs-split.md)).
This lane answers the setup question: can we match it one block at a
time, and how. The draft is [`us/vs/8009FCE0.c`](../us/vs/8009FCE0.c).

All counts are from `tools/match/try.py` in this lane. "Loose" is
`--block A:B --loose`. "Exact" is `--block A:B`.

## 1. The block method

### The tool

`try.py --block A:B` compares one part of a function. It takes the retail
words `A` to `B-1`. It finds the window of our code that is most like
them, aligns the two, and drops our rows outside the window. It tries
the window search with the full words and with the loose words, and it
keeps the window with fewer differences.

`try.py --loose` masks the register fields. A base `$sp` stays, so frame
offsets stay visible. The loose count is the shape count: opcodes,
constants, frame offsets, and the order.

The old modes give the same output as before. Checked: `md5sum` of the
full output of the old and the new tool on `drafts/us/main/80015388.c` and
`drafts/us/main/80019130.c`, with no option, `--aligned`, and
`--aligned --range 10:40`. All six pairs are the same. The new options
give 0 on `src/job/vs/800BBC78.c` and `src/main/80016AE0.c`.

Commands (WSL, repo root, after `make`):

```sh
python3 tools/match/try.py drafts/us/vs/8009FCE0.c --block 0x800A7C10:0x800A8050 --loose
python3 tools/match/try.py drafts/us/vs/8009FCE0.c --block 0x800A7C10:0x800A8050 -q
```

### Why a block cannot match alone

Measured. These parts of the code come from the whole function, not
from one block:

- **Spill slots.** The locals end at `sp+0x1EC`. From `0x1F0` to `0x2E4`
  are reload spill slots (8-byte steps for most). The argument `i` is a
  spilled pseudo at `0x1F0`: 129 reloads, each `lhu` and a shift pair. An
  addressable `s16` would be read with `lh`. The setup values are spilled
  too: the model pointer at `0x208`, the other fighter at `0x1F8`, the
  depth at `0x200`, and ten `s16` set to 0 at `0x210`-`0x268`.
- **No saved register crosses a block.** A scan of each block for `$s`
  and `$fp` reads before writes found none. Two exceptions: the
  `D_800ED6A0 + i * 2` base of effects 11-13 is used again by the flag
  test of effect 14 (`$s1`), and effects 18-26 share `$s1`-`$s3` with the
  tail. So each block gets its own `$s0`-`$s7` and `$fp`.
- **Dead setup values.** In a partial draft, a setup value that only an
  unwritten block reads is dead. GCC deletes it, and the setup does not
  look like retail.
- **Loop motion.** `loop.c` uses the life of a register in the whole
  function (round 7, lane `loop`). So the hoisted values of a block can
  change when other blocks come in.

So the registers and the spill offsets of a block are correct only when
all blocks are in the draft. The shape of a block (loose count) is
mostly local.

### The draft aid KEEP4

`KEEP4(a, b, c, d)` in the draft is an empty `asm volatile` with four
`"r"` inputs and the clobbers of a call. It writes no instruction. It
keeps the setup values alive at the place of an unwritten block, and it
makes values that cross it go to saved registers or the stack. The
reloads of its inputs can be in our code at its place. `--block` drops
them. Measured on the setup range: loose 134 without KEEP4, 53 with
four KEEP4 at the place of effect 1. Remove each KEEP4 when its block is
written. It is not original code.

### The method, step by step

1. Write one block as real C in the skeleton, in its place.
2. Make its loose count small with `--block A:B --loose`. Expect a few
   rows at the two ends, and the reloads of `i` (`lhu`, `sll`, `sra`)
   while `i` is not spilled in the draft.
3. Do the next block. Near copies first (table below).
4. When all blocks are in, `i` spills, the spill slots fill, and the
   registers become meaningful. Then work on the exact count, from the
   whole function.

## 2. The GTE forms

Measured: all 22 `mfc2` have one form. It is `avsz3`, then the address
`sp+0x1E8` in a register, then `mfc2 $t4, $19`, a `nop`, `sra $t4, $t4, 2`,
and `sw $t4, 0(addr)`. This is the PSY-Q `gte_stszotz(&otz)`: `OTZ =
SZ3 >> 2`, with `$12` clobbered. The C after it is `otz >>= 4` and a test
`(u32)otz < 0x400` (the `lw`, `sra 4`, `sw` and `sltiu` that follow).

`otz` is a scalar `s32`. Its slot `0x1E8` is the last local slot. That
fits a scalar that gets its slot when the first `&otz` is parsed (in
effect 1), after the array locals that the top declares.

All GTE forms of the function, with counts of groups:

| Form | Count | Macro |
|---|---|---|
| `lwc2 $0,$1` | 22 | `gte_ldv0` (in `gte.h`) |
| `lwc2 $0`-`$5`, three bases or one base three times | 8 | `gte_ldv3(a, b, c)` (new) |
| `lwc2 $0`-`$5`, offsets 0 to 0x14 | 8 | `gte_ldv3c` (in `gte.h`) |
| `lwc2 $2,$3` | 7 | `gte_ldv1` (new) |
| `lwc2 $4,$5` | 7 | `gte_ldv2` (new) |
| `rtpt` / `rtps` | 35 / 3 | `gte_rtpt`, `gte_rtps` (in `gte.h`) |
| `avsz3` | 22 | `gte_avsz3` (in `gte.h`) |
| `mfc2 $t4,$19` + `sra 2` + `sw` | 22 | `gte_stszotz` (new) |
| `swc2 $12` at 0 | 15 | `gte_stsxy0` (new) |
| `swc2 $14` at 0 | 3 | `gte_stsxy` (in `gte.h`) |
| `swc2 $12-$14` at 0, 4, 8 | 1 | `gte_stsxy3c` (in `gte.h`) |
| `swc2 $12-$14` at 8, 0x10, 0x18 | 18 | `gte_stsxy3_ft4` (new; POLY_FT3/FT4 xy) |
| `swc2 $12-$14` at 8, 0x14, 0x20 | 3 | `gte_stsxy3_gt3` (file-local in `src/job/vs/800B7C54.c`) |
| `swc2 $17-$19` at 0, 4, 8 | 1 | `gte_stsz3c` (in `gte.h`) |
| `swc2 $19` at 0 | 3 | `gte_stsz` (in `gte.h`) |

Six forms are new: `gte_ldv1`, `gte_ldv2`, `gte_ldv3`, `gte_stsxy0`,
`gte_stsxy3_ft4`, `gte_stszotz`. They are in the draft for now. Move them
to `include/gte.h` when the first block lands in `src/`.

A note on two odd forms. Some groups load only V0 and then run `rtpt`,
and store only SXY0. The C is `gte_ldv0`, `gte_rtpt`, `gte_stsxy0`. Some
`gte_ldv3` groups use one base three times: the C passes one SVECTOR
three times.

The spimdisasm mark "Handwritten function" (vs-split, "Not done") comes
from these `mfc2` words. spimdisasm marks each one
`/* handwritten instruction */` in the asm.

## 3. The skeleton

### Certain (measured)

- Signature `void func_8009FCE0(s16 i)`. `i` is read as `(i << 16) >> 16`.
- Frame `0x310`. Saves `$s0`-`$s7`, `$fp`, `$ra` at `0x2E8`-`0x30C`.
- Local slots, from the frame offsets that the code uses:

| Offset | Size | Use |
|---|---|---|
| `0x010` | `0x20` | MATRIX, output of `func_800385E0`/`func_800388A0` (27 address uses) |
| `0x030` | `0x20` | MATRIX, output of `func_80034DD0`/`func_80034460`, copied to the coord |
| `0x050` | 4 | `s16 [2]`, cleared by `func_80049D40(p, 0, 4)` |
| `0x058` | `0x30` | Table copy from `0x8009D718` |
| `0x088` | `0x30` | Table copy from `0x8009D748` |
| `0x0B8` | `0x88` | Effect 14. Read with `lhu` at `0xB8`-`0xBE` |
| `0x140` | `0x88` | Effect 14. Read with `lw` at `0x140`, `0x144` |
| `0x1C8`, `0x1D0` | 8 each | Effect 15 (SVECTOR) |
| `0x1D8` | 8 | Effect 16 (SVECTOR) |
| `0x1E0` | 8 | Effect 17 (SVECTOR) |
| `0x1E8` | 4 | `otz` |
| `0x1F0`-`0x2E4` | | Spill slots |

- The table copies: the retail code tests the source alignment at run
  time (`andi 3`), then copies with `lwl`/`lwr` or `lw`. This is the
  `movstrsi` loop of GCC for a source with an alignment of 2. The draft
  copies from an extern struct of `s16 [24]`. Measured: the words of the
  two copies have the same shape as retail (loose), except one delay
  slot that holds the `$s5` set. For a match, the
  tables must be local initializers, so that they go to the `.rodata` of
  the file (vs-split, "For a matching try").
- Control flow: one `if (D_800ED6A0[k][i] != 0)` for each effect, in the
  order of the vs-split table. Effects 11-13 and 18-26 are calls only,
  and the tail is three tests. These parts are written as real C.

### Guesses

- The types of the locals at `0x0B8` and `0x140` (the draft says
  `SVECTOR [17]` and `s32 [34]`).
- The names and the order of the ten `s16` that the setup sets to 0, and
  the variable that the setup keeps in `$s5` (0 at the end of the setup).
  The first three are the target x, y and z of effect 1 (spill slots
  `0x210`, `0x218`, `0x220`).
- `other` and `depth` are `u16`: the code uses them with `lhu` and no
  sign extension (`depth - 0x28 - z`, `other * 8`).

## 4. The first block: effect 7

I picked effect 7 (`0x800A7C10`-`0x800A8050`, 272 instructions) as the
first block. It is small, and effect 8 is a near copy (shape ratio 0.89).
Effect 1 is 1,679 instructions and is better done after the method is
proven.

Effect 7 in our words: it places the model with `func_80017E1C`, then
advances a timer `D_800ED774[i]` to 24. It scales an SVECTOR list by the
timer. Then for each face of a face list (`D_800EB8F4`, 0x34 bytes for
each face) it projects four points into a POLY_FT4. When the depth is in
range, it sets the colour from the timer and the flag value (1, 2 or 3),
and links the quad into the ordering table with `addPrim`.

Count: loose 60, exact 152 (of 272).

First differences (loose):

- The first 10 rows: our code has the reloads of the KEEP4 values, and
  retail reloads `i` from `0x1F0`. Expected in a partial draft.
- Retail reloads `obj`, `other`, `depth` from spill slots before the
  call. Ours has them in registers. Expected.
- The fourth argument: retail does `(depth - 0x28) - z` and loads x, y, z
  in order. Ours does `depth - (z + 0x28)` and loads z first. Not solved.
  A cast `(s32)(depth - 0x28)` did not change it.
- The colour: retail computes `0x2E000000 + x + y` before the
  `0xFFFFFF` mask constant. Ours computes the mask first. Not solved.
- The `addPrim` part: retail loads `D_800EC0E8[D_800EC322]` three times.
  The form that gives the closest code: a pointer local `p` for the
  colour store and for `D_800EC6F0 = p`, and the full expression in both
  `setaddr`. The `P_TAG` bit fields give the masks. Order is not exact.

## 5. Plan table

Ranges are US. "Ratio" is the difflib ratio of the loose words with the
most similar block (a scratch script, not kept). A ratio of 0.75 or more
is a near copy.

| Block | Range | Instr. | What it does (vs-split, battle docs) | Near copy | Order |
|---|---|---|---|---|---|
| Setup | `0x8009FCE0`-`0x8009FF24` | 145 | Tables, flags, model, other fighter, depth | none | with effect 1 |
| 1 | `0x8009FF24`-`0x800A1960` | 1,679 | Scaled model and triangles; classes 2-4 go to effects 21, 18, 24 | 4 (0.90), 5 (0.76) | 11 |
| 2 | `0x800A1960`-`0x800A30F0` | 1,508 | GTE triangles from tables `0x800C4B1C`-`0x800C4BBC` | none (0.36 with 5) | 13 |
| 3 | `0x800A30F0`-`0x800A3B50` | 664 | Reads five exe tables | none (0.34 with 6) | 5 |
| 4 | `0x800A3B50`-`0x800A5370` | 1,544 | Same shape as 1 | 1 (0.90) | 12 |
| 5 | `0x800A5370`-`0x800A7468` | 2,110 | Same shape as 1, more parts | 4 (0.79) | 14 |
| 6 | `0x800A7468`-`0x800A7C10` | 490 | Triangles, timer `D_800EC1F8` | none (0.35 with 8) | 4 |
| 7 | `0x800A7C10`-`0x800A8050` | 272 | Scaled face list, POLY_FT4 quads | 8 (0.89) | 1 (started) |
| 8 | `0x800A8050`-`0x800A843C` | 251 | Same as 7, other tables and colour | 7 (0.89) | 2 |
| 9 | `0x800A843C`-`0x800A8A1C` | 376 | Triangles, tables `0x800C4DDC`-`0x800C5034` | none (0.39 with 7) | 3 |
| 10 | `0x800A8A1C`-`0x800A9F0C` | 1,340 | Triangles, timer `D_800ECB48` | none | 10 |
| 11-13 | `0x800A9F0C`-`0x800A9F70` | 25 | Three calls | n/a | written |
| 14 | `0x800A9F70`-`0x800AA7C4` | 533 | Two rotated objects, a ring | none | 9 |
| 15 | `0x800AA7C4`-`0x800AAE04` | 400 | One `rtps` for each point | 16, 17 (0.56, 0.58) | 6 |
| 16 | `0x800AAE04`-`0x800AB4A8` | 425 | Shape of 15 | 15 (0.54) | 7 |
| 17 | `0x800AB4A8`-`0x800ABCC0` | 518 | Shape of 15 | 15 (0.58) | 8 |
| 18-26 | `0x800ABCC0`-`0x800ABDD4` | 69 | Nine calls of `func_800B4364` | n/a | written |
| Tail | `0x800ABDD4`-`0x800ABE68` | 37 | Three calls | n/a | written |

Counts of the written parts now: setup loose 50, effects 11-13 loose 7,
effects 18-26 loose 14, tail loose 14. The rest of these counts is the
reload of `i` and the registers, which the full function decides.

Near copies: three groups. Effects 1, 4, 5 (5,333 instructions). Effects 7
and 8 (523). Effects 15, 16, 17 are partial copies (1,343). So one solved
block gives a start on 2 or 3 others. Six blocks have no copy: 2, 3, 6,
9, 10, 14 (4,911 instructions, 40 % of the function).

Suggested order: small to large, and a group leader before its copies:
7, 8, 9, 6, 3, 15, 16, 17, 14, 10, 1 (with the setup), 4, 2, 5.

### Estimate

Honest estimate, from this lane's speed (effect 7 to loose 60 in about a
third of a lane-run, after the setup work):

- Shape phase (loose count near 0 for each block): about 10 lane-runs.
  Small blocks: 2 or 3 for each lane-run. Effects 1, 2, 5, 10: about one
  lane-run each. Effect 4 is cheap after effect 1.
- Register phase (all blocks in, spill slots and registers): unknown.
  Guess: 3 to 6 lane-runs. This phase is new for this project. The
  spill slot order and the reload choices come from `reload1.c` and
  `global.c`, and they decide 129 reloads of `i` alone.
- Total: about 13 to 16 lane-runs. Blocks can run in parallel lanes in
  the shape phase, if each lane owns one region of the draft.

## 6. Corrections to docs/vs-split.md

- "For a matching try", the argument: `sp+0x1F0` is not an address-taken
  home of the argument. It is the first reload spill slot. Evidence: the
  reads are `lhu` and a shift pair (a spilled HImode pseudo), not `lh`.
  The locals end at `0x1EC`. The values of the setup are spill slots too
  (`0x1F8`-`0x268`).
- "Not done", the "Handwritten function" mark: the cause is the 22
  `mfc2` words (`gte_stszotz`). spimdisasm marks them as handwritten
  instructions.
- The range column mixes end styles. Effect 1 ends at `0x800A195C` (the
  last word), effect 7 ends at `0x800A8050` (the next word). The ranges
  in this note use the next word for each end.
- Effects 7 and 8 draw POLY_FT4 quads (four projected points and
  `addPrim`), not triangles.
- The setup sets ten `s16` locals to 0 (spill slots `0x210`-`0x268`).
  The table does not say so.

## Not done

- Effect 8 (the copy of 7), and all large blocks.
- The setup is written, but most of its values are read by effect 1. Its
  count is not useful before effect 1 is in.
- No JP compare.

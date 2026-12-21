# Pilot: first drafts from a lighter model (US, 2026-12-21)

Question: can a lighter model (Sonnet) write the first draft of a large
function, so that the Opus lanes start from a draft and do only the tail?

Method: nine lanes, one run each. Three targets, three independent
attempts for each target. Each lane had the trace doc, the asm, the tools
in `tools/match/` and a stop rule: stop after 4 compiles with no gain, or
at about 40 compiles. No permuter runs and no compiler-source research.
Each lane wrote in its own scratch folder and did not read the other
folders. All counts below are from one script run after the lanes
stopped, so they can be compared.

All addresses are US.

## Results

| Target | Size | Attempt 1 | Attempt 2 | Attempt 3 | Before |
|---|---|---|---|---|---|
| Exe `Pad_DisconnectPause` `0x80013B54` | 783 | 92 | 58 | 72 | no draft |
| `JOB/SM.X` `Biobank_Cells` `0x800CFCA4` | 1,330 | 194 | 321 | 143 | no draft |
| `JOB/VS.X` `0x8009FCE0`, effect 9 (`0x800A843C`-`0x800A8A1C`) | 376 | 95 | 79 | 75 | 575 |

The two functions use `try.py --aligned -q`. Effect 9 uses
`try.py --block 0x800A843C:0x800A8A1C --loose -q`.

- Each lane ran for 2.5 to 6.5 minutes and used 130,000 to 220,000
  tokens. The nine lanes used about 1.4 million tokens.
- Each lane wrote the whole function or the whole block. Each lane says
  that the differences that are left are registers and scheduling.
- The attempts differ a lot (58 to 92, 143 to 321). So the best of three
  is much better than one attempt.
- The first drafts of the Opus lanes of rounds 4 and 5 are at 367 and 453
  (`0x80017104`, `0x800D9680`). These are other functions, so this
  comparison is weak.

The best draft of each target is now in `drafts/us/`:
`main/80013B54.c` (attempt 2), `sm/800CFCA4.c` (attempt 3) and
`vs/8009FCE0.c` (attempt 3, with one correction, see below).

## What the block score does not show (VS)

- **Symbols.** `try.py` masks the relocated fields. The three lanes of
  effect 9 did not agree on three facts, and the loose count did not show
  it. Checked against the symbols of the retail block in the asm: the
  position array is `D_800ED7B0`, the flag that selects the table set is
  `D_800ED3B0`, and the start position comes from `D_8008C8A0`. Attempt 3
  had all three correct. Attempts 1 and 2 each had two wrong.
- **One constant.** Attempt 3 divided the colour value by 15. Retail
  divides by 30 (the multiply constant with a shift of 4). The draft in
  `drafts/` has 30, and its loose count is 74.
- **Blocks are not independent.** With effect 9 in the function, the
  loose count of effect 7 moved from 60 to 61, 67 and 68 in the three
  copies. The text of effect 7 did not change. So a difference of about
  10 in a loose count is noise.
- **The window.** With the block not written, `--block` finds a window in
  the setup code, and the count (575) does not describe the block. With a
  block next to one that is not written, about 7 to 12 rows at the start
  belong to the other block.
- The whole count of the skeleton with `--aligned` went from 12,169 to
  12,386 when effect 9 was added. Do not use the whole count before most
  blocks are written.

## Findings about effect 9

- It draws 47 points (index 1 to 47) for a fighter. A timer
  `D_800EDAD4[i]` counts to 30. Then the block clears its flag and sets
  `D_800EB878[9][i]` to 1.
- Each point has a velocity (`D_800ED030`) and a position
  (`D_800ED7B0`), both `SVECTOR [][50]` (**inferred** types). On timer 0
  they start from the tables `D_800C4DDC` to `D_800C4FD0`.
- Each point is projected with `gte_ldv3` of one address three times,
  then drawn as a `POLY_FT4` square. The primitive table is `D_800ED720`
  (8 bytes for each entry, pointer at `+4`), not `D_800EC0E8` as in
  effect 7.
- The block sets `obj` again from `i` and stores it to the spill slot
  `0x208`.
- Retail reads `otz` with `lhu` and a shift pair. The form
  `s16 z = otz; otz = z >> 4;` gives that code. It can help other blocks.

## Open differences of the two functions

`Pad_DisconnectPause` (58):

- Retail keeps the colour value in `v0` for the three byte stores of both
  draw loops. Ours has it in `a1`.
- Retail steps a pointer by 3 in the `D_800518C0` loop and keeps
  `&D_8008A800` in a saved register. A `base` variable gave 64.
- Attempt 3 found other forms that are not in the saved draft: the two
  bad-port flags and the return value in one `s32 [3]` array, and one
  `if` around the body with no early return. Attempt 1 found that one
  more local for the pulse value corrects the registers at the top, but
  it makes a second copy of one draw loop.

`Biobank_Cells` (143):

- Retail keeps `&gSave` in `$fp` in the cell loop and spills
  `(col * 96 + 8) << 16`. Ours computes the address again.
- The confirm chain: retail puts the `gBiobankLastCell` case first and
  shares one `Snd_PlaySe` tail.
- The four copies of a `0x82`-byte record use other temp registers.
- Attempt 1 had the frame at `0x100`. Declare the `0x82`-byte buffer
  before the sprite to get `0x108`.

## For a round that uses this

- Give each large function with no draft three attempts by the lighter
  model. Let the script pick the best. Then give one Opus lane the best
  draft and the notes of all three.
- For a block of `0x8009FCE0`, check the symbols of the best attempt
  against the asm before it goes into the skeleton.
- The asm of `JOB/VS.X` was not in `asm/us/` of the main checkout during
  the pilot. A lane needs to know where to read it.
- Give each attempt a file name of its own (`<ADDR>_<lane>.c`) with
  `--func` and `--image`. `try.py` writes to a folder that has the name
  of the file, so two attempts on one file name would collide.

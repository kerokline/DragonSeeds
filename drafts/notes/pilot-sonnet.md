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

## Second stage: one Opus lane on each best draft (US, 2026-12-21)

Question: does an Opus lane get further when it starts from a first draft
of the lighter model? One lane for each target, one run each. Each lane
had the best draft and the notes and drafts of all three attempts. No
lane wrote a first draft of the same function without them, so there is
no direct control.

| Target | Start | End | Lane time | Tokens |
|---|---|---|---|---|
| Exe `Pad_DisconnectPause` `0x80013B54` | 58 | 0, and `make` prints `OK` for all eight US images | 10 minutes | 179,000 |
| `JOB/SM.X` `Biobank_Cells` `0x800CFCA4` | 143 | 50 | 10 minutes | 224,000 |
| `JOB/VS.X` `0x8009FCE0`, effect 9 | loose 74 | loose 43 alone, 50 with effect 8 in the file | 12 minutes | 226,000 |

The VS lane also wrote effect 8 (loose 60, exact 138), with each symbol
checked against the asm.

What the lanes say:

- Each lane used all of its run on the tail. No lane wrote structure.
  Each lane says that the draft replaced the first half of a run or more.
- The first-stage notes called the open differences "registers and
  scheduling". For `Pad_DisconnectPause` each one came from the shape of
  the C: where a variable is set, how long it lives, and which branch
  holds a statement. No weight block was needed.
- The notes of the attempts that were not picked helped in two lanes.
  For `Biobank_Cells` they gave the `switch` for a two-case test and the
  `u32` local for the cursor wrap. For `Pad_DisconnectPause` they showed
  which forms make the count worse.
- The list of open differences in a first-stage report can be wrong. The
  `Biobank_Cells` draft already had three of the forms that its report
  listed as open. Read the rows, not the report.

### Pad_DisconnectPause: the steps from 58 to 0

1. Set `x0 = 0x18` in the else branch of the port-mode test, and put
   `y0 = 0x50` before `count = 2` there (58 to 55).
2. Pass `x0 + i * 0x90` with no copy of it in a local (55 to 53).
3. Write the three colour stores in each branch, not one time after the
   `if`. CSE then does not join the call argument with the store base,
   and the jump pass merges the equal tails (53 to 49).
4. Make the colour value a local of its branch. A store of `0x11F - low`
   to a `u8` field folds the constant, so that branch needs an `s32`
   local (49 to 40).
5. Remove the pointer to the table entry, and index the table in each
   field access. This gave the stepped pointer and the hoisted base of
   the retail loops (40 to 12).
6. In states 6 and 7: put `y0 += 0x14` after the call, pass the literal
   `0x50` as the width, and start the loop with
   `for (i = 0, y0 = 0x50; ...)` (12 to 0).

The match needs one rodata split for its two jump tables
(`[0x868, .rodata, main/80013B54]`). The function has no JP twin.

### Biobank_Cells: 143 to 50

- `Rec.unk4` is `s16 [10]`, and the first glyph is
  `row + col * 8 + 0x5C0` (143 to 132).
- The cancel path is one `if` with three tests and an `else if` on the
  last one (132 to 120).
- A `switch` with cases 0 and 1 and no default for offset 3 of slot 0,
  and the two clears one time after the if/else (120 to 103).
- The help-counter test as `if (a != 0 && (pad & 0x80)) ...; else ...`.
  This puts a label with two uses before the confirm chain, and CSE stops
  there (`cse_end_of_basic_block`). Then `s1` holds the constant 2, as
  in retail (103 to 76).
- A block-local `u32` copy of the cursor for the wraps (76 to 61).
- Read the remake result before the store of 3 (61 to 58), and write
  `D_8010D3D4 + 1` with no local in both places (58 to 50).
- `col * 0x60 + 0x14 + j * 8` for the glyph x. With brackets around the
  last two terms the count is 313, because `loop.c` hoists a value.

All 50 differences that are left come from the exchange case. In two of
its record copies `v0` and `v1` are swapped, so one tail is not shared
with the store case, and the code is one instruction longer. The lead:
local-alloc gives the temp `v0` first. Find a form that changes the
addresses that `expand_block_move` gets. Two forms give a lower count
and are wrong: a copy through `*gSave.unk320` (32, one retail row is
missing) and an index form that is off by one (48).

### VS effect 9: loose 74 to 43

- Read the timer from memory in the `timer < k / 2` test, and use a new
  `s16` local for the radius (74 to 70).
- A new `s32` local for the timer, and the colour store as
  `((u32 *)D_800EC6F0)[1] = g` (70 to 49). The store form alone gave 9.
  `expr.c` sets `MEM_IN_STRUCT_P` only for an address made with a plus,
  and then `sched.c` can move a scalar load above the store.
- Read the projected x and y before `otz = z >> 4`. A store to a fixed
  address removes the memory entries with a varying address in `cse.c`
  (49 to 46).
- Put `sc = tm << 8` at the top of the loop body. `loop.c` then hoists
  the shift and the sign of the divide (46 to 45).
- `vy = (s16)(y - 0x78) + k * 10`. The cast stops `fold` (45 to 43).

The 50 rows that are left with effect 8 in the file: 32 that only the
whole function can fix (spills, reloads, the window start), 18 of
alignment and schedule order, and no known shape difference.

Effect 7 moved from 60 to 68 because of register allocation and loop
motion in the whole function. Measured: with the effect 9 block removed
and its declarations kept, effect 7 reads 60, and the window is the same
retail rows in both cases. During the lane, effect 7 read 61 to 73 with
no change to its text. So a block count moves by about 7 when other
blocks change. Compare block counts only at one state of the other
blocks.

Open in effect 8: retail hoists `t * 3` after the loop-count test. The
draft sets it before the loop and marks it "Not retail". The
`depth - 0x28 - vz` order is open, as in effect 7.

### For the brief of a block lane of 0x8009FCE0

1. Give the retail range of the block and the path of the asm.
2. Tell the lane to check each symbol against the asm and to list the
   result.
3. Ask for the loose count and the exact count, and for the rows that
   are left in three kinds: whole function, shape, order noise.
4. Give the state of the other blocks with each count.
5. Give the forms above as known: the `((u32 *)p)[n]` store, the order
   of a fixed-address store and varying-address loads, a loop invariant
   set inside the loop, a cast that stops `fold`, and a new local where
   the width of retail differs.
6. Tell an Opus lane to write a near-copy block in the same run.
7. A lead for effect 7: the `((u32 *)p)[n]` colour store can correct its
   tail too.

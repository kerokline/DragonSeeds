# Round 13: first drafts from the new Sonnet model (US, 2026-12-21)

The round was a test of a newer lighter model (Sonnet) in the draft
stage of rounds 10 to 12 ([`r12-round.md`](r12-round.md)). It had two
parts:

1. Each of the seven functions with no draft got three independent first
   drafts.
2. The eleven effect blocks of `JOB/VS.X` `0x8009FCE0` that were not
   written got two independent drafts each. One lane then merged the
   better block of each pair into the skeleton.

No Opus lane ran. All addresses are US.

## Part 1: seven functions

All counts are from `tools/match/try.py --aligned -q`, run by one script
after the lanes stopped.

| Function | Size | Draft 1 | Draft 2 | Draft 3 | Result |
|---|---|---|---|---|---|
| `JOB/SM.X` `SpecialGame_Init` `0x800DAE4C` | 502 | 0 | 0 | 0 | matched |
| `JOB/VM.X` `0x800A45D0` | 1,131 | 0 | 0 | 0 | matched |
| `JOB/TM.X` `0x800A0E18` | 1,208 | 0 | 0 | 0 | matched |
| `JOB/DM.X` `0x800A35B4` | 2,065 | 0 | 0 | 0 | matched |
| `JOB/VM.X` `0x800A195C` | 2,845 | 0 | 0 | 0 | matched |
| `JOB/CM.X` `0x8009DF18` | 1,078 | 127 | 31 | 34 | draft, [`r13-cd.md`](r13-cd.md) |
| `JOB/SM.X` `Tournament_Run` `0x800ADF18` | 7,109 | 389 | 521 | 374 | draft, [`r13-tn.md`](r13-tn.md) |

Five functions matched in the draft stage, each in all three drafts.
`make` prints `OK` for the US exe and the seven US overlays with all five
as C. `JOB/VM.X` is now all C on US. `make VERSION=jp` still prints `OK`.
The JP twins are not ported.

The drafts that landed are `sg-1`, `vn-2`, `te-2`, `df-3` and `vw-2`.
Where three drafts matched, the one with no helper macro, no `REFACTOR`
tag and no assignment inside an argument was selected. The types are
local to each file, and the field names are offsets.

One more lane took the old draft of `MuscleGame_Init` `0x800D9680` (453)
with the loop form of `SpecialGame_Init`. It is now at 64
([`r13-mg.md`](r13-mg.md)).

Cost: 22 lane-runs. Each ran 2 to 15 minutes and used 110,000 to 360,000
tokens. Together they used about 5.0 million tokens.

### Compared with rounds 10 to 12

Rounds 10 to 12 had 3 matches in the draft stage in 19 functions. This
round has 5 in 7. Two of the five have more than 2,000 instructions. The
functions are not the same, so this comparison is weak. The briefs were
the same shape as in round 12.

### Forms that closed rows

- **Three `|=` statements, with the flag values in locals of the loop
  body.** The loop over `D_8010DF60[0..1]` writes
  `x.unk0 |= 0x40; x.unk0 |= f1; x.unk0 |= f2;`, with `f1` and `f2` set
  inside the loop, after the store `unkC = i * 2 + 7`. This gives the 44
  insns that the `loop.c` arithmetic of round 7 needs, so `loop.c` moves
  only the values that retail moves. All three lanes of
  `SpecialGame_Init` found it. It also closed the loop blocker of
  `MuscleGame_Init`.
- **A `POLY_G4` in `setXY4` order**: x0, y0, x1, y1, x2, y2, x3, y3, then
  r, g, b for each vertex.
- **A cursor record as a 2D array.** `s32 D_800AB1B0[][16]` in VM
  `0x800A195C`, and `s32 cursor[2]` in TM `0x800A0E18`, not a struct with
  two fields.
- **`case 0:` together with `default:`** in the refusal switch of VM
  `0x800A195C`.
- **Two full calls in an `if`/`else`, not a colour variable.** This is in
  both VM functions and in TM `0x800A0E18`. The chain assignment
  `unk14 = unk15 = unk16 = v` is in each arm.
- **An index variable in place of a literal index.** `i = 7;` then
  `D_800AA748[i]` in VM `0x800A45D0`.
- **A `static __inline__` function for a pair of sprite calls** in DM
  `0x800A35B4`. A macro gives other code. The name and the inline form
  are a guess.
- **A word that is stored whole is an array.** `extern s32 D_800C25A0[];`
  and `D_800C25A0[0]` in DM `0x800A35B4`. This is the round-12 form for
  `gStoryState`.
- **`n = 1; if (q < 4) n = 2;`**, not a ternary, for the row count of the
  choice box in DM `0x800A35B4`.

### What is open

| Function | Left | Where the rows are | Notes |
|---|---|---|---|
| CM `0x8009DF18` | 31 | The first argument of `func_800A09E0` in the `flags & 8` loop: retail has a branch and the draft has `xor`/`sltiu`. The `flags & 4` row loop folds `y` into its start value. Lane `cd-3` (34) has the cause of a swap of `$s6` and `$s7` from `pri.py`. | [`r13-cd.md`](r13-cd.md) |
| `MuscleGame_Init` `0x800D9680` | 64 | All rows are the store order of the `D_8010DE18` and `D_8010DB78` blocks, retail index 352 to 418. A store-order search (`perm.py`) is the next step. | [`r13-mg.md`](r13-mg.md) |
| `Tournament_Run` | 374 | The opponent loads of steps 18, 20, 24 and 30, the battle set-ups of steps 27 and 33, and register choices around `Dlg_DrawText`. The other two drafts name the loops of states 9 and 25, where our code keeps the address of `D_800972FC` in a saved register. | [`r13-tn.md`](r13-tn.md) |

The lanes of DM `0x800A35B4` and of `Tournament_Run` report places where
the code differs from `docs/game-start.md` and `docs/tournament.md`. No
one checked them, and the docs are not changed:

- DM `0x800A35B4`: state 27 also calls exe `0x8001A7F0(0)` when the fade
  is done. The start makes 7 sprite calls, not 6. State 40 runs on into
  the default case.
- `Tournament_Run`: states 20, 24 and 30 test the model against
  `gTournamentOpponents` and load the opponent from `gWdcOpponents`.
  State 30 takes the second term of the stat spread from row 5 of
  `gTournamentStatSpread`.

## Part 2: the blocks of VS 0x8009FCE0

The skeleton had effects 7, 8 and 9 and the call blocks. Eleven effect
blocks were not written. Each got two lanes. A lane wrote its block in a
copy of the skeleton, between marker comments, and compared it with
`try.py --block A:B --loose`. Effects 4 and 5 had the effect 1 block of
lane `e1-a` as a model. Effects 16 and 17 had the effect 15 block of lane
`e15-a`.

"Loose" is the count with the registers ignored. The counts of effect 10
are from the scripts of its lanes, because `try.py` selected a wrong
window.

| Effect | Size | Lane A | Lane B | Notes of the block in the merge |
|---|---|---|---|---|
| 1 | 1,679 | 307 | 325 | [`r13-vs-e1.md`](r13-vs-e1.md) |
| 2 | 1,508 | 209 | 255 | [`r13-vs-e2.md`](r13-vs-e2.md) |
| 3 | 664 | 108 | 92 | [`r13-vs-e3.md`](r13-vs-e3.md) |
| 4 | 1,544 | 314 | 317 | [`r13-vs-e4.md`](r13-vs-e4.md) |
| 5 | 2,110 | 440 | 452 | [`r13-vs-e5.md`](r13-vs-e5.md) |
| 6 | 490 | 114 | 106 | [`r13-vs-e6.md`](r13-vs-e6.md) |
| 10 | 1,340 | 355 | 366 | [`r13-vs-e10.md`](r13-vs-e10.md) |
| 14 | 533 | 184 | 132 | [`r13-vs-e14.md`](r13-vs-e14.md) |
| 15 | 400 | 70 | 75 | [`r13-vs-e15.md`](r13-vs-e15.md) |
| 16 | 425 | 99 | 104 | [`r13-vs-e16.md`](r13-vs-e16.md) |
| 17 | 518 | 77 | 76 | [`r13-vs-e17.md`](r13-vs-e17.md) |

Each lane wrote its whole block with no stub. The lower count of each
pair went into the merge.

### The merged draft

[`../us/vs/8009FCE0.c`](../us/vs/8009FCE0.c) now has all 27 blocks, and
it compiles. [`r13-vs-merge.md`](r13-vs-merge.md) has the notes of the
merge lane.

| Measure | Skeleton before | Merged draft |
|---|---|---|
| `try.py --aligned -q` | 11,769 | 6,260 |
| `try.py --aligned --loose -q` | not measured | 2,660 |
| Instructions (retail 12,386) | not measured | 12,501 |
| Frame (retail `0x310`) | not measured | `0x318` |

The two counts of the merged draft were measured again after the merge
lane stopped. The instruction count and the frame are from the merge
lane only.

- The frame is 8 bytes too large. Each spill offset is wrong until the
  frame is correct, so this is the first job of the next lane.
- The four `KEEP4` lines of the skeleton are removed. With them, the
  count is 9,697 and the frame is `0x340`.
- One declaration had two types: `D_8005509C`. The merge keeps the
  `SinCos` form of effects 1, 4 and 5.
- The `s32 d` of effects 15 to 17 is now `e15d`, because effects 1, 4 and
  5 have an `s16 d`.
- The two ring locals of effect 14 changed: `sp+0xB8` holds 4 bytes for
  each point (screen x and y), and `sp+0x140` holds the depth values.
  Both lanes of effect 14 measured the same thing.
- Each block lane checked its symbols against the asm. No one checked
  them again after the merge.

### What the block count does not show

- `try.py --block` selects a wrong window for effects 4, 5 and 10 in the
  merged file. The two ribbon loops of effect 10 are almost equal, and
  the alignment puts one on the other. The merge lane wrote a script
  with a fixed window (`fixed.py`, in a scratch folder only). By that
  measure, no block is worse after the merge.
- A fixed-window option for `try.py --block` is a useful addition to
  `tools/match/`.

### Forms from the block lanes

- **Read `p->x0` and `p->y0` into `s16` locals, then store `p` to
  `D_800EC6F0`.** This order gives the `lhu` and the shift pair of
  retail, not `lh` (effects 3 and 6). Effect 2 has the same retail rows
  and no form yet.
- **`k - k / n * n`, not `k % n`** (effect 3). Retail has `mflo`, `mult`
  and `subu`.
- **A local for the divisor** where retail has `div` by a constant
  (effect 14).
- **`gte_stsz`, not `gte_stszotz`**, for the depth of effects 15 to 17.
- **A pointer local to the current part** in the draw loop of effect 17.
- Effect 15 has a `do { } while (0)` form for its fade test. It is a
  weight block: add it to `docs/refactor-targets.md` if it lands.
  Effect 16 has the plain `if` there.

### Corrections to docs/vs-split.md

These are in the doc now, in "Corrections of round 13":

- Effects 6 and 10 draw `POLY_FT4` quads, not triangles.
- Effect 15 has no second drawing branch. A positive flag runs the start
  code and sets the flag to -1. A negative flag only skips the start
  code.
- Effect 3 also reads the exe word `0x8008D68C`.
- Effects 4 and 5 pass to effects 22, 19, 25 and 23, 20, 26 for size
  classes 2, 3 and 4. Those paths clear the counter of effect 1
  (`D_800ED67C`), not their own counter.
- In the class-0 loop of effect 4, retail tests a value that only the
  class-1 loop sets. Two lanes measured this. It is probably an error in
  the original source.

Cost: 22 block lanes and 1 merge lane. Each block lane ran 2 to 7
minutes and used 130,000 to 245,000 tokens. Together the 23 lanes used
about 3.9 million tokens.

## Notes for the next rounds

- The draft stage is done for US: each open function has a whole draft.
  The next rounds are Opus lanes on the tails.
- A lane that had the matched draft of a neighbor as a model matched in
  fewer compiles: VM `0x800A195C` started from the TM draft and reached
  0 in 3 compiles in one lane.
- When all drafts of a function are at 0, select the plainest one. The
  count does not tell which form is the source form.
- The asm of CM, DM, TM and VM was missing from `asm/us/` at the start.
  Delete the split stamps and the asm objects of those overlays and run
  `make` before the lanes start (`r10-round.md`).
- Give a merge lane of block drafts a fixed-window compare from the
  start.

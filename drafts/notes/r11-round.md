# Round 11: the round-10 shape on seven functions (US, 2026-12-21)

The round used the shape of round 10 ([`r10-round.md`](r10-round.md)).
Seven functions with no draft got three independent first drafts each
from a lighter model (Sonnet). Then one Opus lane took the best draft of
each function that did not match yet. One target, `Forest_Run`, was a
test of the size: it has 2,212 instructions.

All addresses are US. All counts are from `tools/match/try.py --aligned
-q`, run by one script after the lanes stopped.

## Results

| Function | Size | Draft 1 | Draft 2 | Draft 3 | After Opus | Notes |
|---|---|---|---|---|---|---|
| `JOB/VS.X` `0x8009E698` (starts the effects) | 1,290 | 0 | 0 | 0 | not needed | matched |
| `JOB/VS.X` `0x800B82C0` (effect set-up) | 1,042 | 96 | 484 | 96 | 0 | matched, [`r11-vu.md`](r11-vu.md) |
| `JOB/SM.X` `Forest_Run` `0x800B5EDC` | 2,212 | 105 | 169 | 299 | 4 | [`r11-fr.md`](r11-fr.md) |
| `JOB/VS.X` `0x800C1594` (HUD) | 990 | 195 | 192 | 298 | 4 | [`r11-vh.md`](r11-vh.md) |
| `JOB/SM.X` `0x800D49EC` (breeding room effect) | 1,288 | 44 | 47 | 206 | 6 | [`r11-d4.md`](r11-d4.md) |
| `JOB/VS.X` `0x800BC248` (battle phase 5) | 574 | 75 | 105 | 66 | 16 | [`r11-vd.md`](r11-vd.md) |
| `JOB/VS.X` `0x800B31A0` (effect 13) | 1,137 | 776 | 534 | 871 | 377 | [`r11-vr.md`](r11-vr.md) |

Two functions matched. `make` prints `OK` for `JOB/VS.X` on US with both
as C. The JP lane ported both with no change to the C: JP `0x8009CAA0`
and JP `0x800B671C`. `make VERSION=jp` prints `OK` for all eight JP
images.

`Forest_Run` and `0x800C1594` each got a second run of the same Opus
lane. Neither count moved from 4.

Cost:

- 21 draft lanes. Each ran 2.5 to 11 minutes and used 140,000 to 340,000
  tokens. Together they used about 4.3 million tokens. The usage limit
  of the owner stopped three of them (`d4-3`, `fr-1`, `fr-2`). Each went
  on after the reset and finished.
- 6 Opus lanes. Each first run took 5 to 27 minutes. With the two second
  runs they used about 1.5 million tokens.
- 1 JP lane: 3 minutes and 90,000 tokens.

## What the round showed

- **The draft stage works at 2,200 instructions.** The three drafts of
  `Forest_Run` had the whole function: 24 states and 16 sub-states. The
  best one was at 105, and one Opus lane took it to 4. So the other large
  scene functions of `JOB/SM.X` (`Save_Run`, `Wager_Run`, `Training_Run`,
  `Tournament_Run`) can use this shape.
- **A function with no call and no loop body of its own can match in the
  draft stage.** `0x8009E698` is one chain of tests and stores. All three
  lanes found the same two forms: an `s16` local for `i == 0`, and one
  pattern `if (A == n || B == n) { if (A != n) ... else ... }` for each
  state.
- **A draft can have a wrong symbol.** The best draft of `0x800B31A0`
  wrote `D_800C9300` where retail writes `D_800C92E0`. The draft lane
  reported a clean symbol check. The Opus lane found the error when it
  read the asm. So an Opus lane must do the check again.
- **The list of open differences in a draft report is often wrong.** This
  is the same as in round 10. Examples: the "dead loads" of `0x800C1594`
  are a fourth argument of a call (correction of round 14: they are dead
  loads, from `u += 0`; see `r14-vh.md`), and the 3 missing instructions of
  `Forest_Run` were in the cursor block, not in the record write.
- **Take the best of three, and give the lane all three.** Each Opus lane
  used a form from a draft that was not the best one.

Forms that closed rows:

- **A counter of its own for each loop.** `0x800B82C0` has five fill
  loops. With one shared counter, the counter has the highest priority
  and takes the register of the induction variable. A block-scope counter
  for each loop gives the retail registers (`pri.py`, `r11-vu.md`).
- **An `s32` copy of an `s16` index before a loop.** `move_movables`
  (`loop.c`) doubles its count for each candidate that it moved before,
  so only the first candidates of an outer loop move. `i * 2` on an `s16`
  uses three candidates, and on an `s32` copy it uses one. A constant
  that is next in the list then moves out of the loop (`r11-vu.md`).
- **A cast that stops a reassociation.** `a + (s16)(b + 0x10)` keeps the
  add of the constant first. Without the cast, GCC makes `(a + b) + 16`
  (`r11-d4.md`).
- **The order of stores after a call.** `perm.py` on the stores closed
  12 rows of a register swap in `0x800D49EC`, and the prologue of
  `0x800BC248` (18 rows).
- **A K&R declaration for a callee with a variable argument count.** Two
  calls of `0x800C1594` pass four arguments to functions that other
  calls give three (`r11-vh.md`). Correction of round 14: this is wrong.
  The callees take three arguments (`r14-vh.md`).
- **A literal against a variable for the same constant.** In
  `0x800C1594` the value `0x10` is a literal in some stores, an `s16`
  local in others and an `s32` variable in the loop. Each choice moves
  the saved registers (192 to 52 in two steps, `r11-vh.md`).
- **A local for a scratchpad address.** `s32 *scr = (s32 *)0x1F800000`
  gives a constant pseudo that gets no hard register, so reload loads the
  address at each use, as retail does (`r11-vr.md`).

## What is open

| Function | Left | Cause, as the lane measured it | Lead |
|---|---|---|---|
| `Forest_Run` | 4 | The order of three set-up insns before the panel loop of sub-state 3. sched1 breaks the tie by luid. | Keep the pointer local for `gWildDragonForms`, and add two outer-loop movables before the `D_800DFA00` low part. They must not be copies of that base and must not take a saved register (`r11-fr.md`, "Second lane-run"). |
| `0x800C1594` | 4 | At two calls, retail loads the table index before the fourth argument. Combine folds our argument load into the write of `a3`, and sched1 then puts it first. | A form in which the index load writes a hard register before sched1, or a bounded try of a weight block on the index load (`r11-vh.md`, "Second run"). |
| `0x800D49EC` | 6 | Retail stores 0 to a stack slot and loads it again as the start value of the first loop. Both CSE passes fold our copy to a constant. | A start value that CSE cannot see, with a loop that has no test before its first pass (`r11-d4.md`). |
| `0x800BC248` | 16 | Retail loads `D_800EEDF8[0].unk0` again for the inner KO test. The second CSE pass merges our two loads. With `-fno-rerun-cse-after-loop`, as a test only, the rows take the retail form. | A store in the player-0 KO block that CSE treats as a write to all memory (`r11-vd.md`). |
| `0x800B31A0` | 377 | The frame is `0xB8` and retail has `0xC0`. Retail hoists `arg0 * 2` out of both main loops and spills it. | A second use of `arg0 * 2` in the same block, so that its life passes the `move_movables` threshold (`r11-vr.md`). |

The two drafts at 4 have a `REFACTOR(weight)` tag (`Forest_Run`, two
places) or none (`0x800C1594`). Add the tagged forms to
`docs/refactor-targets.md` when the function lands.

## Notes for the next round of this shape

- The briefs of this round are the round-10 briefs with the round number
  changed. They worked with no other change.
- For a function of more than 2,000 instructions, give the draft lane a
  stop rule of about 60 compiles. No lane reached it: each stopped at 26
  to 29.
- Tell an Opus lane to do the symbol check again, on every symbol.
- A second run of an Opus lane on 4 rows found the cause in the dumps
  and no form. So after one run that ends below 10, give the function to
  a lane with one job: that cause and the pass source.
- `make` for US ran between the first and the second Opus runs, with no
  lane at work. The JP lane ran `make VERSION=jp` while two US lanes
  worked. That gave no problem: the JP build does not touch `build/us`
  or `asm/us`.

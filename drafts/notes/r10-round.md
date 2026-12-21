# Round 10: first drafts from a lighter model, then Opus tails (US, 2026-12-21)

The round used the shape that the pilot tested
([`pilot-sonnet.md`](pilot-sonnet.md)). Six functions with no draft got
three independent first drafts each from a lighter model (Sonnet). Then
one Opus lane took the best draft of each function that did not match
yet. One more Opus lane went on with `Biobank_Cells`.

All addresses are US. All counts are from `tools/match/try.py --aligned
-q`, run by one script after the lanes stopped.

## Results

| Function | Size | Draft 1 | Draft 2 | Draft 3 | After Opus | Notes |
|---|---|---|---|---|---|---|
| `JOB/SM.X` `MuscleTraining_Run` `0x800D71EC` | 1,401 | 0 | 0 | 0 | not needed | matched |
| `JOB/SM.X` `SpecialTraining_Run` `0x800DB6F4` | 1,287 | 0 | 0 | 10 | not needed | matched |
| `JOB/VS.X` `0x800BA3B4` (battle phase 3) | 731 | 142 | 126 | 172 | 0 | matched, [`r10-vc.md`](r10-vc.md) |
| `JOB/VS.X` `0x800C276C` (arena draw) | 683 | 369 | 406 | 494 | 0 | matched, [`r10-va.md`](r10-va.md) |
| `JOB/TM.X` `0x800A20F8` (exchange) | 922 | 204 | 209 | 199 | 35 | [`r10-tm.md`](r10-tm.md) |
| `JOB/CM.X` `0x8009F830` (round) | 746 | 42 | 66 | 49 | 22 | [`r10-cm.md`](r10-cm.md) |
| `JOB/SM.X` `Biobank_Cells` `0x800CFCA4` | 1,330 | | | | 50 to 27 | [`r10-bio.md`](r10-bio.md) |

Four functions matched. `make` prints `OK` for the US exe and the seven
US overlays with all four as C.

Cost:

- 18 draft lanes. Each ran 3 to 7 minutes and used 140,000 to 225,000
  tokens. Together they used about 3.3 million tokens.
- 5 Opus lanes. Each ran 8 to 22 minutes and used 160,000 to 285,000
  tokens. Together they used about 1.15 million tokens.

## What the round showed

- **A first draft can be a match.** Two functions of 1,300 to 1,400
  instructions matched in the draft stage, in 5 to 9 compiles for each
  lane. Both are state machines with jump tables and few loops. Their
  trace doc gives the states and the tables.
- **The draft count tells what an Opus lane can do.** The two functions
  that the Opus lanes closed started at 126 and 369. So a high draft
  count does not mean a hard tail. What decided it was the kind of code:
  no record copy.
- **Take the best of three, and give the lane all three.** Each Opus lane
  used a form from a draft that was not the best one. Examples: the
  array form of the player-2 cancel (`r10-vc.md`), the first argument of
  `func_8001B25C` (`r10-va.md`), the nested form test (`r10-tm.md`).
- **The list of open differences in a draft report is often wrong.** Two
  Opus lanes found that the first item of the list was not in the
  compare rows. Read the rows.
- **"Registers and scheduling" is the shape of the C.** Each Opus lane
  found this again. The forms that closed rows:
  - One C variable for many jobs. Retail uses `i`, `j`, `k` and `x` for
    counters, temps and values in the whole function. GCC 2.8.1 makes one
    pseudo for one variable, so the register comes from the sum of the
    uses (`r10-va.md`, `r10-tm.md`, `r10-vc.md`, `r10-cm.md`).
  - `extern const` on a table. A read of a const object does not conflict
    with a store in `true_dependence` (`sched.c`), so the loads can move
    above the stores (`r10-vc.md`).
  - An if/else with the stores in each arm, not a ternary. CSE follows
    the path through a ternary and shares a constant, and then `loop.c`
    hoists it into one more saved register (`r10-tm.md`).
  - A value read into a local before a loop changes the `loop.c`
    threshold, and a constant then leaves the loop (`r10-vc.md`).
  - A local that holds a call result keeps its sign extension, because
    combine does not know its bits (`r10-cm.md`).
- **One open problem is shared.** The 27 rows of `Biobank_Cells` and 27
  of the 35 rows of TM `0x800A20F8` are the same thing: in a copy of a
  `0x82`-byte record, retail has the alignment temp in `v1` and the base
  in `v0`, and ours has the reverse. Two lanes found the same cause.
  Local-alloc gives the temp the lowest free register. Retail fits a
  temp that global-alloc placed. The lead is a C form that makes the temp
  live in two blocks (`r10-bio.md`, `r10-tm.md`). The same retail pattern
  is in TM `0x800A2708` and VS `0x8009FDC8`.

## The two matches of the draft stage

`MuscleTraining_Run`: three lanes found the same forms.

- State 2: in each of the five setting cases, the choice on the time is
  a `switch` with two cases and a `default`. An if/else chain does not
  share the tail.
- State 5 does not add the points on the round-2 path. States 6 to 8 do.
- State 9 uses `% 30` for both calls. Only state 0 uses `% 60`.
- The sprite loop stores `unkF` before `unk6`.
- A `goto done` skips the state switch when the scene starts.
- The fields of `gMiniGame` are unsigned in this function. The file has
  its own struct, because `UnkAE40` in `sm.h` has `s16` fields.

`SpecialTraining_Run`: two of three lanes reached 0.

- State 8: each of the four cases calls `Dlg_DrawText` and
  `func_800BFAE4(0)`. One call after the switch gives 67 to 90.
- The 12 cells of the cursor are 12 cases with if/else chains. GCC merges
  the tails.
- `gMiniGame.unk8 % 30` needs an unsigned field.
- State 5: `unk4++` comes before the state store in all three cases. The
  third lane stopped at 10 with a shared block there.

## Notes for the next round of this shape

- Give a draft lane the trace doc, the asm path and the siblings. Tell it
  to check each symbol against the asm. No draft of this round had a
  wrong symbol after that check. One lane found a missing argument with
  it.
- A brief must not give a fact that is not measured. The brief of
  `0x800BA3B4` gave a jump table that belongs to another function. One
  draft lane found the error.
- A draft lane uses about 5 minutes, so three attempts cost less than
  one Opus lane.
- Run `make` only when no lane is at work. The lanes read the ELFs and
  the asm. The exe split removes `asm/us/job/`: delete the overlay split
  stamps and the overlay asm objects, then run `make`, to get the asm
  back.
- Give each attempt a file name of its own with `--func` and `--image`.

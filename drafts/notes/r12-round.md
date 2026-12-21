# Round 12: the draft shape on the large scenes (US, 2026-12-21)

The round used the shape of rounds 10 and 11
([`r11-round.md`](r11-round.md)). Six functions with no draft got three
independent first drafts each from a lighter model (Sonnet). Then one
Opus lane took the best draft of each function. Three targets were large
scene functions of `JOB/SM.X`, each with 2,669 to 2,974 instructions.
Two more Opus lanes each had one job: one measured cause of a near miss
of round 11.

All addresses are US. All counts are from `tools/match/try.py --aligned
-q`, run by one script when the three drafts of a function were ready.

## Results

| Function | Size | Draft 1 | Draft 2 | Draft 3 | After Opus | Notes |
|---|---|---|---|---|---|---|
| `JOB/SM.X` `Save_Run` `0x800A82FC` | 2,669 | 146 | 239 | 215 | 0 | matched, [`r12-sv.md`](r12-sv.md) |
| `JOB/SM.X` `Wager_Run` `0x800AAFC0` | 2,947 | 162 | 331 | 317 | 0 | matched, [`r12-wg.md`](r12-wg.md) |
| `JOB/SM.X` `Training_Run` `0x800B8EF0` | 2,974 | 180 | 314 | 430 | 0 | matched, [`r12-tr.md`](r12-tr.md) |
| `JOB/SM.X` `0x800D9EA4` (muscle game sprites) | 675 | 512 | 126 | 220 | 0 | matched, [`r12-ms.md`](r12-ms.md) |
| `JOB/VS.X` `0x800B1B58` (effect 11) | 781 | 428 | 317 | 312 | 49 | [`r12-vb.md`](r12-vb.md) |
| `JOB/VS.X` `0x800B4364` (effects 18 to 26) | 2,552 | 357 | 617 | 543 | 93 | [`r12-vf.md`](r12-vf.md) |

The two lanes with one cause:

| Function | Before | After | Notes |
|---|---|---|---|
| `JOB/VS.X` `0x800BC248` (battle phase 5) | 16 | 10 | [`r12-vd.md`](r12-vd.md) |
| `JOB/SM.X` `0x800D49EC` (breeding room effect) | 6 | 6 | [`r12-d4.md`](r12-d4.md) |

Four functions matched. `make` prints `OK` for the US exe and the seven
US overlays with all four as C. No draft matched in the draft stage.

Cost:

- 18 draft lanes. Each ran 3.5 to 17.5 minutes and used 92,000 to
  359,000 tokens. Together they used about 3.2 million tokens.
- 8 Opus lanes. Each ran 10 to 28 minutes and used 91,000 to 333,000
  tokens. Together they used about 1.6 million tokens.
- The usage limit of the owner stopped no lane. The lanes started in
  groups: 11 first, then 6, then 3, and each Opus lane when the three
  drafts of its function were ready.

## JP

One JP lane ported two of the four matches ([`r12-jp.md`](r12-jp.md)).
`make VERSION=jp` prints `OK` for all eight JP images.

| Function | JP address | The US C at JP | Result |
|---|---|---|---|
| `0x800D9EA4` | `0x800D6F38` | 6 | ported, one small conditional |
| `Wager_Run` | `0x800A945C` | 414 | ported, small conditionals |
| `Training_Run` | `0x800B6C74` | 507 | 4 rows left, draft in `drafts/jp/sm/800B8EF0.c` |
| `Save_Run` | `0x800A68EC` | 1,009 | not started: an older screen that needs a JP body |

The lane ran 21 minutes and used about 117,000 tokens. It found a name
in `config/symbol_addrs.jp.txt` that points into the JP `Training_Run`
(`func_800B9644 = 0x800B7810`).

## What the round showed

- **The shape works on the largest scene functions.** Three functions of
  2,669 to 2,974 instructions went from no draft to a match in one draft
  stage and one Opus lane-run each. The best drafts were at 146 to 180.
  So `Tournament_Run` (7,109 instructions) is the next test of the size.
- **Take the best of three, and give the lane all three.** This is the
  same as in rounds 10 and 11. The lane of `Wager_Run` took its
  12-entry switch from the draft that was at 317.
- **The list of open differences in a draft report gives the place, not
  the cause.** All three drafts of `Wager_Run` put the missing spill in
  the loop of state 17, and that was correct. The cause that they gave
  was not. The drafts of `0x800D9EA4` listed three symptoms of one
  cause.
- **A lane with one cause can move a count that a second full run did
  not.** `0x800BC248` went from 16 to 10: the lane read `cse.c` and
  found why the second CSE pass merges two loads. `0x800D49EC` did not
  move, but the lane proved that the value is a pseudo that reload puts
  on the stack, so a memory local is not the form.
- **No draft had a wrong symbol.** Each Opus lane did the check again.
  The lane of `Wager_Run` wrote a script that checks each relocation of
  the object against the retail words.

Forms that closed rows:

- **`x % 24` at each use, not in a variable.** With `r = x % 24`, the
  quotient and the remainder share the register of `r`. With the plain
  expression at each index, local-alloc ties the remainder to the
  register of `x`, and CSE makes one division of the 12 uses. This one
  change took `0x800D9EA4` from 126 to 18 (`r12-ms.md`).
- **The order of the stores to one record.** The last 18 rows of
  `0x800D9EA4` were the order of the field stores of two sprites.
  `perm.py` and a script for interleavings found it. The order is close
  to the order of the fields.
- **`base + (i - 1)`, not `base + i - 1`.** The parentheses make the
  value its own induction variable. `0x800B1B58` then has one more
  pseudo that lives across a call, so the slot counter loses its saved
  register, and the frame grows from `0xD0` to the retail `0xD8`
  (`r12-vb.md`). VS `0x800B31A0` has the same frame problem (`0xB8`
  against `0xC0`).
- **A multiply that the loop pass can combine.** The glyph x of
  `Wager_Run` state 17 is `i * 0x50 + 0x18`, not a counter that adds
  `0x50`. The `i * 4` step combines with the address step, so the pass
  reduces it, and the x value is spilled as in retail (`r12-wg.md`).
- **One variable for two values that never live at the same time.** The
  draw tail of `Save_Run` uses `i` for the loop counter and for the
  pulse value, and `n` for the colour. This closed a swap of two saved
  registers in ten loops (`r12-sv.md`). In `0x800B1B58`, the ring
  variable `n` also holds `8000 / tz` in the last loop, which makes it a
  global pseudo. `0x800B4364` needed both directions: one variable for
  the state copy and a scale, and a variable of its own for a quotient
  in one arm (`r12-vf.md`).
- **A temporary for each use, when retail keeps a value and its test in
  `v0`.** A temporary that lives in one basic block gets a register from
  local-alloc. A function-wide variable does not (`r12-sv.md`).
- **A `break` at the end of a case that falls into the next one.**
  State 31 of `Save_Run` ends with `break`. Retail then gives state 32
  its own jump-table entry, and the tail of state 11 cross-jumps into
  state 31.
- **The same statement in both arms.** `D_8010D100[1] = 0;` is in both
  branches of state 7 of `Save_Run`. Retail has the shared block that
  cross-jump makes.
- **A variable with more than one set keeps its register.** The `-1` of
  four `Dlg_DrawText` calls in `Training_Run` is one variable `col` that
  is set in several places. A variable with one set gets `REG_EQUIV`,
  and reload loads the constant again (`r12-tr.md`).
- **An array or a union for a word that is stored whole.** The store
  `gStoryState = 0x10009` matches only when `gStoryState` is an `s32[]`
  or a union with an `s32` member. GCC then counts the store as a store
  in a structure for the alias test of sched1, and the store stays after
  the stores of `gBattleCtx` (`r12-tr.md`, `r12-wg.md`).
- **An `(s16)` cast before a division by 8.** `(s16)rd->b2 / 8` gives the
  signed divide of retail. Without the cast, GCC makes a shift
  (`r12-vf.md`).
- **Two loads of one address through one variable.** In `0x800BC248`,
  each KO test loads its value into the same variable `a`. The second
  set removes `a` from the equivalence class, so the inner test loads
  again (`r12-vd.md`). The registers of that block show that this is
  probably not the source form.

Weight blocks, for [`docs/refactor-targets.md`](../../docs/refactor-targets.md):

- `Save_Run`, the name loop of state 10: the pointers `cpo` and `cp`
  always hold `gCardPort`.
- `Training_Run`, step 29: a `do { } while (0)` around one store and
  `cls = 0`.

Forms of `Wager_Run` that are plain C and were selected by the count:
the x value is set inside a call argument, the init of one `for` is
split, and the panel x of state 15 is written as two products.

## A trace error that the match found

`docs/training.md` gave the words `+0x2C` and `+0x30` of the result
screen in the wrong order, and it reported a bug in the game: SPEED and
SPECIAL in the rows of the other. The matched C of `Training_Run` stores
SPECIAL to `+0x2C` and SPEED to `+0x30`. So each row shows the gain of
its label. The doc is corrected.

## What is open

| Function | Left | Cause, as the lane measured it | Lead |
|---|---|---|---|
| `0x800BC248` | 10 | One variable holds both KO test values. Retail has two pseudos (`v1` and `v0`). One more row is the load order at the top of the hit loop. | A second jump to the label after the player-0 KO block, so that the second CSE pass does not skip the block (`r12-vd.md`). |
| `0x800D49EC` | 6 | Retail stores 0 to the last spill slot before the first branch and loads it as the start of loop 1. CSE folds our copy to a constant. | A zero that CSE cannot see, with a `do`-`while` loop: the loop form alone is proved (`r12-d4.md`). |
| `0x800B1B58` | 49 | The ring variable `n` shares a register with `8000 / tz`. In the last loop, sched1 puts `z >> 6` before a store, which shortens the life of the z copy. | A form that keeps `z >> 6` after the code store in sched1 (`r12-vb.md`). |
| `0x800B4364` | 93 | About 40 rows are register swaps in block D. The `n == 5` block computes `i * 2` after the calls, and retail computes it before. | Change the references or the life of the `&lw` pointer and of `pos` in block D (`r12-vf.md`). |

`Forest_Run` (4) and VS `0x800C1594` (4) had no lane in this round.

## Notes for the next round of this shape

- The briefs are the round-11 briefs with the round number changed, and
  a stop rule of 60 compiles for a function of more than 2,000
  instructions. No draft lane reached 60: the highest count was about
  40.
- Start an Opus lane when the three drafts of its function are ready.
  Do not wait for the other draft lanes.
- Prepare the landing (the C files and the config) while lanes work.
  Run `make` only when no lane is at work.
- A lane with one cause needs the note of the earlier lane and the name
  of the pass. Both lanes of this round started at the right function of
  the pass source.

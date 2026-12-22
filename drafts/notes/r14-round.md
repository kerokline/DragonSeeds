# Round 14: Opus lanes on the tails, and GCC 2.8.0 (US, 2026-12-21)

Each open US function had a draft after round 13
([`r13-round.md`](r13-round.md)), so this round had no draft stage. It had
four passes:

- **First pass:** seven Opus lanes took nine drafts. All nine matched. One
  lane found that the US compiler is GCC 2.8.0, not 2.8.1.
- **Second pass:** the owner asked for one lane on each of the 30 functions
  that were still open. 29 matched. The one that did not is `JOB/VS.X`
  `0x8009FCE0`, which went from 6,247 to 1,281.
- **Third pass:** four lanes on groups of blocks of `0x8009FCE0` took it
  from 1,281 to 87.
- **Fourth pass:** three lanes took it from 87 to 4. The 4 were one `nop`
  that maspsx did not write. With a patch for maspsx the function
  matches.

The round total is 39 US matches and 49 JP ports. After it, each US game
function is C, and two JP functions are open (see "State after the
round").

All addresses are US, unless a line says JP. All counts are from
`tools/match/try.py --aligned -q`. The start counts of the first pass
were measured by one script before the lanes started. The start counts of
the second pass are from each lane's note.

## First pass: results

| Lane | Function | Size | Start | End | Notes |
|---|---|---|---|---|---|
| `tn` | `JOB/SM.X` `Tournament_Run` `0x800ADF18` | 7,109 | 374 | 0 | matched, [`r14-tn.md`](r14-tn.md) |
| `cd` | `JOB/CM.X` `0x8009DF18` | 1,078 | 31 | 0 | matched, [`r14-cd.md`](r14-cd.md) |
| `mg` | `JOB/SM.X` `MuscleGame_Init` `0x800D9680` | 521 | 64 | 0 | matched, [`r14-mg.md`](r14-mg.md) |
| `fr` | `JOB/SM.X` `Forest_Run` `0x800B5EDC` | 2,212 | 4 | 0 | matched, [`r14-fr.md`](r14-fr.md) |
| `vh` | `JOB/VS.X` `0x800C1594` (HUD) | 990 | 4 | 0 | matched, [`r14-vh.md`](r14-vh.md) |
| `vh` | `JOB/VS.X` `0x800BC248` (battle phase 5) | 574 | 10 | 0 | matched, [`r14-vh.md`](r14-vh.md) |
| `vb` | `JOB/VS.X` `0x800B1B58` (effect 11) | 781 | 49 | 0 | matched, [`r14-vb.md`](r14-vb.md) |
| `rc` | `JOB/SM.X` `Biobank_Cells` `0x800CFCA4` | 1,330 | 27 | 0 with GCC 2.8.0 | matched, [`r14-rc.md`](r14-rc.md) |
| `rc` | `JOB/TM.X` `0x800A20F8` (exchange) | 922 | 35 | 0 with GCC 2.8.0 | matched, [`r14-rc.md`](r14-rc.md) |

`make` prints `OK` for the US exe and the seven US overlays with all nine
as C. `make VERSION=jp` prints `OK` for all eight JP images. `JOB/TM.X`
is now all C on US, as `JOB/VM.X` is. The US overlays have 375 of 397
functions (`tools/progress.py`). 30 US functions were open after this pass.

The lanes worked in one checkout. No lane ran `make` or made a commit.
Each lane wrote its draft and its note after each gain, and the
orchestrator landed the matches when all lanes had stopped.

Cost: 7 lane-runs, about 1.16 million tokens together.

| Lane | Time | Tokens |
|---|---|---|
| `mg` | 2 minutes | 131,000 |
| `fr` | 3 minutes | 119,000 |
| `vh` | 5 minutes | 173,000 |
| `cd` | 5 minutes | 168,000 |
| `vb` | 6 minutes | 155,000 |
| `rc` | 7 minutes | 185,000 |
| `tn` | 9 minutes | 232,000 |

## The US compiler is GCC 2.8.0

Lane `rc` had one job: the record copy of `0x82` bytes that held
`Biobank_Cells` and TM `0x800A20F8` since round 10. In retail, the
alignment temp of the block move is in `v1` and the base is in `v0`. GCC
2.8.1 gives the reverse, and two lanes of round 10 found no C form that
moves it.

The cause is the compiler version. `docs/toolchain.md`, section 7, has
the record. The evidence:

- The lane compiled a test file of record copies with GCC 2.8.0 and
  2.8.1. GCC 2.8.0 gives the retail register in each copy that it
  compared. GCC 2.8.1 gives `v0` in all of them.
- The two drafts: 50 and 23 differences with 2.8.1, and 0 and 0 with
  2.8.0. The orchestrator counted this again after the lane stopped, with
  the same result.
- The lane compiled all 506 files of `src/` with the two versions, with
  the settings of the `Makefile`. The objects are the same. No one did
  that comparison a second time. But the next item proves the 2.8.0
  half of it.
- The orchestrator set the US `CC1` to 2.8.0, removed all US C objects
  and ran `make`. It prints `OK` for all eight US images.
- The archive is `gcc-2.8.0-psx.tar.gz` of old-gcc release `0.17`. The
  SHA-256 of the copy on the owner's machine is equal to the digest in
  the release metadata. `tools/setup.sh` now pins it.
- The lane reports that the 7 JP files of `GCC281_FILES` give the same
  objects with 2.8.0. The JP block of the `Makefile` is not changed, and
  `make VERSION=jp` prints `OK`.

What is not measured: which change in the compiler is the cause. The GCC
`ChangeLog` has one `combine.c` change between the versions that fits
(the `REG_DEAD` note of `i3dest_killed` in `try_combine`). No one read
the dumps of 2.8.0 to confirm it.

The same retail pattern is at the start of VS `0x8009FCE0`. Its draft
goes from 6,260 to 6,247 with 2.8.0. The lane reports that no other draft
changed.

`Tournament_Run` gives 0 with the two versions. Its lane did the search
with 2.8.1.

## Forms that closed rows

`Tournament_Run` (374 to 0, the table of each step is in `r14-tn.md`):

- **The text pointer in a variable before `Dlg_DrawText`**, as in
  `Training_Run`. One function-wide variable for each of the x and y
  arguments. One variable for both `-1` arguments.
- **The stores of a record in field order.** This closed the opponent
  stats and some rows of steps 17, 19 and 24.
- **A variable used for a second value.** The cursor colour of step 17 is
  in `species`, and the panel value of step 21 is in the y variable. Each
  one changes the conflicts or the priorities of the other values.
- **`if`/`else` with two stores, not a ternary**, for the 8/9 and
  0x64/0x24 values. This is the round-10 form.
- **Each case has its own fade check.** Cross-jump merges them. The
  `goto` forms of the draft are gone.
- **The place of one store.** `gBattleCtx[4] = prize` directly after
  `gBattleCtx[3]` closed the last 18 rows, a local-alloc swap of `a0` and
  `a1`. The lane found it with about 300 scripted order tries.
- Three rows of the round-13 draft were errors of the draft, not forms
  (see "Doc errors").

`MuscleGame_Init` (64 to 0):

- **The order of the stores to `D_8010DB78[1]`.** The cause was one
  local-alloc choice. The constant 0x40 had a short life and a higher
  priority than the base of the record, so it took `v0`. With the colour
  stores far from the other store of 0x40, the life is longer, the base
  gets `v0`, and sched2 gives the retail order of all stores. Two orders
  give 0, and the code does not decide between them.

`Forest_Run` (4 to 0):

- **`y = 0x38;` one time before the loop, and `y + n * 0x10` at each
  use.** `strength_reduce` puts the start of a reduced giv after the
  insns that `move_movables` moved. With a register addend, the shift of
  the sum is not a giv and stays in the loop, as in retail. A constant
  addend gives 40.

VS `0x800C1594` (4 to 0):

- **`D_80092170[0].u += 0;` before `v += 0x10`.** The load stays and
  `reload_cse_regs` deletes the store. The other bar blocks have
  `u += 6; v += 0x18;`, so this is the same source line with another
  constant. The callees take three arguments.

VS `0x800BC248` (10 to 0):

- **The mask store before the `unk20 +=` line**, and the table element
  in the test with no variable.
- **A local `h` for the first KO test value, with a dead `h = 0;`** at
  the end of the player-0 block. Tagged.
- **`a = dmg / s0; D_800EDB38[i] = a;`** with a variable that has uses in
  other blocks, so global-alloc places the quotient.

CM `0x8009DF18` (31 to 0):

- **`y + (s16)(j * 16 + N)` in the four row loops.** The cast keeps `y`
  out of the giv, and the giv start goes after the hoisted insns.
- **Two sets in each arm of the test before `func_800A09E0`.** A second
  set stops the store-flag change of `jump.c`. The second set is dead.
  Tagged.

VS `0x800B1B58` (49 to 0):

- **The colour word stored through a cast**, `*(u32 *)&prim.r0 = ...`,
  with the primitive bytes `r0, g0, b0, code`. The store is then a `mem`
  with no `/s` flag, and sched1 keeps the store of `z` after it.
- **A dead `sc = age / 8;` after `k = 8000 / tz;`.** Its branch splits
  the basic block and leaves no code. Tagged.

TM `0x800A20F8` and `Biobank_Cells`:

- **GCC 2.8.0** closed the record-copy rows of the two functions.
- **One function-wide `s32 t` for a shifted call result** in TM cases 3
  and 9. It lives in two blocks, so global-alloc places it.
- **No `goto clear` in `Biobank_Cells`.** A plain
  `gBiobankLastCell = 0; break;` in cases 2 and 3 shares its tail with
  2.8.0.

## What the round showed

- **A tail lane on a draft can be fast.** The seven lanes ran 2 to 9
  minutes each. The largest function of the game went from 374 to 0 in
  one lane-run of 9 minutes.
- **An old note gives the place, not the cause.** Three leads were
  wrong:
  - `0x800C1594`: round 11 said that the load of `u` is a fourth
    argument. It is a dead load from `u += 0`. The drafts of round 11
    that said "dead load" were correct.
  - `MuscleGame_Init`: round 13 said to search the store order of two
    sprite blocks. One block was wrong, and the cause was a register
    priority.
  - The record copy: round 10 said to find a C form that makes the temp
    live in two blocks. No C form is necessary.
  The brief of each lane said to confirm the cause from the rows and the
  dumps before a change. Each lane did that first.
- **When no C form moves a compiler choice, test the compiler.** The
  first toolchain sample could not separate 2.8.0 from 2.8.1, and 506
  matched files did not separate them. One kind of code did.
- **Compare priorities before a store-order search.** `pri.py` on the
  first register that differs gave the cause of 64 rows in 6 compiles.
- **A dead statement can be the form.** Three matches of this round have
  a statement that leaves no code: a dead set in an arm (CM), a dead
  store after a block (VS `0x800BC248`), and a dead divide (VS
  `0x800B1B58`). Each one changes what a pass sees before flow removes
  it. Each has a tag, because the source statement is not known.
- **Give each lane its own scratch folder.** Lane `cd` ran `rm` with a
  wide pattern in `build/match/` at its end. Lane `vb` lost a script.
  No draft and no note was lost.
- **A lane can pass its stop rule with a script.** Lane `tn` made about
  360 compiles against a rule of about 80. About 300 were order tries of
  less than one second each.
- **No draft had a wrong symbol.** Each lane compared the relocations of
  its object with the retail words.

## Weight forms

For [`docs/refactor-targets.md`](../../docs/refactor-targets.md). Each has
a `REFACTOR(weight)` comment in the C. Only the TM blocks are
`do { } while (0)` blocks.

| Function | Form |
|---|---|
| `Forest_Run` | The form names of `D_800DFA00` are read through a byte offset, `c = row * 24`, in sub-states 3 and 5. |
| TM `0x800A20F8` | Two blocks that raise the references of `k`. They are from round 10. |
| VS `0x800B1B58` | The dead `sc = age / 8;`. |
| VS `0x800BC248` | The dead `h = 0;`. |
| CM `0x8009DF18` | The dead set of `id` in each arm. |

`Tournament_Run`, `MuscleGame_Init`, `Biobank_Cells` and VS `0x800C1594`
have no tagged form. `Tournament_Run` has two variables that hold a
second value because the count selected that (`r14-tn.md`, "Forms to
review").

## Doc errors

The lanes found these, and the docs are corrected:

- `docs/toolchain.md` and the `Makefile` gave GCC 2.8.1 as the US
  compiler.
- `docs/matching.md` (round 10) and `docs/HANDOFF.md` gave the record
  copy as an open problem of the C form.
- `docs/forest.md` named an asm file that does not hold `Forest_Run`.
- `docs/battle-systems.md` gave the round-11 counts for `0x800C1594` and
  `0x800BC248`.
- `docs/tournament.md`: step 30 takes the weight-hundredths term of the
  stat spread from row 5 of `gTournamentStatSpread`. The doc gives the
  table 4 rows, so this read is after its end. The doc now says so. Step
  21 has two branches in the C that matches, and the doc said "three
  paths".
- `r11-round.md` and `r11-vh.md` have a correction line at the "fourth
  argument" and at the K&R declarations.

The round-13 draft of `Tournament_Run` had three errors that
`docs/tournament.md` did not have: the refusal line of step 9, a store of
`0x22` to `D_8010D1F8[1]` in step 33, and the row index of step 30.

## Landing

- `config/job/sm.us.yaml`:
  - `[0x10800, c, 800ADF18]`, with `[0x5C0, .rodata, 800ADF18]` and
    `[0x74C, rodata, sm_rodata_74C]` after `sm_rodata_598`.
  - `[0x187C4, c, 800B5EDC]`, with `[0x768, .rodata, 800B5EDC]` for its
    two jump tables (24 and 16 words).
  - `[0x3258C, c, 800CFCA4]` and `[0x3BF68, c, 800D9680]`, text only.
- `config/job/sm.symbol_addrs.us.txt`: `D_8010D3D7` and `D_8010D3DB`.
  `Biobank_Cells` writes these two bytes with their own names.
- `config/job/tm.us.yaml`: `[0x49E0, c, 800A20F8]` and
  `[0x1A8, .rodata, 800A20F8]`. The jump table is `0x4C` bytes, so
  `[0x1F4, pad]` fills the 4 bytes to the next file. Without the pad, the
  image was 4 bytes short and the check failed.
- `config/job/cm.us.yaml`: `[0x800, c, 8009DF18]` and
  `[0x38, .rodata, 8009DF18]` for a table of 6 words. The 4 bytes at
  `0x34` stay in `cm_rodata_34`.
- `config/job/vs.us.yaml`: `[0x1EB30, c, 800BC248]` and
  `[0x23E7C, c, 800C1594]`, text only. The asm segment at `0x14440` held
  four functions, so it is now `[0x14440, c, 800B1B58]` and
  `[0x15074, asm, vs_text_15074]`.
- `Makefile`: the US `CC1` is `gcc-2.8.0`. `tools/setup.sh` pins the
  archive.

## Second pass: one lane for each open function

The owner asked for one try on each of the 30 open functions, to find
which ones close fast. Each lane had its own scratch folder
(`build/match/r14b-<lane>/`), a stop rule of about 40 compiles, and the
instruction to count its draft with the other compilers when a register
pattern did not move. 29 of the 30 matched.

| Lane | Function | Start | End | Note |
|---|---|---|---|---|
| `x1` | Exe `0x8001365C` | 2 | 0 | [`r14-x1.md`](r14-x1.md) |
| `x2` | Exe `Pad_Update` `0x80015388` | 21 | 0 | [`r14-x2.md`](r14-x2.md) |
| `x3` | Exe `Model_PoseAndDraw` `0x80017104` | 367 | 0 | [`r14-x3.md`](r14-x3.md) |
| `x4` | Exe `0x80018218` | 6 | 0 | [`r14-x4.md`](r14-x4.md) |
| `x5` | Exe `0x80019130` | 35 | 0 | [`r14-x5.md`](r14-x5.md) |
| `x6` | Exe `0x800199AC` | 39 | 0 | [`r14-x6.md`](r14-x6.md) |
| `x7` | Exe `Menu_DrawChoiceBox` `0x8001A1E4` | 207 | 0 | [`r14-x7.md`](r14-x7.md) |
| `x8` | Exe `0x8001B06C` | 5 | 0 | [`r14-x8.md`](r14-x8.md) |
| `c1` | `JOB/CM.X` `0x8009F830` | 22 | 0 | [`r14-c1.md`](r14-c1.md) |
| `c2` | `JOB/CM.X` `0x800A03D8` | 199 | 0 | [`r14-c2.md`](r14-c2.md) |
| `c3` | `JOB/CM.X` `0x800A0D18` | 76 | 0 | [`r14-c3.md`](r14-c3.md) |
| `d1` | `JOB/DM.X` `0x800A1624` (load a game) | 384 | 0 | [`r14-d1.md`](r14-d1.md) |
| `d2` | `JOB/DM.X` `0x800A9128` | 22 | 0 with `REORDER_FILES` | [`r14-d2.md`](r14-d2.md) |
| `s1` | `JOB/SM.X` `Dlg_DrawText` `0x800BC434` | 159 | 0 | [`r14-s1.md`](r14-s1.md) |
| `s2` | `JOB/SM.X` `WeaponShop_DrawStock` `0x800C4228` | 79 | 0 | [`r14-s2.md`](r14-s2.md) |
| `s3` | `JOB/SM.X` `JunkShop_DrawItems` `0x800CAC94` | 175 | 0 | [`r14-s3.md`](r14-s3.md) |
| `s4` | `JOB/SM.X` `Breed_Menu` `0x800CCD78` | 7 | 0 | [`r14-s4.md`](r14-s4.md) |
| `s5` | `JOB/SM.X` `0x800D49EC` | 6 | 0 | [`r14-s5.md`](r14-s5.md) |
| `s6` | `JOB/SM.X` `0x800D6158` | 150 | 0 | [`r14-s6.md`](r14-s6.md) |
| `s7` | `JOB/SM.X` `MuscleGame_ResetRound` `0x800D9344` | 8 | 0 | [`r14-s7.md`](r14-s7.md) |
| `v0` | `JOB/VS.X` `0x8009FCE0` (27 effect blocks) | 6,247 | 1,281, not matched | [`r14-v0.md`](r14-v0.md) |
| `v1` | `JOB/VS.X` `0x800B278C` (effect 12) | 177 | 0 | [`r14-v1.md`](r14-v1.md) |
| `v2` | `JOB/VS.X` `0x800B31A0` (effect 13) | 377 | 0 | [`r14-v2.md`](r14-v2.md) |
| `v3` | `JOB/VS.X` `0x800B4364` (effects 18 to 26) | 93 | 0 | [`r14-v3.md`](r14-v3.md) |
| `v4` | `JOB/VS.X` `0x800B7264` (effect 27) | 293 | 0 | [`r14-v4.md`](r14-v4.md) |
| `v5` | `JOB/VS.X` `0x800B98B4` (battle phase 0) | 173 | 0 | [`r14-v5.md`](r14-v5.md) |
| `v6` | `JOB/VS.X` `0x800B9F70` (battle phase 2) | 14 | 0 | [`r14-v6.md`](r14-v6.md) |
| `v7` | `JOB/VS.X` `0x800BAF20` (CPU command pick) | 315 | 0 | [`r14-v7.md`](r14-v7.md) |
| `v8` | `JOB/VS.X` `0x800C0508` (battle camera) | 175 | 0 | [`r14-v8.md`](r14-v8.md) |
| `v9` | `JOB/VS.X` `0x800C3608` (special attack) | 50 | 0 | [`r14-v9.md`](r14-v9.md) |

`make` prints `OK` for the US exe and the seven US overlays with all 29
as C (commit `7638eec`). `tools/progress.py` then gives: exe 146 of 146,
CM 16/16, DM 68/68, O1 5/5, SM 165/165, TM 18/18, VM 19/19 and VS
105/106.

No function needed a compiler other than GCC 2.8.0. Each lane counted
its end draft with 2.8.1 too, and several counted the start draft with
2.7.2, 2.7.2-cdk and 2.6.3. The compiler was the cause in no lane of
this pass. DM `0x800A9128` needed the `REORDER_FILES` settings of its
three neighbors, which are in the `Makefile` since round 4.

The cost of the pass was not totalled. The lanes whose numbers were
recorded took 14 to 22 minutes and 158,000 to 358,000 tokens each. Lane
`v0` took 53 minutes.

### Forms of the second pass

Each row has more detail in the note of its lane.

Callee declarations and types:

- **A wrong callee declaration looks like a register problem.** DM
  `0x800A9128` declared `func_8004A140` as `void`, and it returns `s32`.
  That one change closed the "dead volatile read" of round 4 (`r14-d2.md`).
  CM `0x8009F830` gave one argument to a callee that takes two
  (`r14-c1.md`). VS `0x800B7264` declared `rsin` and `rcos` as `s16`, and
  they return `s32` (`r14-v4.md`).
- **A second array dimension.** `extern s32 D_800C91E8[][3];` closed all
  50 rows of VS `0x800C3608` in one compile (`r14-v9.md`). DM `0x800A1624`
  uses `gCardDir[][15]` (`r14-d1.md`).
- **A struct for a pair of names.** CM `0x8009F830`: `D_800A8480` is a
  record. VS `0x800C0508`: `D_800EDBE0` is a struct of two `SVECTOR`s.
  DM `0x800A1624`: `gCardPort[port].unk20`, not four separate names.

Variables:

- **No pointer variable: index the table at each use.** VS `0x800B31A0`
  (377 to 222), VS `0x800BAF20` (315 to 84), SM `0x800C4228`, VS
  `0x800B4364`. In `0x800B31A0`, `loop.c` then moves `arg0 * 2` out of
  two loops, which gives the retail spill slots and the frame `0xC0`.
- **No local for a shared value.** VS `0x800C0508` writes the mode, the
  index and the model pointer as text at each use (175 to 123).
- **One function-wide variable where retail has one register.** `col` in
  VS `0x800B278C` and `0x800B4364`. In `0x800B278C`, `col` is also the
  argument of a call.
- **A copy of a parameter to a local.** `playerAt = arg3;` in
  `Dlg_DrawText` halves the life in `pri.py`, and the copy takes the
  saved register that a counter had (`r14-s1.md`).
- **The declaration order sets the stack slots of spilled pseudos**
  (`Dlg_DrawText`, 86 to 67).
- **A constant in a variable with a known value.** DM `0x800A1624`:
  `port = 0;` one time, then `gCardPort[port]`. Combine knows the value,
  and the loop keeps an `or` with a zero register, as in retail.
- **Two index variables for two tables**, not one that lives in two
  loops (`WeaponShop_DrawStock`, 63 to 2).

Statements:

- **The statements of a shared tail in each arm.** `Pad_Update` has the
  last two stores in each arm of the `if`, not one time after it
  (`r14-x2.md`). CM `0x800A0D18` and SM `0x800CAC94` have the colour
  stores in each arm or case. Cross-jump merges what retail merges.
- **Stores in field order.** VS `0x800B9F70` (14 to 0, all in case 1), VS
  `0x800C0508`, SM `0x800D6158`, `Menu_DrawChoiceBox`. A lane found the
  order of `0x800B9F70` with a scripted search of 4,212 line orders.
- **`y + (s16)(i * 16 + N)`**, the giv form of the first pass, closed
  rows in CM `0x800A03D8` (199 to 54), CM `0x800A0D18`, SM `0x800C4228`
  and SM `0x800D6158`. `Dlg_DrawText` has the `Forest_Run` form with the
  opposite sum: `arg2 + y`, with `y` from 0 in steps of 16.
- **`*++p`, not `*p++`**, for the archive headers of exe `0x800199AC` and
  `0x8001B06C`. Retail has the pointer step in the delay slot of the loop
  branch, so the step is the first insn of the loop body.
- **A `static inline` helper.** Exe `0x80019130` (`LoadTim`) and
  `Menu_DrawChoiceBox` (the sprite block and the box block). The helper
  has its own locals, so retail's second `&im` is not one shared value.
- **Each store reads the table** (`D_8008A828[0] = D_80051910[1].w;`),
  with no local, in exe `0x8001365C`.
- **`n = total = 0x13;`** at the top of a loop in VS `0x800B31A0`: the
  extra sign extension also moves out of the loop, and that uses the
  threshold of `move_movables`. The JP port replaced the pair with one
  `len = 0x13`, which is 0 on both discs.
- **The colour and uv words through a cast** (`*(u32 *)&p->r0`,
  `*(u16 *)&p->u0`), and `setaddr`/`getaddr` or `addPrim` on a `P_TAG` bit
  field for the tag links, in the four VS effect functions.

### Weight forms of the second pass

Seven functions have a new `REFACTOR(weight)` tag, and two have a new
`REFACTOR(count)` tag. `docs/refactor-targets.md` has a row for each.

| Function | Form |
|---|---|
| Exe `0x80018218` | A second store of the same value. It keeps one arm out of the cross-jump. |
| Exe `0x80019130` | An empty `do { } while (0);` in `LoadTim`, and two names each for the archive base and the entry pointer. |
| Exe `0x800199AC` | `t` holds the archive address, then the entry count. |
| `Breed_Menu` | A dead pointer test. Retail keeps the address load with no use. |
| SM `0x800D49EC` | `sp48 = (u8)(mode >> 8);`, which is always 0. |
| SM `0x800D6158` | `if (j != 0) { j = 0; }`, which leaves no code. |
| VS `0x800B4364` | A dead load of `D_800ED67C[i]`, from round 12. |
| VS `0x800C0508` | `do { x = ...; } while (0);` in the first loop. |

The other 21 matches of the pass have no tagged form.

### Landing of the second pass

- `config/slus_007.34.yaml`: eight `asm` lines became `c` lines.
  `0x80018218` has `[0x954, .rodata, main/80018218]`, and the remaining
  rodata starts again at `[0xB94, rodata, main/80010394]`.
- `config/job/cm.us.yaml`: `[0x2118, c, 8009F830]`,
  `[0x2CC0, c, 800A03D8]` and `[0x3600, c, 800A0D18]`, with
  `[0x68, .rodata, 8009F830]`, `[0x90, .rodata, 800A0D18]` and
  `[0xA8, rodata, cm_rodata_A8]`.
- `config/job/dm.us.yaml`: `[0x3F0C, c, 800A1624]` with
  `[0x338, .rodata, 800A1624]` and `[0x4D0, rodata, dm_rodata_4D0]`.
  `[0xBA10, c, 800A9128]`, then `[0xBA8C, pad]` and
  `[0xBA94, asm, dm_text_BA94]`. Without the pad, splat gave the two zero
  words a function label, and `tools/progress.py` counted 69 functions
  (commit `a3de3b2`).
- `Makefile`: `800A9128.c` is in `REORDER_FILES` on both discs.
- `config/job/sm.us.yaml`: seven `c` lines.
  `[0x255C, .rodata, 800D6158]`, then `[0x2568, rodata, sm_rodata_2568]`.
  `config/job/sm.symbol_addrs.us.txt` has `D_8010AE31` and `D_8010D417`
  for `0x800D49EC`.
- `config/job/vs.us.yaml`: nine `c` lines. `vs_text_15074` held three
  functions and `vs_text_1C19C` held two, and each is its own `c` line
  now. `[0xBF8, .rodata, 800B9F70]`, `[0xC0C, rodata, vs_rodata_C0C]` and
  `[0xD50, .rodata, 800C0508]`.

## JP

Six JP lanes ran in two passes, and a seventh ported VS `0x8009FCE0`
after the fourth pass (see below). All 49 ports use the Cygnus compiler,
the JP default, so the JP block of the `Makefile` changed only in its
`REORDER_FILES` list. `make VERSION=jp` prints `OK` for all eight JP
images, and `make` prints `OK` for all eight US images, after the last
port (commit `c3521bd`).

First JP pass, 14 ports: the nine matches of the first US pass and the
five matches of round 13 ([`r14-jp-sm.md`](r14-jp-sm.md),
[`r14-jp-ov.md`](r14-jp-ov.md), commits `a702e56` and `2722876`).

| US | JP |
|---|---|
| SM `MuscleGame_Init` `0x800D9680` | `0x800D670C` |
| SM `SpecialGame_Init` | `0x800D7EE0` |
| SM `Forest_Run` `0x800B5EDC` | `0x800B3EAC` |
| SM `Biobank_Cells` `0x800CFCA4` | `0x800CD62C` |
| SM `Tournament_Run` `0x800ADF18` | `0x800AC284` |
| VS `0x800C1594` | `0x800BFA04` |
| VS `0x800BC248` | `0x800BA450` |
| VS `0x800B1B58` | `0x800B00DC` |
| TM `0x800A0E18` | `0x8009F1AC` |
| TM `0x800A20F8` | `0x800A0454` |
| VM `0x800A45D0` | `0x800A2AE0` |
| VM `0x800A195C` | `0x8009FE04` |
| CM `0x8009DF18` | `0x8009C37C` |
| DM `0x800A35B4` | `0x800A18CC` |

`Biobank_Cells` and TM `0x800A20F8` match on US only with GCC 2.8.0. Their
JP twins match with Cygnus.

Second JP pass, 34 ports: the 29 matches of the second US pass and five
older open ports. Four lanes worked at the same time: `exe`, `sm`, `vs`
and `cd` (CM and DM, then TM and VM).

| Lane | US | JP | US C at the JP address |
|---|---|---|---|
| `exe` | `0x800199AC` | `0x80019398` | 0 |
| `exe` | `0x8001B06C` | `0x80019220` | 0 |
| `exe` | `0x80019130` | `0x80018538` | 0 |
| `exe` | `0x8001365C` | `0x80013284` | 0 |
| `exe` | `0x80018218` | `0x80017044` | 0 |
| `exe` | `Menu_DrawChoiceBox` `0x8001A1E4` | `0x80019D24` | 24 |
| `exe` | `Pad_Update` `0x80015388` | `0x80014140` | 0 |
| `exe` | `Model_PoseAndDraw` `0x80017104` | `0x80016004` | 0 |
| `cd` | DM `0x800A9128` | `0x800A7288` | 0 with `REORDER_FILES` |
| `cd` | CM `0x800A03D8` | `0x8009E7C8` | 19 |
| `cd` | CM `0x8009F830` | `0x8009DC30` | 87 |
| `cd` | CM `0x800A0D18` | `0x8009F104` | 13 |
| `cd` | DM `0x800A1624` | `0x8009FA54` | 987 |
| `cd` | TM `0x800A35E8` (older) | `0x800A190C` | JP draft at 157 |
| `cd` | VM `0x800A5FB4` (older) | `0x800A4584` | JP draft at 171 |
| `cd` | TM `0x800A5B94` (older) | `0x800A3D88` | JP draft at 12 |
| `sm` | `MuscleGame_ResetRound` `0x800D9344` | `0x800D6394` | 0 |
| `sm` | `Breed_Menu` `0x800CCD78` | `0x800CA590` | 59 |
| `sm` | `0x800D49EC` | `0x800D21EC` | 283 |
| `sm` | `0x800D6158` | `0x800D3840` | 28 |
| `sm` | `WeaponShop_DrawStock` `0x800C4228` | `0x800C1B20` | 220 |
| `sm` | `JunkShop_DrawItems` `0x800CAC94` | `0x800C8524` | 193 |
| `sm` | `Dlg_DrawText` `0x800BC434` | `0x800BA0D4` | 56 |
| `sm` | `Breed_PhraseSelect` `0x800CD6C4` (older) | `0x800CAE80` | JP draft at 3 |
| `sm` | `Training_Run` `0x800B8EF0` (older) | `0x800B6C74` | JP draft at 4 |
| `vs` | `0x800C3608` | `0x800C1B5C` | 0 |
| `vs` | `0x800B9F70` | `0x800B8068` | 0 |
| `vs` | `0x800BAF20` | `0x800B9114` | 7 |
| `vs` | `0x800B98B4` | `0x800B7958` | 59 |
| `vs` | `0x800C0508` | `0x800BE878` | 0 |
| `vs` | `0x800B7264` | `0x800B570C` | 11 |
| `vs` | `0x800B278C` | `0x800B0D10` | 112 |
| `vs` | `0x800B31A0` | `0x800B16C0` | 108 |
| `vs` | `0x800B4364` | `0x800B2838` | 36 |

The notes are [`r14-jp-exe.md`](r14-jp-exe.md),
[`r14-jp-cd.md`](r14-jp-cd.md), [`r14-jp-sm2.md`](r14-jp-sm2.md) and
[`r14-jp-vs.md`](r14-jp-vs.md).

One older port did not close: VS `0x800C276C` (JP `0x800C0BA8`) went from
289 to 33. All code outside the strip loop matches, and the frame is
correct. The rows left are the set-up of one pointer in that loop. The
better draft is `drafts/jp/vs/800C276C.c`.

What the JP passes showed:

- **Most differences are the same few.** JP has no `gPadPaused` test,
  names of fewer glyphs (macros for the lengths), another save layout,
  and no close button in some menus. The four VS effect functions differ
  in one more way: JP advances the age counter of the effect at the
  start, and has no last-frame array.
- **Try a form that is 0 on both discs before a conditional.** A JP
  register swap often closed with a form that US also accepts: the order
  of two reads in `Menu_DrawChoiceBox`, `D_8008D610.unk3C` in place of a
  separate name in VS `0x800BAF20`, a separate `drawn` flag in
  `Dlg_DrawText`, and `len` in VS `0x800B31A0`.
- **One more movable set changes what `loop.c` moves.** In TM
  `0x800A35E8` and VM `0x800A5FB4`, the saved-register swap and the
  hoisted `player * 5` were one problem, open since JP round 4. `loop.c`
  lowers its threshold by 3 for each set that it moves. A local
  `s32 font = 3;` in the row loop keeps the add in the loop, and `player`
  then has the references to get `s4`. US gives 76 with the form, so it
  is under a JP macro.
- **`floor_log2` steps at 32 references.** In TM `0x800A5B94`, `i` needed
  a priority between 2.36 and 2.54. A weight block takes `i` from 29 to
  33 references.
- **A wrong register at one place can come from a variable that is
  missing at another place.** About 120 forms of one statement of
  `Training_Run` had failed in round 12. A search of the retail code for
  the other uses of that register found the answer: the colour of the
  closing line uses the function-wide `col`.
- **When retail computes a value first but adds it second, give the value
  a local of its own** (`Breed_PhraseSelect`, a JP-only `v = i * 64`).
- **A JP name can be a field of a struct that is mapped already.** Look
  for `gSave.unkC4E`, `gBattleSetup.unk6` or `gBattleCtx[8]` before you
  add an exe name.
- **DM `0x800A1624`:** JP draws the panels inside states 10, 12, 14 and
  16. US draws them after the switch. The file has conditionals and no
  separate JP body.
- **A read with no use:** VS `0x800B98B4` has `n = *p` in one file loop
  on both discs. The value is not used. The C has a comment.

Rules for parallel JP lanes:

- **An edit of `config/symbol_addrs.jp.txt` or of the exe config makes
  the next `make` of any lane split the exe again.** That deletes
  `asm/jp/`. An overlay build then stops with a missing `.s` file,
  because the overlay stamps stay. Delete `build/jp/.split-job_<name>`
  and build again. This happened one time in this pass.
- So one lane, `exe`, owned the exe map and did not run `make`. It
  resolved each relocation against the JP retail words with a script:
  657 relocations, none wrong. The full build after all lanes proved it.
- An overlay lane that needs a new exe name reports the line, and the
  orchestrator adds it. Two ports waited for that: CM `0x800A03D8` (one
  name) and VS `0x800B4364` (three names).
- A name must be in one map only. The `exe` lane added 55 names, and
  six of them were names that VS files use.

## Third pass: VS `0x8009FCE0`

Lane `v0` of the second pass did not match the function, but it changed
what is known about it ([`r14-v0.md`](r14-v0.md)):

- **Retail uses a few variables for the whole function.** One variable
  is in the same saved register in many effect blocks. The older note,
  that no saved register crosses blocks, is wrong. This was the main
  gain: 6,247 to 1,281.
- **The frame follows from the register choices.** It is `0x2F8` in the
  draft and `0x310` in retail (`0x318` at the start). The extra bytes
  were spill temps in effects 1, 4, 5, 10 and 14, and slots that did not
  share. So the frame closes only as the blocks close.
- **A fixed-window compare gives a stable count for each block**
  (`blk.py`, described in the note). The whole-function count of a far
  draft is not stable.
- Effect 8 is at 0. Twelve small blocks are at 1 or 2 rows. Effects 1, 4
  and 5 have the same shapes and hold 495 of the 1,086 strict rows.
- About ten of the variable merges have only the count as evidence. The
  note lists them.

The third pass had four lanes, each on a group of blocks and on its own
copy of the draft in `build/match/r14c-<lane>/`. The rows are strict
rows of the fixed-window compare. The total is the whole-function count
on the copy that the lane ended on, so it includes the work of the lanes
that ended before it.

| Lane | Blocks | Rows at start | Rows at end | Total after | Note |
|---|---|---|---|---|---|
| `bd` | Effects 9, 15, 16, 17, 18-26, set-up, end | 45, 43, 30 and small | 0 in 9, 15-17 and 18-26 | 914, frame `0x308` | [`r14-bd.md`](r14-bd.md) |
| `bb` | Effects 10, 14 (and 11-13) | 163, 66 | 0 | 582, frame `0x310` | [`r14-bb.md`](r14-bb.md) |
| `bc` | Effects 2, 3, 6, 7 | 94, 26, 76, 16 | 4, 0, 31, 6 | 528 | [`r14-bc.md`](r14-bc.md) |
| `ba` | Effects 1, 4, 5 | 98, 128, 269 | 0, 0, 15 | 87 | [`r14-ba.md`](r14-ba.md) |

No merge lane was necessary. Each lane that ended took the newest copy
as its base, and the last lane (`ba`) ended on the merged copy.

### Fourth pass

Three lanes worked on the rows left, each on its own copy in
`build/match/r14d-<lane>/`.

| Lane | Job | Result | Note |
|---|---|---|---|
| `cb` | Effects 6 and 7 | 31 and 6 to 0. Total 87 to 25 | [`r14-cb.md`](r14-cb.md) |
| `cc` | Effect 2, and the missing `nop` | 4 to 0. Total 25 to 19. The `nop` is a maspsx error | [`r14-cc.md`](r14-cc.md) |
| `ca` | Effect 5 | 15 to 1. Total 19 to 4, and 0 with the patched maspsx | [`r14-ca.md`](r14-ca.md) |

The function matched after the maspsx patch landed: `make` from clean
objects prints `OK` for all 16 images, and `tools/progress.py` shows
`JOB/VS.X` at 106 of 106 on US. The C has no weight block on US. It has
one count form for US (a read with no use in effect 6), and the two
local tables are read through `extern` names
([`refactor-targets.md`](../../docs/refactor-targets.md)).

### The maspsx patch

ASPSX 2.30 and later keep two instructions between an `mflo` or `mfhi`
and the next `mult` or `div`. maspsx leaves out the `nop` when the
instruction between them is a load that expands to two instructions. Its
pattern for a load also matched `lui reg,%hi(sym)`, which is one
instruction. Effect 5 has this case on both discs.

- Lane `ba` found the cause, and lane `cc` confirmed it in the maspsx
  source and with a scan of retail: no `mult` or `div` comes less than
  two instructions after an `mflo` or `mfhi` in a known function of the
  16 images.
- With the patch, the 542 C files of each disc give the same objects as
  before, with the settings that the `Makefile` gives each file. The 165
  unit tests of maspsx pass.
- Upstream has no fix, in the pinned commit or in the newest one. So the
  pin stays, and `tools/setup.sh` applies
  `tools/patches/maspsx-lui.patch`. The owner approved this on
  2026-12-21. A report to the maspsx project is the owner's decision.
- Each machine must run `make setup` again. `patch` is a new host tool.

### The JP port of `0x8009FCE0`

JP lane `v0` ported the function (JP `0x8009E11C`, 12,011 instructions,
frame `0x2E0`) with the Cygnus compiler: 5,775 to 0
([`r14-jp-v0.md`](r14-jp-v0.md)). The JP code has no pause test, moves
the counter of effect 1 at another place, has another order in the third
loop of effect 2, and has no last-frame array in effect 17. Four macros
select a different shared variable on each disc for a register choice
only, and one `do { } while (0)` in effect 2 is necessary on JP only.
Those are in `refactor-targets.md`.

### The method that worked for a function of this size

1. **One lane on the frame and the structure first.** It found the
   function-wide variables and wrote the fixed-window compare. A lane on
   one block could not have found either.
2. **A stable count for each block.** The whole-function count moves
   when the aligner pairs rows in a new way. The sum of the block counts
   does not.
3. **Lanes on groups of like blocks, each on its own copy.** Effects 1,
   4 and 5 have the same shapes, so one lane had all three.
4. **The orchestrator sent each lead to the other lanes at once.** The
   return types (from `bc`), the slot table (from `bd`) and the shared
   `s16` (from `bb`) each closed rows in blocks of other lanes.
5. **Each lane that ended later took the newest copy as its base.** So
   the last lane ended on one merged file.
6. **A change counts only if no closed block opens again.** The blocks
   share variables, so each lane counted all blocks and the frame after
   each gain.

### Lessons of the third and fourth pass

- **A few variables serve the whole function.** One `s16` can hold values
  that have no relation, in different effects. To find one, look for a
  saved register that holds an `s16` in two effects (`r14-bb.md`).
- **Give the callees their return types.** Three callees were declared
  `void`. With a return type, the call sets `v0` in the RTL, reload puts
  `v0` in its forbidden registers, and the products and quotients that
  reload moves out of `hi`/`lo` can no longer get `v0`. This closed rows
  in seven blocks (`r14-bc.md`).
- **A value in a shared variable that has other sets can go to memory.**
  The frame lacked one slot. In effect 2, a sine is in a function-wide
  variable, so the high word of a product finds no free register and gets
  a stack slot, as in retail (`r14-bc.md`).
- **Two equal sets in different cse blocks add their life and savings.**
  `loop.c` moves a value when threshold x savings x life is at least the
  number of instructions in the loop. One read of an array element was
  too small. A second read after a label with more than one jump to it is
  a second set, and `combine_movables` adds the two. Repeated reads in
  one cse block do not help: cse joins them (`r14-cb.md`).
- **A variable for a shifted product can change a life by 1.** Two
  products had equal references and lives of 15 and 14. A local for the
  shifted product moved the `lui` of the store address in the first
  scheduler pass, the lives became equal, and the lower pseudo number
  went first (`r14-cc.md`).
- **`find_reg` skips a register that a conflicting pseudo prefers.** A
  value could not get `a2` because another value, which is an argument,
  prefers it. A shared variable that also prefers `a2` is not kept out
  (`r14-ca.md`). The last step of this cause is a reading of the compiler
  source, not a trace.
- **`gte_ldv0`, `gte_ldv1`, `gte_ldv2`, not `gte_ldv3`.** Where retail
  has `lui`/`addiu` between the `lwc2` lines, the source loads each
  vector with its own macro. On JP this was the largest gain of the port
  (`r14-bc.md`, `r14-jp-v0.md`).
- **Test again the forms that failed for the frame.** A form that made
  the frame wrong at 796 closed its block at 538, after another block had
  changed (`r14-bc.md`).
- **The count does not prove each choice.** Several forms give the same
  0: which variable holds a value, a local for one product or for four.
  The lane notes list them.

## What the second pass and the JP passes showed about lanes

- **One lane for each open function worked.** 29 of 30 closed in one
  lane-run each, and 12 of them started above 150 differences. The old
  drafts of rounds 3 to 5 were a good base: no lane needed three new
  first drafts, and most lanes did not write the function again.
- **The forms of one match close its siblings.** Lane `c2` closed CM
  `0x800A03D8` (199) in 8 compiles with the forms of CM `0x8009DF18`,
  which matched in the first pass. The orchestrator sent each new form
  to the lanes on sibling functions while they worked.
- **Old diagnoses were wrong again.** `r5-vs-b.md` said that no statement
  order closes VS `0x800B9F70`. Round 4 said that DM `0x800A9128` needs a
  flag that no setting has. Round 12 said that the rows of SM
  `0x800D49EC` at the `sh` stores follow from the `sp48` cause. Each
  lane confirmed the cause from the rows first.
- **`try.py` does not show a wrong symbol or wrong `.rodata`.** Each lane
  resolved the relocations of its object against the retail words. No
  wrong symbol was found, and `make` found none.
- **A scratch folder for each lane stopped the lost files** of the first
  pass. One lane still saved a work copy in `drafts/`, and it went into a
  commit. It is deleted.
- **A stop rule in compiles does not limit a scripted search.** Several
  lanes ran 140 to 1,000 scripted compiles.
- **The orchestrator lands, and one full build proves.** 29 drafts went
  to `src/` in one step, and the first full `make` printed `OK` for all
  eight images.

## State after the round

Measured with `tools/progress.py` after `make` and `make VERSION=jp`,
which print `OK` for all 16 images.

| Image | US | JP |
|---|---|---|
| Exe, game code | 146 of 146 | 140 of 140 |
| `JOB/CM.X` | 16 of 16 | 16 of 16 |
| `JOB/DM.X` | 68 of 68 | 68 of 68 |
| `JOB/O1.X` | 5 of 5 | 5 of 5 |
| `JOB/SM.X` | 165 of 165 | 163 of 164 |
| `JOB/TM.X` | 18 of 18 | 18 of 18 |
| `JOB/VM.X` | 19 of 19 | 19 of 19 |
| `JOB/VS.X` | 106 of 106 | 103 of 104 |

Nothing is open in the US game code. Open on JP: `Save_Run` (JP
`0x800A68EC`, which needs a JP body of its own), and VS `0x800C276C` (JP
`0x800C0BA8`, 33 differences).

## Notes for the next round

- The GCC source on the owner's machine is 2.8.1. Get the 2.8.0 source
  before a lane reads a `combine.c` rule.
- Give each lane a scratch folder of its own, and tell it to delete only
  there and to keep work copies out of `drafts/`.
- Before a segment becomes `c`, count the functions in its asm file, and
  compare the size of the `.rodata` of the object with the gap in the
  config. Look also for padding words after the function: they need a
  `pad` line.
- For parallel JP lanes, give the exe map to one lane, and tell the
  others to report the exe names that they need.
- The SDK question is next for US: 0 of 934 US functions are C.
- For a large function, use the method of the third pass: a frame lane
  first, a fixed-window compare, and group lanes that pass their leads on.
- Put the fixed-window compare in `tools/match/try.py`. It is still a
  scratch script (`blk.py`, described in `r14-v0.md`).

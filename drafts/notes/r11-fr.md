# opus-fr: Forest_Run (US JOB/SM.X 0x800B5EDC, image sm)

Draft: `800B5EDC_opus.c`. Start 105 (fr-1 draft). End 4. Size: ours 2212, retail 2212.
Count command: the one in the brief (`try.py ... --aligned -q --func Forest_Run --image sm`).
Backups of each step are beside the draft (`v105_start.c`, `v102.c`, `v62.c`, `v40.c`, `v33.c`, `v31.c`, `v27.c`, `v4.c`).

## First review

- The first-stage list was partly out of date. Sub-state 6 and the record write
  of sub-state 11 already matched. The 3 missing instructions were not in the
  record write. They were in the cursor block of sub-state 3 (see step 8).
- All branch-target rows (about 20) went away when the size became equal.

## Steps that moved the count

1. 105 -> 102. Sub-state 3 cursor, right key: `if (D >= 2) D = 0; else D++;`.
   Retail falls through to the store of 0 (`bnez` to the `++` store).
2. 102 -> 81 -> 62. The panel loops. Measured in the `.loop` dump (`move_movables`):
   the inner glyph loop has 25 insns, and the start threshold is 29. The
   `D_800DFA00` base (2 movables) and the row multiply `row * 24` (3 movables)
   come first, so T is 14 when the `sll y,16` comes, and 14 x 1 x 1 < 25:
   not moved. Retail moved it. With the row offset computed before the inner
   loop (`c = row * 24`, read as `*(s16 *)((u8 *)D_800DFA00 + c + i * 2)`),
   the loop has 22 insns and 2 movables before the shift: 23 >= 22, moved.
   Then cse2 joins the second loop's hoisted shift with the one of the 0x5A7
   call, as retail. Same for `D_800DDBA8` (`type * 14`) and for sub-state 5.
   Tagged `REFACTOR(weight)`.
3. 62 -> 62. `sp *= 3` (one variable for species and row): the `addu` operand
   order became retail (`addu a1,a1,v0`).
4. 62 -> 51 -> 40. One variable (`c`) for species, row offset, type offset and
   the cursor color. Retail has all of them in `a1`.
5. 40 -> 33. A separate `s16 y2` for sub-state 5. Retail has y in `s5` in
   sub-state 3 and in `s6` in sub-state 5, so they are two pseudos.
6. 33 -> 31. `for (n = 0, y2 = 0x38; ...)`: retail sets y after the counter.
7. 31 -> 27. A local `py = 0x38` set at the top of sub-state 3, used for the
   loop start (`y = py`) and the cursor. It is set once in an earlier block, so
   cse does not fold it. It gets a `REG_EQUIV`, no hard register, and reload
   loads 56 into `t1` at each use (`li t1,56; addu v0,t1,v0`,
   `addiu a3,t1,-124`). This is the docs row of `0x800CC338`. The sum is
   assigned inside the expression, `py + (k = D_8010D1E0 * 16 - 0x78)`, so fold
   does not move the constant (docs row of `0x800C9A44`).
8. 27 -> 4. The sixth argument of the second `func_8001AF50` is the literal
   `0x38`, not `py`. Then `li v0,56` is made, and post-reload cse
   (`reload_cse_regs`) turns it into `move v0,t1`, as retail. With `py` the
   store was `sw t1,20(sp)`. The size is now equal.

## Tried, no gain

- `s32 y` (the fr-1 note): the three `y << 16` givs of the outer loop are
  combined (benefit 6 - 2 > 0) and reduced (count 99 in the loop range).
- `y = n * 16 + 0x38` in the body (s16), and an s32 helper `yy`: the plus has a
  lifetime of 1, so its giv is "not worth while"; worse (93).
- `D_800DFA00[0][c + i]` with `c *= 12`: 90.
- Search of the species/offset variable over sp, c, row, idx, form, arg (30
  pairs): only the shared `c` form above helps.
- `s16 py`; `k = py` as the sixth argument; `py` set next to `y = py` or before
  `x`: no gain.
- A pointer local `wf = gWildDragonForms` set before `y`: fixes the 4 rows of
  the y order, but `loop.c` then moves the `D_800DFA00` low part out of the
  outer loop (T is higher with 2 fewer movables): 7.

## What is left (4 rows, retail index 1302-1307)

Before the sub-state 3 panel loop, retail order is: base of
`gWildDragonForms` (hoisted), `li s5,56` (y), `lui s4; addiu s4,s4` (ids
pointer). Ours sets y first, and loads the ids high part into `v0`. The
`.loop` dump shows the insn order: y copy, moved forms hi/lo, moved ids
hi/lo, giv init. sched1 (`rank_for_schedule`) breaks the tie by luid, so y
stays first. Retail must have y later in luid (a giv start emitted by
`strength_reduce` after the moved insns) or with a higher priority.
Best lead: the `wf` form (step list above) gives the right order; add two
outer-loop movables before the `D_800DFA00` base so T is 14 there again.

## Second lane-run (about 25 minutes): still 4

The draft is not changed (`v4final.c` = `800B5EDC_opus.c`). The variants are
made by the scripts `var.sh`, `var2.sh`, `var3.sh`, `var4.sh`, `var5.sh`, which
start from `v4final.c`.

Measured facts:

- With `wf = gWildDragonForms;` set before `y = py`, the `.sched` dump shows
  the forms high/lo_sum before the y copy in luid order. The ids start is a
  separate copy (`2342 = 1130`, REG_EQUAL symbol), so all three get `s4`
  (`lui s4; addiu s4,s4`), as retail. Rows 1302-1307 then match.
- In that form the outer loop has 3 moves before the `D_800DFA00` low part
  (ids hi, ids lo, DFA00 hi), so T is 20 at the low part. `insn_count` is
  doubled twice ("halved since already moved"), so 20 x 1 x 27 = 540 >= 412,
  and it moves. Then it gets no saved register, and reload loads it again in
  the inner loop (`lui t1; addiu t1,t1`). Count 7. Retail needs T <= 15 there,
  so one or two more movables before it.
- `wf2 = wf;` at the top of the outer body, used for the type read: one more
  move (T 17), still moved (459 >= 416): 9.
- Two copies (`wf3`, `wf2`) of `wf`: cse1 joins them with `wf`, no move: 7.
- `wf2 = wf; g3 = 3;` (g3 as the last argument of a glyph call): the low
  part stays in the loop (T 14), but cse2 then gives the forms base to the
  moved copy `wf2`, so the forms lo_sum is again after the y copy: 4, the same
  rows as before.
- Constant locals only (`g3 = 3`, `h3 = 3`): cse joins them (one move), and
  the constant gets a saved register `s8`: 41.
- `x2 = x;` copies: the allocation of x changes: 30 to 54.
- Other direction, the y copy later in luid: `yy = n * 16 + py; y = yy;` in
  the body (with the 0x5A7 call on `yy` or `y`): the giv is not reduced
  (lifetime 1) or `yy` is joined with `y`: 79 to 89.
- Mixed reads (species through the global, type through `wf`, and the
  reverse): 27 and 24.

Lead for the next try: the `wf` form plus two outer movables that are not
copies of `wf` and that do not take a saved register. A movable copy of an
invariant that cse2 deletes is the docs row of `0x800B4E2C`; the value must
be one that the code already has before the loop and that is not the forms
base (for example a copy of `py` or of the `gForestWildIds` base used in the
loop).

## Symbol check

Every `%hi`/`%lo`/`jal` symbol of Forest_Run in `asm/us/job/sm/sm_text_187C4.s`
is in the C, except aliases at fixed offsets of symbols the C uses:
`D_80084670` (= `gSave + 0x320`, our `addiu s0,s0,800` links to the same
bytes), `D_80092194` (= `D_80092170[1]`), `D_8010D1FC`, `D_8010D204`
(= `D_8010D1F8[1]`, `[3]`), `D_8010D238`, `D_8010D23C` (= `D_8010D230[2]`,
`[3]`), and the two jump tables. The C has no symbol that the asm does not have.

## Landing notes (for a match)

- Text: `[0x187C4, c, 800B5EDC]` replaces `[0x187C4, asm, sm_text_187C4]`; the
  function is the whole segment (0x187C4-0x1AA54, 2212 insns).
- Jump tables: `jtbl_8009DE80` (rodata file offset 0x768, 24 words, 0x60
  bytes) and `jtbl_8009DEE0` (0x7C8, 16 words, 0x40 bytes). Split
  `[0x768, .rodata, 800B5EDC]` before the existing `[0x808, .rodata, 800B8558]`.
- `D_8009DE74` (the string at 0x75C) is shared with `800B88F8.c`; keep it extern.

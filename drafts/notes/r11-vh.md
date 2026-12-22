# opus-vh notes: func_800C1594 (US, JOB/VS.X 0x800C1594, image vs)

- Start: 192 (the vh-2 draft, exact brief command).
- Final: 4 (exact brief command). Retail 990, ours 990. Loose count 4.
- Draft: 800C1594_opus.c (final.c is the same file). No weight block.
  No REFACTOR tag.

## Steps that moved the count

1. 192 -> 192 (rows fixed, length +2): a 4th argument `D_80092170[0].u`
   on the last draw call of each HP bar (`func_80035E30` for player 1,
   `func_80035610` for player 2). The prototypes are now `void f();`.
   This explains the "dead" `lbu a3, 0xE(a0)` of the first stage: it is
   the a3 argument. Rule: a load into a3 just before a jal is an argument.
2. 192 -> 132: the first 0x10 (w and h of the dial sprite) as literals, not
   the C variable `s1`. The C `s1` (also loop counter and HP percent) got
   too low a priority, and the frame saved s8.
3. 132 -> 124: the damage-countdown loop uses `s2` as its counter.
   Retail keeps that counter in s2, a saved register with no call in the
   loop, so it is the same pseudo as the long-lived `s2` variable.
4. 124 -> 52: a `s16 size = 0x10` local for the w/h stores of the dial
   sprite and of the command-slot sprite, and `s3 = 0x10` set after those
   stores. The HImode local is block-local (local-alloc gives it s1
   before global alloc runs), so the sprite base goes to s2 and the
   D_8008D610 base to s4, as in retail. A SImode local is unified with
   `s3` by cse and lets reload_cse turn `li s3,16` into a move.
5. 52 -> 42: in the command-slot sprite, store w and h before y. Retail
   puts the y store in the branch delay slot.
6. 42 -> 38: in the blink block, test `D_8008D610[1] >= 0` directly, then
   `s2 = D_8008D610[1]; s2 = s2 / 30;` (retail: `move s2,a0` after the test).
7. 38 -> 22: perm.py on the first sprite stores: w before h and v
   (order u, x, y, w, h, v).
8. 22 -> 18: in the second 0x10 icon block, a pointer local
   `p = D_800EE5B8` and `p[1].unk0`, `p[1].unk4`. Retail addresses both
   fields as base+0x40 and base+0x44 from a full base register.
9. 18 -> 16: `D_80092170[0].u += 0x20; s4 = D_80092170[0].u;` in place of
   `s4 = (u += 0x20)` (the sb now comes before the andi).
10. 16 -> 4: in the blink sprite, `w = 0x10; h = 0x10;` as literals and
    `s3 = 0x10` after them. This gives the retail `move v1,s3`.

## Tried, no gain or worse

- X (first 0x10) in the C variable `s1` together with the other steps: 184.
- `s32` or `u16` locals for the first 0x10 with `s3 = 0x10` kept before
  the stores: 132 (cse uses s3 for the second pair of stores).
- `s2 = D_8008D610[1] / 30` with no copy: 63.
- Pointer local for D_800EE5B8 in both icon blocks: 45.
- Chained `w = h = s3` or `h = w = s3`: no change. `w = h = 0x10` with
  `s3` after: 6 (stores reversed); `h = w = 0x10`: 4, same as the plain form.
- For the last 4 rows: a `u8` 4th parameter in a prototype, a varargs
  prototype, `(s32)` cast, `->u`, `D_8005AC58 + D_800972FC`, a pointer
  temp for the table entry (before or after the stores), a temp for u
  before the stores (17 to 20), perm.py over the five HP-bar stores with
  one order for both blocks (no gain).

## What is left (4 rows)

- At 0x800C1E78 and 0x800C2098, retail loads the table index
  (`lh a1, D_800972FC`) before the 4th argument (`lbu a3, 0xE(a0)`).
  Ours loads the 4th argument first. All other rows match.
- Best lead: the order comes from sched (rank_for_schedule ties on
  INSN_LUID) or from the order in which expand_call evaluates the
  arguments (calls.c, PUSH_ARGS_REVERSED: last argument first). Find the
  form of the 4th argument whose insn comes after the index load. The
  RTL dumps (dump.py) of the two call sites show the luids.

## Second run (the last 4 rows): count stays 4

Measured with dump.py (.combine, .sched, .greg) at the first call site
(insns 1684 lh, 1699 a0, 1703 a2, 1705 a3, call 1707).

- Combine merges the 4th-argument load into the move to a3. So in sched1
  insn 1705 already sets the hard register a3.
- In the sched1 trace, 1699, 1703 and 1705 (hard argument registers)
  lose each tie to the stores ("greater potential hazard"). They go to
  the top of the block. The lh (1684) is a pseudo. It is launched at
  T-12/T-13, so it lands between the w and h stores.
- Sched2 then lifts the lh up to just below the lbu, not above it. With
  equal rank the tie-break is INSN_LUID (rank_for_schedule), so the
  sched1 order (lbu before lh) stays.
- So the order is a scheduling result, not the argument expansion order.
  Moving where the index or the table pointer is computed (a local before
  or after the stores, 6 positions) did not change it. Those forms gave
  4 (no change) or 22 (worse).
- If the u load is in a named local before any store, it is not combined
  into a3, and sched puts the lbu after everything: 29 to 34 (the opposite
  error). Temps tried: new `s32 t`, and reuse of `s1`, `s2`, `s3` and `size`.
- Earlier tries (u8 4th parameter, varargs prototype, casts, `->u`) did not
  change it either.
- Lead left: retail needs the lh ahead of the a3 set at sched1 time.
  Possible ways are an lh that is itself a hard-register set, or an a3
  set that is not combined but is still placed after the lh. I found no
  C form for either. A weight block on the index load is the next thing
  to try. I did not try it.

## Symbol check

Every %hi/%lo/jal symbol of the retail function (asm/us/job/vs/
vs_text_23E7C.s, lines 12 to 1040) was counted against the relocations
of the compiled draft. All counts match, with one naming difference:
retail names `D_800921B8` (4 relocations) where the draft has
`D_80092170` with addend 0x48 (`D_80092170[2]`, same address). Symbols:
D_8005AC58, D_8005AC80, D_80084342, D_8008D610, D_8008D654, D_80092170,
D_800921B8, D_800972FC, D_8009E4E0, D_800C8DCC, D_800EDB38, D_800EDB3C,
D_800EDB90, D_800EDC00, D_800EE5B8, D_800EE5E4, D_800EE624, D_800EEDF8,
D_800F0518, D_800FBA08, func_8001E1E8, func_800340D0, func_800341A0,
func_80035610, func_80035E30, func_800C250C.

## For a landing (when it reaches 0)

- Text: 0x800C1594 to 0x800C250C (990 instructions), VS file offsets
  0x23E7C to 0x24DF4. The next function, func_800C250C, starts there.
  The asm segment vs_text_23E7C holds only this function.
  The asm has one `jr` (the return) and no jump-table or rodata
  reference, so no rodata split is needed.
- Use `D_800921B8` or keep `D_80092170[2]`: make decides.
- The K&R declarations of func_80035E30 and func_80035610 are needed
  for the 4-argument calls; other files declare them with 3 parameters.
  Correction of round 14: there is no 4th argument. The load comes from
  `u += 0`, and the match has the usual prototypes (`r14-vh.md`).

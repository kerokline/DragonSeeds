# cause-vd notes: func_800BC248 (US JOB/VS.X 0x800BC248, battle phase 5)

Draft: 800BC248_cvd.c. Start 16. End 10 (brief command, --aligned -q).
Ours now has 574 instructions, the same as retail. About 20 compiles.

## Why cse1 does not merge the two loads, and cse2 does

- `-fno-cse-follow-jumps` keeps the merge. So the merge comes from
  skip_blocks: `cse_end_of_basic_block` marks the jump around the
  player-0 KO block as AROUND, and `cse_basic_block` calls
  `invalidate_skipped_block` on that block.
- `invalidate_skipped_block` sees the skipped insns with no
  equivalences. In cse1, the stores of the skipped block still have the
  address in a pseudo (`(mem (reg 516))`, as in the .jump dump). So
  `cse_rtx_addr_varies_p` says "varying", `note_mem_written` sets
  nonscalar, and `invalidate_skipped_set` promotes it to "all". All memory
  entries go, and the second load stays.
- By cse2, cse1 has rewritten those stores to `(mem (lo_sum (reg) sym))`.
  `rtx_varies_p` of a LO_SUM looks only at the symbol, so they are fixed.
  Nothing is invalidated, and cse2 replaces the inner load with the
  first value.

## Step that moved the count

1. 16 -> 10. Load each KO test value into the variable `a` as a statement:
   `a = D_800EEDF8[0].unk0; if (a <= 0) {...}` and
   `a = D_800EEDF8[1].unk0; if (a <= 0) {...}`.
   Rule: the load goes straight into the user pseudo of `a`, so the
   equivalence class of the memory is {mem, a}. The second assignment to
   `a` invalidates `a` on every path, so the class has no register left,
   and the inner test loads again. The 2 missing instructions are back
   (rows 308, 310 now match). Same with `hp` (12), `dmg` (12), `b` (12),
   `s0` (10, but a saved register: not kept).

## Tried, no gain

- A pointer for the player-0 store (`*q = 3` or `q[0][0] = 3`), with q set
  before the loop, before line 138, before the call, or before `hp =`:
  39 to 60. They bring the inner reload, but the store through the
  pointer is also varying on the normal path. So D_800EDC00 is reloaded
  in the player-0 block, and the store becomes `la t3` + `sw 0(t3)`
  (3 instructions; retail has lui + sw %lo).
- Only the first test in a variable (`hp`): 20. First `hp`, second `a`:
  21. Two different variables do not kill the class.

## What is left (10 rows)

1. Hit-loop top (row 161): retail loads D_800EDC00 before D_800C7968[i].
   Same as before; not touched.
2. KO block registers (rows 271-281, 298-300): one variable for both
   tests gives one hard register (a2) for both. Retail has v1 for the
   first test and v0 for the second, so in retail they are two pseudos.
   So the retail kill is not this one variable. Then the quotient and
   the D_800C8DCC value shift (retail a2 and a0; ours a0 and v1).

Best lead: in retail, something kills the class of the first load on
the skip path at cse2, but the first and second test values are
different temps. Each store of the retail player-0 block is a fixed
lui/%lo form, and no store I found stays "varying" at cse2 and still
ends as lui/%lo. Other leads not tested: a second use of the label after
the player-0 block at cse2 (LABEL_NUSES 2 stops the AROUND path), or a
dead assignment to the first-test variable on the path that flow
deletes later.

## Symbol check

No symbol changed. The D_/func_ set of the C body equals the set in the
asm of func_800BC248 (43 symbols, script over vs_text_1EB30.s). The
earlier lane checked each relocated row; my change only moves two
D_800EEDF8 reads into `a`.

## REFACTOR tags

None.

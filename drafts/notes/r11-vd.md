# opus-vd notes: func_800BC248 (US JOB/VS.X 0x800BC248, battle phase 5)

Draft: 800BC248_opus.c. Start 66 (vd-3 draft). End 16 (brief command,
--aligned). Retail 574 instructions, ours 572 (the 2 missing are the
reload of D_800EEDF8[0].unk0 in the KO block). About 60 compiles, plus
perm.py and forms.py runs.

## First review

The vd-3 "what is left" list was partly out of date. The s-register swap
in the hit loop (its first item) was not in the rows any more. The real
open rows were: the entry block, the sprite loop (sllv), the hit-loop top,
the damage/KO block, loop 3 (rand temp), loop 4 (hoisted bases) and the
round-end block.

## Steps that moved the count

1. 66 -> 63. `D_800EDC00 |= D_800C8DCC[i];` before
   `D_800EDB38[i] = dmg / s0;` (was after). Retail loads D_800C8DCC and
   D_800EDC00 before the store of the quotient. Then `|=` and not
   `= C8DCC | EDC00`: same count, but the `or` operand order is retail's.
2. 63 -> 43. Round-end block: the second D_800C8D5C value goes in `b`,
   not in a separate local `max`. Rule: one C variable for many jobs
   (r10). `b` is also the loop-4 command, so the value is global-alloc'd
   and gets a1; and the D_800EDB78 value gets t0, 1 gets t2, hi of
   D_8008D610 gets t1, as retail. `hp` also gave 43.
3. 43 -> 41. Loop 3: the rand index goes in `a` (was `dmg`). Retail keeps
   it in a2.
4. 41 -> 38. Loop 4: `if (D_8008D610[20] == D_800C8DB0[b = D_800EDB68[i][D_800EDB78]] && D_800EDB7C[i] == -1)`.
   The assignment inside the test gives the order of the hoisted bases
   (t0 = D_800EDB68, t1 = D_800C8DB0, t2 = D_8008D610). Other forms
   (separate `b =` line, nested ifs, other variables, no variable) gave
   41 to 87.
5. 38 -> 20. Entry block order (perm.py 102:4, 24 orders): `D_800EDC00 |= 3;`
   first, then `D_800F0518 &= 0x7FFFFFFF;`, then the two D_800C8D5C reads.
   Several orders give 20; this one reads most naturally. It closed all 18
   rows of the prologue (lui of D_800EDB68 before the sw, index in a0).
6. 20 -> 16. Sprite loop: `s0 = 0x94;` after the func_80035E30 call (was
   before). Then sched1 puts `li a2,1` (the third argument) before the .u
   row read, and reload_cse_regs (reload1.c) gives the shift count a2:
   `sllv v0,v1,a2` as retail. Found with forms.py.
7. Removed the unused local `max` (16, no change).

## Tried, no gain

- Explicit pointer for D_800EDB38 in the hit loop: 90. Pointer local for
  D_800EDC00 in the hit loop: 130; only in the KO block: 20 (same code).
- `const` on D_8009E3BC, D_800C7968, D_800C8DDC, D_800C8D94: no change.
  D_800C8DCC const: 21. D_800C8D44 const: 66.
- perm.py of all 720 orders of the sprite field lines: no gain.
- Hit-loop top: `(max = D_800EDC00) & (a = ...)` with `D_800EDC00 = max & ~a`,
  `== 0` form, `a` read first on its own line: 20 or worse (86/87).
- KO block: `< 1`, `> 0` with swapped arms, `D_800EEDF8->unk0`,
  `D_800EDBA8[1][0]` for D_800EDBB0, `D_800EDC00 = D_800EDC00 & ~0x4000`,
  a pointer `f = D_800EEDF8` for the KO tests: all 20 to 29.
- A pointer `q = D_800EDBA8` set before the loop and used for the KO
  stores: 43 to 87 (it brings the reload, but also reloads D_800EDC00).

## What is left (16 rows)

1. Hit-loop top (rows 161-162): retail loads D_800EDC00 before
   D_800C7968[i]; ours after. Same instructions, two loads swapped.
2. KO block (rows 271-281, 308-310, plus branch rows that only move by
   the size): retail reloads D_800EEDF8[0].unk0 for the inner test of the
   player-1 KO. Ours reuses the first load (in a2), so registers at
   271-280 differ too (retail: quotient a2, D_800C8DCC a0, first test v1).
   Measured: with `-fno-rerun-cse-after-loop` (test only) rows 271-312 are
   the retail form. So cse2 (after loop) merges the two loads in ours: it
   follows the jump around the player-0 KO block (skip_blocks,
   `cse_end_of_basic_block` / `invalidate_skipped_block` in cse.c). cse1
   does not merge them. Best lead: in retail a store in the player-0 KO
   block has a varying in-struct address at cse2 time (for example the
   D_800EDBA8 store through the loop-hoisted base register). In the
   skipped-block scan a nonscalar write is promoted to "all"
   (`invalidate_skipped_set`), which drops the load; on the normal path it
   drops only in-struct entries, so D_800EDC00 is still not reloaded, as in
   retail. I did not find a plain C form that does this.

## Symbol check

Every D_/func_ symbol in the C body is in the asm of func_800BC248
(asm/us/job/vs/vs_text_1EB30.s), and every one in the asm is in the C
(43 symbols). A script over the --all output compared all 171 relocated
rows: each %hi, %lo and jal value of retail equals the address of the
symbol in our row. No mismatch. D_800EDBB0 stays a separate extern (the
asm names it).

## REFACTOR tags

None. No weight block.

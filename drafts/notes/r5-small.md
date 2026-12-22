# Round 5 lane small notes

Correction (round 14, 2026-12-21): the open functions of this note matched in round 14. DM `0x800A9128`: the early `v0 = 0` came from a `void` declaration of a callee that returns `s32`, not from a form of the `return` or a flag (`r14-d2.md`). CM `0x800A03D8`: the cause was a missing `(s16)` cast (`r14-c2.md`). CM `0x800A0D18`: the fold of `y - 0x10` is from the second cse, not from `update_equiv_regs` (`r14-c3.md`).

## CM 0x8009F43C
- r4 near miss (2): blez fold missing. Cause: total=0 before the branch is in another basic block, so combine has no LOG_LINK to fold the test (cse leaves `lt total n`; combine folds it when total=0 is in the same block).
- j-form (total=0 inside if, weight i): 6 diffs, i/total s1-s2 swap (total 9/106 .2547 vs i 8/95 .2526).
- z1-form (guard `if (total < n) { do{i=0}while(0); do {...} while (i < n); }`): regs match, 2 diffs = delay slots: total=0 moved by combine to guard compare, blez backward fill takes it; beqz slot nop.
- reload_cse_regs makes the `addu s1,s2,zero` copies (greg shows const 0).
- In every order the test operand pseudo is total (86), never i.
- cse1 often uses i in the entry test (the first set wins), but cse2 always swaps it to total (86), whatever the order or the pseudo numbers. Retail needs i in the test (i set late at the test by combine, total early). Not solved. Stopped here (time box).

## DM 0x800A9128
- REORDER settings: 11. gcc-2.8.1 -mno-split-addresses: 11. Plus -fno-delayed-branch: 8 (epilogue matches). v0=0 early is still the blocker. `ret` local set anywhere: cse folds it, no change.

### MATCHED CM 0x8009F43C (commit c89f4f4)
- Form: sums stores; `do { total = 0; } while (0);` (weight); `for (i = 0; ...)`; after `mod = total % 429 + 3;` a dead `n = i;`.
- Why: cse2 joins i and total (both 0) in one qty; make_regs_eqv makes the reg with the later REGNO_LAST_UID the head, so the test used total. A dead use of i after the last use of total makes i the head; combine then folds i=0 into the test (blez), the set of i moves late (blez slot copy), total=0 stays early (beqz slot via eager fill).
- Rodata: [0x50, .rodata, 8009F43C], [0x64, rodata, cm_rodata_64]. Text: [0x1D24, c], [0x2118, asm, cm_text_2118]. make OK first try.

## CM 0x800A0D18
- Found: local-alloc update_equiv_regs replaces a pseudo set once to a constant and used once (REG_N_REFS 2) by the constant at the use, so `y - 0x10` folds to 80. Retail keeps `addiu t5,0x60; addiu v0,t5,-0x10` (y REG_EQUIV, unallocated, used more than once). Variants of y placement/type: 75-97, no gain.

## CM 0x800A03D8
- y + (yy - 0x70) spelled the other way, or y set earlier: 209-211, no gain. Not continued.

## Not tried this round (time): DM 0x800A1624, 0x800A35B4; TM 0x800A0E18, 0x800A20F8; VM 0x800A195C, 0x800A45D0; CM 0x8009DF18, 0x8009F830. Opcode-signature search (sigs.py, ratio > 0.45) found no twin for any of them among all built objects.

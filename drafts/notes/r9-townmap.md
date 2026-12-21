# Round 9 lane townmap notes

## TownMap_Enter, US `JOB/SM.X` `0x800A15A4`: matched

Start: 2 differences (r5 draft). In case 0, retail puts `li a0,7` above
`lui s4` (the base pointer). Ours had the other order. Now in
`src/job/sm/800A15A4.c`, with the rodata split `[0x1F0, .rodata, 800A15A4]`
(the jump table, 8 words) and `make` prints `OK` for `JOB/SM.X`.

### The rules that decided it (sched.c, measured in the `.sched` log)

1. sched1 schedules from the end of the block. In `schedule_insn`, the
   insn that is scheduled gets `LAUNCH_PRIORITY` first. So when a
   predecessor becomes ready, `adjust_priority` gives a "birthing" insn
   that launch priority (`0x7f000001` in the log). A birthing insn is a
   SET of a register that is live and has `REG_N_SETS == 1`.
2. So a constant set of a pointer that is set once (base) is picked as
   soon as it is ready. It moves down to just above its first use (here,
   after the jal of `func_800187F4` or `func_8001A7B8`). This is what r5
   saw as "base floats to the end of the region".
3. The hard register `a0` has many sets, so `a0 = 7` is never boosted.
   It keeps priority 1, and the lbu/lo/hi chain of the gSave code is
   boosted above it. So `a0 = 7` goes to the top of the block by itself.
4. A loop note (the old weight block around `base = ...`) puts a barrier
   on the next insn (`reg_pending_sets_all`). Every later insn depends on
   it, also `a0 = 7`. So with the barrier, `a0 = 7` can never go above
   the base set. This was the old 2.
5. The fix: give base a second set, so it is not boosted. Then base has
   priority 1 and ties with `a0 = 7`. A tie goes by insn order (luid):
   the later insn is picked first and lands lower. So the first base set
   must come after `func_800187F4(7)` in the source (luid above `a0 = 7`)
   and before `i = 0` (so `i = 0` fills the lbu delay slot).
6. The second set must make no code. `p = (s32 *)base; base = (u8 *)p;`
   does this: cse2 turns the copy into `base = p` with p equal to the
   constant, and post-reload cse (`reload_cse_regs`, reload1.c) deletes
   `move s4,s2` because s4 already holds the constant. reload_cse also
   turns the constant loads `a1 = 0x80160000`, `p = 0x80160000` and the
   zero arguments back into `move a1,s4`, `move s2,s4` and `move aN,s3`.
   So cse1 putting the constant into these copies does no harm.
7. The copy must come after the uses `((s32 *)base)[2] + (s32)base`. If
   p is set before them, cse uses p in those uses, the first base set
   dies and is deleted (16 differences). If the second set comes before
   any use of the first value, the first set is dead (16). If the first
   value has one use only, combine joins it into that use and takes the
   count back to 1 (16).
8. Global allocation then: p 0.172, base 0.137 (5 refs, life 73), i 0.114
   (4 refs): base got s3 and i s4 (13 differences, all register
   numbers). A one-pass loop around `if (i < 3) goto loop;` makes i 5
   refs (0.143), above base and below p. The loop notes there do not
   move any insn. Then 0.

### Tries, with the count

| Form | Count |
|---|---|
| r5 draft: weight block around `base = ...` at the case top | 2 |
| base set after `func_800187F4(7)`, no loop notes | 4 |
| same, empty `do {} while (0)` after `func_8001A7B8(i)` | 2 (order right at the top, base set below the second jal) |
| same, `do { func_8001A7B8(i); } while (0)` | 2 |
| two equal `base = C` sets in a row | 2 (cse deletes one) |
| `base = base;` or `base += 0;` in the loop, `base = (u8 *)p` after the loop | 2 (deleted or dead) |
| second set in a weight block before the first use | 16 (first set dead) |
| second set after the first use only | 16 (combine joins the first set) |
| second `base = C` at the end of the block | 13 (registers only) |
| second `base = C` before `func_8001AC08` or later, p after it | 15 |
| `do { i++; } while (0)` in the loop | 7 (barrier moves the increments) |
| `do { i = 0; } while (0)` | 16 |
| `do { if (i < 3) goto loop; } while (0)`, second set at block end | 13 |
| `p = base; base = C;` after the `func_80016AE0` call, test weight | 0 |
| `p = base; base = (u8 *)p;` after the call, test weight | 0 (kept) |
| same, without the test weight | 13 |
| real `do { } while (i < 3)` loop | 43 |

The empty `do {} while (0)` is not necessary in the final form. The case
1 and case 7 weight blocks are still necessary (5 and 10 without them).

### Weight forms in the match (refactor targets)

- `base = (u8 *)p;` after `p = (s32 *)base;` in case 0: a second set of
  base, count only.
- `do { if (i < 3) goto loop; } while (0);`: one more use of i.
- `do { func_800168F4(...); } while (0);` in cases 1 and 7 (from r5).

### General lesson

When a set of a pseudo that is set once moves down to its use in sched1,
the cause is the launch-priority boost, not the luid tie. Give the pseudo
a second set that a later pass deletes (post-reload cse deletes a load of
a value that the hard register already holds). Then the set keeps
priority 1 and the luid tie places it.

## Breed_Menu, US `JOB/SM.X` `0x800CCD78`: not matched (bounded try)

`try.py --aligned` gives 7 for the draft (the draft line says 4 in sdiff).
Retail keeps a dead `lui v0` / `addiu v1,v0,%lo(D_80092170)` in the
`else if (D_80100CDD)` block and has no loop there. Forms tried for that
block, with the count: `for (i = 0, p = D_80092170; i < 3; i++) p++;` 7;
`p = D_80092170;` before the empty loop 7; `for (p = .., i = 0; ..;
i++, p++) {}` 7; `for (p = D_80092170; p < &D_80092170[3]; p++) {}` 12;
`while (--i >= 0) p++;` 7; `p = &D_80092170[i]` in the loop 7;
`p = D_80092170` in the loop 7. Each one keeps a loop.

Next idea, from the TownMap_Enter rule: a dead set in retail can be a set
that flow saw as live, whose only use a later pass deleted. Look for a use
of `p` that post-reload cse or reload removes (for example a copy into a
register that already holds the same value), instead of a loop form.

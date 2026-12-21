# opus-sv: Save_Run (US JOB/SM.X 0x800A82FC, image sm)

Draft: `800A82FC_osv.c`. Start 146 (sv-1 draft). End 0. Size: ours 2669, retail 2669.
Count command: the one in the brief (`try.py ... --aligned -q --func Save_Run --image sm`).
The plain compare (no `--aligned`) also prints 0.
Backups of each step are beside the draft (`v136.c`, `v100.c`, `v79.c`, `v76.c`,
`v38.c`, `v32.c`, `v28.c`, `v2.c`, `v0_final.c`).

## First review

- The first-stage list was mostly right. One item was missing: state 31 must end
  with `break`. Retail has a jump table entry of its own for state 32
  (0x800A9AF4), and state 31 ends with a jump to the shared tail.
- All branch-target rows went away when the size became equal (step 7).

## Steps that moved the count

1. 146 -> 136. `break;` at the end of case 31. Then state 11's
   `D_8010D180++; break;` is cross-jumped into state 31's increment at
   0x800A9AE8, as retail.
2. 136 -> 100. The draw tail uses `i` for the outer loop counter and for
   `t & 0xFF`, and `n` for the colour value. Retail has the colour in `s3` and
   the pulse in `s4`, with no call in between. So both values must share a
   pseudo with a variable that lives across calls (sv-1: retail i=s4, n=s3).
   This fixed all ten draw loops (the s3/s4 swap).
3. 100 -> 79. One temporary for each use in the tail (`t1`, `t2`, `t3`), not
   the function-wide `t`. Retail has `lw v0; sll v0; andi s4,v0; andi v0,v0`:
   the value and the test share `v0`. That is a local-alloc tie, so the
   temporary must live in one basic block. The global `t` got `a0`, and
   sched2 then moved the `andi s4` into the delay slot.
4. 79 -> 76. `D_800931F8[j].unk6` (retail stores it as `sh t0,6(a3)`, relative
   to the `j` address).
5. 76 -> 38. The `unk6` store before the three colour stores.
6. 38 -> 32. `D_8010D100[1] = 0;` in both branches of state 7. Retail's shared
   block at 0x800A8D90 is `addiu v0,v0,%lo(D_8010D100); sw zero,4(v0)`. That
   is the form of a two-element store (cse shares the base), with the tail
   cross-jumped.
7. 32 -> 28. State 12: `gCardRequest.unk20 = (u8 *)&gSave;` and a separate
   `p = (u8 *)&gSave;` after the `gCardPort` stores. Retail makes
   `addiu v0; move a2,v0`. The size is now equal.
8. 28 -> 2. `cp = gCardPort;` also at the top of the inner name loop body. In
   the `.loop` dump, the inner loop moves this set to its preheader. In the
   outer loop it is a user variable after the inner pre-test (`maybe_never`),
   so it does not move. Its high part is moved "halved since already
   moved". This doubles `insn_count` again, so the `gCardDir` low part is
   "not desirable" in the outer loop and stays in the inner preheader, as
   retail.
9. 2 -> 0. The pre-test of the inner loop needs a pseudo of its own (retail
   `fp`, set before the outer loop). `cpo = gCardPort;` before the outer loop,
   and `cp = cpo;` before the inner loop. cse puts `cpo` in the pre-test, and
   the copy into `cp` is dead. Tagged `REFACTOR(weight)` (steps 8 and 9 are
   count-only forms: every pointer holds `gCardPort`).
10. 0 -> 0. Removed the unused locals `k` and `c`.

## Tried, no gain

- No `cp` at all (guard on `gCardPort`): 172, later 123. The pre-test address
  gets no hard register, and reload loads it into `t1`. Reload picks spill
  registers round-robin (`last_spill_reg` in `allocate_reload_reg`,
  reload1.c), so this one reload rotates `t1..t4` in every later by-value
  `func_80018218(gCardRequest)` copy. This is the "register rotation" that
  sv-1 fixed with `cp`.
- `if (i & 0x80)` in place of `if (t & 0x80)`: same code.
- A user pointer `dir = gCardDir;` in the inner body: 193 (the giv loses the
  `gCardDir` base).
- `cp` set inside the loop condition `(cp = gCardPort)[...]`: 10.
- `cp` set in the outer body before the inner loop: 28 and 129.
- `cp` set at the end of the inner body: 38.
- A dead `cp = gCardPort;` with the guard on `gCardPort`: 123 (cse deletes it
  before loop).
- `gCardRequest.unk20 = p = (u8 *)&gSave;` in state 12: 32.

## Symbol check

Every `%hi`/`%lo`/`jal` symbol of Save_Run in `asm/us/job/sm/sm_text_ABE4.s`
is in the C, except aliases at fixed offsets of symbols the C uses:
`D_8008D804` (= `gCardRequest.unk4`, gCardRequest is 0x8008D800),
`D_8008D828` (= `gCardRequest.unk28`), `D_8010D234` and `D_8010D238`
(= `D_8010D230[1]` and `[2]`), and the jump table `jtbl_8009DA58`. The C has
no symbol that the asm does not have. `memcpy` is only a prototype: both
calls become inline block moves (no `jal`).

## Landing notes

- Text: `[0xABE4, c, 800A82FC]` replaces `[0xABE4, asm, sm_text_ABE4]`. The
  function is the whole segment (0xABE4-0xD598, 2669 insns).
- Jump table: `jtbl_8009DA58`, rodata file offset 0x340, 101 words (0x194
  bytes), to 0x4D4. Split `[0x340, .rodata, 800A82FC]` and
  `[0x4D4, rodata, sm_rodata_4D4]` after `[0x2D0, rodata, sm_rodata_2D0]`.
- The strings at 0x2D0-0x340 (`D_8009D9E8` to `D_8009DA48`) are used only by
  Save_Run, but the draft keeps them extern. Keep them in `sm_rodata_2D0`.
  The draft declares `D_8009D9E8` and `D_8009D9F8` `aligned(4)` (the copies
  use lw/sw).
- `D_8009DBEC` at 0x4D4 belongs to `sm_text_D8A8`.
- No new header macro. The draft has local typedefs (CardPort, CardReq,
  SaveBlk and others). They compile with `sm.h` now.

# opus-bio (round 10 tail): Biobank_Cells, US JOB/SM.X 0x800CFCA4

Start: 50 (ours 1331, retail 1330). Final: 27 (ours 1330 = retail 1330).
With --loose the count is 1, and that row is a register field too
(`addiu v1,sp,168` against `addiu v0,sp,168`). Only v0/v1 differ now.
About 40 compiles and 3 forms runs. The 50 file is kept as v50.c.

## Review of the start

The first run's report was right. All 50 rows were in the exchange case.
Copy 1 (buf = slot 0) and copy 3 (cell = buf) have v0 and v1 swapped. The
v1 destination of copy 3 let the scheduler move `lui v0,gBiobankLastCell`
up, so the tail was not cross-jumped with case 2.

Symbols: every %hi/%lo/jal symbol of the function in
asm/us/job/sm/sm_text_3258C.s is in the draft, with the same name. The
draft also uses D_8010D3D7 and D_8010D3DB. The asm names these
`D_8010D3D6 + 0x1` and `D_8010D3DA + 0x1`: the same addresses. A landing
needs the two symbols (or the +1 form).

## Step that moved the count

1. 50 -> 27. Case 2 ends with `goto clear;`, and the label `clear:` is
   in front of `gBiobankLastCell = 0;` in case 3. The label starts a basic
   block, so sched cannot move the `lui` up into the copy 3 block. The
   tail is now shared as in retail, and the extra instruction is gone.
   Tagged `/* REFACTOR(goto) */`: with the right registers, the plain
   form (a `gBiobankLastCell = 0; break;` in each case) should cross-jump
   by itself.

## Tried, no gain

- Pointer forms for copy 1 (`Rec *p = &gSave.unk320[0]`, `gSave.unk320`
  through a pointer, a `Save *` local): 32, the known false gain (gSave+800
  folds into one %lo, a retail row goes).
- `Rec *d = (Rec *)buf` and a `Save *s = &gSave` local for copy 1: 50.
- Pointer forms for copy 3 (`Rec *p = &gSave.unk320[...]`, byte offsets,
  an `s32 i` index): 103 to 119. The +1 folds into +930.
- A test file with 15 plain struct copies (all compiled with the pinned
  cc1 2.8.1): the alignment temp is v0 in every one. A call before the
  copy, an index, a pointer source or a u8 buffer does not change it.
- The 2.7.2-cdk cc1 gives the retail v1 temp in one test, but the whole
  function is 352 with it. Not the compiler of this file.

## What is left, and the lead

Pass research (gcc-2.8.1 mips.c expand_block_move, local-alloc.c,
global.c, combine.c):

- expand_block_move makes `temp = src | dst; temp &= 3; beq temp`. With
  buf on the stack, combine drops the `or` (nonzero bits of fp+40), so
  temp is `src & 3` in one insn.
- temp lives in one block and dies once, so local-alloc gives it the
  lowest free register, v0 (local-alloc.c line 472, block_alloc). The
  address pseudo (copy 1: the gSave base, which the two +928 adds use;
  copy 3: the cell address) is global and gets v1.
- Retail looks as if temp was allocated by global-alloc. Then the lower
  priority address pseudo, which prefers v0 (global.c set_preference from
  the local high part / index chain in v0), puts v0 in
  regs_someone_prefers of temp, and find_reg pass 0 gives temp v1. That
  gives all of retail's registers in copies 1 and 3.
- In the cdk compiler the temp becomes global because combine puts a
  `(use temp)` with REG_DEAD at the block label (combine.c
  distribute_notes, the "hit a CODE_LABEL" case), so temp dies twice.
  In 2.8.1 the same case is skipped for temp (elim_i2), so temp stays
  local in all my tests.
- The same retail pattern (temp v1) is in TM 0x800A2708 and VS
  0x8009FDC8, both unmatched. VS 0x8009FD28 has temp v0. A form that
  matches one of these will likely fix the others. Best next test: find
  what makes the temp of a 2.8.1 block-move test die twice or live in two
  blocks (for example a REG_DEAD note of an eliminated `or` operand that
  dies there, or a jump threaded through the test).
- A weight block was not tried. temp is local, and local-alloc takes the
  lowest free register whatever the priorities, so a weight block cannot
  move it.

No stubs. Tags: one REFACTOR(goto), line 398 area of the draft.

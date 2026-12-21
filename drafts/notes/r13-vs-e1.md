# Lane e1-a: effect 1 of func_8009FCE0 (US 0x8009FF24-0x800A1960)

State of the other blocks: skeleton (effects 7, 8, 9 written, the rest not).

Counts: loose 307, exact 805 (retail block about 1,679 instructions).
First draft: loose 366, exact 850. About 8 compiles.

## Forms that lowered the count
- `n = (u16)D_800ED67C[i] * 4;` (retail reads it with lhu).
- Branch B: `c = -sz; px = c + 0xFA; if (D_800EDB00[i] == 1) px = c;`
- Branch A: `c = t & 1;` once, used as the index of D_800ED720 (366 area -> 308).
- Branch B: p->x0 and p->y0 into s16 locals, store of D_800EC6F0 after the reads.
- Table value of t[2] into a local before the add.

## Measured shape of the block
- ECF30[i] 2, 3, 4: pass to effect 21, 18, 24 (copy of D_800ED6A0[1][i]);
  when D_800EB878[n][i] is 1, clear D_800ED67C[i] and flag 1, set free 1.
  These three cases draw nothing.
- Other classes: movement of D_800ECF80[i] to a target, timers, two scaled
  models (k < 2), one POLY_GT4, then particles. Class 0: POLY_FT4 array
  D_800ED720. Other classes: 13 POLY_FT4 in D_800ED010.
  This agrees with docs/vs-split.md.

## Rows left
- Whole function: i reloads from 0x1F0, spill slot offsets, registers,
  hoisted addresses (D_800ED720, D_800C5A8C, D_8005509C, D_800EC898).
- Order noise: delay slots and the order of address computations.
- Shape: none known. Small open row: retail loads `lhu` of D_800ED678[i]
  together with the `lh` for the `>= 6` test; our code has a nop there.

## Symbol check
All D_ and func_ names of the retail range are in the block, and no other
ones, except D_800EB910: written as &D_800EB8F8[3] (same address). Callees
match retail by count. Uses were written from the asm; the automatic check
compares sets of names, not each use. New extern types are guesses from the
access widths and strides (POLY_GT4, SinCos, the array row sizes).

## Changes outside the three marker pairs
None. KEEP4 lines are kept.

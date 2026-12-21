# Lane e2-a: VS effect 2 (US 0x800A1960-0x800A30F0)

Draft: `8009FCE0_e2-a.c` (built by `gen.py` from `e2_file.inc`, `e2_locals.inc`, `e2_body.inc`).

## Counts
- `--loose`: 209 rows. Exact: 719 rows. Every statement and branch of the block is written.
- About 8 distinct sources, about 15 `try.py` runs. Loose: 623, 580, 224, 209, then 3 variants with no gain.

## Forms that lowered the count
- Sine and cosine of the second pair in loops 3 and 4: load both into `s32` locals, then store (retail has `lh`, and loads before the stores). 580 -> 224.
- Angle of loop 4 in an `s32` (no sign extension before the add of D_800C4B5C).
- `if (t >= 19)` on the local, not on `D_800ECF78[i]`: the second `lh` of retail appears.
- In loop 4, the radius 800 set inside the loop, and the colour 0x2E808080 set in `x` before the loop.

## Rows that are left
Whole function: spill slot of `i` and other spill offsets; `obj` is in `$s8` here and reloaded from 0x208 in retail;
registers; the rows of `KEEP4` at the start of the window; hoisted table bases materialized at other places.

Shape (real): in the three "flag 1/2/3" branches, retail reads `p->x0` and `p->y0` with `lhu` and then `sll`/`sra`.
Ours has `lh` (two places in the output, 6 rows each). Tried: `u16` field cast, `u16` locals, loads before the divide.
No change.

Order noise: the `lh D_800972FC` before the `addiu` of D_8005AC80; the `srl` of the sine in loop 3; the order of the
four colour stores in the size 1 triangle loop; the stores of the zero and product words in loop 3.

## Symbol check
Every `%lo` symbol and `jal` of the retail range is in the block, with the same use. `D_800EB900` and `D_800EB910` of
retail are `D_800EB8F8[1]` and `D_800EB8F8[3]` in the C. No symbol of the C is missing from retail.
- Flag == 1, 2, 3 use D_800ED7A0[i], D_800ED778[i][1], D_800ED750[i][0] (index D_800EC322).
- Size 2 or 4: D_800ECA48, D_800EC05C, D_800EC998, D_800EC058, D_800ECFF8. Size 1: D_800ECE30, D_800EC060,
  D_800ECA3C, D_800EC05A, D_800ED638.
- Loop 3: D_800C4BBC, D_800EC200, D_800ECB50, D_800C4B7C, D_800C4B9C, D_800ECA18.
- Loop 4: D_800C4B3C, D_800C4B1C, D_800C4B5C, D_800ECA28.
Constants are immediates that the loose count compares; none differs in the rows.

## For the merge
- File-scope names that another block can also declare: D_8008BB00, D_8005509C, D_800ECF30, D_800EC0F8, D_800ECF78,
  and others in the E2 FILE section. Types `E2Gt4` and `E2Pair` are local to this block.
- New locals: e2ang, e2sin, e2cos, e2rad, e2gt, e2s, e2c, e2n. The label `e2_end` is in the body.

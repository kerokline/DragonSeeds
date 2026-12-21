# Lane e6-b: effect 6 of func_8009FCE0 (US VS, 0x800A7468-0x800A7C10)

Draft: 8009FCE0_e6-b.c (markers E6; gen.py makes it from the skeleton).
State of other blocks: the skeleton (effects 7, 8, 9 written).

Counts: loose 106, exact 309 (block of about 490 instructions).
Compiles: 3 sources (loose 118, 126, 106), plus one exact and one -q run.

## Forms that lowered the count
- `b = D_800EC1F8[i]` in an s32 local, not the s16 `t` (with the next two, 118 to 126, mixed).
- `px = p->x0; py = p->y0; D_800EC6F0 = p;` in this order, s16 px/py. The fixed
  store between load and use stops the lh merge: retail has lhu + sll/sra (126 to 106).
- Signed `c = e6f & 0xFF` for the clut tests gives slti as retail.

## Rows left
- Whole function (most): reloads of i (lhu 0x1F0), other/depth/obj slots,
  the hoisted flag address at 0x2D8, hoisted bases in the loop, window start.
  The case 4 / case 6 else paths are cross-jumped in ours, because i is in a
  register (retail has one more lhu i copy; same C).
- Order noise: the mask constant `ori` position, the hi of D_8005AC80.
- Shape: none seen.

## Symbols (checked against the retail range)
Same set of symbols and callee in retail and draft: D_800ED6A0 (flags of
effects 6, 15, 16, 17), D_800EB878 (6, 15, 16, 17), D_800EC1F8, D_800EEE50,
D_8008C8A0, D_800EB8F8, D_800C4C88, D_800EC808, D_800EC322, D_800ED718,
D_800C4CA0, D_800C4DD0, D_800C4D38, D_800EC6F0, D_8005AC80, D_800972FC,
D_800EDAD0, func_80017E1C.
Guesses (types): D_800C4CA0 and D_800C4D38 are u8 [][25]; D_800EC808 is
POLY_FT4 *[][8]; D_800EEE50 is in 0x140-byte records.

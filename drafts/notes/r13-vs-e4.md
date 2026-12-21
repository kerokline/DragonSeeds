# Lane e4-a: effect 4 of func_8009FCE0 (US 0x800A3B50-0x800A5370)

State of the other blocks: skeleton (effects 7, 8, 9 written, the rest not).

Counts: loose 314, exact 737 (retail block about 1,544 instructions).
Compiles: 5 (first 331/737; then 323/752; then 323/752; then 314/737).

## Forms that lowered the count
- Modelled on the effect 1 draft, with every symbol and constant measured again.
- Class 1 colour: `if (sz >= lim) g = 0x2E000000; else {...}` (retail branch order).
- `t = (u16)D_800EDAE4[i]` / `else t = D_800EDAF0[i]` as if/else (323 -> 314).

## Differences from effect 1 (measured)
- Flag row 4. Pass-on rows: size 2 -> 22, 3 -> 19, 4 -> 25. Those three
  cases clear D_800ED67C (effect 1's counter), not D_800ED00C. Retail does so.
- Clamp of the counter to D_800ED648: D_800ED008 = 1 only, no store of 0x10 to D_800EDAF0.
- Two objects: D_800EEE80 / D_800EEFC0, second one is obj++. Spin 0x118.
- No POLY_GT4 and no frame counter after the models.
- Particles: size 0 and size 1 only (`else if == 1`), other sizes draw nothing.
- Size 0: n = count*4, max 0x28; t wraps at 14; sx, sy = table >> 1;
  z offset +0x64 / 0xFA - z; array D_800ED778[buf][t&1][k]; grey colour.
- Size 0 reads `sz` (the s5 register) before any write in this branch,
  in the test `dy && dz && sz < lim`. The draft keeps this.
- Size 1: n = 14, k from 1; D_800C4AE8; tables EC938, EC068, EC9A0 [2][24];
  width t*w*14 (+10), height t*w*7 (+0x14); colour from (lim-sz)*84/lim,
  with green = a, red = a, blue = a + (a >> 2).

## Rows left
- Whole function: reload of i from 0x1F0 and other spill slot offsets,
  registers, hoisted addresses, obj kept in a slot (lw/sw 0x208), tx/ty/tz
  stores, one reload of D_800EDAF0 at the count path.
- Order noise: address computations and delay slots, the colour sum in
  class 1 (sra before the add), the second address of p in class 1.
- Shape: none known. Small open rows: retail has two loads (lh and lhu)
  in some places where ours has a nop.

## Symbol check
The set of D_ and func_ names in the body equals the set in the retail
range. Flag offsets 0x10, 0x4C, 0x58, 0x64 = rows 4, 19, 22, 25. Uses were
written from the asm; the automatic check compares names, not each use.
New extern types are guesses from access widths and strides.

## Changes outside the marker pairs
None. KEEP4 lines are kept. Locals lim, dy, dz, sx, sy, sz, d have the same
declaration text as in e1-a; FILE externs shared with e1-a too.

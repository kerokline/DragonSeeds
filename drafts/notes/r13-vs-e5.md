# Lane e5-a: effect 5 of func_8009FCE0 (US 0x800A5370-0x800A7468)

State of the other blocks: skeleton (effects 7, 8, 9 written, the rest not).

Counts: loose 440, exact 1074 (retail block about 2,110 instructions).
First draft: loose 471. Lowest seen: 437 (before the table rows were loaded
inside both branches). About 10 compiles. Stopped: no gain in 4 compiles.

## Forms that changed the count or the shape
- `if (sz >= lim) g = 0x2E000000; else {...}` gives the retail branch order.
- cos and sin of the 10-point loop read once into x and y (471 -> 437,
  together with the line above).
- Loop k = 10..13: all six table values loaded inside both branches of the
  D_800ECF30 test. The retail loads then agree (count +9, inside the noise).
- `b = lim * zb >> 10; zb = -b;` then the D_800ED4BC test.

## Measured shape of the block
- ECF30[i] 2, 3, 4: pass to effect 23, 20, 26. The pass cases clear
  D_800ED67C[i] (not D_800ED580[i]) and draw nothing.
- Else: movement of D_800EC248[i] to a target, timers, two scaled models
  (k < 2, objects D_800EEEA0 / D_800EEFE0 and the next one), one
  func_80017E1C. No POLY_GT4 (effect 1 has one here).
- Particles: class 0, D_800ED750[][2], n = D_800ED580[i] * 4 up to 0x28,
  frame period 14. Other classes, 10 quads in D_800ED010.
- Then, for all classes: counter D_800ECA38 (0..4), 10 quads with constants
  from the class and k < 5 (angle D_800ED598[i][k]), and 4 quads (k 10..13)
  from the two local tables, 6 s16 for each row. Both sets draw
  D_800ECF98[buffer][frame], frame = (D_800ECA38 + D_800ED480[i][k]) % 5
  (written as a subtract loop, as retail).

## Rows left
- Whole function: i reloads, spill offsets, registers, hoisted addresses
  (D_800ED750, D_800C5A8C, D_8005509C, D_800ECF98, tblA/tblB bases). tx,
  ty, tz stores in the init path (retail keeps no store of tx).
- Order noise: delay slots, address order.
- Shape, small: retail loads lh and lhu of D_800EDAE8[i] together (3 places,
  our code has a nop; the ternary form gave the same count). Same for
  D_800EDAF4[i] in the `>= 6` test (as in effect 1).

## Symbol check
All D_ and func_ names of the retail range are in the block and no others,
except D_800EB910, written as &D_800EB8F8[3] (same address). Callee counts
agree. Uses were written from the asm; the automatic check compares sets of
names, not each use. Extern types are guesses from access widths and
strides (D_800ED750 [][2], D_800ED350 / D_800EC738 / D_800ED4C0 [][24],
D_800ED598 / D_800ED480 [][15], D_800ECF98 [][5]).

## Changes outside the three marker pairs
None. KEEP4 lines are kept. LOCALS adds scalars and one pointer (`s16 *q`).
Names shared with effect 1 (lim, dy, dz, sx, sy, sz, d; VECTOR, SinCos,
externs) have the same declaration text.

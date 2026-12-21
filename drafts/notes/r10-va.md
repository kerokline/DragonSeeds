# opus-va notes: func_800C276C (US JOB/VS.X, arena draw)

Result: 0 differences (aligned and plain), 683 of 683 instructions, frame 272.
Exact brief command: `try.py ... --func func_800C276C --image vs --aligned -q` prints 0.
Start: va-1 draft, 369 aligned, 182 loose. About 45 compiles.

## Main finding

Retail reuses a few C variables for many jobs. GCC 2.8 does not split live
ranges, so one variable is one pseudo. The register of each pseudo comes from
the sum of its uses:
- `j` (t0): both rounding temps of the prologue, the grid inner counter, the
  quad row counter, `(v >> 17) & 0x1FF` of each strip, the case-2 depth value
  and its clamp, and the counter of the last FT4 loop. With all of these uses
  the pseudo has enough refs for caller-save (`CALLER_SAVE_PROFITABLE`:
  refs > 4 * calls crossed, regs.h). Without them it is spilled.
- `i` (fp): D_800FBA10[3], the grid outer counter, the quad column, the x of
  the last FT4 loop.
- `x` (s2): D_800FBA10[5], the grid x, the corner y copy in the quad loop,
  `-0x78 - h` of the first strip, and the clamped `j + 0x18` of the last loop.
- `c` (spill slot 0xC0): the grid z and the checkerboard parity.
- the strip x offset and the FT4 pointer of the last loop: one pseudo (s4).
  This needs the union (see REFACTOR below).

## Steps that moved the count (aligned / loose)

1. 369/182 -> 351: `p = D_800F06B8[idx]; p++;` at the end of a pass. The
   separate `addiu 0x34` adds refs to p (18 -> 22, pri.py), so caller-save
   becomes profitable and p goes to t2 as in retail.
2. -> 318: one variable `j` for the prologue temp, the grid counter and the row
   counter.
3. -> 322: `j` also for the strip and case-2 values and the tail counter; tail
   x into `i` (330 before the `i` change).
4. -> 343/170: `c` also holds the grid z (retail spills both to 0xC0);
   `c` declared before `k` (spill slots follow pseudo order: C0 c, C4 k).
5. -> 303: the quad corner y copy goes through `x`.
6. -> 153/125: the tail `s = j + 0x18` is `x`. Now x crosses calls and gets s2.
7. -> 147: `x = -0x78 - h;` before the first strip call.
8. -> 139: first D_8008D610[14] store before `if (x < 0)` (bgez delay slot);
   grid x reset written at the end of the outer loop body.
9. -> 99/65: corner copy as `x = c.vy; p->x0 = c.vx; p->y0 = x;` (retail loads
   y, then x).
10. -> 94/62: second quotient into `j`; D_8008D610[14] store before the
    D_800F0520 stores.
11. -> 87/55: `p += 2, i += 2` (p first). -> 84/53: `x += 0x258` in the for
    increment of the grid loop.
12. -> 75/49: the strip accumulators as `D_8008D610[11] += s * 0x3000;` and
    `D_8008D610[13] += s * 0x2800;` (no local). -> 73/47: `D_8008D610[10] =
    D_8008D610[5];` before the `+=`.
13. -> 66/40: `switch (D_800FB9E0) { case 1: ... break; case 2: ... }`. CSE
    puts the spilled `c` (known 1) in the case-1 compare, as in retail.
14. -> 60/34: `coord.t[1] = 0x104` after the `t[0]` statement.
15. -> 47/29: `q = D_800EE290[idx]; q += 4;` (separate `addiu 0xA0`).
16. -> 35/27: D_800C9198 as `u8 [][4]` read with `[j][0]` (retail steps it as a
    loop giv, set after the hoisted constants).
17. -> 16/10: u before v in each FT4 vertex (perm.py --move pointed at it).
18. -> 12/5: `q++, j++` in the for increment.
19. -> 2/2: union for the strip offset and the FT4 pointer.
20. -> 0: `v = (w & 0xFFFF) + (j << 16);` in a new variable (the andi then has
    no anti-dependence on the first store, and sched places it as retail).

## Tried, no gain

- `j` for the strip values without the tail x in `i`: 330 (worse than 318).
- Order of the D10/D11 stores with a local `v`: no change.
- Five prologue forms for the low-half mask (`w &= 0xFFFF` in other places,
  `(u16)w`, `|`, operand swap): 2 to 4.
- perm.py over the prologue stores (720 orders): no better than 2.
- perm.py --move found one 1-row form, but it masks w after the use: a
  false gain, not kept.

## REFACTOR(weight)

- `union { s32 n; POLY_FT4 *q; } y;` (draft line 126). Retail keeps the strip
  x offset (arg 7 of func_800C4318) and the FT4 pointer of the last loop in one
  pseudo (s4). Two plain locals give 10 (plain.c in this folder): the offset
  goes to t1 and the D_800972FC base moves from s6 to s4. Only a shared
  pseudo gives s4 here. The original was likely one variable with casts.

## Symbol check

All 94 %hi/%lo/jal relocations of the compiled function, in order, match
the symbols of the retail asm (asm/us/job/vs/vs_text_25054.s). All addends
are 0. Symbols: D_8008A7B0, D_8008A7D8, D_8008D610, D_8008D62C, D_80092028,
D_800972FC, D_8009E670 (as .rodata, the CVECTOR initializer), D_800C9198,
D_800EDC00, D_800EE100, D_800EE290, D_800EE640, D_800EE660, D_800EF0F8,
D_800F0518, D_800F0520, D_800F06B8, D_800FB9E0, D_800FBA00, D_800FBA10,
func_8001B25C, func_800340D0, func_800341A0, func_80034744, func_80035440,
func_80036790, func_8003682C, func_800388A0, func_80038B70, func_800C4318.
D_8008A7D8 is D_8008A7B0 + 0x28 (element 2, stride 20); retail names both.

CVECTOR initializer: the word at D_8009E670 (VS rodata, file offset 0xF58)
is 0x00808080 (read with common.Image('us','vs').words), so bytes
0x80, 0x80, 0x80, 0x00. The first-stage guess was right.

## For a landing

- Text: VS offset 0x25054 to 0x25B00 (0x800C276C to 0x800C3218). The asm
  segment `[0x25054, asm, vs_text_25054]` holds only this function; it
  becomes `[0x25054, c, 800C276C]`.
- Rodata: the 4-byte initializer at offset 0xF58 (D_8009E670), inside
  vs_rodata_DC8. Split it like 800C1184: `[0xF58, .rodata, 800C276C]`, then
  `[0xF5C, rodata, ...]` for the rest.
- No jump table (the switch is two compares).
- New macro for include/gte.h: store IR0, `swc2 $8, 0(r0)`. The draft calls
  it `gte_stdp` (the PsyQ name, from memory, not checked).
- Types are local to the draft (MATRIX, SVECTOR, CVECTOR, GsCOORDINATE2,
  POLY_GT4, POLY_FT4); a landing should use the shared headers if they exist.
- Only make proves the match.

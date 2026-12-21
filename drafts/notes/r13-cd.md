# cd-2: func_8009DF18 (US JOB/CM.X)

- Count: 31 (try.py --aligned -q). Ours 1073 instructions, retail 1078.
- Compiles: about 38 (approximate, hand count).
- Draft: 8009DF18_cd-2.c. It has every state and every branch.
- No weight blocks. The frame matches (0x70). Saved registers match.

## Forms that lowered the count

| Change | Count |
|---|---|
| First draft | 473 |
| `x + (k = i * 8 + N)`, D_800A8028 as a 1-D array `[p * 4 + n]`, `type` local before the 4-glyph loop | 473 to 329 |
| A variable `m` (`m += 16` in the body) for the y offset of the name loop and tile loop. Without it, y gets a saved register and the frame is 8 bytes short. | frame correct |
| One `id` variable for the two blink/pulse values (not a new local `c`). The new local took t0, so reload used t1 everywhere. | 215 to 38 |
| `y + (s16)(choice * 16 - 0x70)` | 2 rows |
| `for (j = 0, m = 0x50; ...)` | 34 to 32 |
| `i * 8 + 0x10 + p * 0xA0` in the last loop (not through a local: `ori`) | 32 to 31 |

## Forms that made it worse, or did nothing

- Plain `y + (j * 16 + N)` in all four row loops: y gets a saved register.
- `if (i == sel) f(1, ...); else f(0, ...);` in the flags & 8 loop: the
  branch shape is retail's, but the D_800A815C giv then outranks `i` and
  s2/s3 swap (309).
- `c = 0; if (...) c = 1;`, an `s16` flag, a static inline helper, a
  ternary: all give xor/sltiu.
- One `m` for B and a new local for C: `n` and `m` swap s6/s7.
- A separate counter `m3` for the flags & 4 row loop: the start value is 32
  as in retail, but the inner giv of D_800A8038 is not reduced (44).

## What is left

1. flags & 8 loop: the first argument of func_800A09E0 (about 8 rows).
   Probably the source has two calls (guess). The lead is one more
   reference to `i`, or a longer life for the table giv (pri.py: i 1.88,
   giv 1.93).
2. flags & 4 row loop: our start value is y + 0x20 = 112 and y is not
   added in the outer body. Retail keeps 0x20 and adds y in the body (about
   5 rows).
3. One `li s1,96` is one row early.
4. The other rows are branch offsets.

## Odd forms for the next lane to check

- `m` is reused for two loops and `m4` is a third variable. Retail has four
  registers for these offsets (s6, s4, s5, s1), so these are probably
  givs in the source, not variables (guess).
- `j = 0x50;` passes the y of the 15-glyph row, so that `lui 0x50` is
  hoisted.

## Symbol check

Every %hi, %lo and jal symbol of the function was compared with the draft.
Three names are not in the draft:

- D_80092194 is `D_80092170[1]`.
- D_80092248 is `D_80092170[6]`.
- jtbl_8009D750 is the compiler's table of the sub-state switch.

The draft has no symbol that the asm does not have.

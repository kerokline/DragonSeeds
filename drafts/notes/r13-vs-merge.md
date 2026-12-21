# Round 13 merge of func_8009FCE0 (US VS.X)

File: 8009FCE0_merge.c (made by merge.py from the skeleton and the eleven lanes).

## Whole function
- try.py --aligned: 6260 differences (--aligned --loose: 2660). Ours 12501 instructions, retail 12386.
- Frame: ours 0x318, retail 0x310 (8 bytes too large).
- KEEP4: removed. With the four lines: 9697, 12679 instructions, frame 0x340. `python merge.py keep` makes that variant.

## Block counts
"Tool" is try.py --block. "Edit" is the loose edit distance (optimal alignment) with our window
taken from the whole-function alignment (fixed.py).

| E | Lane loose | Tool loose | Tool exact | Edit lane | Edit merged |
|---|---|---|---|---|---|
| 1 | 307 | 248 | 750 | 273 | 219 |
| 2 | 209 | 209 | 674 | 175 | 176 |
| 3 | 92 | 57 | 206 | 87 | 48 |
| 4 | 314 | 623 | 1695 | 311 | 214 |
| 5 | 440 | 1929 | 2535 | 382 | 280 |
| 6 | 106 | 153 | 297 | 97 | 96 |
| 7 | 66 (skeleton) | 78 | 165 | - | 56 |
| 8 | 60 (skeleton) | 63 | 153 | - | 46 |
| 9 | 50 (skeleton) | 40 | 123 | - | 34 |
| 10 | 355 (lane script) | 913 | 728 | 242 | 221 |
| 14 | 132 | 102 | 269 | 123 | 95 |
| 15 | 70 | 87 | 237 | 57 | 66 |
| 16 | 99 | 87 | 239 | 84 | 73 |
| 17 | 76 | 73 | 252 | 61 | 57 |

Large rises in the tool column (no block has a real rise; no other choice was tried):
- E4, E5: the tool picks a wrong window. Fixed window, same difflib loose: 242 and 351.
- E6: the edit distance does not move (97 to 96). Window or alignment effect.
- E10: the two ribbon loops are almost equal, and difflib pairs one with the other.
  Lane script on the merged file: loose 906, exact 721 (lane 695). Edit distance 242 to 221.

## Type and name decisions
- D_8005509C: SinCos {s, c} (effects 1, 4, 5) instead of E2Pair {x, y} (effect 2). E2 body: .x -> .s,
  .y -> .c. E2Pair removed. Same layout; E2 count stays 209.
- The `s32 d` of effects 15-17 is now `e15d` (effects 1, 4, 5 have `s16 d`).
- Equal duplicates kept once: VECTOR, SinCos, E15Model, matrix prototypes (parameter names differ
  only), shared externs, locals lim dy dz sx sy sz d mdl buf.
- No other conflicting declaration in the chosen lanes (checked by script, decls.py). Labels are unique.
- Effect 14: `SVECTOR ring[17]` -> `DVECTOR ring[34]`; frame comment for 0x0B8 and 0x140 corrected.

## Not done
- No block tuning. No symbol check again (try.py masks symbols; the lane checks stand).
- D_800ED770 (effect 8, s16) and D_800ED772 (effect 2, s16) stay two symbols.

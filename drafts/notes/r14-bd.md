# Lane bd: VS 0x8009FCE0, effects 9, 15 to 26, Setup and End (US)

Copy: `build/match/r14c-bd/work.c`. Whole function (`try.py --aligned -q`,
GCC 2.8.0): **1281 to 914** (936 with GCC 2.8.1). Frame: **`0x2F8` to `0x308`**; retail has
`0x310`. No weight block. The function is not matched.

| Block | Start (loose / strict) | End (loose / strict) | Rows that are left |
|---|---|---|---|
| 9 | 4 / 4 | **0 / 0** | |
| 15 | 10 / 45 | **0 / 0** | |
| 16 | 16 / 43 | **0 / 0** | |
| 17 | 12 / 30 | **0 / 0** | |
| 18 to 26 | 1 / 2 | **0 / 0** | |
| 11 to 13 | 1 / 2 | 1 / 2 | One reload register: `t9` in retail, `s6` in ours |
| Setup | 13 / 13 | 11 / 11 | Frame size only |
| End | 11 / 11 | 11 / 11 | Frame size only |

Reload takes its registers in rotation. The row of effects 11 to 13 is the
first reload after effect 10. So it probably closes with effect 10. This is
not proved. The rows of effects 18 to 26 closed in this way, when effect 17
closed its registers.

## Forms that closed rows in my blocks

1. **Colour (15, 16, 17):**
   `*(u32 *)&p->r0 = 0x2E000000 | (w << 16) | (w << 8) | w;` with `w` as an
   `s16`. No copy in `C`. This is the form of the matched effects 11 to 13.
2. **Effect 15:** the brightness is a local `s16 w_15a`, and not `T`. The
   retail `beqz` and `j` pair of the fade test then comes from a plain
   `if`/`else`. This closed the block (51 strict rows to 0).
3. **Effect 16:** the depth is a local `s32 g_16a`, and not `A`. The end
   value is read into `s16 e_16a` before the fade test, as in effect 15.
   The angle stores are in the order `vx`, `vy`, `vz`.
4. **Effect 17:** no pointer `e_17a`. The part index is in `s16 sl_17a`, and
   each use is `D_800C6BFC[sl_17a].x`. The loop pass then moves the address
   of `D_8005AC80` out of the loop. The buffer index is a local
   `s16 buf_17a`, and not `N2`. The last 3 rows (`v0` for the high word of
   the product) closed with the lead from lane bc.
5. **Setup:** `SZ = 0;` in place of `n_Xa = 0;`. Retail sets `s5` to 0 there,
   and effect 4 can read `SZ` before its first set. `n_Xa` does not exist.

## Changes outside my blocks

The merge lane needs these. The effect on the total is for the step alone,
in the order of the work.

| Change | Total | Effect |
|---|---|---|
| Setup: `SZ = 0;`, and no `n_Xa` | 1177 to 1175 | Setup |
| From lane bc: a return type for `func_80034460`, `func_80034DD0` and `func_80049D40` | 1175 to 1100 | 1, 2, 3, 4, 5, 10, 17 |
| `w_3a` (effect 3) and `r_10c` (effect 10) are declared at the top of the function, after `N2` | 1100 to 1081 | Slots `0x2D0` and `0x2C0`. Both are necessary: one alone gives 1103 |
| Effect 14, first arm: `sc_14a = ...` before `D_800ED028.vy = ...` | 1081 to 1020 | The extra temp goes away. Closes 9 and 16. Effect 14 strict 66 to 47 |
| `C` is `s16`, not `s32` (the scale 6 of effect 4) | 1020 to 972 | Effect 4 nospill 116 to 71 |
| Effect 5: the scale 6 is also in `C`, and no `sc_5a` | 972 to 914 | Effect 5 nospill 255 to 206 |

- The colour form in effects 15 to 17 removes all uses of `C` there. Before
  `C` was `s16`, this put effect 4 up by 9 rows.
- `buf_17a` takes one use from `N2`. This puts effects 1, 4 and 5 up by 3
  rows each. With `N2`, effect 17 has 11 rows and effects 18 to 26 have 2.
  So `N2` needs another use or another form in effects 1, 4 and 5.
- Effect 1: the scale 6 in `C`, or as an `s16`, makes the count worse now.

## The frame: each slot above the locals

How the compiler gives the slots (`reload1.c`, `alter_reg`):

- First, each value that global-alloc did not place gets its own slot, in the
  order of its number. The number is the order of the declaration. Values
  that the loop pass makes come last.
- Then reload takes a hard register away from a value. Such values share one
  slot for each hard register. In one register, the value with the lowest
  number makes the slot. An `s16` makes a small slot, and a later `s32` cannot
  use it, so that register gets a second slot.
- So an `s16` that has a slot of its own before an `s32` slot has a low
  number. It is declared at the top of the function. This is the evidence for
  `w_3a` and `r_10c`.

"r" and "w" are the numbers of loads and stores.

| Slot | Retail | Ours at the end | State |
|---|---|---|---|
| `0x1F0` to `0x268` | Variables at the top of the function | Same. `0x1F0` has 1 more load in effect 6 | OK |
| `0x270`, `0x274`, `0x278` | Effect 1 | Same | OK |
| `0x27C`, `0x280` | Effect 4 | Same | OK |
| `0x284`, `0x288` | Effect 5 | Same | OK |
| `0x290` | 14: `e14idx_14a` | Same | OK |
| `0x298` | 14: `k_14a` | Same | OK |
| `0x2A0`, `0x2A4` | 14: `0x28 - n`, and that value `<< 7` | Same | OK |
| `0x2A8` | 16: `buf_16a` | Same. At the start, `n << 12` of effect 14 was here | Closed |
| `0x2B0` | 14: address of `D_800C9650` | Same | Closed |
| `0x2B4` | 9 | 9, and 10 (1r 1w) | Extra temp in 10 |
| `0x2B8` | 1 (1r 1w), 2, 3, 10 | 2, 3, 10 | Temp of 1 is missing: the loop limit |
| `0x2C0` | 10: `r_10c` | Same | Closed |
| `0x2C8` | 1 (2r 1w), 4, 5, 10, 14 | 1 (1r 1w), 4, 5, 10, 14 | Effect 1: the loop limit is here, and in retail a table offset |
| `0x2D0` | 3: `w_3a` | Same | Closed |
| `0x2D8` | 1 (5r 3w), 4 (5r 3w), 5 (2r 1w), 6, 9, 10 (6r 3w), 14 | 1 (6r 3w), 2 (1r 1w), 4 (5r 3w), 5 (4r 3w), 6, 9, 10 (5r 3w), 14 | Effect 2: extra temp. Effect 5: 2 extra stores, 2 extra loads. Effect 10: 1 load is missing |
| `0x2DC` | 2: two stores of `hi` (0r 2w) | 3: one store of `lo` | **The slot of effect 2 is missing** |
| `0x2E0` | 3: one store of `lo` (0r 1w) | None | It moves here when `0x2DC` exists |

- **One slot is missing: `0x2DC`.** In effect 2, retail stores the high word
  of two divisions by a constant and never loads it. These rows are near
  retail instructions 2858 and 2886. When effect 2 has this store, the last
  slot goes to `0x2E0`, and the frame should then be `0x310`. This is a
  prediction. Setup and End do close with a frame of `0x310`: that was
  measured on trial versions that had this size for another reason.
- The table was measured on the final `work.c` (914).

### Why effect 14 had one temp too many

`loop.c` moves a value with a short life when its input also moves, and when
this is the last use of that input. In the draft, `n << 12` was the last use of
the sign extension of `n`. So it moved out of the loop and got a slot. With the
`vy` store after it, it is not the last use, and it stays in the loop, as in
retail. The dump of the loop pass shows the "forces" line. Four orders of the
three statements give the same count of 1020. The code does not decide
between them.

## Symbol check

A script compared each relocation of effects 9, 15, 16, 17, 18 to 26 and End
with the retail word at the same place: 269 relocations, 55 symbols, 0 wrong.
In effects 9 and 15 to 26, all other words are equal too. In End, only the 11
frame rows differ. Setup and effects 11 to 13 were not in this check.

## Wrong in earlier notes

- `r14-v0.md`: `T` is not the brightness of effect 15, `A` is not the depth
  of effect 16, and `N2` is not the buffer index of effect 17.
- `r14-v0.md`: `C` is not a copy of the colour in effects 15 to 17. It is the
  `s16` scale of effects 4 and 5.
- `r14-v0.md`: "effect 9 has offsets only" is correct. The cause was the temp
  of effect 14.
- `r13-vs-e15.md`: the fade test needs no `do { } while (0)`.
- `r13-vs-e17.md`: the pointer `e` lowered the count then, but it is wrong.

## Next

1. Effect 2: the two stores to `0x2DC`. This is the last slot of the frame.
2. Effect 1: the table offset that retail keeps in `0x2C8`.
3. Effect 10: the extra temp in `0x2B4`, then the row of effects 11 to 13.

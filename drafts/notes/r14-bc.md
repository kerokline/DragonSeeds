# Lane bc: VS 0x8009FCE0, effects 2, 3, 6 and 7 (US)

Copy: `build/match/r14c-bc/work.c`. The function is not matched. Effect 3 is
equal to retail, with registers and spill slots. No weight block.

| Rows (loose / strict) | Start | End |
|---|---|---|
| Effect 2 | 33 / 94 | **0 / 4** |
| Effect 3 | 11 / 26 | **0 / 0** |
| Effect 6 | 31 / 76 | **20 / 31** |
| Effect 7 | 3 / 16 | **3 / 6** |
| Whole function (`try.py --aligned -q`, GCC 2.8.0) | 1281 | **528** |
| Frame | `0x2F8` | `0x310` (as retail) |

The end total includes the work of lanes bd and bb. This copy is lane bb's copy
(582) with the last changes of this lane (582 to 528). The insn counts of
effects 2, 3, 6 and 7 are equal to retail (1508, 664, 490, 272).

Other effects on this copy: 1 is 44/87, 4 is 32/69, 5 is 54/208. Setup, effects
8 to 26 and the end are 0/0.

## Forms that closed rows

1. **A return type for three callees** (1281 to 1207):
   `MATRIX *func_80034460(...)`, `MATRIX *func_80034DD0(...)` and
   `void *func_80049D40(...)`. The draft had `void`.
   - A call with a return type sets hard register `v0` in the RTL, also when
     the source ignores the value. `reload1.c` puts each explicit register in
     `bad_spill_regs`, and copies this set to `forbidden_regs`.
   - When reload spills `hi` and `lo`, `retry_global_alloc` then cannot give
     `v0` to a product or a quotient. Retail never has `v0` there.
   - One callee with a return type is sufficient. This proves only that some
     callee has one. It does not prove which one.
2. **Function-wide `s16` variables.** This is the main cause in these blocks. A
   shared variable has other references, another life and more conflicts, so
   `global.c` gives it another register.

   | Variable | Uses in these blocks | Retail register |
   |---|---|---|
   | `W` | First width of effect 2, width of effect 6 | `t0` |
   | `PX` | Radius in loop 3 of effect 2, `y` and frame value of effect 6 | `a2` |
   | `Q` | Cosine in loop 3 of effect 2, `& 7` index of effect 3, `z` of effect 6 | `t2` |
   | `KS` | Sine in loop 3 of effect 2, factor 800 in its last loop, last loop counter of effect 10 | `s1` |
   | `Z` | `vz` value 300 in the last loop of effect 2 | `t6` |
   | `SZ` | Frame index of effect 6 | `s5` |
   | `B` | Green part of effect 7 | `a0` in effect 2 |

   Lane bb found `KS`. The sine of effect 2 also made slot `0x2DC` and the
   frame of `0x310`. First it was in `LIM`. `KS` is better.
   The factor 800 gives the same count in `KS`, `W`, `Q`, `PX`, `N`, `LM2` or
   `LIM`. `KS` is a choice, because retail has it in `s1`. The value 300 also
   gives the same count in `C`.
3. **Effect 3, `Q = D_800ECA10[i] & 7`, not `Z`** (10 rows). This form needs
   `Z = 0x12C` in effect 2. Without it, the frame drops to `0x300`.
4. **Effect 2, last loop.** The store of the first `vz` comes after the `vx`
   and `vy` stores (2 rows). `b_2a` is `s16`, and it adds `D_800C4B5C[K]`
   before the two table reads. `D_800C4B1C` is `s16`.
5. **Effects 2 (last loop) and 6: `gte_ldv0`, `gte_ldv1`, `gte_ldv2`**, not
   `gte_ldv3`. Retail forms the address between the loads.
6. **Effect 7: each arm writes the full colour word.** Cross-jump then merges
   the tails. There is no temp for the colour.
7. **Effect 2, loop 3: the colour is one assignment to `c_2a`**, and then the
   store.
8. **Effect 6: `D_800ED718 = 6;` before `SZ = D_800EC1F8[i];`.** Combine then
   merges the load and its sign extension into one `lh`, as retail has. With the
   store between them, combine cannot do this.
9. **Effects 3 and 6: `x0` and `y0` are read through the array**, and the
   pointer is set after the reads (1 row each).

## Rows left

- **Effect 2, 4 rows** (retail insns 2915, 2922, 2935, 2937). The products
  `PX * KS` and `PX * Q` have `t0` and `t1` exchanged. I did not find the cause.
  Tried with no gain: the order of the stores, the order of the operands, the
  order of `KS` and `Q`, and each shared variable for `py_2d`, `e2s_2a` and
  `e2c_2a`.
- **Effect 6, 31 rows.** Retail moves the full address of `D_800ED6A0[6][i]` out
  of the loop to slot `0x2D8`, and does not move the address of `D_8005AC80`.
  Ours does the opposite.
  - Measured in the loop dump: `i << 16` has life 2 and savings 2, and the loop
    has 227 insns. `loop.c` calls it "not desirable", so the rest of the address
    stays in the loop.
  - The rest of the address is 4 more moves. Each move lowers the threshold by
    3. This can also explain why retail does not move `D_8005AC80`.
  - So `i << 16` needs a longer life in the loop. I did not find a form.
  - Tried with no gain: 2, 3 and 4 reads of the array, a pointer set before the
    loop, at the loop top or in the `if`, the read at the loop top, other index
    forms, and `D_800EC1F8[i]` read in the loop.
- **Effect 7, 6 rows.** These are reload registers in rotation. Effect 7 goes to
  0/0 in several effect 6 variants, so it probably closes with effect 6.

## Checks

- Symbols: for effects 2, 3, 6 and 7, the set of addresses and the calls are
  equal to retail (`sym2.py`).
- The check for each row (`sym.py`) reports 3 rows, at retail insns 7446, 7902
  and 8061. All 3 are in effects 5 and 6, in rows that still differ.
- Constants: no constant is only in ours, or only in retail (`con.py`).
- I did not run `make`.

## Changes outside my blocks

| Change | Effect on the total |
|---|---|
| Return types of three callees | 1281 to 1207. No block goes up. |
| `W`, `PX`, `Q`, `KS` declared after `w_3a` or `N2` | Included in the gains above. |
| `Z`, `B`, `SZ`, `KS` get more uses in my blocks | Included in the gains above. |

The rows of effects 1, 4 and 5 did not change in the step from 582 to 528.

## Corrections to earlier notes

- Lane v0: `w_3a` of effect 3 was already in memory. Only its slot was wrong.
  The order of the declarations (lane bd) corrects it.
- Lane v0: the first width of effect 2 is not `LM2`, and the sine is not a local.
- A repeated array read does not add savings in the loop pass, when the first
  cse pass can join the reads. `toplev.c` calls `delete_dead_from_cse` before
  the loop pass. With more reads in effect 6, `i << 16` has the same life and
  savings in the loop dump.

## Leads for effects 1, 4 and 5

- Look at `gte_ldv0`, `gte_ldv1`, `gte_ldv2` in place of `gte_ldv3`.
- In effect 1, retail sets `N` (`s4`) to 13, not `N2`.
- Test again the variants that failed because the frame changed. `Q` in effect 3
  failed at 796 (frame `0x300`), and closed the effect at 538.

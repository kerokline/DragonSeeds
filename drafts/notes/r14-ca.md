# Lane ca: VS 0x8009FCE0, effect 5 (US)

Copy: `build/match/r14d-ca/work.c`. It is the merged file: the lane cb and
cc copy (`build/match/r14d-cc/work_cb.c`) with the effect 5 changes of this lane.
It has no weight block from this lane. `make` was not run.

| | Start | End | End, with the lane cc maspsx patch |
|---|---|---|---|
| Effect 5 (loose / strict) | 2 / 15 | **1 / 1** | **0 / 0** |
| Whole function (`try.py --aligned -q`, GCC 2.8.0) | 87 (19 after the merge) | **4** | **0** |
| Instructions (retail 12,386) | 12,385 | 12,385 | 12,386 |

All other blocks are 0 / 0. The last row is the `nop` at retail index 7207
(`r14-cc.md`).

## Forms that closed rows

1. **`PX` replaces `q0_5a` in the two ring loops, and it holds the first
   radius.** This closed 5 rows. `PX` is a function-wide `s16` that effects 2
   and 6 also use.
   - Lane ba was correct on the cause. `a_5f` has a preference for `a2` (measured
     in the `.greg` dump), because its extension is a local pseudo in `a2`.
     `find_reg` then keeps a pseudo with a higher priority out of `a2`.
   - `PX` has a preference for `a2` too (preferences `6 11` in the dump).
     `prune_preferences` does not keep a pseudo out of a register that it also
     prefers. So `PX` gets `a2`.
   - The retail second ring loop has the first value in `a2` too. That agrees with
     one variable for the two loops.
2. **`h_5a = PX * y_5a; D_800EB8F8[0].vy = h_5a >> 10;`** This closed 9 rows.
   - The products of `vx` and `vy` have equal priority: 4 references, life 7. On a
     tie, the lower pseudo number goes first. A declared variable has a lower
     number than a temp. The order in the dump changed from `vx`, `vy` to `vy`,
     `vx`.
   - The first product is then in `t0` and not `t2`, so `a_5f` moves from `t0` to
     `t1`.
   - Probable reason, read in the source and not traced: the first of the two gets
     `lo`, and reload gives it another register after all the others.

## Tried with no gain

- An `s32` copy of `a_5f` in `a_5g`, `b_5e`, `b_5d`, `m_5a`, `a_5b`, `A`, `B` or
  `C`. The `move` then comes back in some of them, but `za_5a` takes `a2`.
- `PX` for the first radius only, with `C` for `a_5f`: it opens effects 1 and 4.
- Other orders of the four `vx`/`vy` statements, other operand orders, and
  `s32` copies of the radii.
- A variable for the shifted product, or for the product of another `vx`.
- A variable for the two `vy` products gives the same count as one for the first.
  So the count does not prove which of the two forms retail has.

## Checks

- Each relocation was compared with the retail word, with the patched maspsx: all
  blocks from the setup to effect 26 and the end have 0 wrong symbols, 0 unknown
  symbols and 0 different words.

## Changes outside my block

None. `PX` is declared for the whole function, but its other uses did not change.

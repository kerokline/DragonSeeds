# Lane ba: VS 0x8009FCE0, effects 1, 4 and 5 (US)

Copy: `build/match/r14c-ba/work.c`. Effects 1 and 4 are equal to retail, with
registers and spill slots. Effect 5 has 15 rows. The function is not matched.
This lane added no weight block.

| | Start | End |
|---|---|---|
| Effect 1 (loose / strict) | 44 / 98 | **0 / 0** |
| Effect 4 (loose / strict) | 59 / 128 | **0 / 0** |
| Effect 5 (loose / strict) | 82 / 269 | **2 / 15** |
| Whole function (`try.py --aligned -q`, GCC 2.8.0) | 1281 | **87** |
| Frame | `0x2F8` | `0x310` (as retail) |

The end total includes the work of lanes bb, bc and bd. `work.c` is the last
lane bc copy (528) with the bodies of effects 1, 4 and 5 from this lane. It is
the merged file of the block lanes. The rows that are left are in effect 2
(0 / 4), effect 5 (2 / 15), effect 6 (20 / 31) and effect 7 (3 / 6).

## Forms that closed rows

1. **Scale 6 is one function-wide `s16` (`C`) with constant sets only.** Its
   sign extension is then a plain move, and `loop.c` takes it out of the loop.
   The set comes before `if (D_800ECF30[i] == 0)` in effects 1 and 5, and in
   the `== 1` arm in effect 4.
2. **`SX`, then `SZ = table[T]`, then `SY`.** The extension of `C` then lives
   longer. With a short life it fails the `loop.c` threshold and stays in the
   loop.
3. **The parity `T & 1` goes in the function-wide `c`** in the three effects.
   A variable with more than one set stays in its place in the first scheduler
   pass.
4. **`D[i].vx += (tx - D[i].vx) / T;`** with no variable for the quotient.
5. **`tx`, `ty`, `tz` in this order before the four stores** in the start arms.
6. **`SX = D[..][c][K].x0; SY = ..y0; p = &D[..][c][K];`** gives the retail
   operand order of the address.
7. **`N * 14` as `(N * 7) << 1`, `N * 20` as `(N * 5) << 2`, `N * 8` as
   `N << 3`.** With the product, `fold` moves the constant to the table value.
8. **The second colour is in `B`**, and the shifts are written as shifts.
9. **The loop count goes through `N`**: `N = 13; .. cnt = N;`. `N` also has
   sets that are not constant, so retail has a shift pair for its extension.
10. **Effect 5: `d_5a` is a local `s16`.** It is not merged in `N`.
11. **Effect 5, ring loops:** `tt_5a` holds the buffer step in the two loops,
    one `za_5a` and one `zb_5a` serve the two loops, and `a_5f` is `s16`.
12. **Effect 5, second ring loop:** `j_5a = K - 10;` before the `if`, then
    `m_5a = j_5a * 12` in each arm. This closed 3 rows.
13. **Effect 5, first ring loop:** the first radius is in `q1_5a`, not in
    `q0_5a`. This closed 6 rows. `SY` and `W` give the same count, so the count
    does not prove the variable.

## Rows that are left in effect 5

All 15 are in the first ring loop, retail index 7120 to 7207.

- **14 rows are one register choice.** Retail has the first radius in `a2`, and
  the second radius (`a_5f`) in `t1` with `move a2,t1` as its extension. Ours
  has the first radius in `t0`, and `a_5f` in `a2` with no move.
- Probable cause: `a_5f` has a copy preference for `a2` (measured in the dump).
  `find_reg` in `global.c` skips a register that a conflicting pseudo of lower
  priority prefers (`regs_someone_prefers`). It then gives `t0` to the first
  radius. This is a reading of the compiler source, not a traced run.
- Tried with no gain, on the lane bb copy: the other `s16` variables as the
  first radius, the same for `a_5f`, a copy of `a_5f` in another variable at
  three places, and other orders of the sets.
- Next lead: a form that gives the first radius a preference for `a2`, or that
  removes the preference of `a_5f`.
- **1 row is a `nop` that maspsx does not write** (see below).

## A possible maspsx error

At retail index 7207, retail has a `nop` between `lui` and `mult`, after an
`mflo`. maspsx does not write it.

- `uses_at()` in `maspsx/__init__.py` has a pattern for loads, `l[a-z]+`. It also
  matches `lui $22,%hi(sym)`. maspsx then takes the `lui` for a load that
  expands through `$at`, and leaves out the `nop`.
- Test: a scratch copy of maspsx in which `uses_at()` returns false for `lui`
  (`build/match/r14c-ba/maspsx_fix`). The function goes from 87 to 83, effect 5
  goes to 1 / 14, and the length becomes 12,386, as retail.
- `build/match/r14c-ba/mx.py` compiled each file in `src/` for the two versions
  and compared the text of the two copies: 542 and 542 files, no difference. It
  used `--aspsx-version=2.56` for all files. It did not use the settings of the
  files with other maspsx flags. A control on this draft does show a difference.
- The installed tool is not changed. No count in the table uses the scratch copy.
  A tool change needs its own commit and a full `make` for the two versions.

## Symbols

`try.py` masks relocations, so each relocation was compared with the retail
word at the same place (the script of lane bb).

| Effect | Relocations | Symbols | Wrong |
|---|---|---|---|
| 1 | 313 | 49 | 0 |
| 4 | 288 | 47 | 0 |
| 5 | 370 | 51 | 0 |

The check of effect 5 needs equal lengths, so it used the scratch copy of maspsx.

## Changes outside my blocks

- The declaration of `N2` is deleted. It had no use. The total does not change.
- From lane bc: the return types of `func_80034460`, `func_80034DD0` and
  `func_80049D40`. They are in the base.
- All other code outside effects 1, 4 and 5 is the lane bc copy.

## Corrections to earlier notes

- Lane v0 put the quotients in shared variables. Retail has no variable there.
- Lane v0 put `d_5a` in `N`, and used `T` in the ring loops. The other forms
  close the rows.
- Lane bd found that scale 6 as an `s16` makes effect 1 worse. The cause was the
  statement order (form 2), not the type.
- Lane bd looked for another use of `N2`. The count is in `N`.

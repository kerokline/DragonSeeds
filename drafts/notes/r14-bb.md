# Lane bb: VS 0x8009FCE0, effects 10 and 14 (US)

Copy: `build/match/r14c-bb/work.c`. Effects 10, 11 to 13, and 14 are equal to
retail, with registers and spill slots. The function is not matched. No weight
block.

| | Start | End |
|---|---|---|
| Effect 10 (loose / strict) | 55 / 163 | **0 / 0** |
| Effect 14 (loose / strict) | 22 / 66 | **0 / 0** |
| Effects 11 to 13 (loose / strict) | 1 / 2 | **0 / 0** |
| Whole function (`try.py --aligned -q`) | 1281 | **582** |
| Frame | `0x2F8` | `0x310` (as retail) |

The end total includes the work of lanes bd and bc. `work.c` is a snapshot of
the lane bc copy (796) with the changes of this lane. This lane alone takes
that snapshot from 796 to 582. An older file, `work_m607.c`, has the same
changes on an earlier snapshot. GCC 2.8.1 gives 629 on that older file, and
2.8.0 gives 607.

## Forms that closed rows: effect 14

1. **`sc` before the `vy` store in the two arms.** With the `vy` store last,
   `n << 12` is not the last use of the sign extension of `n`. Then `loop.c`
   does not force it out of the loop, and the extra temp goes away. Lane bd
   found the same form. The first arm is sufficient. The second arm has the
   same order only because it looks the same: it gives no change.
2. **A local `s32 l_14b = 0x30` for the divisor of the last part**, not `A`.
   With `A`, the compiler used the value 48 in `s0` also for the address of
   `rot`. The literal in the division gives 30 rows more.
3. **One `sc` and one z sum for the block.** `sc_14b` and `e14z_14b` do not
   exist. Retail has `s2` and `t0` in the two places.
4. **`vy = vx = vz = sc` in the last part**, and `vx = vy = vz = sc` in the
   first part. The order of the stores is different in retail.

The last 7 rows were reload registers. They closed when effect 10 closed its
extra temp, because reload takes its registers in rotation.

## Forms that closed rows: effect 10

1. **`(tx - vx) * (...) / D_800EC1E0[i] + vx`: the product first (last loop).**
   This removed the extra temp in slot `0x2B4`, and closed 20 loose rows. The
   cause is the threshold of `loop.c`, which goes down by 3 for each value
   that moves. With `vx` first, `i * 8` was tested before `tx`, and it moved.
   The threshold was then too low for the address of `D_800ECB90`. With the
   product first, `tx` moves first, `i * 8` stays, and the address moves.
2. **No variables for the three quotients:**
   `D_800EC6D0[i].vx += (tx - D_800EC6D0[i].vx) / n;`. This closed the last
   14 rows. The change of registers comes from local-alloc: the priority of
   the third quotient and of the last sum are almost equal.
3. **One variable (`KS`) for the counter of the last loop and for the sine in
   effect 2.** Retail has `s1` in the two places. The counter alone has a
   priority of 0.123, and the row offset has 0.127, so they changed places.
   This closed 10 rows here and 14 in effect 2.
4. **The projected x is in `SY`, and the doubled size is in `T`, in the first
   two loops.** Retail has `t4` and `t5` in the two loops. The older draft had
   the two values in `T` in the second loop.
5. **`T = px << 1`, not `px * 2`.** The product uses the sign extension that
   `cse.c` has from the line before. The shift uses the `s16` value. Retail
   has the shift.
6. **`(px + r)`, not `(r + px)`.** The sum then gets `v0`, and `r` stays in its
   register.
7. **`tz - D_800ED680[i].vz`** after the copy to `D_800ED680`, and not
   `D_800EC6D0[i].vz`. Retail loads the value one time.
8. **The points in the order 1, 2, 3, each with `vy` and then `vz`.** Five
   orders give the same count. This one is the plain order.

## Changes outside my blocks

| Change | Effect on the total |
|---|---|
| `s16 KS;` at the top of the function, after `N2`. The place in the list has no effect: 8 places give the same count. | With the next row: 644 to 621 |
| Effect 2, loop with `px_2d` (`PX` in the lane bc copy): the sine `a_2d >> 16` is in `KS`, and not in `LIM`. | It needs the `KS` counter of effect 10. Without it, the total goes up from 644 to 681, and the frame is `0x308` |
| From lane bc: return types for `func_80034460`, `func_80034DD0` and `func_80049D40` | 1212 to 1138 |
| From lane bd: `r_10c` and `w_3a` at the top of the function, `C` as `s16`, and its other changes | In its note |

For a merge: take the text from `BEGIN E10 BODY` to `END E10 BODY` and from
`BEGIN E14 BODY` to `END E14 BODY`, and the two `KS` rows above. `r_10c` must
not have a declaration in the effect 10 block.

## Symbol check

A script compared each relocation with the retail word at the same address, in
`work.c`. Effect 10: 206 relocations, 31 symbols. Effects 11 to 13: 5 and 4.
Effect 14: 67 and 20. All agree, with their addends. All jumps inside the
blocks and all other words agree too.

## Forms to review

- `KS` is one variable for two values that have no relation. The register
  proves that they share, and the count agrees. The real name is not known.
- `(s16)(px_10b * 2)` in the second loop, and `T = px_10b << 1` after it. The
  first one can also be a shift, with the same count.

## Wrong in earlier notes

- `r14-v0.md`: the counter of the last loop of effect 10 is not `LM2`.
- `r14-v0.md`: `qx_10b` is not in `T`. It is in `SY`.
- `r14-v0.md`: `A` is not the length of the last part of effect 14.
- `r14-v0.md` asks which value retail keeps in `0x2D8` in effect 10. It is the
  address of the timer in loops 1 and 2, and `tx` in the last loop.

## Lead for other blocks

Look for one retail saved register that holds an `s16` in two different
effects. Such a value can be one variable for the function, although the uses
have no relation. This found `KS`: a search of the retail code for `s1` as an
`s16` gave only effects 2 and 10 as clear places.

# opus-vb notes: func_800B1B58 (US, JOB/VS.X 0x800B1B58)

Start: 312 (vb-3 draft). Final: 49 (aligned). Best draft: 800B1B58_ovb.c
(also best49.c). Saved steps: start312.c, best183.c, best118.c, best117.c,
best99.c, best55.c, best49.c.

## Steps that moved the count

1. 312 -> 183. In the four ring ternaries, `base + i - 1` -> `base + (i - 1)`.
   Prediction: retail keeps `base+i-1` in its own register (s4), started
   as s2 + s6, so it is a giv of its own, not `(base+i) - 1` derived from
   the s2 giv. Result: frame is now 0xD8, `s` goes to t5 with the
   caller-save slot 0xA8, obj in $fp, k-1 in s4. All ring-loop rows match.
   THE FRAME ANSWER: the missing pseudo was the k-1 giv. With it there are
   10 call-crossing pseudos, so `s` loses its saved register and gets
   caller-save (slot 0xA8) and the frame grows by 8. For 0x800B31A0 this
   says: look for an index form that makes one more call-crossing giv.
2. 183 -> 118. OT link in both loops with the PSY-Q P_TAG bit-field
   setaddr/getaddr (as drafts/us/vs/8009FCE0.c), not the hand masks.
   Prediction: retail loads 0xFFFFFF before 0xFF000000 (bit-field store
   order).
3. 118 -> 117. Ring OT loop: `i + base`, not `base + i` (retail
   `addu v0,s1,s0`).
4. 117 -> 99. D_800ED028 stores in the order vx, vy, vz (was vx, vz, vy).
   Everything up to the 30-loop now matches.
5. 99 -> 55. In the 30-loop, `n = 8000 / tz;` and use `n` in x1 and x3.
   Prediction: retail keeps 8000/tz in t2, so it is a global pseudo, not a
   block-local one (a local gets the lowest free register, a1). Reusing
   the ring variable `n` makes it global. A fresh variable (a, j, k) stays
   at 99; `col` gives 72.
6. 55 -> 49. `a = z; tz = a / 4 + 500; ... z = a >> 6;`. Retail loads z
   into the long-lived register (t1) and the division temp is the copy;
   this form gives that shape.

## Tried, no gain

- Other forms of sc placement, `len` direct, `tz = 500 + z / 4`: no change.
- No variable for the ring n (`age * 75 + 200` twice): 115.
- Separate variables for ring n and 8000/tz: 99.
- n reused for `age * 1500 / len` in the 30-loop: 77-81.
- z as `s32 z[1]` (to force a store dependency): 110.
- `*(u32 *)&...code` store: 49 (no change).
- perm.py --move over the 30-loop store block: 26 only when the x1 store is
  moved after the code store, which changes the retail store order. False
  gain, not kept. But it shows that the 30-loop registers (Dptr a3, i*40 t0,
  z copy t1) follow from the life of the z copy.

## What is left (49 rows)

- Ring top: n is t2 (retail a3), 3 rows. Cause: n is shared with 8000/tz,
  so one hard register for both lives. Retail has a3 in the ring and t2 in
  the 30-loop, so in retail they are two pseudos, and 8000/tz is global for
  another reason. I did not find that reason.
- 30-loop: retail allocates Dptr (&D_800C9350[idx]) a3, i*40 t0, z copy t1;
  ours z copy a3, Dptr t0, i*40 t1. Retail's z copy has a lower priority,
  because sched1 puts `z >> 6` after the code store (long life). Ours puts
  it after the y3 store (dump: build/match/us/best49/best49.c.sched, insn
  2104). Best lead: find the form that keeps `z >> 6` and its store after
  the code store in sched1 (a store dependency or a sched tie-break).
- Three blez/beqz rows are only branch-target offsets after the inserts.

## Symbol check

All 21 externs of the draft are the %hi/%lo/jal symbols of the asm, and no
other: D_8005AC80, D_8008D6A0, D_800972FC, D_800C4770, D_800C6D38,
D_800C6DEC, D_800C6DF0, D_800C9290, D_800C92B0, D_800C9340, D_800C9350,
D_800EB878, D_800ECF78, D_800ED028, D_800ED6A0, D_800EDAD0, D_800EEE50,
func_80034DD0, func_800385E0, func_800388A0, func_8003682C.

## Weight blocks

None.

# opus-cm notes: func_8009F830 (US JOB/CM.X 0x8009F830)

- Start: 42 (the cm-1 draft). Final: 22. About 14 compiles, 1 perm run.
- Best draft: 8009F830_opus.c. Saved steps: best23.c, best22.c.
- No weight blocks. No REFACTOR tags.

## Steps that moved the count

1. 42 -> 45 -> 43 (draw tail, not kept as is): a local `x = p * 0xA0 + 0x10`
   in the outer loop, used by the first call and by the inner call.
   This made the three retail givs (x, x<<16, (0x5B7+p)<<16).
   A local y for 0x50 was folded away: combine knew y = 0x50, so it
   removed the sign extension (combine.c set_nonzero_bits_and_sign_copies).
2. 43 -> 24: the 0x50 goes in the existing local `id`, set before the outer
   loop (`id = 0x50;`), and the inner call passes `id`. Because id is now
   live in the draw tail, the set-up loop registers came out as retail too:
   counter s4, gTeam pointer s3, offset s2. That fixed the swap in the
   set-up loop and in the draw-tail outer loop (about 19 rows).
3. 24 -> 23: `id = Rng_Range(2); gBattleSetup.unk6 = D_800A83DC[id];`.
   A call result has unknown sign bits, so the (s16) extension of id
   stays in the inner loop (sll/sra), as in retail.
4. 23 -> 22: inner x as `x + (k = n * 8 + 8)` (matching.md row
   "a*K + C made before the add to x or y"). Retail adds the 8 to n*8,
   then adds x. Ours had folded the 8 into the x giv (24 in place of 16).

## Tried, no gain

- `s16 y` for 0x50 (46), `s16 id` (32), `y = 0x50` in the outer loop (43).
- A register local k for gSave.unk38F and unk395, used for the two table
  indexes: 61. GCC then shares the address chain, and retail does not.
- perm.py --move over the first 8 stores of the start block: no gain (22).

## Symbol check

Every %hi/%lo/jal symbol of func_8009F830 in asm/us/job/cm/cm_text_2118.s
was compared with the identifiers of the draft. The sets are equal, except
jtbl_8009D780 (the jump table of the switch, made by the compiler).
The rows with gBattleCtx, D_8008A9AC and D_8008A9B8 carry the same symbol
as retail.

## What is left (22)

- Draw tail, about 10 rows: retail moves `t = id << 16` out of the inner
  loop (s1, set before each inner loop), and keeps 0x50 in s6. Ours keeps
  the sll in the inner loop. The loop dump says why: "regno 928 (life 1),
  savings 1 not desirable". In retail the shift lives longer inside the
  loop body. Best lead: a form that makes the y conversion come earlier in
  the inner body than the a0/a1 arguments (life > 1), so loop.c moves it.
- The 38F/395 table indexes, about 6 rows: retail loads unk38F early in a1
  and copies it to v1 (one load for 390 and 392); ours loads it at the
  place of use. The same for unk395 and the hoisted D_800A30A4 base.
- Start block, 2 rows: `sh zero,2(v1)` one row later in ours (scheduling).
  The order of the source stores does not change it.
- 4 branch rows that are offsets only; they follow the rows above.

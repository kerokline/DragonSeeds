# Round 7 lane cse (US)

The method of this round: read the source of the pass, and do not permute.
GCC 2.8.1 source: `cse.c`, `local-alloc.c`, `global.c`. All addresses
are US. Counts are from `tools/match/try.py --aligned -q`.

## What the passes do

- `cse.c`, `fold_rtx`: for a commutative operation, the operands are
  swapped when operand 0 has a constant value (`equiv_constant`) and
  operand 1 has none. So `base + word` with a constant `base` becomes
  `word + base`. This swap is real, but it is not the blocker. Retail has
  the same operand order (`addu a0,v0,s0`: word first).
- `local-alloc.c`, `block_alloc` and `combine_regs`: for
  `(set a0 (plus word base))`, `word` gets `a0` as a hint, because the
  output is a hard register. `local_alloc` handles a pseudo only if it is
  used in one basic block and dies one time (`REG_N_DEATHS == 1`).
  A variable that is set three times dies three times. So it is not
  local, gets no hint, and global allocation gives it `v0`. This is the
  real blocker of `0x800187F4`.
- `cse.c`, `make_regs_eqv`: when a copy makes two pseudos equal, the new
  one becomes the head of the class only if it lives outside the cse
  block (first use before the block, or last use after it) and its last
  use is later. A local that is set at the top of the function and again
  in a later block is such a head. cse then keeps its constant set and
  its use, and does not replace it with the older pseudo.
- `local-alloc.c`, `update_equiv_regs`: a pseudo with one set to a
  constant and one use gets its set moved to the use (after sched1).
  So it does not separate the loads in sched1.
- After reload, a constant load into a register is changed to a move
  from a register that holds the same value (`move a0,s0`).

## 0x800187F4: matched

- Form 1: a local `base` set at the top, used in the third call only.
  Prediction: cse does not know it there, so it stays a separate pseudo.
  Result: 6 (from 8). The third call got `move a0,s0`, but the `move
  a2,zero` was in the wrong place.
- Form 2: one variable `off` for the three header words. Prediction: not
  local, no `a0` hint, word in `v0`. Result: 2. The prediction held.
- Form 3: also set `base` again just before the third load. Prediction:
  the set stays in the block for sched1. Result: 0. `make` OK.
- Without the set at the top, form 3 gives 8: cse then makes the older
  constant pseudo the head and removes `base`.
- Other tries: a pointer variable `p` for each sum (6, combine joins it);
  integer sums `(u8 *)(word + 0x80160000)` (no change); `base` in all
  three calls (33: `base` gets `s0` from the top).

## 0x8001B06C: 5 (not matched)

- The plain C (no weight, no `n0` local, `*p` in the `if`) gives the
  retail order in the `if` block. Only the `p`/`n` swap is left (14).
- Priority: `n` 10 refs, life 41, 0.73; `p` 8 refs, life 55, 0.44.
  `p` needs about 14 references to win.
- Plain forms tried with no change (14): `p` set before the call, `p =
  base + 3`, `*++p`, `while`, `n > 3`, `!arg0`, `p[0]`, `n0 = *p`.
- Weight forms: around the `p` set (21), around the whole `if` (11 to
  20), around the `if` call (10 to 19), around `n0 = *p` 6 levels (5,
  the round-5 draft). The weight fixes `p`/`n`, but its loop notes put
  the `lw a0,0(s1)` before `move a2,zero` and the `lui`.
- Next: find a form that adds references to `p` with no loop notes.

## 0x80019130: 35 (not changed)

- Retail keeps two copies of the base (`s7`, `s3`) and of the entry
  pointer (`s1`, `s0`), and computes `&im` again for each load. Our build
  keeps `&im` in `s0`, because cse follows the path around each `if`
  (`-fcse-skip-blocks`) and reuses the pseudo.
- Tried: literal base (47), a `base` local (35), an entry pointer local
  (35), block-scope copies (35), integer sums (35). With
  `-fno-cse-skip-blocks`: worse (43 to 66).
- The `x` constant is set first in the second load in retail. So the
  retail source sets it there, or cse carried it from there.

## 0x800199AC: 39 (not changed)

- Retail puts the table entry pointer and the archive base in the same
  register (`s3`), and keeps `p = arc + 4` and `p += 4` as two insns.
  So cse did not fold them. Ours folds them to `arc + 12`.
- Tried: one local for the entry pointer and the archive (43), with
  `p = arc + 1; n = *arc` (42), with `p++` as its own statement (40).

# Round 14, lane cd: func_8009DF18 (US JOB/CM.X 0x8009DF18)

- Start: 31 (`try.py --aligned -q`). End: 0, with and without `--aligned`.
- Draft: `drafts/us/cm/8009DF18.c`. Length 1,078, the same as retail.
- `make` was not run. The orchestrator must do that.
- One `REFACTOR(weight)` tag (see form 2). About 75 compiles.

## Forms that closed rows

1. **`y + (s16)(j * 16 + N)` in the four row loops (31 to 11).** The cast
   replaces the variables `m` and `m4`.
   - The `(s16)` keeps `y` out of the giv. Retail has a giv that starts at
     N, and adds `y` in the outer body. A plain `y + (j * 16 + N)` folds
     `y`, or gives `y` a saved register and a short frame.
   - It also makes the counter offset a giv of the loop. `loop.c` emits
     the start of a giv after the moved insns. This put `li s1,96` in its
     place, and fixed the order and the registers of the name loop.
   - `(s16)(i * 8 + N)` also replaces each `(k = i * 8 + N)`. The count
     does not change, and the variable `k` is not necessary.
2. **Two sets in each arm of the `func_800A09E0` test (11 to 0).** The
   arms set a block-local `on` (1 or 0) and `id` (0xA0 or 0x30).
   - Cause: `jump.c` changes `if (c) x = 1; else x = 0;` to `x = 0;
     if (c) x = 1;`, and then to a store-flag (`xor`/`sltiu`). It does
     this only when `x = a;` is the only insn between the branch and the
     jump. A second set in the arm stops it.
   - The set of `id` is dead, because the loop does not read it. flow
     removes it after the jump passes, so it leaves no code.
   - `id` must be a variable that the function uses in a different place.
     A new local that nothing reads is deleted before the jump pass (11).
   - `on` must be local to the block. With `id` as the flag: 5.

## Forms that did not work for the test

| Form | Count |
|---|---|
| Two calls, `f(1, ...)` and `f(0, ...)` | 100 |
| A new flag local with no second set, `switch (i == sel)`, two `if` tests, `on++` | 11 |
| A `do { } while (0)` around `on = 1;` | 9 |
| The dead set only in the `else` arm, `id = 0` | 3 |
| The dead set only in the first arm | 0 |
| The dead set in `j` and not in `id` | 0 |

Two calls give the retail instructions, but `$s2` and `$s3` swap. The
giv of `D_800A815C` has 41 references in 106 insns (priority 1.93). `i`
has 85 in 287 (1.78). `i` needs 93 references. A second counter for some
of the loops cannot do it: the best split, without the `D_800A37A8` loop
of `flags & 4`, gives 1.84.

## Symbol check

A script resolved the 204 relocations of `.text` with the addresses of the
symbols, and compared the 1,078 words with the words of the function in
`build/us/job_cm.elf`. No word differs. This check includes the symbols
and the constants. The switch table has the address `0x8009D750`
(`jtbl_8009D750`), so the function needs a `.rodata` split there.

## Corrections to r13-cd.md

- The guess "probably the source has two calls" has no support. One call
  with a flag gives 0.
- The guess that the four offsets are givs, not variables, is correct.

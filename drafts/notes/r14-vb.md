# Lane vb: VS 0x800B1B58 (battle effect 11, US)

Start: 49 (`try.py --aligned -q`). End: 0, with and without `--aligned`.
Draft: `drafts/us/vs/800B1B58.c`. About 27 compiles. `make` is not done.

## Forms that closed rows

1. **49 to 20: the colour store goes through a cast.** The primitive has
   the PSY-Q bytes `r0, g0, b0, code`, and the store is
   `*(u32 *)&prim.r0 = ...`. The draft had one `u32 code` field.
   - A field store gives a `mem/s`. `output_dependence` in `sched.c` says
     that a `mem/s` at a varying address does not conflict with the scalar
     `z` on the stack. So sched1 can move the store of `z` up.
   - The cast to another type gives a `mem` with no `/s`. The store of `z`
     then depends on the colour store. `z >> 6` stays after it, and the z
     copy lives longer. This gives the registers of retail.
   - Round 12 tried `*(u32 *)&...code` with no change. The field was
     already `u32`, so the cast had no effect. The type of the field must
     be different.
2. **20 to 0: a branch that makes no code after `8000 / tz`.** `n` is not
   shared now. The quotient has its own variable `k`, and
   `sc = age / 8;` comes after it. `sc` is set again below, so the value
   is dead.
   - The signed divide by 8 makes a branch. Flow deletes the arithmetic,
     but the branch splits the basic block for sched1 and for the register
     allocation. The branch goes to the next instruction, and it is not in
     the final code.
   - `tz` and `8000 / tz` then live in two blocks, so global-alloc gives
     them `v1` and `t2`. `32000 / tz` stays in one block and gets `a0`.
     The colour rows close too.

## Evidence for the split

These forms at the same place also give 0:
`if (tz < 0) { sc = 0; }`, `if (a < 0) { sc = 0; }` and
`if (age < 0) { sc = 0; }`. `if (k < 0) { sc = 0; }` gives 8, because it
adds a reference to `k`.

These forms do not close the rows:

| Form | Count |
|---|---|
| no split | 70 |
| `sc = k / 2`, `sc = tz / 2`, `sc = a / 4` | 70 |
| `j = age / 8` (`j` has no other use) | 70 |
| `sc = 32000 / tz / 4` | 29 |
| `if (age < 8)` / `else` from the ring loop | 53 |
| `if (age < 0)` before the last `sc` | 86 |
| the form of the draft, but with no copy `a` of `z` | 14 |

The match proves that a split is there. It does not prove which dead
statement the source had. The draft uses the shortest one, and it has a
`REFACTOR(weight)` comment.

## Symbol check

A script compared the relocations of the object with the symbols of the
asm, at each address. All 76 relocations agree (21 symbols), and each
addend is 0.

## Wrong in an earlier note

- `r12-vb.md`: "n is shared with 8000/tz" is not the source form. It hid
  the split.

## Lead for other functions

- When a value is in a global register but has one block in our dump, look
  for a dead branch in that block.
- Use the PSY-Q bytes and the cast for each colour word that a sched1 row
  touches.

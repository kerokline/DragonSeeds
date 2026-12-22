# Lane cb: VS 0x8009FCE0, effects 6 and 7 (US)

Copy: `build/match/r14d-cb/work.c`. Effects 6 and 7 are equal to retail, with
registers and spill slots. The function is not matched.

| | Start | End |
|---|---|---|
| Effect 6 (loose / strict) | 20 / 31 | **0 / 0** |
| Effect 7 (loose / strict) | 3 / 6 | **0 / 0** |
| Effect 2 (lane cc) | 0 / 4 | 0 / 4 |
| Effect 5 (lane ca) | 2 / 15 | 2 / 15 |
| Whole function (`try.py --aligned -q`, GCC 2.8.0) | 87 | **25** |
| Frame | `0x310` | `0x310` |
| Instructions (retail 12,386) | 12,385 | 12,385 |

All other blocks stay at 0 / 0. There were 24 source variants.

## The form

A second read of `D_800ED6A0[6][i]` in the last loop of effect 6, after the
`if` chain that selects the clut. Its value is not used, so flow deletes it:

    c_6a = D_800ED6A0[6][i];

It has the tag `REFACTOR(count)`. It is a count-only form. It adds no code.
Effect 7 closed with it. Its rows were reload registers in rotation.

## The cause (`loop.c`)

- A value moves when `threshold * savings * life` is not less than the number
  of insns in the loop. Each move lowers the threshold by 3.
- 13 moves come before `i << 16`. The dumps put the first threshold between
  54 and 64, so it is between 15 and 25 there.
- With one read, `i << 16` has life 2 and savings 2 in 227 insns. The product
  is too small, so it stays, and the 3 insns that need it stay too.
- `combine_movables` adds the life and the savings of two equal sets. With two
  sets, `i << 16` has life 4 and savings 4 in 236 insns, and it moves. The 3
  other insns of the address then move too.
- These are 4 more moves, thus the threshold is 12 lower at `D_8005AC80`
  (life 9, savings 2). It then stays in the loop, as in retail.
- So the address is a movable, and not a reduced giv.
- The two reads must be in different blocks for the first cse pass. If not,
  cse joins them before the loop pass. The label after the clut chain has more
  than one jump to it, and cse stops there. Lane bc put the reads where cse
  could join them.

## Other forms with the same count (25)

The object code does not decide between these forms.

- The flags are read two times, for the `& 0xF00` test and for the `& 0xFF`
  test, with a `do { ... } while (0);` between the reads. The first cse pass
  stops at the end of a loop. The second pass does not, and it joins the reads.
- The block can hold `T = D_800C4D38[K][SZ];`, also `a_6c = 0x3C5C;`, or
  nothing. Three places of an empty block or a filled block were tested.
- This can be a macro in the original source. That is a guess.

## Forms with no gain

- 87: two reads with nothing between them, a block around `W <<= 1` only,
  `W` with `? :` and a shift, a `switch` for the `0x200` test (3 forms), an
  `else` with `W = W`, and the clut chain with a read in each test (3 forms).
- 92 to 307: `W * 2` with `? :`, `W <<= (test)`, a `switch` for the clut,
  tests with `==`, the width in each arm, the clut store in each arm, and a
  block around the first test.

## Checks

- `sym.py`: 2123 relocations in the function agree with retail, 0 are wrong.
- `sym2.py`: the address sets of effects 6 and 7 and the calls are equal. The
  script lists `D_800ED6A0` as only in ours for effects 18 to 26. Those rows
  are 0 / 0, and `sym.py` finds no wrong symbol there.
- I did not run `make`.

## Changes outside my blocks

None.

## Correction to `r14-bc.md`

"A repeated array read does not add savings" is correct only when the first cse
pass can join the reads.

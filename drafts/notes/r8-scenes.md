# Round 8 lane scenes notes (US, JOB/SM.X)

## Records_Run 0x800A6804: matched

- Start: the round 5 draft, 201 differences.
- Path: 214, 205, 197, 140, 123, 92, 34, 1, 0.
- The setup loop needs the table address as `((s32 *)(base + 4) + l)[i * 5]`.
  The other spellings give a different sum of the loop address.
- A constant 0xF0 in the sprite index is in a local (`k`). With the
  constant in place, fold() joins it with the index. loop.c then reduces
  a different giv. Tag: REFACTOR(count).
- The values `a * 0x38 + C` are assigned to a temporary in the argument
  (`x + (t = a * 0x38 + 0x20)`). Then the product is made before the add
  to x or y, as in retail. Tag: REFACTOR(count), three places.
- One global pseudo covers the whole function for each variable. The
  setup rows and the trophy rows are in different saved registers in
  retail, so they are different variables.
- The store of unk6 comes first. A byte store makes cse load the memory
  `n` again. A halfword store does not.
- The clamp of the count is `m = 8; if (a - b < 9) m = a - b;`.

## TownMap_Run 0x800A0040: matched

- Written from the trace in docs/town.md and from Rest_Run. First try: 128
  differences. Three changes closed it.
- The form test (forms 1, 2, 9, 10) is a `switch`. An `if` with `j < 11 &&
  j >= 9` becomes one range test. The switch gives the compare tree of
  retail.
- In panel state 2, the two keys are two `if` statements that each set
  the panel word to 0. Jump cross-jumping then shares the tail with state
  1. One `||` test gives a single test of the mask 0x30.
- The place markers load x and y into locals before the `if`. The `if`
  has two full calls (sprite 0x1EE or 0x1EF). Cross-jumping merges the
  tails, so the arms keep only the first arguments.
- The two links into the ordering tables are the PsyQ `addPrim` macro
  (`setaddr` and `getaddr` on a P_TAG bitfield). The plain bitfield form
  gave one swapped `lui`. With the macro form, 0 differences.
- State 0 falls into state 1, and state 3 falls into state 4. Cross-
  jumping makes the two wait blocks one label. The plain `case 1:` and
  `case 4:` blocks work.
- No steering form was needed.

## TownMap_Enter 0x800A15A4: not matched, 2 differences

- I did not grep the notes first and wrote a new draft. That draft
  reached 4 differences with no weight block. The round 5 draft is at 2
  and stays as it is.
- Same blocker as round 5 (r5-sm-a.md). The base pointer 0x80160000 must
  keep a register (s4) from the start of case 0. Without a weight block,
  the constant goes into the argument of func_800168F4 and into the loop
  pointer.
- New tries this round: `register`, `s32 base`, a pointer for the rows,
  the assign inside the argument, a second assign before the loop, and
  four orders of the first statements. None kept the register.
- With `do { base = ...; } while (0);` first in case 0 my form also
  reaches 2. The last difference is the order of `li a0,7` and `lui s4`
  (sched1). This lane found no form for it.
- Idea for the next try: read sched.c `rank_for_schedule` and the
  priority rules. Find which order of the two sets in the RTL puts the
  argument load first.

# Round 7, lane `loop` (US, 2026-12-20)

Method: read the compiler pass first, then derive the C form from its rule.
The pass is GCC 2.8.1 `loop.c`, functions `scan_loop`, `move_movables`,
`force_movables` and `count_loop_regs_set`. The counts are from
`tools/match/try.py --aligned -q`. The loop facts are from the `-dL` dump
(`tools/match/dump.py`).

## The rule

Status: **measured** on two functions. Each prediction below came true.

- `scan_loop` counts the real insns of the loop: `n`. This count is taken
  after cse1 and after `delete_dead_from_cse`. Dead insns and copies that
  cse1 removes do not count.
- The start threshold is `T = 29` for a loop with a call, and `T = 58` for
  a loop with no call. The value is `(call ? 1 : 2) * (1 + n_non_fixed_regs)`,
  and this target has 28 registers that are not fixed. Both values were
  measured on dumps.
- `move_movables` looks at each movable in insn order. It moves the
  movable if `T * savings * life >= n`.
- Each move makes `T` smaller by 3, for every movable after it. A movable
  that does not move does not change `T`.
- `life` is the distance in insns from the first to the last reference of
  the register in the whole function. `savings` is 1 for a single set.
- A `lui`/`addiu` address pair is two movables. `force_movables` adds the
  life and the savings of the `addiu` to the `lui`. So an address used
  next to its set has life 2 and savings 2. Both halves count as moves.
- A local that is set at the top of the loop body, and that the loop uses
  later, has a long life. It always moves, and it costs 3 from `T` for the
  movables after it.
- A local that the loop sets after a conditional jump does not move. The
  loop does not know that the set runs on each pass.
- A constant set in the loop and used after the loop: cse1 cannot join
  the two uses, because the loop label ends its block. cse2 runs after
  `loop.c`, and it joins them if the constant stayed in the loop.

How sure: high. The arithmetic predicted each move and each "not
desirable" line in about 30 dumps of this lane.

## `JOB/SM.X` `0x800B4E2C` (`Tournament_DrawPanel`): matched

- The digit loop has a call: `T = 29`, `n = 85` or 86.
- Retail moves only the `D_800F0B54` address (2 moves). The `D_8005AC58`
  address (life 2, savings 2) stays. So `T * 4 < n` there: `T <= 21`,
  which needs 3 moves before it.
- The round-5 draft got 3 moves, but one of them was `arg1 + 0x18`. That
  value is not in retail, and it took `s1`.
- `x = n * 16 + 0x18;` as a statement removed that move. Then `T` was 23
  at `D_8005AC58`, and it moved (28 differences). This was predicted.
- Fix: `yy = y + 0x18;` at the top of the loop body (life 41). It moves
  and costs 3. Its value is the same as before, so nothing extra shows in
  the code. `D_8005AC58` now stays (2 differences).
- The last 2 differences were the place of one stack store. The form
  `arg1 + (x = n * 16 + 0x18)` fixed it. The assignment stops `fold()`
  from making `arg1 + 0x18`.
- The round-5 weight block around the `else` arm is not needed now. The
  two count locals `k = 16` and `k1 = 1` are still needed: without them
  the count is 72 and 121.

## `JOB/SM.X` `0x800D9680` (`MuscleGame_Init`): not matched, 420

- The loop has no call: `T = 58`. `n = 42` for every plain form tried.
- Retail moves the base (2 moves), `0x2C0` and the two flag constants.
  It keeps `0x1F0`, `0x100`, `0xF0` and `-0x78` in the loop. cse2 then
  joins the last three with their uses after the loop.
- With `n = 42`, a life-1 constant stays only when `T < 42`, that is after
  6 moves. Retail shows only 5 moves. So retail had a sixth move that
  leaves no trace, or `n` was 44 to 46. Neither is found.
- The flags: literal flags are joined by `fold()` into one constant
  `0x9000040`. Retail has three `or` operations. Flags in locals give the
  three `or` operations, but only with `v = x | 0x40; x = v | f1 | f2;`.
  The form `x | 0x40 | f1 | f2` lets `fold()` put `0x40` beside `f1`, and
  cse1 then makes `0x1000040`.
- The flag locals set at the top of the loop body move (life 33). With
  `0x2C0` first among the constants, the moves are f1, f2, base, base,
  `0x2C0`, `0x1F0`. One move too many. 409 to 427 differences.
- Forms tried that did not change `n` (all 42): `for`, `while`, `do`,
  `do ... while (++i < 2)`, a pointer local `p = &D[i]`, `s16` temps for
  the computed fields, other spellings of the `unk4`, `unk8` and `unkC`
  values. A pointer step `p++` gives `n = 37` and no base movable (462).
- Other forms that do not work, by the rule: in-loop locals used after
  the loop (they move); flags set before the loop (only 3 moves, so
  `T = 49` at the first constant).
- A second difference: retail shifts the sign-extended `i` for
  `(i << 8) - 0xA0`. Our build shifts the unextended register. The form
  `i * 256 - 0xA0` is a little nearer (420 against 427).

## Not reached

`0x800DAE4C` (no draft), `0x800D9EA4` and `0x800D9344`.

# Round 8, lane `storage` (US, `JOB/SM.X`)

Counts are from `tools/match/try.py --aligned -q`.

## `WeaponStorage_Run` `0x800A32D4`: 180 to 3

Fixes, in the order that they were found:

1. List loop colour: call `Text_SetGlyphStyle` in each arm of the
   `if (buf[j] & 1)`. Do not put the colour in a variable. 180 to 101.
   Retail cross-jumps the two calls. The variable form kept one more
   pseudo alive, and global-alloc then kicked a local out of `s7`.
2. Case 1 (the two choice rows): no `y` variable. Write
   `D_80092170[4].unk6 = i * 0x20 - 0x10;` in the loop. Loop makes it a
   giv. 64 to 44 (with fix 3). `y` before the loop and `y += 0x20` gave the
   wrong order.
3. Tail: `j = (D_8008A774 * 8) & 0xFF;` in one statement. The two-statement
   split (`j = ... * 8; j &= 0xFF;`) was needed only while the stats block
   used `j`.
4. Tail `D_800931F8` loop: store `unk6` (the y from `D_8010D230[0]`) before
   the `unkC`, `unkD`, `unkE` colour bytes. 44 to 31.
5. Stats block: use a new variable `w` for the stock index
   (`w = buf[D_8010D230[0] + D_8010D230[1]]`), and index
   `gWeaponStats[w].unkX` directly in each statement. No pointer `e`.
   31 to 3.

Why fix 5 works: with `j` as the stats index, the temp `j << 1` of the
first `gWeaponStats[j]` got `s0` as a local. Global-alloc then gave `j` a
copy preference for `s0`. That preference went on through copies to the
case 3 `j + 1` pseudo and the `D_8010D230[1]` list start. They took `s0`,
and the switch join `%hi` pseudo went to `a0`. A new variable `w` has no
copies to those pseudos, so the chain stops.

Left (3): the tail keeps the full address of `D_8010D230` in `s1` across
`func_80035360`. Retail keeps only the `%hi` in `s0` and adds the `%lo`
again after the call. Tries that did not change it: `*D_8010D230`,
`(D_8010D230[0] - 5) * 16`, `-0x50 + ...`, `(s16)` cast, a chained
`unkC/unkD/unkE` store, the index sum written in other orders, removing the
unused `c` and `e` declarations. A scalar alias of `D_8010D230` by
`__asm__` name made it 13.

## `ReflectorStorage_Run` `0x800A4D80`: new draft, 7

Made from the weapon draft with the town.md differences, then these:

- The stats block has three rows, not two. Row `0xB0` is `unk4` (digits 2
  for the difference), row `0xC0` is `unk2` with label glyph `D_800E4850`,
  row `0xD0` is `unk6`/`unk8` as in the weapon scene. The weapon-only
  loops (`D_800E472C`, `D_800DDBA8`, `D_800E4F08[i + 7]` and the
  `unk4` class glyph) are not in this scene.
- The label table `D_800E47B8` is rows of 9 `s16`. The weapon scene uses
  rows 0 and 5; the reflector scene uses rows 3, 4 and 5, always as
  `[row][i + 1]`. `[0][i + 28]` gave a strength-reduced loop and the wrong
  code.
- One panel call differs: `func_8001AE4C(3, 0, 0x300, 0x100, 0, 0x38, 0x18,
  0x48, 0x10, 0x90, 0x80, ...)`. The weapon scene has `0x60` there. This
  one constant was 19 differences of reload-register order.
- The `0xB0` row difference is in a new variable `m`. With `k` there, `k`
  has 36 refs and goes before the tail pseudo that takes `s1`, so `k` gets
  `s1` and all the rows shift (56). With `m`, `k` gets `s2` as in retail.

Left (7) after the first run: the same `D_8010D230` address in the tail
(3), and `m` is in `s0` where retail has `s2` (4). Retail looks like one variable for both, with
`k` at a lower priority than ours. A forms search over `k` or `m` in each
of the four difference sites gave 7 at best. `j` or `n` in place of `m`
gave 48 and 50.

## Second run: the shared tail, by reading the passes

Where the two shapes part. Expand is the same for every global: a `high`
pseudo, then a `lo_sum` pseudo with a `REG_EQUAL` of the symbol, then a
load through it. This is true for `D_8010D230[0]`, `*D_8010D230` and
`*(s32 *)&D_8010D230` (dumped with `-dr`). The first cse pass (`.cse`)
joins the two sides of the call. After the call, the new `high` becomes
the old one, and the new `lo_sum` becomes the old full-address pseudo.
That pseudo then lives across the call in a saved register. Sched1 moves
its set to just after the call, but global-alloc still puts it in `s1`.

The rule. `cse_end_of_basic_block` in cse.c ends a cse path at a
`NOTE_INSN_LOOP_END`, but only in the first pass. With `after_loop` set,
the second pass ignores the note. After the first pass, the old
full-address set has no use left before the call, so it is deleted as
dead. The second pass then finds the old `high` but no register for the
`lo_sum`. So the `%hi` stays in `s0` across the call, and a new `lo_sum`
is made just before the load. That is the retail shape.

Notes on other passes that I read and ruled out:
- `update_equiv_regs` in local-alloc.c moves a set to its single use only
  when the `REG_EQUIV` value is equal to the set source. A `lo_sum` set
  has the symbol as its note, so the move never applies to it.
- `invalidate_for_call` in cse.c removes only hard registers and memory.
  Pseudos and constant addresses stay in the table across a call.
- The 1000-insn table flush in `cse_basic_block` cannot apply. The path
  from the label before the tail is about 60 insns.

Prediction: a loop end between the load before the call and the loads
after it gives the retail shape. Nothing else must change. Tests:
- `do { ... } while (0);` around the `unk6` store: 19. The tail is
  right, but the loop notes move the store in sched1.
- Around the stores and the call, or from `i = 1` to the call: 38. The
  tail is right, but `k` is then inside the loop, and the loop depth
  raises its refs. It takes `s1`.
- Around `lim = 100` and its `if`: 21. Around `lim = 100` only: 5.
- An empty `do { } while (0);` just after the `func_80035360` call: 0.
  It has no refs in it, so no priority changes.

`WeaponStorage_Run` is matched with the empty loop, tagged
`REFACTOR(weight)`. The original may be a debug macro that expands to an
empty loop in the release build.

## Second run: `ReflectorStorage_Run`, 7 to 4

The same empty loop after the call removes the 3 tail differences.

Left (4): the `0xB0`-row difference `m` is in `s0`, retail `s2`.
`pri.py --saved` gives these numbers:
- With `m`: `k` (83) has 31 refs, life 97, priority 1.28, and gets `s2`.
  `m` (87) has 5 refs, life 10, priority 1.00. It gets `s0`, because
  `s0` and `s1` are free in its life. In retail they are free there too.
- With `k` in that row: `k` has 36 refs, life 107, priority 1.68. It goes
  before pseudo 1715 (11 refs, life 21, priority 1.57). `k` gets `s1`, and
  the count is 53.

Retail most likely has one variable `k` for all four rows, at a priority
below 1.5714. With life 107 that needs 33 refs or fewer, 3 fewer than ours.
With 36 refs it needs a life of 115 or more, 8 more than ours. I did not
find the source fact that gives this. A forms search put `k` or `m` at
each of the six sites of `k` (list loop, colour, four rows). The best was
4. `j` or `n` in place of `m` gave 45 and 47.

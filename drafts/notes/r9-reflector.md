# Round 9, lane `reflector` (US, `JOB/SM.X`)

Counts are from `tools/match/try.py --aligned -q`. Priorities are from
`tools/match/pri.py --saved` (`floor_log2(refs) * refs / life`).

## `ReflectorStorage_Run` `0x800A4D80`: 4 to 0, matched

`make` prints `build/us/JOB/SM.X: OK`. The `.rodata` split is the jump
table at 0x248 to 0x260. The file name string at 0x238 stays in
`sm_rodata_238`, and the C names it `extern` (`D_8009D950`).

### What closed it

One variable `k` for all four rows (no `m`), as in the weapon scene, and
a weight block in the list loop:

```c
do {
    k = buf[j];
    for (i = 0; i < 12; i++) { ... }
} while (0);
```

Tagged `REFACTOR(weight)`.

### The rule

With one `k`, the order of global-alloc decides the rows. `k` (36 refs,
life 107, 1.68) goes before the `x` giv of the name loop (11 refs, life
21, 1.57). The name-pointer giv (1.83) takes `s0`, `k` takes `s1`, and
the giv takes `s2`: 53 differences. Retail has the givs in `s0` and `s1`
and `k` in `s2`.

flow.c counts `REG_N_REFS (regno) += loop_depth`, and the depth comes
from the loop notes. A `do { } while (0)` gives notes. Around the name
loop, it adds one to the depth of the loop and of its preheader, where
loop.c puts the giv inits and `k * 3`. The two givs go to 15 refs (2.50
and 2.14). `k` goes to 38 refs (1.78), still below them. So the givs
take `s0` and `s1` first, and `k` takes `s2`.

The block around the `for` only gave 8. The copy of the `j * 16` giv
into the `y` giv is in the preheader, so that giv got one more ref
(10 refs, life 72, 0.42). It then went before the `buf` pointer giv
(9 refs, life 70, 0.39), and the two swapped `s5` and `s6`. With
`k = buf[j]` in the block too, the load through the `buf` pointer is
also at the new depth. That giv goes to 10 refs, life 70 (0.43), and the
order is right again. Count 0.

### Other things measured (all with one `k`)

- Life of `k`: flow says 120 and sched1 makes it 107. Retail with 36
  refs would need 115 or more. Moving `g = 0x4D7;` before the set of
  `k` in rows `0xB0` and `0xC0`: life 107, 53. The `unk6` store after
  the colour stores: 106, 66. The negate in row `0xD0` after the glyph
  call: 107, 54. The `else g = 0x4D7;` of the last row written as the
  other rows: 103, 72.
- A chained `unkC = unkD = unkE = k;`: still 36 refs, 53.
- No variable in the list loop (`buf[j]` in place of `k`): 169.
- `m` in the list loop, `k` in the rest: `k` then takes `s1` (no
  conflict with the name-loop givs), 63.
- Refs cannot go down by a combine form: flow counts them before
  combine, and combine does not change `REG_N_REFS`. The flow dump
  (`-df`) gave the same 36 refs as the lreg dump.
- A separate `m` can only get `s2` if `s0` and `s1` are blocked in pass
  0 of `find_reg` (global.c). The locals in `s0` and `s1` in that row
  die before the set of `m`, and nothing that conflicts with `m`
  prefers them. So the retail form is one `k`.

## Exe `0x8001365C`: bounded try after the match, still 2

The two `lui` of `D_8008A828` and `D_8008A830` are in the wrong order.
In the sched1 dump, the `%hi` of `D_8008A830` is just before its first
store, and the `%hi` of `D_8008A828` is later, before its first store.
sched2 then keeps that order for the tie.

Tries, all with `--aligned`:

- `perm.py --move` over the 25 store lines (577 variants): 2 at best.
- Chained `D_8008A828[0] = D_8008A828[1] = w;`: 4. Both arrays
  chained: 10.
- `D_8008A828[1] = w;` first: 27. The `D_8008A830[1]` store first: 8.
- The `D_8008A828[0]` store before `D_8008A830[0]` (flips the `lui`
  pair), in 16 combinations with the `h`/`w` load order, the
  `D_8008A978[1]`/`D_8008A990[1]` order, the two `>> 1` stores and
  `D_8008A830[0] / 480` in place of `h / 480`: 23 at best. Local-alloc
  changes with the new sched1 order.

Next idea: find a form where the first consumer of the `D_8008A828`
`%hi` in sched1 is the `%lo` address of `D_8008A828[1]`, not a store.
Retail has that address early. Then the local-alloc order can stay.

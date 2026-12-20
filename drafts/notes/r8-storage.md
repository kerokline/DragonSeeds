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

Left (7): the same `D_8010D230` address in the tail (3), and `m` is in `s0`
where retail has `s2` (4). Retail looks like one variable for both, with
`k` at a lower priority than ours. A forms search over `k` or `m` in each
of the four difference sites gave 7 at best. `j` or `n` in place of `m`
gave 48 and 50.

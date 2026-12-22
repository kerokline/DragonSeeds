# Lane vh of round 14 (US, `JOB/VS.X`)

| Function | Start | End | Draft |
|---|---|---|---|
| `0x800C1594` (HUD) | 4 | 0 | `drafts/us/vs/800C1594.c` |
| `0x800BC248` (battle phase 5) | 10 | 0 | `drafts/us/vs/800BC248.c` |

All counts are from `try.py --aligned -q`. The plain count is also 0 for
the two drafts. `make` did not run in this lane.

## `func_800C1594`

### Cause

The load of `u` into `a3` before the last draw of each HP bar is not an
argument. It is what stays of `D_80092170[0].u += 0;`.

1. The front end folds `u += 0` to a load and a store of the same byte.
2. The load and the store are in all dumps up to `.greg` (12 stores of
   `u` in the function).
3. `reload_cse_regs` (`reload1.c`) runs after reload.
   `reload_cse_noop_set_p` sees that the memory holds the value
   already, and deletes the store (10 stores in `.sched2`).
4. No pass deletes the load, because `flow` ran before. The load pseudo
   gets `a3` because `v0`, `v1`, `a0`, `a1` and `a2` are in use.

With the 4-argument form, combine put the load into the write of the hard
register `a3`, and sched1 put it first. With `u += 0` the load is a
pseudo in sched1, and the index load goes first as in retail.

### Form that closed the rows

- Put `D_80092170[0].u += 0;` before `D_80092170[0].v += 0x10;` in the two
  blocks, and give three arguments to the calls (4 to 0). The other
  bar blocks have `u += 6; v += 0x18;`, so this is the same source line
  with another constant.
- The callees now have a usual prototype with three parameters. The K&R
  declarations are gone. Matched files declare the same three parameters.

No weight block.

### Rule

A load with no use in retail can be `x += 0` or `x = x` on a memory field.
Look for this before you add an argument to a call. The register is then
the first free one, and it can be an argument register by chance.

## `func_800BC248`

### Forms that closed the rows

1. Hit-loop top (row 161, 10 to 8). Use `D_800C7968[i]` in the test with
   no variable, and put `D_800EDC00 &= ~D_800C7968[i];` before the
   `D_80091DF8[i].unk20 +=` line. With this order cse keeps the mask in a
   register. After the `+=` line the mask loads again (29).
2. KO block, first test value (8 to 2 together with item 3). Load
   `D_800EEDF8[0].unk0` into a new local `h`, test `h`, and write
   `h = 0;` at the end of the player-0 block. The second test is a plain
   `if (D_800EEDF8[1].unk0 <= 0)`.
   - In cse2, the path around the player-0 block calls
     `invalidate_skipped_block`. The write of `h` there removes `h`
     from the class of the memory value. Thus the inner test loads
     again.
   - `flow` then deletes the dead write. `h` has one write and one block
     left, so local-alloc gives it `v1`. The second value is a temp and
     gets `v0`.
3. Quotient (2 to 0). `a = dmg / s0; D_800EDB38[i] = a;`. `a` has uses
   in other blocks, so global alloc gives it `a2`. A temp gets `v1`.

### REFACTOR tag

One: `REFACTOR(weight)` on `h = 0;`. It is not a `do { } while (0)`
block, but it is a dead store that is there only for cse2. The plain
source line is not known. `h = 0;` after the block (outside the `if`)
also gives 0.

### Tried for a plain form, not 0

All with items 1 and 3 in place unless a line says other.

- `h` with no dead write: 12. The same with `s0`: 12, `b`: 14, `hp` or
  `dmg`: 16.
- The dead write on an existing variable: `s0` 4, `b`, `hp` or `dmg` 6.
- `h = D_800EEDF8[1].unk0;` after the block as the dead write: 6.
- `D_8008A9B8 = h = 1;`: 12 (without item 3).
- The load of `h` before the store to `D_800EDB38[i]`: 9 to 16 (without
  item 3). The store removes the class, but the load then stays above
  the store.
- `D_800EDBA8[1][0]` in place of `D_800EDBB0`: no change.
- The lead of round 12 (a second jump to the label after the player-0
  block) was not necessary. I found no form for it.

## Symbol check

A script resolved each relocation of each object (symbol and addend) and
compared the field with the retail word.

| Function | Relocations | Symbols | Wrong |
|---|---|---|---|
| `0x800C1594` | 220 | 25 | 0 |
| `0x800BC248` | 173 | 43 | 0 |

The words with no relocation are equal in the two functions.

## Text that is wrong in other files

- `r11-vh.md`, step 1 and "For a landing": the "4th argument" and the K&R
  declarations. The two functions take three arguments.
- `r11-round.md`: "the dead loads of `0x800C1594` are a fourth argument of a
  call", and the item "A K&R declaration for a callee with a variable
  argument count". The drafts of round 11 that said "dead load" were
  correct.
- `docs/battle-systems.md`, "Draft of round 11 (4 differences)" for
  `func_800C1594`: the count is now 0.

## For a landing

- `0x800C1594`: 990 instructions, one segment (`vs_text_23E7C`), no
  `.rodata`.
- `0x800BC248`: 574 instructions. It is in `vs_text_1EB30`.

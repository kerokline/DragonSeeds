# tn-3: Tournament_Run (US 0x800ADF18, sm)

## Result
- `try.py --aligned`: 374 rows differ. Retail 7109 instructions, ours 7107. Not matched.
- All steps are written: setup, 0-39, default, bottom loop. No stubs.
- About 43 compiles (approximate: the first part was counted from a summary).
- Stopped after a batch of 5 variants gave no gain.

## Symbol check
- jal targets: 360 in retail, 360 in ours, same names in the same order.
- LO16 relocations in aligned row pairs: 677 checked (low 16 bits of symbol plus
  addend against retail). 3 differ. All 3 are pairs of different instructions in
  rows that already differ. Unpaired rows are not covered by this check.
- Script: `sym.py` in this folder (run from the repo root in WSL).

## Forms that lowered the count (before -> after)
- Opponent tables as `s16 [][8]`, indexed `[row][i*4+k]`, not flat: 1102 -> 862.
- Weight statement order `weight = ...; i = spread...; weight += Rng_Range(i+1);`: 862 -> 741.
- Outer `case 2: default:` on D_8010D230[1]: 692 -> 678.
- Step 17 colour: keep `n & 0xFF` in `weight`: 693 -> 624.
- Stats copied straight to unk36/unk38, no hi/lo locals: 624 -> 577.
- `col = D_800EF040[..].x;` as its own statement before Dlg_DrawText (4 places): 577 -> 561.
- Step 20/33 "best record" test as if / else if with the same body: 561 -> 535.
- Champion slot index in its own variable `slot`: about 500 -> 451.
- gBattleCtx[4] stored right after gBattleCtx[3]: tried, 561 -> 552 alone.
- LOAD_OPPONENT takes the spread row as an argument (step 30 passes `row`),
  flag tests written as `!(flags & m)`, `slot` for the short if-values,
  `goto` into the shared tail of steps 29 and 35: together 451 -> 374.

## Forms that made it worse or did nothing
- `switch` on u28.b.d in step 9 (if-chain is better): 714 -> 692 with the chain.
- Reuse of `row` for the colour value: 624 -> 693.
- hi/lo as s32: 598 (against 577). u16: 624.
- Dlg_DrawText x, y both as locals: 509, 510 (against 451).
- `-1, -1` through a local (`weight`, `col`, `col = -1` in the argument): 383 to 393 (against 374).
- `?:` for the 8/9 value: 376. `?:` for the 0x24/0x64 value: 374, no change.

## Odd forms in the draft (look again before a merge)
- The `goto`s in steps 29 and 35 are probably not the original source (guess).
  Case order or a shared tail may give the same code.
- `col`, `weight`, `slot` carry values that their names do not describe.

## Rows left (by step)
- Step 5, step 1/3 area: register for -1 (t0/t1) and the order of `li a3,-1` against the
  5th-argument store. The second kind repeats in steps 27, 33 and 35.
- Step 17: colour calculation register and delay slot; case 3 argument order; default
  store order.
- Step 18: register and `lui` order at the opening and in the opponent load.
- Steps 19, 21, 23: order of the x/y loads and argument set-up for Dlg_DrawText
  through D_800EF040.
- Step 20: order of the zero stores to gBattleCtx against the prize load; opponent
  load (a2/a3 swapped).
- Step 24: prize store register; opponent load.
- Steps 27, 33: register for the 9/8 value; register use in the battle setup
  (a0/a1 swapped).
- Step 30: the largest block (about 50 rows): opponent load from gWdcOpponents and
  the stats copy, scheduling and registers.
- Step 33: s-register for D_8010D1F8 / gSave after the champion code.
- Step 35: register for the 0x24/0x64 value.

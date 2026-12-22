# r14-tn: Tournament_Run (US 0x800ADF18, sm)

## Result

- Start: 374 rows. End: 0 rows, aligned and plain. Retail 7109
  instructions, ours 7109.
- GCC 2.8.1 and GCC 2.8.0 both give 0 for the final draft.
- Only `make` proves a match. This lane did not run `make`.
- About 360 compiles. About 300 of them were scripted order searches for
  the last 18 rows. This is more than the stop rule of the brief.
- The draft has no weight block and no `goto`.

## Forms that closed rows

| Count | Form | Why |
|---|---|---|
| 374 -> 328 | `tx = TABLE[i];` before `Dlg_DrawText(tx, 8, 0xB0, -1, -1)` | The load comes before the stack store in the RTL. Same form as `Training_Run`. |
| 328 -> 314 | One variable for both `-1` arguments (step 15, and the first two texts of step 33). `tx` also in steps 5 and 17. | The variable has more than one set, so it keeps its register. |
| 314 -> 248 | At `D_800EF040`: x, then y, then `tx`, each in a variable (steps 19, 21, 23) | Retail loads both bytes before the call set-up. |
| 248 -> 239 | Opponent stats in field order: `unk3A`, then `unk3C = 0`, then `unk3E`, and so on | Order of the stores. |
| 239 -> 227 | Step 9: record `0x00` = 0 gives `[6] = 1`, not 2 | The draft was wrong. |
| 227 -> 221 | Step 33: no store of `0x22` to `D_8010D1F8[1]` | The draft had a store that retail does not have. |
| 221 -> 164 | Step 30: the second spread term is the constant row 5, `gTournamentStatSpread[5][1]` | With `row` as the index, CSE shares `row * 16`. |
| 164 -> 157 | Step 17: a block local for `D_8008A774 * 8`, `n` for the pulse, and `species` for the colour | `species` then conflicts with `a2` and gets `a3` in all opponent loads. |
| 157 -> 150 | Steps 29 and 35: each case has its own fade check. No `goto`. | Cross-jump merges the checks. |
| 150 -> 106 | Step 21: the panel value 8 or 4 is in `my` (the y variable), not in `mx` | This changes the priorities. `mx` gets `t0` and `my` gets `t1`, as retail. |
| 106 -> 30 | `row` of step 18 in three statements. `row = gBattleCtx[3]` after the context stores in steps 20 and 24. `if`/`else` with two stores for 8/9 and 0x64/0x24. Step 30: `[5] = 0` after `[9]`. | Step 20 and 24: CSE makes the copy that retail has. |
| 30 -> 18 | Step 17: `gBattleCtx[5] = 0` first. Step 19: `unk6` before the three zeros. Step 24: `n = 2` after `row`. | Order of the stores. |
| 18 -> 0 | Steps 27 and 33: `gBattleCtx[4] = prize` directly after `gBattleCtx[3]` | See below. |

The last 18 rows were a swap of `a0` and `a1`. The constant 1 had
priority 0.138 in local-alloc and the prize value 0.143. The constant
0x1000D had 0.087. The position of the prize store changes the life of
the prize value, and then the constant 1 gets `a1`. The exact allocation
order after the change was not dumped.

With the prize store in this position, `unk6 = 2` can be at three
positions with the same count. The draft uses the field order.

## Symbol check

- A script compared each `HI16`, `LO16` and `26` relocation of the object
  with the retail words. 1973 checks, 0 errors, no unknown symbol.
- All 99 words of the jump tables agree with retail.
- The result is the same with GCC 2.8.0.

## Landing

- Text: `[0x10800, c, 800ADF18]` replaces `[0x10800, asm, sm_text_10800]`.
  The function is the whole segment.
- Rodata: the tables are `0x8009DCD8` to `0x8009DE63`, file `0x5C0` to
  `0x74B`. Add `[0x5C0, .rodata, 800ADF18]` and
  `[0x74C, rodata, sm_rodata_74C]` after `[0x598, rodata, sm_rodata_598]`.
- The strings `D_8009DCB8`, `D_8009DCC4` and `D_8009DCCC` stay extern.

## Forms to review

- `species` also holds the cursor colour in step 17, and `my` also holds
  the panel value in step 21. The count selected both.
- `row = gBattleCtx[3]` in steps 20 and 24. Step 30 uses `row = 5`.
- Step 21 writes byte 6 of `gBattleSetup` through `D_80084346` in one
  branch.

## For the docs

- `docs/tournament.md`, the entry checks: the doc is correct (record
  `0x00` = 0 gives line 1). The draft of round 13 was wrong.
- `docs/tournament.md`, step 33: the code does not write 34 to
  `D_8010D1F8[1]`. It writes `0x22` to `gBattleCtx[1]` only. Step 27
  writes 28 to both. The doc says "34 (through the battle)", which agrees.
- `docs/tournament.md`, the opponent rules and the type table: step 30
  reads the weight-hundredths spread (`[1]`) from row 5 (`0x800F12F4 + 0x52`). The table has 4
  rows by the doc, so this read is after its end. The other terms use the
  division row.
- `docs/tournament.md`, the C notes on step 21: the doc gives three paths
  that store 2. The C that matches has two branches.

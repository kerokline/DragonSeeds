# opus-vc notes: func_800BA3B4 (US JOB/VS.X 0x800BA3B4, battle phase 3)

Draft: 800BA3B4_opus.c (copy: best0.c). Start 126 (vc-2 draft). End 0.
Command: try.py ... --func func_800BA3B4 --image vs --aligned -q prints 0.
Without --aligned it also prints 0. 731 instructions on both sides.

## First review

The first-stage report was partly out of date. The CPU-loop register swap
(p in s2, report item 1) was not in the diff any more. The real open rows
were the help panel, the pad loop of player 1, the player-2 cancel and the
entry block.

## Steps that moved the count

1. 126 -> 54. `extern const Row24 D_8009E33C[]...`. Retail loads all four
   halfword row fields before the sprite stores, but the byte fields (u, v)
   after them. sched.c `true_dependence`: an unchanging read
   (RTX_UNCHANGING_P, from `const`) never conflicts with a normal store.
   The QImode rule of the same function does not apply here. So the table
   is const data.
2. 54 -> 52. `D_8009E33C` is `[][2]`, not `[][4]`. Retail multiplies
   D_800EEDF0 by 48 (3 << 4), ours by 96. The fixed row at +0x30 is
   `D_8009E33C[1][0].a`.
3. 52 -> 40 (perm.py, 720 orders). Sprite field order x, y, w, h, u, v
   in both row blocks.
4. 40 -> 26. Player-2 cancel writes `D_800EF890[1] = 4` (array element,
   in-struct) and not the scalar `D_800EF894`. The scalar store was free
   to move above the slot store. Same address; see the symbol check.
5. 26 -> 25. Meaning fix: the third `func_8001E1E8` call of the fixed
   panel passes (0, spr, 1, 1). Retail sets a3 from a2 (= 1). The draft
   had 0 as the last argument.
6. 25 -> 23 (perm.py --move). `w = 0x40` before `h = 0x18` in the first
   fixed-panel block.
7. 23 -> 18 (perm.py --move). `y = py + 4` before `v = 0x70` in the third
   fixed-panel block.
8. 18 -> 4. Player-1 pad value read into a local before the loop:
   `j = (u16)gPadPressed;`. Retail loads it before `i = 0`, so it was not
   a loop movable. loop.c `move_movables` lowers `threshold` by 3 for each
   move. With 2 fewer moves the constant 1 of the D_800EF890 store is
   "desirable" and goes out of the loop, as in retail. `j` (retail a1) is
   correct; `k` gave 25 and `pad` gave 9.
9. 4 -> 0. `extern s32 D_800EE0F0[];` read as `D_800EE0F0[0]`. Retail
   keeps the loads of D_800EE0F0 and D_8008D610[2] after the two zero
   stores to D_8008D610[17] and [27], but moves the lui/addiu up. So it is
   a memory dependence, not a priority. As an in-struct fixed MEM the load
   gets no exemption in `true_dependence` and conflicts with the stores.
   D_800EE0F0 is probably the first field of a struct or array (guess).

## Tried, no gain

- `const` on D_8009E3AC, D_800C7EC0, D_800C7F40, D_800C7F5C, D_800C7F64,
  D_800C7F6C, D_800C7F74, D_8009E39C: no change (52 each). Not kept.
- Entry block: all orders of the last 7 statements (perm.py, 5000 of
  5040): best 4. Forms with a local for [2], for the table value or for
  the index, `* 0x10001`, `30 * x`, chained zero stores: 4 or worse.
  do-while(0) around entry parts: 6 or worse (blocks the lui/addiu too).
- Swapping the two stores of the player-1 loop: 12 (hoists the 1, but the
  store order is wrong). Not kept.

## Symbol check

Done with a script over all 190 relocated rows of the final --all output
against the %hi/%lo/jal symbols of retail in asm/us/job/vs/vs_text_1C19C.s.
188 have the same name. The 2 rows at 0x800BA6F4 and 0x800BA6FC are
retail `D_800EF894`, ours `D_800EF890` with offset 4 (`D_800EF890[1]`).
That is the same address. The set of symbols in the draft is the set of
the asm (no extra, none missing). D_80088694/D_80088695 are used for the
two cancel reads, `D_80088690[4]`/`[5]` for the loop reads, as in retail.

## For a landing

- Text: US VS.X 0x800BA3B4 to 0x800BAF20 (0xB6C bytes, 731 insns),
  file offset 0x1CC9C to 0x1D808 in the overlay (from the asm).
- No switch, no jump table, no rodata of its own.
- No new header macro. The file declares its own types (GsSPRITE, Row12,
  Row24, LogRow, two struct views) and externs. GsSPRITE is also declared
  in other VS files; use the shared one if there is one.
- No REFACTOR(weight) block.

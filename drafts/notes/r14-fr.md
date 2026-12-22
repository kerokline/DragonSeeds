# Lane fr, round 14: Forest_Run (US JOB/SM.X 0x800B5EDC, image sm)

Draft: `drafts/us/sm/800B5EDC.c`. Start 4. End 0 (`try.py --aligned -q`, and
0 without `--aligned`). Size: 2212 and 2212. About 30 compiles.
Only `make` proves the match. This lane did not run `make`.

## Cause of the 4 rows

- Retail sets `li s5,56` after the hoisted base of `gWildDragonForms`.
- `loop.c` (`strength_reduce`) puts the start of a reduced giv after the
  insns that `move_movables` moved. So in retail the glyph y is a giv of the
  row counter. It is not a variable that the code steps (`y += 0x10`).
- Round 11 tried a giv, but through a copy or with a constant start. Both
  forms are wrong:
  - `n * 16 + 0x38` has a constant addend. Then `(n * 16 + 0x38) << 16` is
    also a giv, and `loop.c` can reduce the shift too. Retail has the shift
    in the loop.
  - `y = yy` or `yy = py + n * 16` as a statement: 24 to 89.
- When the addend is a register, the product of that register and 65536 is
  not a legal invariant in `simplify_giv_expr` (case `MULT`, then `USE`). So
  the shift is not a giv. The `.loop` dump shows this: the y givs have
  "mult 16 add (reg y)", and no giv has the shift.
- The retail code after the loop has the same register: `li t1,56`, then
  `t1 - 124`. So the register is a local that holds 0x38.

## Form that closed the rows

- `y = 0x38;` one time before the loop, and `y + n * 0x10` in each of the
  three glyph calls. No `y += 0x10`. 4 to 0.
- The x argument `x + i * 8` has the same form, and its shift also stays.

## Simpler forms that also give 0 (all are in the draft)

- One `s32 y` replaces `y`, `y2` and `py`. Sub-state 5 has the same form.
- `y - 0x78 + D_8010D1E0 * 16` replaces `py + (k = D_8010D1E0 * 16 - 0x78)`.
  The local `k` and its weight tag are gone.
- `D_800DDBA8[c][j]` replaces the byte offset `c * 14`.

## Weight form that stays

- `REFACTOR(weight)`: the byte offset `c = row * 24` for `D_800DFA00`, in
  sub-states 3 and 5. Forms that do not match with the new y:

| Form | Count |
|---|---|
| `D_800DFA00[c][i]`, sub-state 3 only | 7 |
| `D_800DFA00[c][i]`, sub-state 5 only | 7 |
| `D_800DFA00[c][i]`, both (also as a struct row, or `*(D[c] + i)`) | 14 |
| `D_800DFA00[c * 3][i]`, both | 46 |
| `[][3][12]` with `[c][0][i]`, both | 46 |
| `D_800DFA00[0][c * 12 + i]`, both | 58 |
| `c *= 12`, then `[0][c + i]`, both | 74 |

- Other forms that do not match: the sixth argument `y` for `0x38` (23),
  `0x38 + n * 0x10` in sub-state 5 (41) or in sub-state 3 (40).

## Symbol check

A script applied each relocation of our object with the addresses in
`build/us/job_sm.elf` and the main ELF. It compared the result with
`build/us/JOB/SM.X`. All 2212 words are equal, and no symbol is missing. The
160 bytes of `.rodata` are also equal, with the object linked at 0x8009DE80.

## Landing

- Text: `[0x187C4, c, 800B5EDC]` replaces `[0x187C4, asm, sm_text_187C4]` in
  `config/job/sm.us.yaml`. The next segment is `[0x1AA54, c, 800B816C]`.
- Rodata: the handoff is correct. Add `[0x768, .rodata, 800B5EDC]` after
  `[0x598, rodata, sm_rodata_598]` and before `[0x808, .rodata, 800B8558]`.
- `jtbl_8009DE80`: offset 0x768, 24 words, 0x60 bytes.
  `jtbl_8009DEE0`: offset 0x7C8, 16 words, 0x40 bytes. The sum is 0xA0, and it
  ends at 0x808. There is no other rodata and no pad. The `.rodata` section
  of our object is 0xA0 bytes, with 8-byte alignment.
- `D_8009DE74` (0x75C) stays in `sm_rodata_598`. It is `extern` in the C.

## Wrong in a doc

- `docs/forest.md` line 4 gives `sm_text_10800.s` as the asm file. The
  function is now in `sm_text_187C4.s`.
- `docs/HANDOFF.md` lines 105 to 112 say that there is no plain C form for the
  4 rows. The form above closes them.

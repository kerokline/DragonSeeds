# opus-tr: Training_Run (US JOB/SM.X 0x800B8EF0, image sm)

Draft: `800B8EF0_otr.c`. Start 180 (tr-1 draft). End 0, aligned and plain.
Size: ours 2974, retail 2974. Count command: the one in the brief.
Backups of each step are beside the draft (`v180_start.c`, `v143.c`,
`v126.c`, `v123.c`, `v119.c`, `v95.c`, `v76.c`, `v74.c`, `v68.c`, `v62.c`,
`v49.c`, `v18.c`, `v13.c`, `v10.c`, `v0.c`; `v0b.c` is the final file).

## Steps that moved the count

1. 180 -> 153 -> 143. Step 31 text with `D_8010D234 == 7 ? 0x26 : -1`.
   Retail computes the fifth argument first (`t0`) and stores it in the
   call delay slot. A block local for the value, and the text pointer read
   into `tx` before the call. With `tx` read first, the stack store comes
   after the load in the RTL, so sched1 keeps it last.
2. 143 -> 129 -> 126. The four sites with `li t0,-1; move a3,t0`
   (steps 15.3, 15.5, 17, 25). One function-wide variable `col`, set to -1
   before `tx = TABLE[...]`, and passed as both arguments. It must have
   more than one set, or it gets REG_EQUIV and reload loads the constant
   again. Then post-reload cse makes `move a3,t0`, as retail.
3. 126 -> 123. Step 3 text with table bytes: read `[1]` before `[0]`.
4. 123 -> 119. Step 2 greeting, first branch: `if (!(C50 & 1)) D200 = 0;
   else D200 = 2;`. Our build cross-jumped the first branch into the third.
5. 119 -> 95 -> 76. Step 31.5 digit rows. Pointer locals `pi = &it`,
   `w = W`, `pd = digits` (in that order; retail keeps them in s2, s3, s0),
   `i = digits[6]` (the loop counter, so s1), and
   `x = 0xFA0; if (i != 0) x = i + 0x5B6;`.
6. 76 -> 74. Step 31.4: retail stores the SPECIAL value to `W[11]` and the
   SPEED value (x 15 / 10) to `W[12]`. The tr-1 draft had them the other
   way. See "For the docs" below.
7. 74 -> 68. Step 23: `if (W[4] <= 0) W[4] = 0; else { dec: ... }`.
8. 68 -> 62. Picture loops (steps 0 and 17): `for (i = N, rp = ...; ...)`.
   Retail sets the counter before the base.
9. 62 -> 49. Step 3 text with table bytes: the fifth argument is `col`
   (the same variable as in step 2): `ta = p[0]; col = p[1]; tx = ...`.
10. 49 -> 18. Step 29, reflector part. sched1 moved `cls = 0`, `k = 1`
    and the hoisted table base above the record stores. Retail keeps them
    after the `unk78` store. A weight block around the `unk78` store and
    `cls = 0` (loop notes stop sched1). Tagged `REFACTOR(weight)`.
11. 18 -> 13 -> 10. Step 29: `j = gSave[0].rec.unk75;` after the first
    `func_8004A140` call, and `j` in the second loop test. Retail loads the
    byte once into a2. `col`, `ta`, `i` give t0 (13); a new variable gives 35.
12. 10 -> 2. Step 29 tail: `gStoryState` as `extern s32 gStoryState[]`,
    written `gStoryState[0] = 0x10009`. The array store is MEM_IN_STRUCT,
    so `output_dependence` (sched.c) keeps it after the gBattleCtx stores.
    The scalar and the `*(s32 *)&pair` forms let sched1 move it up (the
    cast is a NOP_EXPR, so the MEM is not in-struct).
13. 2 -> 0. `gBattleCtx[1] = 30;` right after `gBattleCtx[0]` (the
    `perm.py --move` list showed this one).

## Tried, no gain

- Block-scoped `m = -1` with the table read inside the call: cse folds it
  (184). `m` as the fourth argument only: 180.
- Ternary as if/else with two calls: 176.
- All 16 orders/inline forms of `ta`, `tb`, `tx` at the step 3 sites:
  best 123 (ta loaded straight into a3).
- `rp = gBattleCtx` (multi-set pointer) for the tail: 151.
- Weight blocks in the gBattleCtx tail: 51 to 99.
- `perm.py 895:5` on step 29 gave 38, but by a false gain (the block got
  worse, only the size became equal). Not kept.
- `perm.py --move` on the battle setup block: moving the byte store of
  gBattleSetup first gave 67, a false gain. Not kept.

## Symbol check

Every `%hi`/`%lo`/`jal` symbol of Training_Run in
`asm/us/job/sm/sm_text_1B7D8.s` is in the C, except aliases:
`D_8008A77A` (= `D_8008A778.unk2`), `D_80092194` (= `D_80092170[1]`),
`D_80160004` (the literal `0x80160000` base, read at +4), and the four
jump tables. The C has no extern that the asm does not have (the unused
`D_80160000` extern was removed).

## Landing notes

- Text: the function is the whole segment `sm_text_1B7D8`
  (0x1B7D8-0x1E650, 2974 insns). `[0x1B7D8, c, 800B8EF0]` replaces
  `[0x1B7D8, asm, sm_text_1B7D8]`.
- Rodata: the strings at 0x838-0x857 (`D_8009DF50`, `D_8009DF5C`,
  `D_8009DF68`, `D_8009DF6C`) stay extern in the C. The four jump tables
  are 0x858-0x937: `jtbl_8009DF70` (0x858, 32 words, step switch),
  `jtbl_8009DFF0` (0x8D8, 8 words, step 3), `jtbl_8009E010` (0x8F8,
  6 words, step 15), `jtbl_8009E028` (0x910, 10 words, step 31).
  Split `[0x858, .rodata, 800B8EF0]` and `[0x938, rodata, sm_rodata_938]`
  after `[0x838, rodata, sm_rodata_838]`. `D_8009E050` at 0x938 is used by
  `800BCD6C.c`. The try.py row for the step 3 table reads `.rodata+0x80`,
  which agrees with this order.
- `gStoryState` is declared `s32[]` in this file only.

## For the docs

`docs/training.md`, "The result screen (step 31)": the table gives SPEED
at `D_8010D230 + 0x2C` and SPECIAL at `+ 0x30`. Retail (US) stores the
SPECIAL value (record 0x5A/0x5C x `[12]` / 100) to `+0x2C` and the SPEED
value (record 0x52/0x54 x `[10]` x 15 / 10 / 100) to `+0x30`. The match
proves it (step 6 above). Sub-step 5 draws rows 0, 1, 2 from words
[10], [11], [12], so row 1 gets the SPECIAL number and row 2 the SPEED
number (from the code; the row labels in the template were not checked).

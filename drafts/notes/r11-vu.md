# opus-vu notes: func_800B82C0 (US, JOB/VS.X 0x800B82C0)

- Start count: 96 (draft vu-1, aligned). Final count: 0, aligned and not aligned.
- About 12 compiles, plus two forms.py runs (24 and 36 variants).

## Review of the rows at the start

- All 96 rows were in the 5 POLY_FT4 fill loops, as vu-1 and vu-3 said.
- Their report was right, but it had two causes, not one.
- Cause 1: retail loads the clut constant once before the outer (m) loop.
  0x2E and the tpage stay at the outer-loop level.
- Cause 2: register order. Retail puts the giv (q * 40) in v1 and the
  counter in a0. It puts the outer counter in a2 and the sext of i in a1.

## Steps

1. 96 -> 57. Each fill loop indexes the table with `n * 2 + m`, where
   `s32 n = i;` is set just before the loop.
   - Measurement: the .loop dump. In move_movables (gcc-2.8.1 loop.c, near
     the "halved since already moved" print) insn_count doubles for each
     movable that was moved once before. So only the first 5 movables of
     the outer loop pass the threshold test.
   - With `i * 2` (s16 i) the outer loop has 5 movables before the clut:
     the high and lo_sum of the table, and sll 16, sra 16, sll 1 for i * 2.
     The clut was the 7th, "not desirable".
   - With an s32 n, n * 2 is one insn. The clut moves; 0x2E (next) does not.
   - Without n (block locals kept) the count is 42.
2. 57 -> 22. One s32 inner counter for each fill loop, not one `b` for all 5.
   - Measurement: pri.py. The shared `b` had refs 75, life 85, pri 5.29,
     so it took v1 before the giv (pri 4.09). Each separate counter has
     pri 2.65, so the giv takes v1 first.
3. 22 -> 0. One s32 outer counter for each fill loop too.
   - Measurement: pri.py. The shared `a` (pri 2.36) took a1 before the
     sext of i. A counter for each loop lets the sext temp take a1.
4. Clean form, still 0: a macro `POLY_FILL(tbl, idx, cnt, clut, tpage)`
   with block-scope locals `n`, `m`, `q` and `p`. So the separate pseudos
   come from the block scope, not from ten named counters.
5. Prototypes made the same as src/job/vs: `func_8009FAC0(void)`, the first
   argument s16 or s32 as each callee's src file has it. Still 0.

## Tried, no help

- All 24 orders of the four stores of the fill body: 96 is the best (the
  draft order). Other orders give 101 to 196.
- `n = i * 2` with `[n + m]`: 203 or more. `[a + i * 2]`: no change.

## Type of the argument

- arg0 goes only to callees whose src prototypes take `u8 *arg1`. So it is
  a `u8 *`. The draft uses `u8 *arg0`.
- A draft with `s32 arg0` (and s32 second arguments) also gives 0, so the
  type does not change the code.
- src/job/vs/800B9308.c declares `void func_800B82C0(s32 arg0);` and passes
  its s32 arg1. A landing can keep that line (other file), or change it to
  `u8 *` and cast `(u8 *)arg1`. Both compile the same; check 800B9308 with
  make after the change.
- func_800AFE8C, func_800B05DC, func_800AE240, func_800AE380 and
  func_800AE5E4 have one argument in src, but retail sets a1 = arg0 before
  each jal. The draft declares them with two arguments (comment in the file).

## Symbol check

- All %hi/%lo/jal symbols of the function in asm/us/job/vs/vs_text_1ABA8.s
  (55 names) equal the D_/func_ names of the draft. None missing, none extra.

## For a landing

- Text: VS.X file offset 0x1ABA8 to 0x1BBF0 (0x1048 bytes, 1042 insns).
  The next function, func_800B9308, is already in src.
- No jump table and no rodata of its own. No new header macro: POLY_FT4,
  Struct_800EE5B8 and POLY_FILL are local to the file.
- No REFACTOR(weight) tags.

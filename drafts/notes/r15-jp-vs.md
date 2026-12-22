# Round 15, lane r15-jp-vs (JP disc, 2026-12-22)

## Battle_DrawArena, US 0x800C276C, JP 0x800C0BA8: ported, 33 to 0

- `try.py` gives 0 on both discs. `make VERSION=jp check-job_vs` and
  `make check-job_vs` both print `OK`.
- JP differences in `src/job/vs/800C276C.c`:
  - The macro `ARENA_ROW(n)`. On US it is `D_800EE660[n]`. On JP it is a
    statement expression that puts the row address in a local first.
  - Case 2 adds 0x8000 before `s << 13`, with no test of the battle phase.
- Config: `[0xF40, .rodata, 800C276C]`, `[0xF44, rodata, vs_rodata_F44]` and
  `[0x25070, c, 800C276C]`.
- Names in the VS map: `D_800C9198`, `D_800EE640`, `D_800EF0F8`, and
  `D_800EE660` in place of `D_800EC248_jp` (no C file used the old name).
- `func_80034744 = 0x80032D3C` and `func_80038B70 = 0x80037168` are exe names.
  The orchestrator moved them to `config/symbol_addrs.jp.txt` at the landing.

## Cause

- The r14 draft set `r1` (row j + 1) first. That order is wrong. `loop.c`
  makes the reduced values in the opposite order to the source. The retail
  slots are row j + 1, row j, `j * 88`, so the source uses row j first.
- The inner loop must move nine values: five for `j * 88`, two for the address
  of `D_800EE660`, and the two row sums. The threshold is then too low for
  `&col` and for `D_800EF0F8`.
- The address of `D_800EE660` moves only if its life is 7 insns or more. The
  first use of row j + 1 must thus be after the first test.
- Each row sum must be a value of its own, and then `i * 4` is added. A plain
  `D_800EE660[j][i].vx` adds `i * 4` and `j * 88` first.
- The middle loop doubles its insn count for each value that moved before.
  Three such values keep `&col` in the loop. A local for the array address
  is not one of them.
- A named pointer for row j + 1, set in the test, gives the correct slots but
  `loop.c` does not reduce it. The pointer must be new in each use.

## Forms tried (JP, aligned count)

- Row and cell pointers at the top, r0 first: 253 to 287.
- A local for the array address: 200 and more.
- `r1` set in the test, with a row pointer for row j: 92.
- A row pointer for row j and `({ ...; })` for row j + 1: 0.
- The same with an inline function `RowBelow(j)` for row j + 1: 0.
- `({ ...; })` for both rows: 0. This is the form in `src/`. On US it gives
  444, so the macro has one form for each disc.
- An inline function with the row number as its argument: 177 to 290.

## Lessons

- Read the order of the stack slots from the end: the last slot is the first
  reduced value in the source.
- When a pointer has the correct sum but does not move out of the loop, try a
  statement expression or an inline function. Each use then has a new value.
- `jpport.py seg` refuses after `rodata` has added the name of the file. Add
  the `c` line by hand.

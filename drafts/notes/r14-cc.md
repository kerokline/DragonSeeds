# Lane cc: VS 0x8009FCE0, effect 2 and the maspsx `nop` (US)

Copy: `build/match/r14d-cc/work.c`. Effect 2 is equal to retail, with registers
and spill slots. The function is not matched. This lane added no weight block.

| | Start | End |
|---|---|---|
| Effect 2 (loose / strict) | 0 / 4 | **0 / 0** |
| Effect 5 | 2 / 15 | 2 / 15 |
| Effect 6 | 20 / 31 | 20 / 31 |
| Effect 7 | 3 / 6 | 3 / 6 |
| Whole function (`try.py --aligned -q`, GCC 2.8.0) | 87 | **81** |
| Same, with the maspsx patch below | 83 | **77** |
| Frame | `0x310` | `0x310` |

`build/match/r14d-cc/work_cb.c` is the lane cb copy (25) with the same change.
It is at **19**, and at **15** with the maspsx patch. Only effect 5 is open there.

## Effect 2: the form

In loop 3, the shifted products go in two local `s16` variables before the
stores: `x_2d = PX * KS >> 12; y_2d = PX * Q >> 12;`, then `.vx = x_2d;` and
`.vy = y_2d;`. The four vertices use the same form.

## Effect 2: the cause (`global.c`, `sched.c`)

- The two products are global pseudos with 4 weighted references each. The
  priority is `floor_log2(refs) * refs / life`. The first one gets `t0`.
- With the old form, `PX * KS` has life 15 and `PX * Q` has life 14. Thus
  `PX * Q` gets `t0`. Retail has the opposite.
- The first store needs the high part of the address of `D_800EB8F8`. With the
  old form this `lui` comes before the first `>> 12`, in the life of `PX * KS`
  and of `PX * Q`.
- With the variable, the shift comes before the address in the insn order. The
  first scheduler pass then puts the `lui` after the first `>> 12`. The first
  life is 14, and the second stays 14.
- With equal priorities, the lower pseudo number is first. Thus `PX * KS` gets
  `t0`, as in retail.

## Other forms with the same count

The object code does not decide between these forms.

- A variable for the first product only, or for the first vertex only.
- `s32` variables, for the first vertex only.

## Forms with no gain

- All 1680 valid orders of the `py_2d` set and of the six stores of the first
  two vertices.
- The operand orders of the products (63 variants), and casts of a factor.
- A variable for the product without the shift.
- Other places and orders for the sets of `KS`, `Q`, `e2s_2a` and `e2c_2a`.
- The function-wide `tx` and `ty` (effect 2 goes to 7 rows or more).
- `s32` locals for the two vertices or the four vertices (18 rows or more).

## maspsx: a `nop` that is not written

- ASPSX 2.30 and later keep two instructions between `mflo` or `mfhi` and the
  next `mult` or `div`. The maspsx fixture `aspsx/fixtures/mflomt.yaml`
  records this from the real assembler.
- maspsx counts one instruction between them as two when `uses_at()` says that
  it expands through `$at`. The load pattern `l[a-z]+` also matches
  `lui $22,%hi(sym)`. A `lui` is one instruction, so the `nop` is necessary.
- Retail agrees. In all functions of the eight images of the two versions, no
  `mult` or `div` comes less than two instructions after an `mflo` or `mfhi`.
  In JP `JOB/VS.X`, the JP twin of this function has the same `lui`, `nop`,
  `mult`.
- The pinned commit has the error, and the newest upstream commit
  (`2ef6e9cd`, 2026-11-27) also has it.
- Patch: `build/match/r14d-cc/maspsx-lui.patch`. It changes one pattern, and it
  adds one unit test. All 165 unit tests pass.
- Comparison: all 542 files in `src/`, for the two versions, with the
  `Makefile` settings of each file. The object bytes and the assembler text are
  the same with the two copies of maspsx (`allf.py`).

## Checks

- Effect 2 has the same 275 relocations, in the same order, as the base copy.
- I did not run `make`. I did not change the installed maspsx or
  `tools/setup.sh`.

## Changes outside my block

None.

## Lead for effect 5

A variable for a shifted product moves the `lui` of the store address, and this
changes a life by 1. Look for equal or almost equal priorities in the first
ring loop.

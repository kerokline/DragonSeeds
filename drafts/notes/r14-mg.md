# r14-mg: MuscleGame_Init (US JOB/SM.X 0x800D9680)

Result: 0 differences (`try.py`, plain and `--aligned`), 521 = 521.
Start: 64 (`--aligned`). Compiles of variants: 6. `make` not run. JP not
tried. No weight block.

## Rows at the start

All 64 rows were in retail index 352 to 418, as `r13-mg.md` says. The cause
was not the store order of `D_8010DE18`. The statements of `D_8010DE18` and
of `D_8010DB78[0]` were already correct.

## Cause (measured with `pri.py` and the `.lreg` dump)

1. Retail has the base of `D_8010DB78` in `v0`. The draft had it in `v1`.
2. `local-alloc.c` gives registers in the order of priority. In the draft
   the constant 0x40 (8 references, life 16) had priority 1.50. The base
   (26 references, life 86) had 1.21. Thus the constant got `v0` first,
   and the base could not use `v0`.
3. sched2 then made the large difference. It moves a store earlier when
   the next constant needs the same register. The wrong registers thus
   changed the order of the `D_8010DE18` stores also.

## Form that closed the rows (64 to 0)

The fields of `D_8010DB78[1]` in this order: 0, C, 8, A, E, F, 10, 12, 4, 6,
then the 14/15/16 chain of [1], then the chain of [0].

The colors are now far from the store of `unk8`, which uses the same 0x40.
The life of the constant is 32 and its priority is 0.75. The base gets `v0`
and the constant gets `a0`, as in retail.

How the order came from the retail rows: sched2 keeps the source order of
the stores that use the same constant register. It pulls a store up only
if a later insn needs that register. The stores with no such insn kept the
order 0, A, E, F. The other groups agreed with the field order.

## Variants

| Order of `D_8010DB78[1]` | Count |
|---|---|
| 0, C, 8, A, E, F, 10, 12, 4, 6, chains (in the draft) | 0 |
| C, 0, 8, A, E, F, 10, 12, 4, 6, chains | 0 |
| 0, C, 6, 8, A, E, F, 10, 12, 4, chains | 14 |
| C, 6, 8, 10, 4, 0, A, E, F, 12, chains | 14 |
| 0, C, 8, A, E, F, 10, 12, chains, 4, 6 | 19 |
| 0, C, 4, 6, 8, A, E, F, 10, 12, chains | 37 |

The code does not decide between the first two orders. The draft uses the
first, because `D_8010DB78[0]` also starts with `unk0`.

## Lesson

A block of store-order rows can be the result of one register choice. Find
the first register that differs, and compare its priority with `pri.py`.
Do this before a search of store orders.

## Correction to `r13-mg.md`

The lead there was a search on the `D_8010DE18` [1]/[0] and `D_8010DB78`
lines. Only the `D_8010DB78[1]` block was wrong. Retail stores
`D_8010DE18[0].unkF` early because of sched2, not because of the source.

## Symbol check

The 57 `%hi`, `%lo` and `jal` references of the object are the same as in
the asm, in the same order.

## Landing

- Text only. US SM.X file offsets: start 0x3BF68, end 0x3C78C (the `c`
  segment 800D9EA4 starts there).
- `config/job/sm.us.yaml`: `[0x3BF68, asm, sm_text_3BF68]` becomes
  `[0x3BF68, c, 800D9680]`. The function is the only one in that segment.

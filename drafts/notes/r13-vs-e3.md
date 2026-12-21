# Lane e3-b: effect 3 of func_8009FCE0 (US VS.X 0x800A30F0-0x800A3B50)

Draft: `8009FCE0_e3-b.c` (same text as `best.c`).

State of other blocks: the skeleton (effects 7, 8, 9 written, others not).

- Loose: 92 (first compile 128).
- Exact: 246.
- Retail block: 664 instructions.
- Compiles: about 13 try.py runs. Stopped after 4 or more runs with no gain.

## Forms that lowered the loose count

- `n = k - k / m * m` (retail has mflo, mult, subu; `k % m` gave mfhi).
- A separate local `c = D_800EC118[i][k]` for the two table indexes in the draw loop.
- A local `a = D_800ECA10[i] & 7` for the three products in the restart branch, set before `n`.
- `k` (not `t`) for the `0x32 / D_8008D5E8[i]` quotient and its clamp (101 to 92).

`k % m` in the last state gives 89, but the opcodes are wrong. Not used.

## Rows that are left

- Whole function: reloads of `i` from 0x1F0, `obj` from a different slot,
  spills of `w` (0x2D0) and of `100 * i` (0x2B8), a product spill (0x2E0),
  hoisted table bases in other saved registers, `li` and `move` setup rows
  at the window start.
- Order noise: the `lhu`/`andi`/`sll` of `D_800ECA10[i] & 7` is scheduled
  later than retail; a `mult` one row off.
- Shape: no real difference of opcode, constant or branch found.

## Symbol check

The set of `D_` and `func_` names in the body equals the set in the retail
range. Uses checked by hand: table D030 to ECBD8 (x), D210 to ECCA0 (y),
D3F0 to ECD68 (z); vx, vy, vz of D_8008C7E0 to EC378, EC540, EC608;
D_800C6930 scale by `D_800ECA10[i] & 7`; D_800C6944 step scale;
D_800C6958 radius; D_800C691C colour. Constants: 0x32, 10, 0x1F, 0x28,
0x400, 0x2E000000, 0xFFFFFF.

## Guesses

- Types: `D_8008D030/D210/D3F0` as `[2][60]` pairs of `u16` (only the first
  half is read here); `D_8008C7E0` as `SVECTOR [2][10]`; the fighter
  arrays as `[2][50]` (from the 100-byte stride).
- `D_800ECA10` is the frame timer, `D_800EC118` the age of each particle.

## Changes outside the marker pairs

None. Only the E3 FILE pair and the E3 BODY pair. No new locals.
The body uses the existing `t`, `k`, `n`, `w`, `z`, `r`, `px`, `py`, `a`,
`c`, `p`, `obj`, `otz`. It has a label `e3end`.

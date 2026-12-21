# Round 9, lane `jp` (JP disc, 2026-12-20)

Method: measure each of the three open `JOB/SM.X` ports, read the RTL
dumps (`dump.py`, plus `--cc1-flags=-dR` for the sched2 dump), then the
GCC 2.7.2 pass, and predict the form. The counts are from
`tools/match/try.py --version jp --aligned -q`. All addresses are JP
unless the text says US.

## NameEntry_Update, US `0x800BCF50`, JP `0x800BAE08`: ported

- The kx start must come after the hoisted `arg2 + ky` in the insn order
  before sched2. `move_movables` (loop.c) puts a moved insn just before
  the loop note, so after every `for` init. But `strength_reduce` emits
  the start of a reduced giv after the moved insns. So kx must be a giv
  of `i`, not a counter of its own.
- `arg1 + (kx = i * 14 + 0x54)` gives this order. The kx giv is
  replaceable. Shape count (`--loose`): 7, all from one register swap.
- `arg1 + (i * 14 + 0x54)` with no assignment: 159. fold joins `0x54`
  with `arg1`. `kx = ...;` as its own statement: 140.
- The swap: in global allocation, the new kx giv (refs 11, life 14,
  priority 2.357) went before `i` (refs 138, life 411, priority 2.350).
  Retail has `i` in `s1` and kx in `s2`. Other variable names for kx,
  `do`/`while`, operand orders: all 134.
- A one-level weight block on `i = 0`: refs 139, but life 413, priority
  2.356, still 134. Two levels (`do { do { i = 0; } while (0); }
  while (0);`) on the first `i = 0` of the up-button block: 0.
  `REFACTOR(weight)`.
- The `w = 0x1000` local of round 5 stays. Retail keeps 0x1000 in `s7`.
  Tagged `REFACTOR(count)`.

## Tournament_DrawPanel, US `0x800B4E2C`, JP `0x800B2E78`: ported

- sched2 (dump with `-dR`): the zero store gets an anti dependence on the
  load of `D_8010D230[8]`, because sched1 put the load first. So the
  sched1 order decides.
- sched1: the store and the load are independent. `init_alias_analysis`
  (sched.c) gives the base pseudo of `D_8010D230` its known value, the
  symbol, because it is set once with a `REG_EQUAL` note. Then
  `memrefs_conflict_p` sees a stack address against a constant address,
  and finds no conflict.
- sched1 schedules backwards. The load waits one cycle for its delay.
  In our build the only ready insn at that point was the zero store, so
  the store filled the load delay. The `D_800F0C4C` address insns came
  after the `D8 * 6` chain in the RTL, so they were placed earlier.
- Prediction: if the table address insns come before the chain in the
  RTL, they are ready late and fill the load delay, and the store stays
  before the load. `tb = D_800F0C4C;` after the `w` test, with
  `row = tb + D_8010D230[8]`: 0. `(row1 = (tb = D_800F0C4C) + ...)`
  for the first row only: 0 too. `tb` set before the `w` test: 53.
- JP symbols, from the relocations: as round 7 listed them.

## Records_Run, US `0x800A6804`, JP `0x800A4CF4`

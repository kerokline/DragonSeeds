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

## Records_Run, US `0x800A6804`, JP `0x800A4CF4`: ported

- Start: 1. Retail keeps the outer giv `&gSave + j * 5` in `s1` and adds
  0xD64 in each outer pass. Ours started the giv at `gSave + 0xD64`.
- Rule 1 (loop.c, `strength_reduce` and `simplify_giv_expr`): the add of
  0xD64 must set a register that is not a giv. A user variable that is
  set in other places too (`n_times_set` > 1) is never a giv. A fresh
  local is a giv, and as a user variable it pays `copy_cost`, so it is
  "not worth while" (17).
- Rule 2 (fold and `plus_constant`): with `&gSave` in the sum, fold or
  `plus_constant` joins 0xD64 with the symbol, in every spelling tried
  (13 to 16). A pointer local `p = (u8 *)&gSave` stops this.
- `p` set before the loops, `v = (s32)(p + j * 5) + 0xD64`: the giv part
  matched, 18 left. The inner loop then had 4 moved insns, not 5.
  `move_movables` lowers the threshold by 3 for each move. The y sum
  `y + j * 0x38` then met `threshold * savings * lifetime >= insn_count`
  (64 insns in the inner loop) and moved out, so it got a copy in each
  outer pass. In the 1-left form it was "not desirable" after 5 moves.
- Fix: set `p` in the inner loop test itself,
  `(v = (s32)((p = (u8 *)&gSave) + j * 5) + 0xD64) + n`. Its two insns
  are movables of the inner loop: 6 moves before the y sum, which the
  loop dump then calls "not desirable". 0.
  The same with `w`: 0. With `t`: 13. `(j * 5 + (p = ...))`: 0.
- Other tries: a biv pointer `p += 5` (25, the 0xD64 goes into the load
  offset); `c = 0xD64` in a local (14 to 27); `(t = (s32)(p + j * 5) +
  0xD64)` with `p` set before the loop (25).
- JP rodata: the jump table is at file offset 0x4C0 to 0x4E0 (searched
  by its words). `D_800E4680_jp` is the JP address that the map already
  names `D_800E4680` (from `0x800A18AC`), so the file uses that name.

## Rules found this round (GCC 2.7.2 source, held on Cygnus 2.7.2)

- `loop.c`, `move_movables`: the threshold falls by 3 for each moved
  insn. A set added to the inner loop (a user pointer set inside the
  loop test) can keep a later sum in the loop.
- `loop.c`, `strength_reduce`: the start of a reduced giv is emitted
  after the moved insns. A counter written as a giv of the loop index
  gets its start after the hoisted values.
- `sched.c`, `init_alias_analysis` and `memrefs_conflict_p`: a base
  pseudo set once with a `REG_EQUAL` symbol is a known constant, so a
  load through it does not conflict with a stack argument store.
- `sched.c`: sched1 schedules backwards and fills a load delay with a
  ready insn. sched2 then keeps the order of a store and a load that
  sched1 made (anti dependence after reload).

## Second run: ReflectorStorage_Run, US `0x800A4D80`, JP `0x800A34F0`: ported

- Twin: `twins.py --c src/job/sm/800A4D80.c --version jp` gave
  `0x800A34F0` (0.943, 1537 insns). It calls the same functions in the
  same order, and it writes `gSave.unk29D` and `unk395` at the JP
  offsets (0x10 lower, as in the weapon scene).
- The US C at JP: 258. The `VERSION_JP` forms of `WeaponStorage_Run`
  (`src/job/sm/800A32D4.c`) brought it to 32. These forms are: the
  shorter save struct, no confirm and no "cannot swap" dialog (`RS_SELL`
  is 3), one refusal copy for each test, 8-glyph names 12 pixels apart,
  and the sell price at (0x48, 0xB0).
- The last 32 were the stats panel, read from the diff:
  - `D_800E47B8` has rows of 5 on JP (rows 3, 4 and 5 give offsets 32,
    42 and 52). The label loops have 4, 3 and 2 glyphs at
    `i * 16 + 0x10`.
  - JP draws a glyph from `0x800E0354` (`D_800E0354_jp`) where US
    draws the constant 0x54.
  - The price label: 3 glyphs at `i * 16 + 0xC0`, the number at 0xF8,
    and the unit glyph at 0x118, as in the JP weapon scene.
  - Count 0.
- Weight blocks, measured on JP: without the name-loop block, JP is
  still 0. Without the empty block after `func_80035360`, JP is 3. Both
  stay, because US needs both. No new weight block for JP.
- JP has no jump table, so there is no `.rodata` split. The string
  `D_8009D950` is at JP `0x8009BFD8`, in `sm_rodata_43C`.

## Third run: TownMap_Enter

`TownMap_Enter`, US `0x800A15A4`, JP `0x800A0090` (`JOB/SM.X`). Ported.
`try.py --version jp --aligned` gives 0. `make VERSION=jp` and `make`
print OK for all eight images of each disc.

- Twin: `twins.py --c src/job/sm/800A15A4.c --version jp` gave JP
  `0x800A0090` (score 0.846). The JP symbol was already in the region
  map. The calls and the jump table of 8 words confirm it.
- The US C at JP gave 70 differences. Two causes:
  - The save flag is at 0x228 on JP, not 0x238. This agrees with the
    TownMap_Run notes (`r8-jp.md`): the save struct is 0x10 shorter
    before 0x228.
  - JP case 0 has no loop. It loads one more picture with a fixed
    rectangle (x 0x280, y 0x100, w 0x280, h 0x1C0), fills only entry 0
    of `D_8008D830`, sets `D_8008A778` to 0x10002 and returns. It does
    not read `D_800E4DB0`.
- A plain JP case 0 under `VERSION_JP` gave 0 at the first try. So JP
  does not need the US forms of case 0: the second set of `base` and
  the one-pass loop. The question of `reload_cse_regs` in Cygnus 2.7.2
  did not come up, because the JP case 0 has no `base` problem.
- JP needs the `do { func_800168F4(...); } while (0);` blocks of cases 1
  and 7, the same as US. Without them, JP gives 10.
- Config: `[0x4558, c, 800A15A4]` and the rodata split
  `[0x470, .rodata, 800A15A4]`, then `[0x490, rodata, sm_rodata_490]`.
  `jpport.py rodata` refuses after `seg` has added the name, so add the
  rodata lines by hand, or run `rodata` first.
- JP symbols added: the four file names `D_8009D8D4` (0x8009BF74),
  `D_8009D8E0` (0x8009BF80), `D_8009D8EC` (0x8009BF8C), `D_8009D8F8`
  (0x8009BF98), and `D_800E48C4` (0x800E0440).

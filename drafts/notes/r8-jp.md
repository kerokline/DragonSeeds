# Round 8, lane `jp` (JP disc, 2026-12-20)

Method: port the two new US matches first, then the open JP drafts. The
counts are from `tools/match/try.py --version jp --aligned -q`. All
addresses are JP unless the text says US.

## Ported

- `JOB/SM.X` US `0x800A0040` `TownMap_Run` (JP `0x8009EE30`). The twin
  calls the same functions and writes the same globals. JP differences:
  - The save struct is 0x10 bytes shorter before `0x228` and 0x10 more
    before `0x348` (data).
  - The first window of the second `func_8001AF50` call is the `Rest_Run`
    JP window (constant).
  - The panel button is 0x10, not 0x20, and panels 1 and 2 have no back
    test (logic).
  - JP draws one help panel, only for panel 0 (logic).
  - The date is the `Rest_Run` JP form: four label glyphs, the year as
    digits, then three numbers with `func_800BF5CC` (text).
  - The place markers are at VRAM y 0x1A8 and v 0xA8 (constants).
  - Rodata split `[0x428, .rodata, 800A0040]` (the jump table).
- `JOB/VM.X` US `0x8009E290` (JP `0x8009C718`). See "Scheduler tie after
  a call". JP `0x800A8734` is now `D_800AAD58`, its US twin. The old
  `D_800A8734_jp` line is gone. No C file used it.

## Records_Run, JP `0x800A4CF4`: 1 left

- The JP screen has 6-glyph names, a 0x24-byte record at save offset
  `0xB24`, title rows of 9 glyphs 12 pixels apart, and a date drawn as
  numbers. The draft holds the whole file with these as `#ifdef`s.
- The grid loop needs the giv `&gSave + j * 5`. A cast of that sum to
  the save struct gives it (2 left). An integer sum in `t` then moves the
  0xD64 out of the load (1 left).
- Left: retail starts the giv at `gSave` and adds 0xD64 in each outer
  pass. Ours starts the giv at `gSave + 0xD64`. In our RTL the
  expansion of the address joins `gSave` and 0xD64 into one constant,
  and the outer loop then reduces that sum as one giv.
- Tried with no gain: a pointer set before the inner loop, a block local
  pointer, 2D casts, `(u8 *)&gSave + j * 5` with `+ 0xD64` in many
  places.

## Scheduler tie after a call (sched.c)

- In a block that holds a call, the insns after the call all get the
  same priority in sched1. `rank_for_schedule` then keeps the original
  insn order. So the order of expand decides.
- `get_inner_reference` and `expand_expr` (COMPONENT_REF) expand the
  base object first. For a global, the base address goes into a register
  before the index multiply is expanded. Every pointer and integer form
  of the address gives the same order.
- To get the index first, emit part of it before the base. In VM
  `0x8009E290`: `(o = arg1 * 4, p = D_800AB290, p[arg1].unk1C == 2)`.
  The assignment emits `arg1 << 2` first. Then `p` loads the base. cse
  then joins the `arg1 << 2` of the index with `o`. This gives the
  retail order: shift, base, add, shift. `o = arg1 << 2` does not work:
  only the multiply form is joined.

## SM `0x800BCF50`, JP `0x800BAE08`: 2 left

- The block is after a code label, with no call. sched2 gives the arg2
  reload, `kx = 0x54` and `i = 0` priority 1. Then the insn order before
  sched2 decides.
- Retail needs this order before sched2: `i = 0`, the arg2 reload,
  `arg2 + ky`, `kx = 0x54`, then the pointer copy. Ours has `kx = 0x54`
  before `arg2 + ky`. loop.c puts the hoisted `arg2 + ky` after the for
  inits.
- `for (i = 0, yy = arg2 + ky, kx = 0x54; ...)` with a new local `yy`
  gives the retail order. But the shift of the s16 argument then stays
  in the loop (5 left). The shift alone has savings 1, which loop.c
  rejects.
- `yy = arg2` and `yy + ky` in the call: cse joins `yy` with `arg2` (2).
- No `kx` (`arg1 + (i * 14 + 0x54)`): 159. The saved registers move.

## Tournament_DrawPanel, JP `0x800B2E78`: 2 left, not changed

- sched1 data: the load of `D_8010D230[8]` and the store of the zero
  argument are independent. `true_dependence` finds no conflict: the load
  is in a struct, from a varying address, and not QImode, and the store
  is to the stack. The load has the longer chain, so it goes first.
- For the retail order the store must have a higher priority, or the
  load must depend on it. A QImode or a not-in-struct load would make
  the dependence. Round 7 tried the not-in-struct read.

## Rules measured in the GCC 2.7.2 source

- `sched.c`, `rank_for_schedule`: priority, then the class against the
  last scheduled insn, then insn order (LUID).
- `sched.c`, `true_dependence`: a store and a load do not conflict when
  one is in a struct with a varying address and not QImode, and the other
  is not in a struct with a fixed address.
- `expr.c`, `expand_expr` COMPONENT_REF: the base object is expanded
  before the variable offset.
- `loop.c`, `simplify_giv_expr`: a giv can be built from another giv, but
  not from a register made by loop optimization.
- `loop.c`, `strength_reduce`: a giv is ignored when lifetime, threshold
  and benefit are small against the insn count of the loop.

## Second run

### WeaponStorage_Run, JP `0x800A1CC8`: ported

- `twins.py --c` gave `0x800A1CC8` (0.942). The US source gave 271 there.
- Save struct: JP fields before `unk239` are 0x10 shorter, and `unk324`
  is 0x10 shorter too. Two `#ifdef`s in the struct fix 20 rows.
- JP has no confirm dialog for the swap and no "cannot swap" dialog.
  The switch has four cases (0, 1, 2 and sell as 3), so cc1 uses a chain
  of compares, not a jump table. The JP object has no `.rodata` at all:
  the file name string stays in `sm_rodata_43C`. A `.rodata` split there
  breaks the link (undefined string symbol).
- Names are 8 glyphs, 12 pixels apart. The stats panel has other loop
  counts, x positions and label rows (rows of 25 `s16`, not 45). One
  label glyph is a load (`D_800E0352_jp`), not the constant 0x54.
- The empty `do { } while (0);` after `func_80035360` is needed on JP
  too. Without it: 3.
- Last 16 rows: the refusal store used a fresh `%hi`/`%lo` where retail
  stores through the switch's address register `s2`. Then jump2 joined
  our refusal with the swap's last store, and one instruction was gone.
- Prediction from `cse_end_of_basic_block` (cse.c): a block is on a cse
  path from the switch only through a fall-through, or a label with one
  use after a barrier. One shared refusal has three jumps into it, so
  cse starts it fresh. A refusal copy for each failed test is a
  fall-through of its test, so each copy knows the switch register.
  After reload the four copies are the same, and cross-jumping makes one
  of them. Result: 16 to 0.

### Records_Run, JP `0x800A4CF4`: still 1

Bounded try on the giv start. Counts of the forms:

- A pointer local for the row (`base = (u8 *)&gSave + j * 5;` before
  the inner loop, then `->unkFD4[n]`, `base[n + 0xD64]`,
  `(base + 0xD64)[n]`, or the field address in `base`): 25 to 30. The
  0xD64 goes into the load offset, and the new local moves registers.
- `base += 5` as the outer step: 26.
- An assignment inside the test that holds `&gSave + j * 5`
  (`v = ...`, `t = ...`): 13 to 17. The giv is then only `j * 5`, and
  `gSave` is added in the loop.
- Two nested assignments (`(t = (v = ...) + 0xD64) + n`): 15. The
  retail add of 0xD64 is there, but the giv is wrong as above.
- The best form stays the first-run form (1).
- The rule: the outer giv must be `gSave + 5 * j` with no user variable
  in it. The 0xD64 must come from an insn that loop.c makes in the inner
  loop (a moved invariant), so that the outer loop cannot fold it into
  the giv. Every C form that I found either folds the 0xD64 at expand
  time or puts a user variable in the chain.

### Tournament_DrawPanel: not changed

- No new try. The zero store must get a priority equal to or higher than
  the load of `D_8010D230[8]`. In our sched1 nothing after the store
  depends on it except the call.

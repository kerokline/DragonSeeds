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

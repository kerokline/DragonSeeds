# Round 7, lane `jp` (JP disc, 2026-12-20)

Method: read the GCC 2.7.2 pass first, then derive the C form. The
counts are from `tools/match/try.py --version jp --aligned -q`. All
addresses are JP unless the text says US.

## Ported

- Exe US `0x800187F4` (JP `0x80017990`). JP has no `D_800884DC &= 1`.
  The words at `0x8016000x` have the same address on both discs. splat
  names them, so they need no JP map line.
- `JOB/SM.X` US `0x800C1D68` `WeaponShop_Buy` (JP `0x800BF694`). See
  "Jump threading" below.

## Jump threading (jump.c, `thread_jumps`)

- `thread_jumps` runs right after cse1. It joins branch B1 with branch B2
  after the target of B1 when the insns before both branches match back
  to that label.
- It does not thread when a code label is between the target and B2, or
  when a MEM is volatile, or when a register is a user variable
  (`REG_USERVAR_P`).
- It also needs the last use of each B2-side register in the B2 block
  (`regno_last_uid`). That data comes from the `reg_scan` before cse1.
  After cse1 joins a later load with the B2 load, the data is stale, and
  the jump threads.
- Fix in `0x800C1D68`: `s16 on = D_8010D29C;` as a block local, and test
  `on`. The local is a user variable, so the jump does not thread. Tagged
  `REFACTOR(count)`.
- A volatile read stops the threading too, but the load is then `lhu`.
  A volatile HImode load goes through `movhi`, and combine does not join
  the sign extension into it. A statement expression does not help.

## Tournament_DrawPanel, JP `0x800B2E78`: 2 left

- JP has another layout (other x offsets) and other branches in the
  `arg8` and `arg6` blocks. The draft holds a whole JP body.
- JP table addresses, from the retail code: `D_800F0B54` = `0x800E9DCC`,
  `D_800F0C4C` = `0x800E9EC0`, `D_800F0C88` = `0x800E9EFC`,
  `D_8010D244` = `0x800FC5F4`. `jpport.py syms` gave `0x800F0208` for
  `D_800F0C88` while the body did not match. Do not trust it then.
- Pair table address: retail computes `D8*6 + base`, then adds `D7*2`
  with the offset first. `fold` and the ARRAY_REF expansion
  (`get_inner_reference`) join `D8*6 + D7*2` into `(D8*3 + D7)*2`. A 2D
  `extern`, a struct of 3 pairs and `(&D[D8*3])[D7]` all give the joined
  form. The ARRAY_REF expansion always builds `base + offset`.
- What works: an integer sum with a row local that is set once:
  `*(u8 *)(D7 * 2 + (s32)(row1 = D + D8))`. One local for each call. A
  local that is set three times is not local to local-alloc, and global
  allocation gives it `a3`.
- Digit loop: the loop.c rule of `r7-loop.md` holds in 2.7.2 too. Without
  `yy = y + 0x18` at the top of the body, `D_800F0B54` moves (2 moves)
  and then `D_8005AC58` moves. With `yy` and the US `(x = n * 16 + 0x18)`
  form, it matches.
- Left: at `0x800B36EC` retail stores the zero argument before it loads
  `D_8010D230[8]`. Ours loads first. sched1 says "launching ... before"
  the store, to fill the load delay. A read that is not "in struct"
  (`*(s32 *)(u32 *)(D + 8)`) does not fix it, and cse then joins the two
  `D8` loads (58). The `w` forms change nothing.

## The 157 and 171 counts (TM `0x800A35E8`, VM `0x800A5FB4`)

- The drafts are not stale. Retail keeps `player` in `s4`, and ours in
  `s5`. The register swap changes almost every row.
- TM: 145 changed rows, and 137 of them differ only in registers or
  offsets. 6 rows are retail-only and 6 are ours-only.
- VM: 164 changed rows, 158 of them register-only, 5 retail-only and 2
  ours-only.
- The earlier lanes counted structure only. Both numbers are correct
  for their method.

## Not changed

- VM US `0x8009E290` (JP `0x8009C718`): 2. Our RTL loads the base of
  `D_800AB290` before the index `arg1*40`. Retail has the index first.
  sched breaks the tie by insn order (`rank_for_schedule`). Pointer and
  integer forms of the address change nothing.
- SM US `0x800BCF50` (JP `0x800BAE08`): 2. The `arg2` reload goes before
  `kx = 0x54` in retail. With `i * 14 + 0x54 + arg1` and no `kx`, the
  reload is in the retail place, but the induction variable starts at 0
  (5). Other places for the `kx` start change nothing.
- SM US `0x800CD6C4` (JP `0x800CAE80`): 3. Seven orders of the
  `unk4` sum tried. None is better.

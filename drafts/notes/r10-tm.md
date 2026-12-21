# opus-tm notes: TM func_800A20F8 (US, JOB/TM.X step 3, the exchange)

Draft: 800A20F8_opus.c (copy: best35.c). Start: 199 (tm-3 draft).
Final: 35 (retail 922 rows, ours 922). About 40 compiles.

## Steps that moved the count

1. 199 -> 122: the draw loop (state >= 12). The menu color stores are an
   if/else with three stores in each arm (not a ternary into `c`), and the
   sprite argument is `&D_80092170[6]` (not D_80092248).
   Rule: cse.c `cse_end_of_basic_block`. A ternary is a branch around one
   set, so `-fcse-skip-blocks` carries the path through it. Then cse1 shares
   0x1E0 between the two func_8001AE4C calls, and loop.c hoists the shared
   pseudo (s8). With two arms that end in a barrier and a two-use join
   label, the path stops. Each call gets its own 0x1E0, nothing is hoisted,
   and cse2 shares only the second one with the call after the loop (s4).
   The row address `s0 + s2` is formed again in each block, as retail.
   The s8 save is gone. `&D_80092170[6]` gives s7 = s1 + 0xD8.
2. 122 -> 155 (worse first), then -> 105: three function-wide variables
   i, j, k are used again in all parts. Retail register map: i = s2
   (loops of the start block, slot of player 0 in case 12), j = s3 (clamp
   of field 0x6F, slot of player 1, draw-loop counter, glyph inner
   counter), k = s0 (clamp of field 0x75, form value of loop 2, glyph outer
   counter). That is why the clamps are in saved registers: the variable
   lives across calls in other parts. The clamp compares are `(u32)j >=
   100`. Loop 1 uses its own pointer `p`; loop 2 uses `r` (retail keeps the
   loop-2 address in a0, so it is not the loop-1 pseudo). The form test is
   the tm-2 nested-if form with a goto to the shared store (two slti).
3. 105 -> 58: k must have the highest priority of all saved pseudos (it
   gets s0 before p and before the two glyph givs, which have pri 2.54 and
   2.36; k had 25 refs, life 60, pri 1.67). Measured with pri.py. Two
   do-while(0) weight blocks (loop-1 clamp of k, and the whole loop-2 form
   block) raise k to 33 refs, pri 2.75. Then k = s0, p = s1, i = s2,
   j = s3, D_800A8B50 step = s4 in loop 1, and the glyph loops and the
   exchange slots take the retail registers too.
4. 58 -> 52: the table index is `D_800A817C[p[0x348] + p[0x349] * 6]`
   (load of 0x348 first in the sum; retail `addu v1,v1,v0`).
5. 52 -> 35: the second set of start stores goes through pointers:
   `q = &D_80092028[1]; q->... ; d = &D_80091DF8[1]; d->...`. Retail forms
   base + 8 and t1 + 0x50 in registers. With `[1].field` the offsets fold
   to 10/12 and 0x68. Pointers for the [0] set too were worse (156): the
   D_80091DF8 base then is not shared with the loop-2 giv in t1.

## Tried, did not help

- Loop 2 address as an inline expression (no `r`): 199.
- Glyph outer counter as i: 133.
- The form test as if / else if with two stores (no goto): 202.
- Only one of the two weight blocks: 83 (k 30 refs, pri 2.0).
- E10 store: `D_80091DF8[0].unk18 = ...`, casts, `* 1024 >> 12`, a block
  local `t` for the call result or for the shifted value: all 35.
  `/ 4096` gave 34 but adds rows (false gain, not kept).
- First record copy: about 10 address forms of `tmp = gSave[0].rec[i]`.
  Forms with one sum (`(u8 *)gSave + i * 0x82 + 0x320` and the like) give
  53 (src computed in one register, final as src + 0x80). The others give 35.

## Symbol check

Every %hi/%lo/jal symbol of the function in asm/us/job/tm/tm_text_3700.s
is in the draft, or is an alias at the same address: D_80084670 =
gSave + 0x320 and D_80085670 = gSave + 0x1320 (Save struct), D_800A8AD0 =
D_800A8AC0[1], D_8008A77E = D_8008A77C + 2 (both declared), D_800A8B14 =
D_800A8B10.unk4 (both declared), D_80091E10 / D_80091E60 = D_80091DF8[n] +
0x18 (declared and used by name). `&D_80092170[6]` is 0x80092248 (retail
s7 = s1 + 0xD8). D_800922B4 is used by name, as retail. The unused
extern D_80092248 is removed. jtbl_8009D8C0 comes from the switch.

## What is left (35)

1. Cases 3 and 9 (8 rows): retail does `sll v0; sra v1` right after
   func_800340D0, then the func_80019E44 args, then `lui v0` and the store
   in the jal delay slot. Ours does the args first, `lui v1`, and the
   shifts into v0. A sched1 order and local-alloc difference; no source
   form found.
2. Case 12, first record copy (27 rows, registers only): retail base
   (gSave + i * 0x82) in v0, src in a0, the and-test in v1. Ours base a0,
   src v1, and-test v0. Measured in the .greg dump: the local and-result
   (pseudo 464) takes v0 in local-alloc, so the global base pseudo (461)
   conflicts with v0, and src (463, higher priority) takes v1. For the
   retail map the base must hold v0 during the and-test at local-alloc
   time, which the current RTL does not allow (the base is used in both
   loop paths, so it is global). Same open problem as the Biobank_Cells
   exchange in the pilot. Lead: a form of the source address that makes
   the final-src (base + 0x3A0) come from a pseudo that local-alloc sees
   as block-local, or that removes the and-test pseudo from block 58.

REFACTOR(weight) tags: two, both on k (lines 160 and 189 of the draft).

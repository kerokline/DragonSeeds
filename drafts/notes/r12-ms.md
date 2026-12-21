# opus-ms notes: func_800D9EA4 (US JOB/SM.X 0x800D9EA4)

Result: 0 differences (try.py --aligned, plain, and --aligned --loose).
Draft: 800D9EA4_oms.c. Start: 126 (copy of ms-2). About 25 minutes.

## Steps that moved the count

1. 126 -> 18. The modulo form. In the sched dump of ms-2, `r = x % 24`
   used the user variable r as the target of the quotient too (pseudo 80
   set twice: srl then subu). So q and r had one register (a2). Retail
   has q in a0 and r in t0, the same register as the loaded unk8: the
   remainder is a fresh pseudo that local-alloc ties to the dying input.
   That is what a plain `x % 24` expression gives. Change:
   `r = gMiniGame.unk8;` and `D_8010CE38[r % 24]` (and CE68, CE98) in
   each index. CSE merges the 12 uses into one multu. This also fixed the
   D_8010DBC0 base register (a2) and the DCC0 flag order (lw of unk8 now
   after the DCC0 flag store). The matched sibling src/job/sm/800D8C38.c
   writes the same index as `D_8010CE98[D_8010AE48 % 24]`.
2. 18 -> 4. D_8010DDA0 field order. The rows were the li of the shared
   constants (-0x70, 0x80, 0x3A0) placed by sched2. An interleave search
   (my inter.py: the six v0-chain stores in retail order, merged with the
   six other stores in retail order, 924 variants) gave the natural field
   order: C, 4, 6, 8, A, F, E, 10, 12, 1E, 1C, 20.
3. 4 -> 0. D_8010DDF0 field order (perm.py 52:6, full): C, 4, 6, 10, 12.
4. 0 -> 0. Replaced the three macros of ms-2 (SETF/SETG/SETH with a
   block temp) with plain statements: `X.unk0 |= 0x40; X.unk0 |= 0x8000000;`
   (and `|= 0x8000000; |= 0x40000000;` for D_8010DCC0, one `|= 0x8000000`
   for the [1] sprites). forms.py showed that every mix of the block-temp
   form and the `|=` pair gives 0. No macro, no weight block.

## Tried, not kept

- Moving the `r =` line around the DBC0/DCC0 blocks with the old form:
  101 to 339. Moving one 0x80 store before r: 53, but it loads 0x80
  early (false gain).
- SETG with 0x40000000 first: 53/62, but it swaps the two `or`
  instructions (false gain).
- A local `flag = 0x8000000` with `x | (flag | 0x40)` (ms-3 form) or
  `x | flag | 0x40000000`: 4 at the end state, so not the original form.

## Symbol check

All 20 extern symbols of the draft equal the %hi/%lo symbols of the asm
(set diff empty). The order of the %hi/%lo references in our .s equals
the order in asm/us/job/sm/sm_text_3BF68.s for this function (diff empty).

## Landing

- Text only, no rodata, no jump table. File offsets (US SM.X): start
  0x3C78C (0x800D9EA4), end 0x3D218 (0x800DA930, which is already the
  `c` segment 800DA930).
- config/job/sm.us.yaml: after `[0x3BF68, asm, sm_text_3BF68]` add
  `[0x3C78C, c, 800D9EA4]`. The asm segment keeps 0x800D9680.
- The draft has a local `Unk8` typedef, as src/job/sm/800D8924.c and
  800D8C38.c do. No new header macro.

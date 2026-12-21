# mg-1: MuscleGame_Init (US JOB/SM.X 0x800D9680)

Result: 64 differences (try.py --aligned), 24 with --loose, 521 = 521.
Start: 453 positional (the draft header said 420 aligned). About 40
compiles (most were script variants). Stopped at the stop rule.
Draft: 800D9680_mg-1.c. make not run. JP not tried.

## Forms that lowered the count

1. sg-1 loop forms (three `|=` statements with f1, f2 set after `unkC`) and
   setXY4 polygon order: 364 (first compile). The loop now has the retail
   movables; the n = 42 problem is closed.
2. After the loop, every flag update as separate `|=` statements (not
   `x | 0x40 | 0x8000000`), and each sprite block in the order
   C,4,6,flags,E,F,8,A,10,12,1E,1C,20: 170.
3. D_8010DE18[1] block then [0], each with its flags first: 169.
4. D_8010DC50[2] and [1] in the order C, flags, 4, 6; D_8010DC50[0] in the
   order flags, C, 4, 6: 65.
5. D_8010DB78: `unk14 = unk15 = unk16 = 0x40;` chains, with the chain of [0]
   inside the [1] block, after the chain of [1]: 64.

## Forms that made it worse

- D_8010DF18[0] unk6 before unk4 (in the 169 state): 179.
- D_8010DE18[0] block before [1]: about +20 to +30.
- Writing D_8010DE18 in the retail store order (unkF of [1], unk4 of [1],
  unkF of [0], then the rest), flags at the end: 87.
- DB78[0] in the order C,4,6,0,E,F,8,A,10,12: 71.

## Rows left

All in one block: retail indexes 352 to 418 (the D_8010DE18 and D_8010DB78
stores and the start of the next block). Everything before and after is
equal, registers too. Retail stores DE18[0].unkF (0xB0) third, before the
lui of D_8010DB78; ours stores it later, after unk2C/unk2E/unk8/unkA of [1].
The later rows are store order in the DB78 block (the order of the
constant loads and of the rgb bytes). Flag position variants (before, inside
and after the DB78[0] stores) gave 64 or more.

## For the next lane

Try perm.py or a store-order interleave search (as r12-ms step 2) on the
DE18 [1]/[0] and DB78 lines only. var*.py in this folder generate the
variants from gen.py + gen2.py.

## Symbol check

The %hi, %lo and jal references of the object equal the asm as a multiset
(57 = 57, no extra, no missing). The order of the references was not
compared.

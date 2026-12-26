# Refactor targets

Status: **measured**, US and JP rounds 4 to 20 (2026-12-19 to 2026-12-26). Each row is a place where
the matching C has a form that exists only to make the compiler choose the
retail registers or the retail order. The form is correct C, and the
function matches. But the original source probably had something else
there: a macro, an inlined function or a different expression. Each row is
a place to look again.

The owner accepts these forms in a match (2026-12-19). The rule is: try
plain forms first, then tag the form in the C, and add a row here.

## Tags

A comment on the line above the form gives its kind. Find all of them with
`grep -rn "REFACTOR(" src`. There are 70 tag lines after round 20.

Round 20 (2026-12-26) compiled the plain form of each row again on both discs. The
number of differences is in the row. It is the masked count of `tools/match/try.py`. "Aligned"
is the count of `try.py --aligned`, where a form with another length does not make all later rows different.

| Tag | The form | What it changes |
|---|---|---|
| `REFACTOR(weight)` | A weight block, `do { x = ...; } while (0);` | It adds about one weighted reference to `x` for each level, so `x` gets a higher priority in register allocation ([`matching.md`](matching.md), round 4). Its loop notes also stop the scheduler from moving an insn across it. |
| `REFACTOR(count)` | A plain form that changes a reference count or a life: a statement split in two, a copy of a parameter, a variable used again, two equal `case` bodies | The same priority, with no loop notes |
| `REFACTOR(volatile)` | A read through `*(volatile T *)&` of a plain global | cse cannot keep the address or the value, so the code loads it again |
| `REFACTOR(layout)` | A `do { ... } while (0);` around code that is not a loop | It stops a pass from moving a block. It is not about register priority. |
| `REFACTOR(view)` | A cast at the use of an object of `include/exe.h` or of an overlay header, to read it with another type | The access keeps the width or the address form of retail. The shared declaration stays the only one. |
| `REFACTOR(order)` | A sum with `+ 4 - 4`, or `base + (offset + n)`, on a pointer | The value does not change. The compiler adds the offset first, so the operands of the `addu` have the retail order. Milestone 3 of the native build added these in place of integer sums ([`native-plan.md`](native-plan.md)). |
| `REFACTOR(sptr)` | An address in a variable of the type `sptr` (`include/common.h`), not in a pointer | The compiler puts a pointer first in a sum. Retail has the address second, and no pointer form gives that. The type has the size of a pointer on a host, so no address is cut. The owner permits it (2026-12-23) only where no pointer form matches. |

## Weight blocks

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x8001B1A4` | `src/main/80017F34.c:1250` | Four levels around `len += 1;`. They raise `len` above `p` in global allocation. Levels 1 to 3 did not change the order. Round 20: no block gives 15 on both discs. This is the best of about 15 forms. |
| `JOB/SM.X` | `0x800ADDCC` | `src/job/sm/800ADDCC.c:18` | Raises `mask` above `j`. One block stays, on both discs. Round 16 tried about 28 plain forms: the best is 5. Round 20: no block gives 8 on both discs. |
| `JOB/VS.X` | `0x800C276C` | `src/job/vs/800C276C.c:43` | A union `y` of an `s32` and a `POLY_FT4 *`. It is not a block, but it has the weight tag. Retail keeps the strip x offset and the sprite pointer of the last loop in one register (`s4`), so one object must hold both. Two plain locals give 10 differences. Round 10. Round 16: one `s32` with casts to `POLY_FT4 *` also gives 0 on both discs. The array form gives 283, and other locals of the function for the offset give 13 or more. Round 20: two locals give 10 on US and 70 on JP. |
| `JOB/VS.X` | `0x800C276C` (JP) | `src/job/vs/800C276C.c:22` | The macro `ARENA_ROW(n)` has no tag. On JP it is a statement expression that puts the row address `gArenaPoints[n]` in a local. On US it is the plain index, and the JP form gives 444 there. The JP compiler must see each row sum as a value of its own before it adds the column. Find one source form for both discs. Round 15. Round 16 tried nine other row forms: the best on JP is 154. Round 20: the plain index gives 566 on JP. |
| `JOB/SM.X` | `Forest_Run` `0x800B5EDC` | `src/job/sm/800B5EDC.c:464` | Not a block, but it has the weight tag. The form names of `gSpeciesNames` (`0x800DFA00`) are read through a byte offset, `c = row * 24`, in sub-states 3 and 5. Seven plainer index forms give 7 to 74 differences (`drafts/notes/r14-fr.md`). Round 14. Round 20: the plain index gives 10 in one of the two sub-states and 20 in both, on US. |
| `JOB/TM.X` | `0x800A20F8` | `src/job/tm/800A20F8.c:66`, `:96` | Two blocks that raise the references of `k`, so that it gets `s0`. Without one or both, the count is 48. Rounds 10 and 14. Round 16: a plain `switch` on the form in place of the second block also gives 48. In both cases one pseudo `k` needs more references. About 50 forms did not give less than 48. Round 20: without one or both, the count is 48 on US and 51 on JP. |
| `JOB/CM.X` | `0x8009DF18` | `src/job/cm/8009DF18.c:270` | A dead set of `id` in each arm of the test before `Menu_DrawFrame` (`0x800A09E0`). It is not a block, but it has the weight tag. A second set in the arm stops the store-flag change of `jump.c`, so retail's branch stays. flow removes the set. Two separate calls give the retail instructions with `$s2` and `$s3` swapped. Round 14. Round 16: two calls are the form of `0x800A03D8`, `0x800A0D18` and `0x800A45D0`. For this function they give 100 on US and 96 on JP. Round 20: without the dead set, the count is 406 on US and 405 on JP. Two calls give 90 and 96. |
| Exe | `0x80018218` | `src/main/80017F34.c:304` | A second store of the same value to `gCardPort[slot].unk24` in case `0x70`. It is not a block, but it has the weight tag. It keeps the `else` arm out of the cross-jump of jump2, and reorg deletes the store. Without it, the arm joins the same store of case `0x10` and the count is 6. Round 14 (`drafts/notes/r14-x4.md`). Round 20: without the store, the count is 152 on US and 153 on JP. `+= 0` in its place gives 0, but that is a dead statement too. |
| `JOB/SM.X` | `Breed_Menu` `0x800CCD78` | `src/job/sm/800CCD78.c:55` | Dead code: a test of `gSprites[3].scaley` and of `gSprites[2].scaley` (`gSprites` is `0x80092170`), with a body that sets a value that no code reads. It is not a block, but it has the weight tag. jump2 deletes the tests, and the address load stays with no use, as in retail. The function sets the two members to 0 at its start, so the tests can be original. The body is not known. Round 14 (`r14-s4.md`) had two tests of a pointer. Round 17 tried 55 forms. An empty body, one test, and tests of `gSprites[7]` alone give 8 or more. Round 20: without the tests, the count is 177 on US and 156 on JP. |
| `JOB/SM.X` | `0x800D49EC` | `src/job/sm/800D49EC.c:53` | `sp48 = (u8)(mode >> 8);`. It is not a block, but it has the weight tag. The value is always 0, because `mode` is a `u8`. cse does not know the value, so loop 1 reads `sp48` from its spill slot, as in retail. A plain `sp48 = 0` makes the loop start a constant. Round 14 (`r14-s5.md`). Round 20: `sp48 = 0` gives 1268 on US and 1210 on JP. |
| `JOB/SM.X` | `0x800D6158` | `src/job/sm/800D6158.c:41` | `if (j != 0) { j = 0; }` before `gRemakeLineStarts[0] = 0`. It is not a block, but it has the weight tag. The test leaves no code. It keeps the first `j = 0` alive, as in retail. The JP port moved it into the first block, and both discs use that place. Round 14 (`r14-s6.md`, `r14-jp-sm2.md`). Round 16 tried 13 forms. `while (j != 0) { j = 0; }` also gives 0. `gRemakeLineStarts[0] = j` gives 1. No statement gives 35. Round 17 tried 132 forms, most of them with `side`, `i` or a store that takes its 0 from `j`. No form without a dead statement gives less than 1 on US and 3 on JP. `w = j / 8;` and `w = j % 8;` also give 0. Round 20: no statement gives 332 on US and 324 on JP (35 aligned). |
| `JOB/VS.X` | `0x800C0508` | `src/job/vs/800C0508.c:33` | `do { x = *(s32 *)(p + 0x90); } while (0);` in the first loop. The loop notes keep the copy `q = p` after the load in sched1. About 100 scripted plain forms did not get below 5. Several places for the block give 0, so the code does not show the source form. Round 14 (`r14-v8.md`). Round 20: no block gives 510 on US and 505 on JP (6 aligned). |

## Count forms

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x80012F08` | `src/main/80012F08.c:159` | Uses the counter `i` again for an archive header word. The longer life puts the clear-loop pointer first. Round 20: `i` is necessary for one word only, so the second use of it on US went. The word directly in the call gives 3 on JP. On US it gives 6 when the two calls have it. |
| `JOB/CM.X`, `JOB/SM.X` | `0x8009F43C`, `0x800B8558` | `src/job/cm/8009F43C.c:79`, `src/job/sm/800B8558.c:79` | `i = 2;` and then `i` as the index of the last store, not the constant 2. The two functions have one body. `i` then has a later last use than `total`, so cse2 keeps `i` in the entry test of the card loop, and `i` gets 8 references. Each set of `i` to a constant after the loop gives 0 on both discs, so the code does not show the source form. SM `0x800A4D80` uses `i = 1;` as an index in the same way, and there retail has the instruction. Round 17. Round 20: the constant 2 gives 29 and 26 in CM (US and JP), and 14 and 11 in SM. |
| Exe | `0x800187F4` | `src/main/80017F34.c:536` | One variable `off` for the three archive header words. It dies three times, so it gets no `a0` hint in local allocation. Round 7. Round 20: the words directly in the calls, or three variables, give 4 on both discs. |
| `JOB/SM.X` | `Save_Run` `0x800A82FC` | `src/job/sm/800A82FC.c:377` | In the name loop of state 10, the pointers `cpo` and `cp` always hold `gCardPort`. `cpo` is set before the outer loop, `cp = cpo` before the inner loop, and `cp = gCardPort` again in the inner loop. They give the first test of the inner loop a register of its own, and they keep the address of the card directory in the preheader of the inner loop. JP needs the form too: it gives 17 differences without it (round 15). Round 12. Round 16: with no `cp` and no `cpo`, the best of ten forms is 123 on US and 17 on JP. Round 20: without the two pointers, the count is 1667 on US and 1610 on JP (123 and 17 aligned). Without `cpo` it is 172 and 63. Without the second set of `cp` it is 1682 and 1626. |
| `JOB/SM.X` | `0x800BCA04` | `src/job/sm/800BCA04.c:12` | Copies of `arg3` and `arg1` to locals. Round 16: both copies are necessary. Narrow parameter types (`u8`, `s8`, `u16`, `s16`) give 9 or more. Round 20: without one copy the count is 14 or more, and without the two it is 18, on both discs. |
| `JOB/SM.X` | `0x800BF310` | `src/job/sm/800BF310.c:30` | A copy of `arg1` to a local. Round 16: narrow parameter types give 22 or more. Round 20: without the copy, the count is 9 on US and 18 on JP. |
| `JOB/SM.X` | `0x800BE048` | `src/job/sm/800BE048.c:28` | A copy of `arg1` to a local. It goes to `t2`. Round 6. Round 20: without the copy, the count is 5 on US and 18 on JP. |
| `JOB/SM.X` | `0x800BE048` | `src/job/sm/800BE048.c:78` | The loop counter `k` used again for record offset `0x2C`, which is then passed in `a1`. So `k` takes `a1` before `arg1`. Round 6. Round 20: with a different variable, the count is 1201 on US and 1241 on JP. |
| `JOB/SM.X` | `0x800C490C` | `src/job/sm/800C490C.c:45` | A copy of `arg0` to a local, after `i = 0`. Round 16: a `u8` parameter with no copy and no casts gives 4, all in the order of the prologue. The caller declares `u8`. Round 20: without the copy, the count is 4 on both discs. |
| `JOB/SM.X` | `0x800D1F18` | `src/job/sm/800D1F18.c:531` (JP arm `:138`) | The name length `len` used again as the inner glyph counter. Round 6. Round 20: an `s16` counter of its own gives 11 on US and 10 on JP. The other types give 750 or more. |
| `JOB/TM.X` | `0x8009E1E8` | `src/job/tm/8009E1E8.c:72` | One sum, byte and pointer for both checksum blocks. Round 20: only the pointer must be the same variable. A second pointer gives 4 on US and 0 on JP. The sum and the byte can be locals of each block (0 on both discs). |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:52` | A copy of `arg1` to a local. Round 16: narrow parameter types give 425 or more. Round 20: the parameter with no copy gives 732 on US and 176 on JP. |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:170` | `case 7` as a separate copy of the `case 1` body. One body for both cases gives 22 differences on US and 21 on JP (VM: 96 and 75). TM `0x8009E1E8` has the same two bodies, so this can be the original form. Round 20: one body gives 1045 on US and 1027 on JP (22 and 21 aligned). |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:269`, `:316`, `:330`, `:342` | `flags \|= 1; flags \|= N;` as two statements. One OR gives 68 differences on US and 234 on JP. The other cases also start with `flags \|= 1;`, so this can be the original form. Round 20: one OR in all four cases gives 61 on US and 1334 on JP. One OR in one case only gives 0 on both discs, and in two cases it gives 44 and 1334. The VM twin does not permit one OR in any case, so the four stay. A grid of 32 joint forms (this row, the two rows above and the view of `gCardWaitPictures`) gives 0 only for the form in the C. |
| `JOB/VM.X` | `0x8009E290` | `src/job/vm/8009E290.c:72` | The same as TM `0x8009E1E8`. Round 20: the same result as TM: the pointer only. |
| `JOB/VM.X` | `0x800A5FB4` | `src/job/vm/800A5FB4.c:54`, `:184`, `:288`, `:335`, `:349`, `:362` | The same forms as TM `0x800A35E8`. Round 20: on US and JP, no copy gives 753 and 220, one `case` body gives 338 and 1346, one OR in all cases gives 59 and 1364, and one OR in one case gives 42 and 0. |
| `JOB/VS.X` | `0x800BF9E8` | `src/job/vs/800BF9E8.c:43` | `tmd += 2; f(tmd, ...);` for `f(tmd + 2, ...)`. `tmd` goes from 55 to 64 references and gets `s1`. This can be the original form. Round 5. Round 20: `tmd + 2` in the calls gives 28 on both discs. |
| `JOB/VS.X` | `0x800C4680` | `src/job/vs/800C4680.c:9` | `*e++`, then `*e`, for `e[0]` and `e[1]`. One more reference decides a `v0`/`v1` tie. This can be the original form. Round 5. Round 16: all forms with `*e++` match, and all forms with an index give 7 or more. Round 20: the index form gives 7 on both discs. |
| Exe | `0x800199AC` | `src/main/80017F34.c:1108` | `t` holds the archive address, and then the entry count. The second set makes cse forget that `p` is `t + 4`, so the first `++p` stays a separate add. The JP twin `0x80019398` uses the same form. Round 14 (`r14-x6.md`). Round 20: two variables give 94 on US and 95 on JP. The natural `n = *p++` forms give the same or more. |
| `JOB/VS.X` | `0x8009FCE0` | `src/job/vs/8009FCE0.c:2200` | `c_6a = gFxOn[6][i];` (`gFxOn` is `0x800ED6A0`) in the last loop of effect 6: a read with no use, and no code. It is a second set of the address in another cse block. `loop.c` adds the two sets and moves the address out of the loop, as retail does. Another form gives the same count: two reads of the flags with a `do { } while (0);` between them. Round 14 (`drafts/notes/r14-cb.md`). Round 16: seven forms that read the flags again in the tests give 62 or more on US. Round 18: about 250 more forms give 31 or more on US: the tail of the block in each arm, chains and a `switch` for the color, the conditional operator, extra range tests, direct reads. The tail in each arm moves the address out of the loop too, but it leaves a second real load. Round 20: without the read, the count is 147 on US and 4324 on JP (62 and 143 aligned). |
| `JOB/VS.X` | `0x8009FCE0` | `src/job/vs/8009FCE0.c:931`, effect 2, loop 3 (`x_2d`) | One loop-local `s16` holds the first `vx` product before its store. It changes one life by 1, and that breaks a priority tie between two products. US needs it (4 without it), and JP matches with it and without it. No tag. Round 14 had two locals for all eight products. Round 18: one local for one product is enough on both discs, so the other `s16` and seven products went. Round 20: the same result (4 on US, 0 on JP). |
| `JOB/VS.X` | `0x8009FCE0` | `src/job/vs/8009FCE0.c`, effect 5, first ring loop (`h_5a`) | An `s32` local holds one product before its shift. It puts the `vy` product before the `vx` product in the allocation order. No tag. A local for both `vy` products gives the same count. Round 14 (`drafts/notes/r14-ca.md`). Round 18: without the local, US gives 9 and JP gives 4. About 500 forms (the order of the statements, the order of the operands, index variables, shared variables for the sine and the cosine) give 0 only when a `vy` product is in an `s32` before its shift. Round 20: the same result (9 on US, 4 on JP). |
| `JOB/VS.X` | `0x8009FCE0` | `src/job/vs/8009FCE0.c`, the declarations at the top | About ten function-wide variables (`K`, `T`, `N`, `A`, `C`, `KS`, `PX`, `Q`, `W`, `SZ` and others) hold values with no relation in different effects. Retail has one saved register for each. No tag. Round 18 measured the choice: at each of 155 places, a script changed the variable to each of 22 others, one place at a time. Only the variable in the C matches at 130 places on US and at 124 on JP. So the retail code supports most of the merges. At the other places more than one variable matches, and the code does not show which one the source had. |

## Layout forms

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| `JOB/SM.X` | `Training_Run` `0x800B8EF0` | `src/job/sm/800B8EF0.c:847` | In step 29, a `do { } while (0);` around the store to record offset `0x78` and `cls = 0`. Without it, sched1 moves them, `k = 1` and a table base above the stores to the record. Round 12. Round 16 tried 8 forms: the best is 23. Round 20: no block gives 612 on US and 620 on JP. The best of 6 forms is 33 (aligned). |

## Views of the shared exe objects

`include/exe.h` gives each object of the boot exe one type. Each row is a
function that does not match with that type, so the C has a cast at the use or
a second name (2026-12-22, both discs). A row with no other note applies to US and JP.

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x80012F08` | `src/main/80012F08.c:124` | `*(s32 *)&gFade.unk0 = 0`. One store clears `unk0` and `unk2`, and all other files use the two halves. Round 20: two half stores give 414 on US and 312 on JP (2 aligned). |
| Exe | `Fade_Start` `0x80014A68` | `src/main/80012F08.c:828` | The same word store, with the argument. Round 20: two half stores give 9 on both discs. A union with no name does not compile in this GCC. |
| Exe | `Tex_Load` `0x8001A098` (US) | `src/main/80017F34.c:1279` | The `x` and `y` of the local rectangle are volatile, for the two dead loads of `rect.x`. The tag is `volatile`. Round 20: `gTextures` is plain now, and `x += 0` gives its dead loads. On JP the rectangle is a plain `RECT` too. On US that gives 52 (5 aligned), because the two loads go. About 45 forms did not bring them back. |
| `JOB/DM.X` | `NameEntry_Reset` `0x800A5B1C` | `src/job/dm/800A5B1C.c:20` | A loop clears the four members of `gNameEntryCursor` as an array of `s32`. Round 20: four member stores give 60 on US and 45 on JP. |
| `JOB/SM.X` | `WeaponShop_Greet` `0x800C0E80` (US) | `src/job/sm/800C0E80.c:69` | The second name `D_80084670` for `gSave[0].unk320`. With the member, GCC joins the two tests of `kind`, and five forms gave 30 or 36 differences. Round 20: the member gives 33, and a `switch` in place of the test gives 20. The volatile read of `rank[0]` went. |
| `JOB/SM.X` | `WeaponShop_AskEquip` `0x800C2A50` (JP) | `src/job/sm/800C2A50.c:19` | JP reads the stock table as byte pairs from `SavePairs`. The shared type gives 172 differences or more on JP. Round 20: the shared type gives 162 on JP. |
| `JOB/SM.X` | `WeaponShop_SendHome` `0x800C37BC` (JP) | `src/job/sm/800C37BC.c:11` | The same view. Round 20: the shared type gives 225 on JP. |
| `JOB/SM.X` | `Lab_Init`, `Nursery_MakeDragon`, `Breed_DrawStats` | `src/job/sm/sm.h` (`gNurseryBoosts`) | The two boosts are two `u8` objects, because GCC aligns an array to 4 bytes and they start at 2. The macro reads them as a struct with one array. A cast to an array gives 6 differences or more. Round 20: a plain array gives 6 on both discs in `Lab_Init`, and 252 on US and 18 on JP in `Nursery_MakeDragon`. |
| `JOB/VS.X` | `Battle_EndTwoPlayerWin` `0x800BE254` | `src/job/vs/800BE254.c:25` | `BattleResult` gives words 6 and 7 of `gBattleCtx` as a member array. The plain index adds two instructions. Round 20: the plain index gives 324 on US and 320 on JP (6 and 9 aligned). |
| `JOB/TM.X` | `0x8009E1E8` | `src/job/tm/8009E1E8.c:611` | Reads `gCardWaitPictures[2][4]` of `tm.h` as a flat array from row 0. With `[arg1][n]`, US uses other registers for the address and each block copy changes. JP matches with both forms, so one form is in the source. Also tried: a struct of four `s16` (US 594 and 791 differences, JP 0), and the type `s16 [8]` (US 0, JP 343 and 574). Round 20: `[arg1][n]` gives 791 on US and 0 on JP. A pointer to the row gives 792 and 3. |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:357` | The same view of `gCardWaitPictures`. Round 20: `[player][n]` gives 594 on US and 0 on JP. A pointer to the row gives 595 and 3. |
| `JOB/VM.X` (US) | `0x8009E290` | `src/job/vm/8009E290.c:695` | The same view, of `gCardWaitPictures[2][4]` of `vm.h`. Round 20: `[arg1][n]` gives 641 on US. |
| `JOB/VM.X` | `0x800A5FB4` | `src/job/vm/800A5FB4.c:377` | The same view of `gCardWaitPictures`. Round 20: `[player][n]` gives 378 on US and 3 on JP. A pointer to the row gives 380 and 6. |
| `JOB/CM.X` | `0x8009DF18` | `src/job/cm/8009DF18.c:53` | The same view, of `gTeamWaitPictures[2][4]` of `cm.h`, in the macro `WAIT_UV`. Round 20: `[p][k]` or a pointer to the row gives 669 on US and 0 on JP. |

## JP-only forms

These forms are in a `VERSION_JP` block. The JP twin needs them, and the US
function does not. Measured in JP rounds 4 to 14, JP disc.

| Image (JP) | Function (US address) | File and line | Tag | What it does |
|---|---|---|---|---|
| `JOB/SM.X` | `0x800BF310` (JP `0x800BD32C`) | `src/job/sm/800BF310.c:27` | count | A copy of `arg0` to a local puts it in `s2`. Round 20: without the copy, the count is 11 on JP. |
| `JOB/SM.X` | `0x800D1F18` (JP `0x800CF88C`) | `src/job/sm/800D1F18.c:239` | volatile | A volatile read of `gBreedNameCategory` in the first category loop. Seven plain forms did not match. Round 6. Round 20: a plain read gives 8 on JP, and so does a `switch`. |
| `JOB/SM.X` | `0x800C1D68` (JP `0x800BF694`) | `src/job/sm/800C1D68.c:157` | count | A block local `s16 on = gWeaponBuyAsk;` stops the jump threading past the second test. A `volatile` read gave `lhu`. Round 7. Round 20: the best of about 9 plain forms is 1 on JP. |
| `JOB/VM.X` | `0x8009E290` (JP `0x8009C718`) | `src/job/vm/8009E290.c:701` | count | `(o = arg1 * 4, p = gCardPanels, ...)` (`gCardPanels` is `0x800AB290`) sets the order of expand: the index shift comes before the base address. Round 8. Round 16: a dead `o = arg1 * 4;` before the test also gives 0. About 40 plain forms give 2 or more on JP. Round 20: the plain test gives 3 on JP. |
| `JOB/SM.X` | `0x800A32D4` (JP `0x800A1CC8`) | `src/job/sm/800A32D4.c:147` | no tag | Three copies of the refusal in case 2. This can be the original form, so it has a comment and no tag. Round 8. Round 20: the first two tests have one copy now (`\|\|`). One copy with a `goto` gives 1093 on JP, and the US form gives 1091 (24 and 16 aligned). |
| Exe | `0x8001D990` (JP `0x8001BCA8`) | `src/main/8001D990.c:113` | layout | `v << 1`, not `v * 2`, keeps two shifts apart in a multiply by 72. Round 20: `v * 2` gives 295 on JP (9 aligned), and `v + v` gives 0. |
| `JOB/TM.X` | `0x800A5B94` (JP `0x800A3D88`) | `src/job/tm/800A5B94.c:25` | weight | A `do { } while (0);` around the table index and the second glyph loop. It takes `i` from 29 to 33 references. `floor_log2` steps up at 32, so the priority of `i` goes between the two values of the row loop, and `i` gets `s2`. Round 14 (`drafts/notes/r14-jp-cd.md`). Round 16 tried 21 orders of the two sums with no block: the best is 29. Round 20: no block gives 25 on JP. |
| `JOB/TM.X` | `0x800A35E8` (JP `0x800A190C`) | `src/job/tm/800A35E8.c:20` | count | `s32 font = 3;` for the font number in the rows of 8 glyphs (macros `TM_ROW_FONT` and `TM_FONT`). `loop.c` moves its set out of the row loop, and lowers its threshold by 3 for each moved set. The add of `player * 160` then stays in the row loop, and `player` gets `s4`. With the form, US gives 76, so it is JP only. The lane did not read the dumps to confirm why `font` leaves no trace in the object. Round 14 (`r14-jp-cd.md`). Round 16: seven orders of the sum with no `font` give 157 or more on JP. Round 20: without the local, the count is 175 on JP. |
| `JOB/VM.X` | `0x800A5FB4` (JP `0x800A4584`) | `src/job/vm/800A5FB4.c:21` | count | The same `font` local as TM `0x800A35E8`. Round 20: without the local, the count is 368 on JP. |

| `JOB/VS.X` | `0x8009FCE0` (JP `0x8009E11C`) | `src/job/vs/8009FCE0.c:919` | count | A `do { } while (0);` around the block after the `gFxChargeTimer[i] < 38` (`gFxChargeTimer` is `0x800ECF78`) test in effect 2. JP needs it for its registers. US matches with it and without it. Round 14 (`drafts/notes/r14-jp-v0.md`) Round 16: six plain forms give 6 or more on JP. Round 18: the cause is a tie. The sign-extended `i` and the high half of the address of `gChargeRingMinRadius` have 3 references and a life of 28 each. The lower pseudo number, `i`, then goes first and takes `$a2`, and retail has the address there. About 170 plain forms do not give 0 on JP. Round 20: no block gives 0 on US and 6 on JP. A `switch` also gives 6. |
| `JOB/VS.X` | `0x8009FCE0` (JP `0x8009E11C`) | `src/job/vs/8009FCE0.c:92`-`:102` | no tag | The macros `R_2D`, `R_5A`, `R_5B` and `N_16A` select a different shared variable on each disc, for a register choice only. The lane found no choice that is 0 on both discs. This can show that the true source form is different at those places. Round 18: US needs `PX` for `R_2D`, `R_5A` and `R_5B`, and `N` or `N2` for `N_16A`. JP needs `W` for `R_2D` and `R_5A`, `SX` or a new local for `R_5B`, and `LM2`, `w_3a` or a new local for `N_16A`. No variable is in the two lists. With the US choice on JP, one more change at another place (79 changes that keep US at 0) does not give 0. So the two discs differ in their source here, or the true form is different: the code does not show which. Round 20: the variable of the other disc, for one macro at a time, gives 10 or more on US and 12 or more on JP. |

## Order forms

Each form came with milestone 3 of the native build, in place of a sum of an
address and an integer.

| Image | Function | File and line | What it does |
|---|---|---|---|
| Exe | `Lzss_DecodeChunk`, `Lzss_DecodeAll` | `src/main/80016B78.c:7`, `src/main/80016E48.c:6` | The ring store is `*(ring + (r + 4) - 4)`. With `ring[r]`, GCC puts the operands of the `addu` the other way. Round 20: `ring[r]` gives 2 in each of the two functions, on both discs. |
| Exe | US `0x80017104` | `src/main/80017104.c:67` | The inline function `Model_At(hdr, offset)` has the same form, for 7 places. Round 20: the plain sum gives 7 on both discs. |
| `JOB/VS.X` | `Cam_Update` | `src/job/vs/800C0508.c:39` | Two sums of the form `base + (offset + 4) - 4`. Plain pointer forms, a local base and a union each left 1 or more rows different. Round 20: one plain sum gives 1, and two give 2, on both discs. |

## Pointers as integers

The seam rule is: never cast a pointer through `u32` or `s32`
([`PLAN.md`](PLAN.md), section 4). No matching function bends it now. Round 16
found array forms for the last two, `Wager_PickOpponents` and
`Tournament_DrawPanel` ([`matching.md`](matching.md), round 16). If a new
function must bend the rule, use the type `sptr` and add a table here.

## Other forms to look at again

These have no tag. They are workarounds for the build, not for the
compiler's choices.

- `src/job/sm/800CE924.c`: two struct copies from `gBreedSpeciesIdOffsets` and `gBreedNameLists`
  (`src/job/sm/data_breed.c`), so that the C rodata holds only the jump
  table (alignment, [`matching.md`](matching.md) round 4).
- `src/job/sm/800C7BFC.c`: an `if` with an empty first arm.
- `src/job/vs/8009FCE0.c` and the other VS effect files define GTE
  macros for themselves (`gte_ldv1`, `gte_ldv2`, `gte_stsxy0`,
  `gte_stsxy3_ft4`, `gte_stsxy3_gt3`, `gte_stszotz`). Move them into
  `include/gte.h`.
- `src/job/sm/800D1F18.c`: the array of the nine values is `float v[8]`,
  as the retail frame proves. `v[8]` is written over the saved `$s0`. The
  native build needs a seam and a `DIVERGENCE.md` entry (round 6).
- `src/job/sm/800D1F18.c`: the boost loop reads `gNurseryBoosts[2]`, the
  byte after the array, when both boosts are set.
- `src/job/sm/800ADF18.c`: the WDC bout reads `gTournamentStatSpread[5]`, and
  the table has 4 rows. So the read goes into `gTournamentArenas`. The seam is
  `WDC_WEIGHT_SPREAD` (`src/job/sm/sm.h`).
- `src/job/sm/800AAFC0.c`: `Wager_Run` writes `gSprites[13]` to `[15]`, and
  the array has 10 entries. The code near it uses `gSprites[4]`. The seam is
  `WAGER_LOST_SPRITE` (`src/job/sm/sm.h`).
- `src/job/vs/800BE254.c` (US): `Battle_EndTwoPlayerWin` writes `gFxSeq[2]` or
  `[3]`, and the array has 2 entries. The JP code writes `[0]` or `[1]`. The
  seam is `END_FX_SEQ` (`src/job/vs/vs.h`).
- `Shop_DrawGearStats` (`JOB/SM.X`) is declared with a `u8` parameter in
  `800C1D68.c` and defined with `s32` in `800C490C.c`. Both match. Put one
  prototype in `src/job/sm/sm.h`.

## How to remove a row

1. Read the two priorities in the `.greg` dump (`cc1 -dg`).
2. Find real source that gives the same counts: a macro that expands to two
   statements, an inlined function, a different loop form.
3. Run `make` for both regions. Remove the tag and the row only when both
   print `OK`.

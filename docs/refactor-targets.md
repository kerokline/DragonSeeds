# Refactor targets

Status: **measured**, US and JP rounds 4 to 14 (2026-12-19 to 2026-12-21). Each row is a place where
the matching C has a form that exists only to make the compiler choose the
retail registers or the retail order. The form is correct C, and the
function matches. But the original source probably had something else
there: a macro, an inlined function or a different expression. Each row is
a place to look again.

The owner accepts these forms in a match (2026-12-19). The rule is: try
plain forms first, then tag the form in the C, and add a row here.

## Tags

A comment on the line above the form gives its kind. Find all of them with
`grep -rn "REFACTOR(" src`.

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
| Exe | `0x8001B1A4` | `src/main/8001B1A4.c:22` | Four levels around `len += 1;`. They raise `len` above `p` in global allocation. Levels 1 to 3 did not change the order. |
| `JOB/SM.X` | `0x800A32D4` | `src/job/sm/800A32D4.c:367` | An empty `do { } while (0);` after a call. Its loop-end note stops the cse1 path, so the full address of `D_8010D230` does not live across the call. It changes no count. The JP twin needs it too. Round 8. |
| `JOB/SM.X` | `0x800A15A4` | `src/job/sm/800A15A4.c:62`, `:131` | `do { File_Load(...); } while (0);` (`File_Load` is `0x800168F4`) in cases 1 and 7. They change the use counts, so local allocation does not swap `v0` and `v1`. US gives 5 and 10 differences without them, and JP gives 10. Rounds 5 and 9. |
| `JOB/SM.X` | `0x800A4D80` | `src/job/sm/800A4D80.c:334` | Around `k = buf[j];` and the name loop. The loop notes add one loop depth, so the two givs of the name loop go before `k` in global allocation, and `k` gets `s2`. US needs it, and JP does not. Round 9. |
| `JOB/SM.X` | `0x800A4D80` | `src/job/sm/800A4D80.c:371` | An empty `do { } while (0);` after a call, as in `0x800A32D4`. Both discs need it. Rounds 8 and 9. |
| `JOB/SM.X` | `0x800BCF50` | `src/job/sm/800BCF50.c:64` | Two levels around `i = 0;`. They put `i` in `s1` before the `kx` giv of the panel loop. The JP twin needs it: one level gives 134 differences. Not measured as necessary on US. Round 9. |
| `JOB/SM.X` | `0x800B8558` | `src/job/sm/800B8558.c:39` | `do { i = 0; } while (0);` raises `i` above `total`. `i` has 7 references and needs 8. About 35 plain forms did not match. |
| `JOB/SM.X` | `0x800ADDCC` | `src/job/sm/800ADDCC.c:28` | Raises `mask` above `j` |
| `JOB/SM.X` | `0x800ADDCC` | `src/job/sm/800ADDCC.c:59` | Around `k++;` after a call. The loop notes keep the increment after the `jal`. |
| `JOB/VS.X` | `0x800AC548` | `src/job/vs/800AC548.c:40` | `do { i = 0; } while (0);` raises `i` above `n` |
| `JOB/VS.X` | `0x800AC548` | `src/job/vs/800AC548.c:51` | Around the inner loop. It adds loop depth with no invariant motion. |
| `JOB/VS.X` | `0x800BEA9C` | `src/job/vs/800BEA9C.c:102` | `do { k = i << 2; } while (0);` raises the scaled index above `w` in local allocation |
| `JOB/CM.X` | `0x8009F43C` | `src/job/cm/8009F43C.c:42` | `do { total = 0; } while (0);` gives `total` one more reference. It then ranks between `i` and `arg0`, and gets `s2`. Round 5. |
| `JOB/CM.X` | `0x8009F43C` | `src/job/cm/8009F43C.c:68` | A dead `n = i;`. It is not a block, but it has the weight tag. It makes the last use of `i` later than that of `total`, so cse2 keeps `i` in the loop entry test. 24 statement orders without it did not match. Round 5. |
| `JOB/VS.X` | `0x800AC724` | `src/job/vs/800AC724.c:48` | Around the inner loop, as in `0x800AC548`. It adds loop depth with no invariant motion. About 24 plain forms did not match. Round 5. |
| `JOB/VS.X` | `0x800C276C` | `src/job/vs/800C276C.c:47` | A union `y` of an `s32` and a `POLY_FT4 *`. It is not a block, but it has the weight tag. Retail keeps the strip x offset and the sprite pointer of the last loop in one register (`s4`), so one object must hold both. Two plain locals give 10 differences. Round 10. |
| `JOB/VS.X` | `0x800C276C` (JP) | `src/job/vs/800C276C.c:26` | The macro `ARENA_ROW(n)` has no tag. On JP it is a statement expression that puts the row address `D_800EE660[n]` in a local. On US it is the plain index, and the JP form gives 444 there. The JP compiler must see each row sum as a value of its own before it adds the column. Find one source form for both discs. Round 15. |
| `JOB/VS.X` | `0x800B7C54` | `src/job/vs/800B7C54.c:141` | `do { c = 0x26808080; } while (0);`. The loop notes keep the colour constant before `z` in sched1. It is a schedule barrier, not a count change. Round 5. |
| `JOB/SM.X` | `Forest_Run` `0x800B5EDC` | `src/job/sm/800B5EDC.c:464` | Not a block, but it has the weight tag. The form names of `gSpeciesNames` (`0x800DFA00`) are read through a byte offset, `c = row * 24`, in sub-states 3 and 5. Seven plainer index forms give 7 to 74 differences (`drafts/notes/r14-fr.md`). Round 14. |
| `JOB/TM.X` | `0x800A20F8` | `src/job/tm/800A20F8.c:105`, `:135` | Two blocks that raise the references of `k`, so that it gets `s0`. Without one or both, the count is 48. Rounds 10 and 14. |
| `JOB/VS.X` | `0x800B1B58` | `src/job/vs/800B1B58.c:169` | A dead `sc = age / 8;`. It is not a block, but it has the weight tag. `sc` is set again below. The branch of the signed divide splits the basic block, so `tz` and `8000 / tz` live in two blocks and get their registers from global-alloc. The branch leaves no code. `if (tz < 0) { sc = 0; }` also matches, so the source statement is not known. Round 14. |
| `JOB/VS.X` | `0x800BC248` | `src/job/vs/800BC248.c:89` | A dead `h = 0;` at the end of the player-0 KO block. It is not a block, but it has the weight tag. In the second CSE pass it removes `h` from the class of the memory value, so the next test loads again. flow then deletes the store. About 25 plainer forms give 4 to 16. Round 14. |
| `JOB/CM.X` | `0x8009DF18` | `src/job/cm/8009DF18.c:331` | A dead set of `id` in each arm of the test before `Menu_DrawFrame` (`0x800A09E0`). It is not a block, but it has the weight tag. A second set in the arm stops the store-flag change of `jump.c`, so retail's branch stays. flow removes the set. Two separate calls give the retail instructions with `$s2` and `$s3` swapped. Round 14. |
| Exe | `0x80018218` | `src/main/80018218.c:100` | A second store of the same value to `gCardPort[slot].unk24` in case `0x70`. It is not a block, but it has the weight tag. It keeps the `else` arm out of the cross-jump of jump2, and reorg deletes the store. Without it, the arm joins the same store of case `0x10` and the count is 6. Round 14 (`drafts/notes/r14-x4.md`). |
| Exe | `0x80019130` | `src/main/80019130.c:42` | An empty `do { } while (0);` in the `static inline` helper `LoadTim`, as in SM `0x800A32D4`. Its end note stops the first cse pass, so each load is a cse block of its own. Round 14 (`r14-x5.md`). |
| `JOB/SM.X` | `Breed_Menu` `0x800CCD78` | `src/job/sm/800CCD78.c:56` | Dead code: `p = gSprites;` (`gSprites` is `0x80092170`) and two tests of `p`. It is not a block, but it has the weight tag. jump2 deletes the tests, and the address load stays with no use, as in retail. The source statement is not known. Round 14 (`r14-s4.md`). |
| `JOB/SM.X` | `0x800D49EC` | `src/job/sm/800D49EC.c:53` | `sp48 = (u8)(mode >> 8);`. It is not a block, but it has the weight tag. The value is always 0, because `mode` is a `u8`. cse does not know the value, so loop 1 reads `sp48` from its spill slot, as in retail. A plain `sp48 = 0` makes the loop start a constant. Round 14 (`r14-s5.md`). |
| `JOB/SM.X` | `0x800D6158` | `src/job/sm/800D6158.c:41` | `if (j != 0) { j = 0; }` before `D_8010DA78[0] = 0`. It is not a block, but it has the weight tag. The test leaves no code. It keeps the first `j = 0` alive, as in retail. The JP port moved it into the first block, and both discs use that place. Round 14 (`r14-s6.md`, `r14-jp-sm2.md`). |
| `JOB/VS.X` | `0x800B4364` | `src/job/vs/800B4364.c:277` | A dead load, `sx = gShotFrame[i];`. It is not a block, but it has the weight tag. Its `i * 2` is computed before the calls, as in retail. Rounds 12 and 14 (`r14-v3.md`). |
| `JOB/VS.X` | `0x800C0508` | `src/job/vs/800C0508.c:33` | `do { x = *(s32 *)(p + 0x90); } while (0);` in the first loop. The loop notes keep the copy `q = p` after the load in sched1. About 100 scripted plain forms did not get below 5. Several places for the block give 0, so the code does not show the source form. Round 14 (`r14-v8.md`). |

## Count forms

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x80012F08` | `src/main/80012F08.c:121`, `:128` | Uses the counter `i` again for two archive header words. The longer life puts the clear-loop pointer first. |
| `JOB/DM.X` | `0x8009E908` | `src/job/dm/8009E908.c:157`, `:338` | `p += 4; p += 4;` for `p += 8;`. It replaced a weight block. |
| Exe | `0x800187F4` | `src/main/800187F4.c:20` | `base` is set at the top, and that value is never read. It is set again before the third load, so cse keeps it as the head of its constant. Round 7. |
| Exe | `0x800187F4` | `src/main/800187F4.c:36` | One variable `off` for the three archive header words. It dies three times, so it gets no `a0` hint in local allocation. Round 7. |
| `JOB/SM.X` | `0x800A6804` | `src/job/sm/800A6804.c:59`, `:184` | `k = 0xF0` in a local, so that `fold()` does not join it with the row term. Round 8. |
| `JOB/SM.X` | `0x800A6804` | `src/job/sm/800A6804.c:174`, `:285`, `:302`, `:327` | Assignments to the temporaries `t`, `u`, `v` and `w` inside an argument. They stop `fold()` or `loop.c` from moving a constant. Round 8. |
| `JOB/SM.X` | `Save_Run` `0x800A82FC` | `src/job/sm/800A82FC.c:386` | In the name loop of state 10, the pointers `cpo` and `cp` always hold `gCardPort`. `cpo` is set before the outer loop, `cp = cpo` before the inner loop, and `cp = gCardPort` again in the inner loop. They give the first test of the inner loop a register of its own, and they keep the address of the card directory in the preheader of the inner loop. JP needs the form too: it gives 17 differences without it (round 15). Round 12. |
| `JOB/SM.X` | `0x800B4E2C` | `src/job/sm/800B4E2C.c:210`, `:213` | `k = 16` and `k1 = 1` in locals keep two adds apart that `fold()` and cse join. Round 7. |
| `JOB/SM.X` | `0x800B4E2C` | `src/job/sm/800B4E2C.c:243` | `yy = y + 0x18;` at the top of the digit loop. `loop.c` moves it, and that lowers the threshold by 3 for the next address. Round 7. |
| `JOB/SM.X` | `0x800B4E2C` | `src/job/sm/800B4E2C.c:251` | `arg1 + (x = n * 16 + 0x18)`. The assignment stops `fold()` from making `arg1 + 0x18`. Round 7. |
| `JOB/SM.X` | `0x800BCF50` | `src/job/sm/800BCF50.c:223` | `w = 0x1000` in a local keeps the constant in one saved register (`s7`) for the loop. Round 5, tagged in round 9. |
| `JOB/SM.X` | `0x800BCA04` | `src/job/sm/800BCA04.c:12` | Copies of `arg3` and `arg1` to locals |
| `JOB/SM.X` | `0x800BF310` | `src/job/sm/800BF310.c:30` | A copy of `arg1` to a local |
| `JOB/SM.X` | `0x800BE048` | `src/job/sm/800BE048.c:28` | A copy of `arg1` to a local. It goes to `t2`. Round 6. |
| `JOB/SM.X` | `0x800BE048` | `src/job/sm/800BE048.c:78` | The loop counter `k` used again for record offset `0x2C`, which is then passed in `a1`. So `k` takes `a1` before `arg1`. Round 6. |
| `JOB/SM.X` | `0x800C1D68` | `src/job/sm/800C1D68.c:119` | Three pointers to one record |
| `JOB/SM.X` | `0x800C490C` | `src/job/sm/800C490C.c:45` | A copy of `arg0` to a local, after `i = 0` |
| `JOB/SM.X` | `0x800D1F18` | `src/job/sm/800D1F18.c:425` (JP arm `:43`) | A call passes `ok`, which is always 0 there. Retail passes the register of `ok`, not `$zero`. Round 6. |
| `JOB/SM.X` | `0x800D1F18` | `src/job/sm/800D1F18.c:526` (JP arm `:132`) | The name length `len` used again as the inner glyph counter. Round 6. |
| `JOB/TM.X` | `0x8009E1E8` | `src/job/tm/8009E1E8.c:148` | One sum, byte and pointer for both checksum blocks |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:97` | A copy of `arg1` to a local |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:215` | `case 7` as a separate copy of the `case 1` body. Not measured as necessary on TM. |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:314`, `:361`, `:375`, `:387` | `flags \|= 1; flags \|= N;` as two statements |
| `JOB/VM.X` | `0x8009E290` | `src/job/vm/8009E290.c:153` | The same as TM `0x8009E1E8`. Not measured as necessary on VM. |
| `JOB/VM.X` | `0x800A5FB4` | `src/job/vm/800A5FB4.c:101`, `:233`, `:337`, `:384`, `:398`, `:411` | The same forms as TM `0x800A35E8` |
| `JOB/VS.X` | `0x800BEA9C` | `src/job/vs/800BEA9C.c:93`, `:100` | A table-base local for each case |
| `JOB/VS.X` | `0x800BF9E8` | `src/job/vs/800BF9E8.c:45`, `:51`, `:56` | `tmd += 2; f(tmd, ...);` for `f(tmd + 2, ...)`. `tmd` goes from 55 to 64 references and gets `s1`. This can be the original form. Round 5. |
| `JOB/VS.X` | `0x800C4680` | `src/job/vs/800C4680.c:9` | `*e++`, then `*e`, for `e[0]` and `e[1]`. One more reference decides a `v0`/`v1` tie. This can be the original form. Round 5. |
| Exe | `0x80019130` | `src/main/80019130.c:51` | Two names for the archive base (`arc`, `base`) and two for the entry pointer (`first`, `entry`). Retail keeps a register for each. Round 14 (`drafts/notes/r14-x5.md`). |
| Exe | `0x800199AC` | `src/main/800199AC.c:19` | `t` holds the archive address, and then the entry count. The second set makes cse forget that `p` is `t + 4`, so the first `++p` stays a separate add. The JP twin `0x80019398` uses the same form. Round 14 (`r14-x6.md`). |
| `JOB/VS.X` | `0x8009FCE0` | `src/job/vs/8009FCE0.c:2252` | `c_6a = gFxOn[6][i];` (`gFxOn` is `0x800ED6A0`) in the last loop of effect 6: a read with no use, and no code. It is a second set of the address in another cse block. `loop.c` adds the two sets and moves the address out of the loop, as retail does. Another form gives the same count: two reads of the flags with a `do { } while (0);` between them. Round 14 (`drafts/notes/r14-cb.md`). |
| `JOB/VS.X` | `0x8009FCE0` | `src/job/vs/8009FCE0.c`, effect 2, loop 3 (`x_2d`, `y_2d`) | Two loop-local `s16` hold the shifted products before the stores. They change one life by 1, and that breaks a priority tie between two products. No tag. A local for the first product only gives the same count, so the code does not show the source form. Round 14 (`drafts/notes/r14-cc.md`). |
| `JOB/VS.X` | `0x8009FCE0` | `src/job/vs/8009FCE0.c`, effect 5, first ring loop (`h_5a`) | An `s32` local holds one product before its shift. It puts the `vy` product before the `vx` product in the allocation order. No tag. A local for both `vy` products gives the same count. Round 14 (`drafts/notes/r14-ca.md`). |
| `JOB/VS.X` | `0x8009FCE0` | `src/job/vs/8009FCE0.c`, the declarations at the top | About ten function-wide variables (`K`, `T`, `N`, `A`, `C`, `KS`, `PX`, `Q`, `W`, `SZ` and others) hold values with no relation in different effects. Retail has one saved register for each. Several of the merges have only the count as evidence: the lane notes list them (`drafts/notes/r14-v0.md`, `r14-bb.md`, `r14-bc.md`, `r14-bd.md`). No tag. |

## Layout forms

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x80016780` | `src/main/80016780.c:25` | A `do { } while (0);` around the entry tests. `loop.c` then does not move the read-error return, and the reload pass keeps `move a2, zero`. |
| `JOB/SM.X` | `Training_Run` `0x800B8EF0` | `src/job/sm/800B8EF0.c:844` | In step 29, a `do { } while (0);` around the store to record offset `0x78` and `cls = 0`. Without it, sched1 moves them, `k = 1` and a table base above the stores to the record. Round 12. |

## Views of the shared exe objects

`include/exe.h` gives each object of the boot exe one type. Each row is a
function that does not match with that type, so the C has a cast at the use or
a second name (2026-12-22, both discs). A row with no other note applies to US and JP.

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x80012F08` | `src/main/80012F08.c:86` | `*(s32 *)&gFade.unk0 = 0`. One store clears `unk0` and `unk2`, and all other files use the two halves. |
| Exe | `Fade_Start` `0x80014A68` | `src/main/80014A68.c:6` | The same word store, with the argument |
| Exe | `Fade_Update` `0x80014790` | `src/main/80014790.c` | `D_8008A756`, `D_8008A75C` and `D_8008A760` are second names for `gFade.unk6`, `.unkC` and `.unk10`. With the members, cse joins the address with the pointer `f`, and the code is one instruction shorter. Since the BSS lane, each name is an `__asm__` name for a place in `gFade` on PS1 and a macro for the member on a host (`include/exe.h`). |
| Exe | `Tex_Load` `0x8001A098` | `src/main/8001A098.c:34` | `TEX(i)` reads `gTextures` as volatile, for the dead loads of retail. The tag is `volatile`. |
| `JOB/DM.X` | `0x800A1624` | `src/job/dm/800A1624.c:362`, `:414` | A struct copy of the blank text into `gSaveTitleName` (`0x8008A858`) |
| `JOB/DM.X` | `0x800A35B4` | `src/job/dm/800A35B4.c:329` | The same struct copy |
| `JOB/DM.X` | `Title_Menu` `0x8009E908` | `src/job/dm/8009E908.c` | `D_80092248` is a second name for `gSprites[6]`. With the member, the registers and one instruction differ. |
| `JOB/DM.X` | `NameEntry_Reset` `0x800A5B1C` | `src/job/dm/800A5B1C.c:20` | A loop clears the four members of `gNameEntryCursor` as an array of `s32` |
| `JOB/SM.X` | `Save_Run` `0x800A82FC` | `src/job/sm/800A82FC.c:350` | Struct copies into the CLUT and the icons of `gSave` |
| `JOB/SM.X` | `WeaponShop_Greet` `0x800C0E80` | `src/job/sm/800C0E80.c:22` | A volatile read of `gSave[0].unk320[0].unk2A[0]`. The tag is `volatile`. The US arm also uses the second name `D_80084670`. |
| `JOB/SM.X` | `WeaponShop_AskEquip` `0x800C2A50` (JP) | `src/job/sm/800C2A50.c:19` | JP reads the stock table as byte pairs from `SavePairs`. The shared type gives 172 differences or more on JP. |
| `JOB/SM.X` | `WeaponShop_SendHome` `0x800C37BC` (JP) | `src/job/sm/800C37BC.c:11` | The same view |
| `JOB/SM.X` | `Shop_DrawFace` `0x800D6870` | `src/job/sm/800D6870.c` | `D_800922B4` is a second name for `gSprites[9]`. The member gives 16 differences. |
| `JOB/SM.X` | `Lab_Init`, `Nursery_MakeDragon`, `Breed_DrawStats` | `src/job/sm/sm.h` (`gNurseryBoosts`) | The two boosts are two `u8` objects, because GCC aligns an array to 4 bytes and they start at 2. The macro reads them as a struct with one array. A cast to an array gives 6 differences or more. |
| `JOB/SM.X` | `Ending_DrawPoster` `0x800C5CC8` | `src/job/sm/800C5CC8.c:74` | A `(u8)` cast of `D_8010D300[0]`. The other functions read the table as `s16`. |
| `JOB/SM.X` | `Breed_DrawTanks` `0x800D49EC` | `src/job/sm/800D49EC.c:221`, `:224` | `(u32)gShopFrameCount`. The other functions read it as `s32`. |
| `JOB/VS.X` | `0x800B06F4`, `0x800B0918`, `0x800B1114`, `0x800B15B4` | `src/job/vs/800B06F4.c:22`, `800B0918.c:26`, `800B1114.c:33`, `800B15B4.c:40` | `BUFFER_NO` reads the library value `gActiveBuffer` (`0x800972FC`) as a struct member, so the loop reads it again in each pass |
| `JOB/VS.X` | `0x800B9F70` | `src/job/vs/800B9F70.c:31` | Reads the low half of the word `gBattleState[21]` |
| `JOB/VS.X` | `0x800BCDE0` | `src/job/vs/800BCDE0.c:64` | The same half-word read |
| `JOB/VS.X` | `Battle_EndTwoPlayerWin` `0x800BE254` | `src/job/vs/800BE254.c:25` | `BattleResult` gives words 6 and 7 of `gBattleCtx` as a member array. The plain index adds two instructions. |
| `JOB/VS.X` | `0x800BEA9C` | `src/job/vs/800BEA9C.c:147` | Reads `gBattleSetup` as an array of `s16` |
| `JOB/VS.X` | `0x800C0264` (JP) | `src/job/vs/800C0264.c:51`, `:63` | A cast without `const` reads `D_8009D778`. With the plain index, JP moves the load over the stores. US uses the plain index. |
| `JOB/VS.X` | `0x800AC724` | `src/job/vs/800AC724.c:43` (US arm; the JP arm has the same cast in a macro, `:41`) | A cast reads `D_800EC7F8` as flat rows of `PrimFT4`, with an index past its 4 declared rows |
| `JOB/VS.X` | `0x800AF0EC` | `src/job/vs/800AF0EC.c:110` | A cast reads the `void *` table `D_800CB650` as rows of `POLY_FT3` |
| `JOB/DM.X`, `JOB/SM.X` (US) | 8 functions | `src/job/dm/800A35B4.c`; `src/job/sm/800A32D4.c`, `800A4D80.c`, `800A82FC.c`, `800AAFC0.c`, `800ADF18.c`, `800B5EDC.c`, `800B8EF0.c` | `D_80092150` is a second name for `D_80092148.unk8`. The code matches with the member, but the US link of these overlays has no symbol for `D_80092148`. |
| `JOB/TM.X`, `JOB/VM.X` (US) | 4 functions | The files that use `D_800863AC` | The same condition: a second name for `gSession[].unk4C` |
| `JOB/TM.X` (US) | `0x8009E1E8` | `src/job/tm/8009E1E8.c:615` | Reads `D_800A823C[2][4]` of `tm.h` as a flat array from row 0. With `[arg1][n]`, US uses other registers for the address and each block copy changes. JP matches with `[arg1][n]`. |
| `JOB/TM.X` (US) | `0x800A35E8` | `src/job/tm/800A35E8.c:361` | The same view of `D_800A823C` |
| `JOB/VM.X` (US) | `0x8009E290` | `src/job/vm/8009E290.c:695` | The same view, of `D_800AA738[2][4]` of `vm.h` |
| `JOB/VM.X` (US) | `0x800A5FB4` | `src/job/vm/800A5FB4.c:383` | The same view of `D_800AA738` |
| `JOB/CM.X` (US) | `0x8009DF18` | `src/job/cm/8009DF18.c:38` | The same view, of `D_800A8028[2][4]` of `cm.h`, in the macro `WAIT_UV` |

## JP-only forms

These forms are in a `VERSION_JP` block. The JP twin needs them, and the US
function does not. Measured in JP rounds 4 to 14, JP disc.

| Image (JP) | Function (US address) | File and line | Tag | What it does |
|---|---|---|---|---|
| `JOB/DM.X` | `0x800A5D00` (JP `0x800A3FD0`) | `src/job/dm/800A5D00.c:112` | weight | Three empty loops raise the count of `i`, so that it gets `s1` |
| `JOB/DM.X` | `0x800A5D00` | `src/job/dm/800A5D00.c:210` | weight, count | Two empty loops and a split statement for the same `i` |
| `JOB/SM.X` | `0x800BF310` (JP `0x800BD32C`) | `src/job/sm/800BF310.c:27` | count | A copy of `arg0` to a local puts it in `s2` |
| `JOB/VS.X` | `0x800AC548` (JP `0x800AA3A8`) | `src/job/vs/800AC548.c:45` | count | A shifted copy of `arg0` before the loop keeps the `sll` out of the loop |
| `JOB/SM.X` | `0x800D1F18` (JP `0x800CF88C`) | `src/job/sm/800D1F18.c:233` | volatile | A volatile read of `gBreedNameCategory` in the first category loop. Seven plain forms did not match. Round 6. |
| `JOB/SM.X` | `0x800C1D68` (JP `0x800BF694`) | `src/job/sm/800C1D68.c:171` | count | A block local `s16 on = D_8010D29C;` stops the jump threading past the second test. A `volatile` read gave `lhu`. Round 7. |
| `JOB/VM.X` | `0x8009E290` (JP `0x8009C718`) | `src/job/vm/8009E290.c:780` | count | `(o = arg1 * 4, p = gCardPanels, ...)` (`gCardPanels` is `0x800AB290`) sets the order of expand: the index shift comes before the base address. Round 8. |
| `JOB/SM.X` | `0x800A32D4` (JP `0x800A1CC8`) | `src/job/sm/800A32D4.c:148` | no tag | Four copies of the refusal in case 2, one for each failed test. One shared refusal gives one instruction less. This can be the original form, so it has a comment and no tag. Round 8. |
| `JOB/SM.X` | `0x800A6804` (JP `0x800A4CF4`) | `src/job/sm/800A6804.c:189` | count | `p = (u8 *)&gSave` set in the test of the inner loop. `loop.c` moves its two insns. The higher move count keeps the `y + j * 0x38` sum in the inner loop, and `0xD64` stays out of the giv start. Round 9. |
| Exe | `0x8001D990` (JP `0x8001BCA8`) | `src/main/8001D990.c:113` | layout | `v << 1`, not `v * 2`, keeps two shifts apart in a multiply by 72 |
| `JOB/TM.X` | `0x800A5B94` (JP `0x800A3D88`) | `src/job/tm/800A5B94.c:46` | weight | A `do { } while (0);` around the table index and the second glyph loop. It takes `i` from 29 to 33 references. `floor_log2` steps up at 32, so the priority of `i` goes between the two values of the row loop, and `i` gets `s2`. Round 14 (`drafts/notes/r14-jp-cd.md`). |
| `JOB/TM.X` | `0x800A35E8` (JP `0x800A190C`) | `src/job/tm/800A35E8.c:51` | count | `s32 font = 3;` for the font number in the rows of 8 glyphs (macros `TM_ROW_FONT` and `TM_FONT`). `loop.c` moves its set out of the row loop, and lowers its threshold by 3 for each moved set. The add of `player * 160` then stays in the row loop, and `player` gets `s4`. With the form, US gives 76, so it is JP only. The lane did not read the dumps to confirm why `font` leaves no trace in the object. Round 14 (`r14-jp-cd.md`). |
| `JOB/VM.X` | `0x800A5FB4` (JP `0x800A4584`) | `src/job/vm/800A5FB4.c:54` | count | The same `font` local as TM `0x800A35E8`. |
| `JOB/VM.X` | `0x800A5FB4` | `src/job/vm/800A5FB4.c:434` | count | `(o = player * 4, q = gCardPanels, ...)` sets the order of expand, as in VM `0x8009E290`. Round 14 (`r14-jp-cd.md`). |

| `JOB/VS.X` | `0x8009FCE0` (JP `0x8009E11C`) | `src/job/vs/8009FCE0.c:957` | count | A `do { } while (0);` around the block after the `gFxChargeTimer[i] < 38` (`gFxChargeTimer` is `0x800ECF78`) test in effect 2. JP needs it for its registers. US matches with it and without it. Round 14 (`drafts/notes/r14-jp-v0.md`) |
| `JOB/VS.X` | `0x8009FCE0` (JP `0x8009E11C`) | `src/job/vs/8009FCE0.c:128`-`:136` | no tag | The macros `R_2D`, `R_5A`, `R_5B` and `N_16A` select a different shared variable on each disc, for a register choice only. The lane found no choice that is 0 on both discs. This can show that the true source form is different at those places |

On JP, `JOB/VS.X` `0x800BEA9C` does not need its US weight block or its two
base locals. They are in the US arm of the conditional.

## Order forms

Each form came with milestone 3 of the native build, in place of a sum of an
address and an integer.

| Image | Function | File and line | What it does |
|---|---|---|---|
| Exe | `Lzss_DecodeChunk`, `Lzss_DecodeAll` | `src/main/80016B78.c:7`, `src/main/80016E48.c:6` | The ring store is `*(ring + (r + 4) - 4)`. With `ring[r]`, GCC puts the operands of the `addu` the other way. |
| Exe | US `0x80017104` | `src/main/80017104.c:62` | The inline function `Model_At(hdr, offset)` has the same form, for 7 places. |
| `JOB/VS.X` | `Cam_Update` | `src/job/vs/800C0508.c:39` | Two sums of the form `base + (offset + 4) - 4`. Plain pointer forms, a local base and a union each left 1 or more rows different. |

## Pointers as integers

The seam rule is: never cast a pointer through `u32` or `s32`
([`PLAN.md`](PLAN.md), section 4). Two functions bend it, with the type
`sptr`. Remove the row when a pointer form matches.

| Image | Function | File and line | What it does |
|---|---|---|---|
| `JOB/SM.X` | US `0x800ADDCC` | `src/job/sm/800ADDCC.c:16` | The US arm holds the addresses of `gWagerSpecies` and `gWagerSpeciesTypes` as `sptr`. Retail adds each address as the second operand of an `addu`. About 50 pointer forms did not match, and the best one left 3 rows different. The JP arm uses pointers. |
| `JOB/SM.X` | JP twin of US `0x800B4E2C` | `src/job/sm/800B4E2C.c:97` | The JP arm adds the address of a row of `gOpponentNamePlaces` as the second operand, in 5 places. They were `s32` casts before. No pointer form was tried there. |

## Other forms to look at again

These have no tag. They are workarounds for the build, not for the
compiler's choices.

- `src/job/sm/800CE924.c`: two struct copies from `gBreedSpeciesIdOffsets` and `D_8009FB58`
  (`src/job/sm/data_breed.c`), so that the C rodata holds only the jump
  table (alignment, [`matching.md`](matching.md) round 4).
- `src/job/sm/800C7BFC.c`: an `if` with an empty first arm.
- `src/job/vs/8009FCE0.c`: the two local tables `tblA` and `tblB` are
  copied from the objects `D_8009D718` and `D_8009D748` (US; JP
  `0x8009BB38` and `0x8009BB68`). The data is in `src/job/vs/data_files.c`.
  The retail code copies them with an alignment test, so the
  source probably has two local initialisers of a type with an
  alignment of 2 ([`vs-split.md`](vs-split.md)). To change this, the
  tables must go into the `.rodata` of the C file, with a config change.
  Round 14.
- `src/job/vs/8009FCE0.c` and the other VS effect files define GTE
  macros for themselves (`gte_ldv1`, `gte_ldv2`, `gte_stsxy0`,
  `gte_stsxy3_ft4`, `gte_stsxy3_gt3`, `gte_stszotz`). Move them into
  `include/gte.h`.
- `src/job/sm/800CC338.c` (US arm): the local `k` is set to `0x80000000`
  in one block and read in a block that runs only when the first one did
  not. So the C reads `k` with no value. The US compiler loads the constant at
  the use, and the function matches. Another compiler can give a wrong
  result. The native build needs a seam here, or the real source form
  (round 5). The JP arm writes the constant at the add and has no such
  read.
- `src/job/sm/800D1F18.c`: the array of the nine values is `float v[8]`,
  as the retail frame proves. `v[8]` is written over the saved `$s0`. The
  native build needs a seam and a `DIVERGENCE.md` entry (round 6).
- `src/job/sm/800D1F18.c`: the boost loop reads `gNurseryBoosts[2]`, the
  byte after the array, when both boosts are set.
- `src/job/sm/800ADF18.c`: the WDC bout reads `gTournamentStatSpread[5]`, and
  the table has 4 rows. So the read goes into `D_800F1334`. The seam is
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

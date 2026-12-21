# Refactor targets

Status: **measured**, US and JP rounds 4 to 12 (2026-12-19 to 2026-12-21). Each row is a place where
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

## Weight blocks

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x8001B1A4` | `src/main/8001B1A4.c:22` | Four levels around `len += 1;`. They raise `len` above `p` in global allocation. Levels 1 to 3 did not change the order. |
| `JOB/SM.X` | `0x800A32D4` | `src/job/sm/800A32D4.c:450` | An empty `do { } while (0);` after a call. Its loop-end note stops the cse1 path, so the full address of `D_8010D230` does not live across the call. It changes no count. The JP twin needs it too. Round 8. |
| `JOB/SM.X` | `0x800A15A4` | `src/job/sm/800A15A4.c:96`, `:183` | `do { func_800168F4(...); } while (0);` in cases 1 and 7. They change the use counts, so local allocation does not swap `v0` and `v1`. US gives 5 and 10 differences without them, and JP gives 10. Rounds 5 and 9. |
| `JOB/SM.X` | `0x800A15A4` | `src/job/sm/800A15A4.c:146` | `base = (u8 *)p;` after `p = (s32 *)base;`. It is not a block, but it has the weight tag. The second set of `base` stops the priority raise of sched1, so the first set stays above the save code. Post-reload cse deletes the copy. US arm only. Round 9. |
| `JOB/SM.X` | `0x800A15A4` | `src/job/sm/800A15A4.c:171` | `do { if (i < 3) goto loop; } while (0);` gives `i` one more reference, so `i` gets `s3` and `base` gets `s4`. US arm only. Round 9. |
| `JOB/SM.X` | `0x800A4D80` | `src/job/sm/800A4D80.c:415` | Around `k = buf[j];` and the name loop. The loop notes add one loop depth, so the two givs of the name loop go before `k` in global allocation, and `k` gets `s2`. US needs it, and JP does not. Round 9. |
| `JOB/SM.X` | `0x800A4D80` | `src/job/sm/800A4D80.c:452` | An empty `do { } while (0);` after a call, as in `0x800A32D4`. Both discs need it. Rounds 8 and 9. |
| `JOB/SM.X` | `0x800BCF50` | `src/job/sm/800BCF50.c:80` | Two levels around `i = 0;`. They put `i` in `s1` before the `kx` giv of the panel loop. The JP twin needs it: one level gives 134 differences. Not measured as necessary on US. Round 9. |
| `JOB/SM.X` | `0x800B8558` | `src/job/sm/800B8558.c:51` | `do { i = 0; } while (0);` raises `i` above `total`. `i` has 7 references and needs 8. About 35 plain forms did not match. |
| `JOB/SM.X` | `0x800ADDCC` | `src/job/sm/800ADDCC.c:29` | Raises `mask` above `j` |
| `JOB/SM.X` | `0x800ADDCC` | `src/job/sm/800ADDCC.c:64` | Around `k++;` after a call. The loop notes keep the increment after the `jal`. |
| `JOB/VS.X` | `0x800AC548` | `src/job/vs/800AC548.c:56` | `do { i = 0; } while (0);` raises `i` above `n` |
| `JOB/VS.X` | `0x800AC548` | `src/job/vs/800AC548.c:67` | Around the inner loop. It adds loop depth with no invariant motion. |
| `JOB/VS.X` | `0x800BEA9C` | `src/job/vs/800BEA9C.c:201` | `do { k = i << 2; } while (0);` raises the scaled index above `w` in local allocation |
| `JOB/CM.X` | `0x8009F43C` | `src/job/cm/8009F43C.c:61` | `do { total = 0; } while (0);` gives `total` one more reference. It then ranks between `i` and `arg0`, and gets `s2`. Round 5. |
| `JOB/CM.X` | `0x8009F43C` | `src/job/cm/8009F43C.c:87` | A dead `n = i;`. It is not a block, but it has the weight tag. It makes the last use of `i` later than that of `total`, so cse2 keeps `i` in the loop entry test. 24 statement orders without it did not match. Round 5. |
| `JOB/VS.X` | `0x800AC724` | `src/job/vs/800AC724.c:57` | Around the inner loop, as in `0x800AC548`. It adds loop depth with no invariant motion. About 24 plain forms did not match. Round 5. |
| `JOB/VS.X` | `0x800C276C` | `src/job/vs/800C276C.c:122` | A union `y` of an `s32` and a `POLY_FT4 *`. It is not a block, but it has the weight tag. Retail keeps the strip x offset and the sprite pointer of the last loop in one register (`s4`), so one object must hold both. Two plain locals give 10 differences. Round 10. |
| `JOB/VS.X` | `0x800B7C54` | `src/job/vs/800B7C54.c:247` | `do { c = 0x26808080; } while (0);`. The loop notes keep the colour constant before `z` in sched1. It is a schedule barrier, not a count change. Round 5. |

## Count forms

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x80012F08` | `src/main/80012F08.c:193`, `:200` | Uses the counter `i` again for two archive header words. The longer life puts the clear-loop pointer first. |
| `JOB/DM.X` | `0x8009E908` | `src/job/dm/8009E908.c:209`, `:390` | `p += 4; p += 4;` for `p += 8;`. It replaced a weight block. |
| Exe | `0x800187F4` | `src/main/800187F4.c:42` | `base` is set at the top, and that value is never read. It is set again before the third load, so cse keeps it as the head of its constant. Round 7. |
| Exe | `0x800187F4` | `src/main/800187F4.c:58` | One variable `off` for the three archive header words. It dies three times, so it gets no `a0` hint in local allocation. Round 7. |
| `JOB/SM.X` | `0x800A6804` | `src/job/sm/800A6804.c:127`, `:252` | `k = 0xF0` in a local, so that `fold()` does not join it with the row term. Round 8. |
| `JOB/SM.X` | `0x800A6804` | `src/job/sm/800A6804.c:242`, `:353`, `:370`, `:395` | Assignments to the temporaries `t`, `u`, `v` and `w` inside an argument. They stop `fold()` or `loop.c` from moving a constant. Round 8. |
| `JOB/SM.X` | `Save_Run` `0x800A82FC` | `src/job/sm/800A82FC.c:508` | In the name loop of state 10, the pointers `cpo` and `cp` always hold `gCardPort`. `cpo` is set before the outer loop, `cp = cpo` before the inner loop, and `cp = gCardPort` again in the inner loop. They give the first test of the inner loop a register of its own, and they keep the address of the card directory in the preheader of the inner loop. Round 12. |
| `JOB/SM.X` | `0x800B4E2C` | `src/job/sm/800B4E2C.c:231`, `:234` | `k = 16` and `k1 = 1` in locals keep two adds apart that `fold()` and cse join. Round 7. |
| `JOB/SM.X` | `0x800B4E2C` | `src/job/sm/800B4E2C.c:264` | `yy = y + 0x18;` at the top of the digit loop. `loop.c` moves it, and that lowers the threshold by 3 for the next address. Round 7. |
| `JOB/SM.X` | `0x800B4E2C` | `src/job/sm/800B4E2C.c:272` | `arg1 + (x = n * 16 + 0x18)`. The assignment stops `fold()` from making `arg1 + 0x18`. Round 7. |
| `JOB/SM.X` | `0x800BCF50` | `src/job/sm/800BCF50.c:239` | `w = 0x1000` in a local keeps the constant in one saved register (`s7`) for the loop. Round 5, tagged in round 9. |
| `JOB/SM.X` | `0x800BCA04` | `src/job/sm/800BCA04.c:16` | Copies of `arg3` and `arg1` to locals |
| `JOB/SM.X` | `0x800BF310` | `src/job/sm/800BF310.c:83` | A copy of `arg1` to a local |
| `JOB/SM.X` | `0x800BE048` | `src/job/sm/800BE048.c:133` | A copy of `arg1` to a local. It goes to `t2`. Round 6. |
| `JOB/SM.X` | `0x800BE048` | `src/job/sm/800BE048.c:183` | The loop counter `k` used again for record offset `0x2C`, which is then passed in `a1`. So `k` takes `a1` before `arg1`. Round 6. |
| `JOB/SM.X` | `0x800C1D68` | `src/job/sm/800C1D68.c:189` | Three pointers to one record |
| `JOB/SM.X` | `0x800C490C` | `src/job/sm/800C490C.c:75` | A copy of `arg0` to a local, after `i = 0` |
| `JOB/SM.X` | `0x800D1F18` | `src/job/sm/800D1F18.c:558` (JP arm `:176`) | A call passes `ok`, which is always 0 there. Retail passes the register of `ok`, not `$zero`. Round 6. |
| `JOB/SM.X` | `0x800D1F18` | `src/job/sm/800D1F18.c:659` (JP arm `:265`) | The name length `len` used again as the inner glyph counter. Round 6. |
| `JOB/TM.X` | `0x8009E1E8` | `src/job/tm/8009E1E8.c:263` | One sum, byte and pointer for both checksum blocks |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:106` | A copy of `arg1` to a local |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:215` | `case 7` as a separate copy of the `case 1` body. Not measured as necessary on TM. |
| `JOB/TM.X` | `0x800A35E8` | `src/job/tm/800A35E8.c:298`, `:334`, `:348`, `:360` | `flags \|= 1; flags \|= N;` as two statements |
| `JOB/VM.X` | `0x8009E290` | `src/job/vm/8009E290.c:291` | The same as TM `0x8009E1E8`. Not measured as necessary on VM. |
| `JOB/VM.X` | `0x800A5FB4` | `src/job/vm/800A5FB4.c:108`, `:217`, `:302`, `:338`, `:352`, `:365` | The same forms as TM `0x800A35E8` |
| `JOB/VS.X` | `0x800BEA9C` | `src/job/vs/800BEA9C.c:192`, `:199` | A table-base local for each case |
| `JOB/VS.X` | `0x800BF9E8` | `src/job/vs/800BF9E8.c:79`, `:85`, `:90` | `tmd += 2; f(tmd, ...);` for `f(tmd + 2, ...)`. `tmd` goes from 55 to 64 references and gets `s1`. This can be the original form. Round 5. |
| `JOB/VS.X` | `0x800C4680` | `src/job/vs/800C4680.c:20` | `*e++`, then `*e`, for `e[0]` and `e[1]`. One more reference decides a `v0`/`v1` tie. This can be the original form. Round 5. |

## Layout forms

| Image (US) | Function | File and line | What it does |
|---|---|---|---|
| Exe | `0x80016780` | `src/main/80016780.c:25` | A `do { } while (0);` around the entry tests. `loop.c` then does not move the read-error return, and the reload pass keeps `move a2, zero`. |
| `JOB/SM.X` | `Training_Run` `0x800B8EF0` | `src/job/sm/800B8EF0.c:898` | In step 29, a `do { } while (0);` around the store to record offset `0x78` and `cls = 0`. Without it, sched1 moves them, `k = 1` and a table base above the stores to the record. Round 12. |

## JP-only forms

These forms are in a `VERSION_JP` block. The JP twin needs them, and the US
function does not. Measured in JP round 4, JP disc.

| Image (JP) | Function (US address) | File and line | Tag | What it does |
|---|---|---|---|---|
| `JOB/DM.X` | `0x800A5D00` (JP `0x800A3FD0`) | `src/job/dm/800A5D00.c:151` | weight | Three empty loops raise the count of `i`, so that it gets `s1` |
| `JOB/DM.X` | `0x800A5D00` | `src/job/dm/800A5D00.c:249` | weight, count | Two empty loops and a split statement for the same `i` |
| `JOB/SM.X` | `0x800BF310` (JP `0x800BD32C`) | `src/job/sm/800BF310.c:80` | count | A copy of `arg0` to a local puts it in `s2` |
| `JOB/VS.X` | `0x800AC548` (JP `0x800AA3A8`) | `src/job/vs/800AC548.c:61` | count | A shifted copy of `arg0` before the loop keeps the `sll` out of the loop |
| `JOB/SM.X` | `0x800D1F18` (JP `0x800CF88C`) | `src/job/sm/800D1F18.c:366` | volatile | A volatile read of `gBreedNameCategory` in the first category loop. Seven plain forms did not match. Round 6. |
| `JOB/SM.X` | `0x800C1D68` (JP `0x800BF694`) | `src/job/sm/800C1D68.c:241` | count | A block local `s16 on = D_8010D29C;` stops the jump threading past the second test. A `volatile` read gave `lhu`. Round 7. |
| `JOB/VM.X` | `0x8009E290` (JP `0x8009C718`) | `src/job/vm/8009E290.c:918` | count | `(o = arg1 * 4, p = D_800AB290, ...)` sets the order of expand: the index shift comes before the base address. Round 8. |
| `JOB/SM.X` | `0x800A32D4` (JP `0x800A1CC8`) | `src/job/sm/800A32D4.c:231` | no tag | Four copies of the refusal in case 2, one for each failed test. One shared refusal gives one instruction less. This can be the original form, so it has a comment and no tag. Round 8. |
| `JOB/SM.X` | `0x800A6804` (JP `0x800A4CF4`) | `src/job/sm/800A6804.c:257` | count | `p = (u8 *)&gSave` set in the test of the inner loop. `loop.c` moves its two insns. The higher move count keeps the `y + j * 0x38` sum in the inner loop, and `0xD64` stays out of the giv start. Round 9. |
| Exe | `0x8001D990` (JP `0x8001BCA8`) | `src/main/8001D990.c:157` | layout | `v << 1`, not `v * 2`, keeps two shifts apart in a multiply by 72 |

On JP, `JOB/VS.X` `0x800BEA9C` does not need its US weight block or its two
base locals. They are in the US arm of the conditional.

## Other forms to look at again

These have no tag. They are workarounds for the build, not for the
compiler's choices.

- `src/job/sm/800CE924.c`: two struct copies from asm rodata, so that the C
  rodata holds only the jump table (alignment, [`matching.md`](matching.md)
  round 4).
- `src/job/sm/800C7BFC.c`: an `if` with an empty first arm.
- `src/job/sm/800CC338.c` (US arm): the local `k` is set to `0x80000000`
  in one block and read in a block that runs only when the first one did
  not. So the C reads `k` with no value. GCC 2.8.1 loads the constant at
  the use, and the function matches. Another compiler can give a wrong
  result. The native build needs a seam here, or the real source form
  (round 5). The JP arm writes the constant at the add and has no such
  read.
- `src/job/sm/800D1F18.c`: the array of the nine values is `float v[8]`,
  as the retail frame proves. `v[8]` is written over the saved `$s0`. The
  native build needs a seam and a `DIVERGENCE.md` entry (round 6).
- `src/job/sm/800D1F18.c`: the boost loop reads `gNurseryBoosts[2]`, the
  byte after the array, when both boosts are set.
- `func_800C490C` (`JOB/SM.X`) is declared with a `u8` parameter in
  `800C1D68.c` and defined with `s32` in `800C490C.c`. Both match. Put one
  prototype in `src/job/sm/sm.h`.

## How to remove a row

1. Read the two priorities in the `.greg` dump (`cc1 -dg`).
2. Find real source that gives the same counts: a macro that expands to two
   statements, an inlined function, a different loop form.
3. Run `make` for both regions. Remove the tag and the row only when both
   print `OK`.

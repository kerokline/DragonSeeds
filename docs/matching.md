# Matching

How to match one function, and what we learned while doing it. The retail
bytes decide. A score or a side-by-side diff is only a lead: `make` must
print `OK`.

## The loop

1. Read the function in `asm/us/`, its callers and its callees.
2. Write the C in a file under `src/`. Make that range a `c` segment in
   `config/slus_007.34.yaml` (example: `src/main/8001A938.c`).
3. Run `make`. A function that does not match changes the SHA-1, and the
   check fails.
4. To see why, compare the compiler output (`build/us/src/<file>.s`) with
   the retail asm, one instruction at a time.

## Frost's lessons from BoF3

*Breath of Fire III* is fully matched, and its matching guide records what
worked at the end, when only the hard functions were left:
[raulcorreia7/bof3-decomp `docs/matching.md`](https://github.com/raulcorreia7/bof3-decomp/blob/73f88f8b6665833ac9cdc69469ac31120b97cfe4/docs/matching.md)
(commit `73f88f8b`, 2026-12-16). That repo is CC0. We link to it and do
not copy it. Read these sections before a long try:

| Section | Use it when |
|---|---|
| Diagnose | The first difference has a type: `branch`, `imm`, `insert`, `delete`, `opcode`, `regalloc`, `scheduling` or `compiler`. |
| Tactics | You see an asm shape and want the C that makes it. Each row names a matched example. |
| Forms that broke ties | The instructions are the same, but the registers or the order are different. |
| Compiler rules by pass | A near miss. Find the pass that decides it (cse, loop, sched1, local or global allocation, jump, reorg), and change what that pass reads. |
| Known blockers | Before a long try. It lists what failed and what helped. |

Earlier, part of these lessons was in a second file,
`.agents/skills/decomp/references/match.md`. In December 2026 the upstream
repo moved that file into `docs/matching.md` (commit `6ba2cd2c`). Use the
link above, not an older copy.

### What carries over to Dragon Seeds

Status: **inferred**, 2026-12-18. BoF3 was built with GCC 2.7.2. Dragon
Seeds was built with GCC 2.8.1 ([`toolchain.md`](toolchain.md)). So read
each lesson as a lead, not as a fact about this game.

- **The pass rules probably carry over.** GCC 2.8.1 writes the same pass
  dumps as 2.7.2. Measured: `cc1 -dl -dg -dL -dS -dc -ds -dj` on
  `src/main/8001A938.c` writes `.lreg`, `.greg`, `.loop`, `.sched`,
  `.combine`, `.cse` and `.jump`. The binary has no gcse pass, and it
  rejects `-fno-rerun-loop-opt`, as Frost found for 2.7.2.
- **Global address lessons do not carry over directly.** GCC 2.7.2 writes
  `sw $2, sym`, and the assembler expands it. GCC 2.8.1 writes the
  `%hi`/`%lo` pair itself and can keep the `%hi` in a register
  ([`toolchain.md`](toolchain.md), section 2). Test each address-spelling
  tactic again (pointer local, symbol, `volatile`).
- **Division lessons carry over to one file only.** BoF3 uses
  `--expand-div`. This game does not, except exe `0x80051090` (US),
  measured in round 3.
- **`char` signedness is open here.** BoF3 uses `-funsigned-char`. We have
  no function yet that decides it.
- **The method carries over completely.** Find the pass, then change what
  it reads. Do not change spellings at random. Only the full link proves a
  match.

When a BoF3 lesson works on this game, add a row below with the US address.
Then the row is **measured** for Dragon Seeds.

## Lessons from this game

| Asm shows | Write | Where |
|---|---|---|
| A buffer address goes into `$a0` before the stores that clear it, and the call after them has no visible argument setup | Pass the buffer to the call. The call takes it as `$a0`. Without the argument, GCC stores through `%lo(sym)` and the order changes. | US `0x8001A938` |

Round 1 (2026-12-18) added the rows below. Each one comes from a matched
function. "Near miss" marks a row that helped but did not finish a match.

**Order of statements and stores**

| Asm shows | Write | Where |
|---|---|---|
| Stores to one struct in an order that is not the field order | Write the stores in the retail order. The scheduler keeps their relative order. | US `JOB/O1.X` `0x8009E304`, `JOB/SM.X` `0x800D6FCC` |
| Byte stores in the order `0x16`, `0x15`, `0x14` | A chain, `s.u14 = s.u15 = s.u16 = x;`. The rightmost is stored first. | US `JOB/DM.X` `0x800A7648`, `JOB/SM.X` `0x800D116C` |
| A load scheduled before earlier stores to the same struct | Put the statement that uses the load first | US `JOB/DM.X` `0x800A6FD8` |
| The order of two `lui` for two global stores | It follows the source order of the stores | US `JOB/CM.X` `0x8009F1DC` |
| A byte global loaded before a halfword global that comes earlier in the argument list | Read the byte into a local first, then pass it | US `0x8001A8E4` |
| `&= ~1` and `&= ~2` as two `and` instructions | Two statements. One statement folds into `& ~3`. | US `JOB/VS.X` (see `0x800BE954`) |

**Globals and pointers**

| Asm shows | Write | Where |
|---|---|---|
| `lui` + `addiu` of a global again for each access, with no base kept in a register | Index the global in each statement (`D[i].f`). Do not keep `&D[i]` in a pointer local. | US `JOB/TM.X` `0x800A6118`, `JOB/CM.X` `0x8009EFF0`, `JOB/VS.X` `0x800ABF98`, `JOB/SM.X` `0x800DCE64` |
| `%lo(sym+0x10)` on a symbol | A struct field, `.unk10[i]` | US `JOB/VS.X` `0x800C3D28` |
| One word stored as `lui 0x1; ori N` to a global that is read as `lh 0x2(base)` | A struct of two `s16`, and the store `*(s32 *)&D = 0x1000N;` | US `0x8001B948` (and 11 functions of this kind, `0x8001B9A0`-`0x8001BEF4`) |
| `lui`/`ori` of a constant address at the function entry, used in one arm | A pointer local at the top: `s32 *p = (s32 *)0x80160004;` | US `JOB/SM.X` `0x800DB65C` |
| The `%hi` of a global is loaded again after a call. GCC keeps it in `$s0` instead | Set the result local in both arms (`ok = 1;` / `ok = 0;`), then store it. A preset `ok = 0` keeps `%hi` in `$s0`. | US `0x800165A0` |
| A function pointer from a table stored to a global in the `jalr` delay slot | `G = T[i]; G();` | US `0x8001BDC8`, `JOB/VS.X` `0x800BB5A0` |
| `addu v0, s2, v0` (base first) for `p->arr[p->idx]` | A struct with an array member. A `s32 *` array gives `addu v0, v0, s2`. | US `JOB/DM.X` `0x800A8880` |
| A load reordered against a store to a struct | Make the scalar an array (`s16 X[]; X[0]`) | US `JOB/VS.X` `0x800BD118` |
| The same pointer into one global, in a different register in each branch | One pointer local for each branch | US `JOB/O1.X` `0x8009E39C` (near miss: 35 differences to 7) |

**Locals, types and constants**

| Asm shows | Write | Where |
|---|---|---|
| `addu vX, sN, zero` copies a flag before `beqz vX` | Declare the flag `s16` or `s8`, not `s32`. With `s32`, combine removes the copy. | US `JOB/DM.X` `0x800A78F8` |
| An `s16` result, zeroed in `$t0` and not `$v1` | Declare the result `s16`, not `s32` | US `JOB/SM.X` `0x800D701C` |
| A constant such as `0x80000000` in `$s0` from the prologue, used after calls | A local `s32 flag = 0x80000000;` that the code uses more than once. With one use, GCC propagates it. | US `JOB/SM.X` `0x800CC99C`, `0x800CF554`, `0x800CBCDC` |
| `lw` of a global, `sll 1; andi 0x10`, stored to a `u8` field, with no `lbu` | `(x * 2 & 0x10)`. `((x << 1) & 0x10)` lets combine narrow the load. | US `JOB/SM.X` `0x800D6E60`, `0x800BFB7C` |
| `(e) * (e)` in one register, and a temp changes the allocation | Write the expression two times in one statement | US `JOB/SM.X` `0x800D7080` |
| `(cond == 0) * 240` as shifts and a subtract, not a branch | `s32 t = x == 0;` and then `t * 240` | US `JOB/DM.X` `0x800A8A84` |
| `addiu` of a constant before the scaled index is added | Keep the source term order: `j + (0x19 - i * 2)`, `arg2 + 0x10 + arg3 * 32` | US `JOB/DM.X` `0x800A78F8`, `JOB/CM.X` `0x800A09E0` |
| `sll`/`sra` 16 kept around an add, and the constant not reassociated | An `(s16)` cast on the subexpression | US `JOB/TM.X` `0x800A58EC` (near miss) |
| An odd `lh` reload in a compare chain | An `(s16)` cast on the later compares | US `JOB/VS.X` `0x800BFFF4` |
| A stack `u16` argument read with `lhu` where it is used | Declare the argument `s32`, and pass it to a `u16` parameter | US `JOB/VS.X` `0x800C4318` |
| A constant counter `lui s0, 0x80; addiu -1`, which splat names `D_7FFFFF` | Write the plain constant `0x800000` | US `JOB/DM.X` `0x800A8880` |
| A divide by the magic number `0x10624DD3` and a shift | Check the shift. It was `/2000`, not `/1000`. | US `JOB/CM.X` `0x8009EFF0` |

**Loops and control flow**

| Asm shows | Write | Where |
|---|---|---|
| A loop counter zeroed in `$s1` in the prologue, before calls that do not use it | `s16 i = 0;` at the declaration, then `for (; i < N; i++)` | US `JOB/DM.X` `0x800A7564` |
| The allocation follows how loop variables are reused | Reuse one counter for both loops, or give each loop its own counter. Try both. | US `JOB/VS.X` `0x800B9308`, `0x800AE9E0`, `0x800AE380` |
| A backward copy loop with `j` to itself and no exit test | An unsigned counter, `for (i = n - 1; i >= 0; i--)`. The original has this bug, and GCC removes the test. | US `0x80016A44` |
| `bnez r, found` and `beqz s0, out` in a retry loop | `while (1) { r = f(); if (r) break; if (--i == 0) return; }` | US `JOB/DM.X` `0x800A8880`, `0x800A8594` |
| `v0 = 1` in a branch slot, then `v0 = 0`, then `v0 = 1` | `if (a \|\| b) return 1; return 0;`. `return a \|\| b;` gives a different shape. | US `JOB/DM.X` `0x800A7648` |
| `blez` and `slti`, not one unsigned range compare | Nested `if (x > 0) { if (x < 4) ... }` | US `JOB/VS.X` `0x800BE954` |
| Two branches end in one shared tail call | Write the same call at the end of each branch. GCC cross-jumps them. | US `JOB/CM.X` `0x800A09E0`, `JOB/VS.X` `0x800C3E58` |
| Two return paths, each with its own move to `$v0` | A separate `return r;` in the first branch | US `JOB/CM.X` `0x8009EFF0` |
| `addu a3, zero, zero` in the `jal` slot, and `$a0` not set before the call | The function passes its own `arg0` through: `func(arg0, 0)` | US `0x80016A98` |
| A local in the frame whose address goes to a call, then used as a counter | `n = arg0; f(&n, buf);`, then use `n` as the counter | US `JOB/TM.X` `0x800A524C` |

**Inlining**

| Asm shows | Write | Where |
|---|---|---|
| A pointer to a local struct in `$v1` (`addiu $v1, $sp, N`), with stores in another function's order | That function is inlined. The original file holds both functions. For now, `src/job/sm/800D6FCC.h` holds the body, and `0x800D70C4` includes it as `static inline`. When files are merged, put both in one file and compile it with `-O3`. | US `JOB/SM.X` `0x800D70C4` (callee `0x800D6FCC`) |

### Round 2 (US, 2026-12-18)

Round 2 added the rows below. Each one comes from a matched function,
unless the row says "near miss". All addresses are US.

**Order and form of statements**

| Asm shows | Write | Where |
|---|---|---|
| A rotate: `or` into the `srl` register | Put `x << 16` in a temp, then `(x >> 16) \| y` | Exe `0x80014B58`, `0x800149F4` |
| Constants that are not hoisted out of a loop | Write the loop with a label and `goto` | Exe `0x800168F4`, `0x80016998`, `0x800165FC` |
| A constant hoisted out of the inner loop, and a giv that retail does not make | Put the code that runs after the loop into the loop's `break` block | Exe `0x80015A44` |
| A redundant `blez` before a clear loop | A redundant guard: `if (lim > 0) { for (n = 0; n < lim; n++) ... }` | `JOB/DM.X` `0x800A2EF0` |
| A bound test at the bottom of the loop | `for (...) { if (i >= lim) break; ... }` | `JOB/SM.X` `0x800C5CC8` |
| A test repeated before the loop | `x = f(); while (a == x) x = f();` | `JOB/SM.X` `0x800C6540` |
| The `else` block comes first | Invert the test: `if (v == 0) { ... } else { ... }` | `JOB/SM.X` `0x800C9444` |
| A store placed early, or a load placed before a constant store | Move that statement in the source. The scheduler keeps most source order. A script that tries each order of a block found two of these. | `JOB/VS.X` `0x800BD118`, `0x800B0E98`, `0x800BCDE0` |
| `sb` before `andi` | `X++; n = X;`, not `n = ++X;` | `JOB/SM.X` `0x800CE514` |
| A constant store after a call | Put the call result in a new local that is used once | `JOB/VS.X` `0x800C0264` |
| An argument field loaded before the call | Read the field into a local before the call | `JOB/VS.X` `0x800C4580` |
| The order of `lbu`/`addu` at the start of a loop | Try each order of the local initializers | Exe `0x800160B8` |

**Control flow and switches**

| Asm shows | Write | Where |
|---|---|---|
| The same instructions at the end of two arms, before one shared call or store | Write the call or the store in each arm. GCC cross-jumps them. | Exe `0x8001B7A4`, `0x80019890`; `JOB/VS.X` `0x800BB788`; `JOB/SM.X` `0x800CA080`; `JOB/VM.X` `0x800A577C` |
| A case jumps into the middle of the tail of another case | The other case falls through into a shared label. The first case ends with `goto common;`. | `JOB/TM.X` `0x800A09C8` |
| `beqz`, `bltz`, `slti 8` | A `switch` with `case 1 ... case 7`, and an explicit `case 0` beside `default` | `JOB/O1.X` `0x8009DF04` |
| A three-way pointer choice with `beqz` and `beq` | A `switch` with `case 0`, `case 4` and `default` | `JOB/SM.X` `0x800CA510` |
| `case 1` and `case 3` placed before `case 2` | Write `case 1: case 3:` before `case 2:` | `JOB/SM.X` `0x800C73E8` |
| The switch value and an earlier test result both in `$v1` | One local for both: `t = (f >> 4) & 1; if (t) ...; t = f & 0xF; switch (t)` | Exe `0x800193DC` |
| Each switch case uses a different temp register | A separate local for each case | `JOB/VS.X` `0x800BBC78` |

**Types, locals and registers**

| Asm shows | Write | Where |
|---|---|---|
| `sll`/`sra` 16 of an argument at each call | Declare the parameter `s16`. With no extension at entry and the raw register stored, declare it `s32`. | Exe `0x8001A840`, `0x800193DC` |
| `andi` after a call | The callee returns `u8`. Where there is no `andi`, declare it `s32`. | `JOB/SM.X` `0x800CE514`, `0x800CA510` |
| `lb` and `bltz` | `(s8)x >= 0` | `JOB/SM.X` `0x800CE514` |
| `srl` and `slt` | `(s32)((u32)(a & 0xFF) >> 3)` | `JOB/SM.X` `0x800C5CC8` |
| A constant loaded into an `$s` register in the prologue | Give the local its value at the declaration: `s16 n = 10;` | `JOB/SM.X` `0x800C5CC8`, `0x800CD150` |
| `s16` locals in registers in an unexpected order | Declare them in the retail register order | `JOB/VS.X` `0x800B7AFC` |
| One callee-saved register holds three different values | Use one variable for all three | `JOB/VS.X` `0x800BB920`, `JOB/O1.X` `0x8009E39C` |
| A ceiling division | `x / 0x2000 + ((x & 0x1FFF) != 0)` | Exe `0x8001A654` |
| A signed `/127` with no sign fix | `u8 * k / 127` | Exe `0x8001A6DC`, `0x8001A9A0`, `0x80018E8C` |
| A volatile counter, loaded again before each compare | `volatile s32 i = N; ... i--; if (i == 0)` | `JOB/DM.X` `0x800A8904` |
| Two call results stored to the stack and loaded again | `s32 res[2]; res[0] = f(0, 0); res[1] = f(0, 1);` | `JOB/TM.X` `0x800A09C8` |
| The order of terms in an address add | Keep the C term order. `arg1 - 0xA0 + k * 8` matched, and `arg1 + k * 8 - 0xA0` left 2 differences. | `JOB/DM.X` `0x800A2EF0`, `0x8009F30C` |
| A giv start value that holds `arg0 * 160`, and a constant that is not reassociated | `i * 8 + 0x28 + arg0 * 160`, and `(s16)(cnt * 8 + 0x10)`. This removed the round-1 "loop-invariant hoisting" blocker for TM `0x800A58EC`. | `JOB/TM.X` `0x800A58EC`, `JOB/VM.X` `0x800A8014` |

**Globals, arrays and structs**

| Asm shows | Write | Where |
|---|---|---|
| A store kept before the load of a scalar global | Read the scalar as an array member (`D_8008D610[2]`, not `D_8008D618`). Through a struct or array, GCC 2.8.1 treats the two as not aliased. Measured: 136 differences went to 47, and then to 0. | `JOB/VS.X` `0x800C32E8`, `JOB/SM.X` `0x800C73E8` |
| One offset register (`+0x320`) for two stores in each iteration | A 2D array: `X[0][i] = ...; X[1][i] = ...;` | `JOB/VS.X` `0x800BF71C` |
| `lbu 0x38F(reg)`, with the constant folded into the offset | A nested struct, `D[p].arr[idx].field` | `JOB/VS.X` `0x800C32E8` |
| A byte at `sym+1` with its own `%hi`/`%lo` | A separate symbol for that byte in the region map | `JOB/SM.X` `0x800CB2AC` |
| A `%hi` used again for an archive at a constant address | `u8 *base = (u8 *)0x80160000;` and `base + ((s32 *)(base + 4))[i]` | Exe `0x8001ACC4` |
| A `MATRIX` copied word by word | A struct assignment, `c->coord = m;` | Exe `0x8001B25C`, `0x80017E1C` |
| A stream pointer that does `+2` and then loads again | `p16 = G; p16++; G = p16 + 1; X = *G++;` | `JOB/VS.X` `0x800ACB0C` and three siblings |
| A second giv with negative offsets in a stream parser | Read `p[k]`, and do `p += 20` at the end of the loop. `*p++` makes no giv. | `JOB/VS.X` `0x800B0B68` |
| GTE instructions | The macros in `include/gte.h` | `JOB/VS.X` `0x800B06F4`, `0x800B0918` |
| A debug string in rodata | `extern char D_xxx[];` in the C file. Strings need no rodata pairing. | `JOB/CM.X` `0x800A19E0` |

**Inlining and siblings**

| Asm shows | Write | Where |
|---|---|---|
| A sibling function's body inside the caller | A `static inline` copy of the callee in the caller's file. GCC 2.8.1 inlines it at `-O2`. | `JOB/DM.X` `0x800A8330`; exe `0x80015BD8`, `0x800160B8` |
| Code that is the same as a matched function in another overlay | Copy that C and change the global names. Compare the opcodes of unmatched functions with all built objects to find these. | `JOB/VM.X` `0x800A75C0`, `0x800A7974`, `0x800A82BC`; `JOB/TM.X` `0x800A58EC` |

**Rodata and jump tables**

| Asm shows | Write | Where |
|---|---|---|
| A function with a jump table | Split the rodata around the table, and give the table range the C file's name: `[0x168, .rodata, 800A09C8]`. Then the linker puts `800A09C8.o(.rodata)` there. | `JOB/TM.X` `0x800A09C8` |
| splat stops with "rodata section was not prefixed with a dot" | A rodata block has the same name as a `c` segment. Name the block by its own address. | Exe rodata at `0x800100C0` |

### Round 3 (US, 2026-12-19)

Round 3 added 77 functions and the rows below. Each row comes from a
matched function, unless it says "near miss". All addresses are US.

**Loops**

| Asm shows | Write | Where |
|---|---|---|
| The archive load loop: `lui 0x8012` in each pass, and the constant not folded into the giv | `src = ((s32 *)(base + 4))[i]; src += (s32)base; dst = 0x80120000; dst += i * 0x8100; f(src, dst, 0);` in a plain `for`. `dst` is set twice, so the loop pass cannot fold the constant. | `JOB/DM.X` `0x800A55F8`, `0x8009DD84`; `JOB/SM.X` `0x8009FEB8` |
| The same loop, with the string call's `lui a1` in the delay slot | Call `func_800168F4(str, (void *)0x80160000)` before `i = 0; base = ...;` | `JOB/CM.X` `0x8009D7D0`, `JOB/TM.X` `0x8009D9AC`, `JOB/VM.X` `0x8009D9A4`, `JOB/O1.X` `0x8009D748` |
| A count-up loop with the bound in a register (`slt`, not `slti`), not reversed | Put the bound in a local: `s32 n = 0x82; for (i = 0; i < n; i++)` | `JOB/SM.X` `0x800BFCF8` |
| A `while` loop that is not rotated (test at the top, `j` back) but is still loop-optimized | `for (;;) { s16 t = X; if (A < t) break; ... }`. The block local stops the copy of the exit test. | `JOB/SM.X` `0x800C3144` |
| A constant loaded again before each `mult`, or `x / 4` not folded | Put the constant in a local that is set before the loop | `JOB/VS.X` `0x800AE5E4` |
| The `%hi` of a global is not hoisted into a saved register | Write the retry loop with a label and `goto`, not `do`-`while` | Exe `0x80016234` |
| A giv start value in the wrong place, or a pointer and its giv in swapped registers | Use a new pointer local for that loop: `p = T[i]; p += 4;`, not `&T[i][4]` | `JOB/VS.X` `0x800BF2E0`, `0x800AE5E4` |
| Two down-counting clear loops with separate pointer registers | `while (i >= 0) { *p = 0; i--; p--; }` with a pointer local for each loop | Exe `0x8001872C` |
| Two givs (object and `object + 4`), and `i++` in the `jal` delay slot | A pointer local, and `obj++, i++` in that order. Direct indexing left 8 and 4 differences. | Exe `0x800517A0`, `0x80051548` |

**Control flow and switches**

| Asm shows | Write | Where |
|---|---|---|
| A store or a call at the join of an `if`/`else` | Write it in each arm. GCC cross-jumps them. | `JOB/SM.X` `0x800A2C80`; `JOB/TM.X` `0x800A5B94`; exe `0x80051090` |
| `move v0, sN` kept at a shared exit | `break` out of the switch, not `return ret` | Exe `0x80017F34` |
| A struct-return copy with `move v0` after it and a label before it | Two `return f;` statements | Exe `0x800158AC` |
| A branch from inside a case into the middle of a test after the switch | `goto chk;` to a label inside that `if` | Exe `0x80014790` |
| `return -1` after the open test, and the read error branches back to it | `if (fd < 0) { err: return -1; }` and `goto err` | Exe `0x80016234` |
| `bgez x`, with `0x80000000` loaded early | `if (x & 0x80000000)`, not `x < 0` | Exe `0x8001BF7C` |
| A jump table with a last case equal to the default | Write `case 10: default:`, so the table has the retail length | `JOB/TM.X` `0x800A2F60` |
| `slt` with its operands loaded in the other order | Swap the comparison: `a > b`, not `b < a` | Exe `0x80051090`, `0x800512F0` |
| `slti`, not `sltiu`, on a `u16` compare | `(x & 0xFFFF) >= N` | `JOB/VS.X` `0x800C409C` |
| The `else` arm comes first in a list cursor | `if (win >= rest) {...} else if ...` | Exe `0x80019540` |

**Globals, arrays and structs**

| Asm shows | Write | Where |
|---|---|---|
| A dead store kept before `x \|= A; x &= ~B` on one global | `t = G \| A; *(volatile s32 *)&G = t; G = t & ~B;`. This removes the round-1 blocker. | `JOB/VS.X` `0x800BE954`, `0x800B9644` |
| The table address loaded after the index | `*(T + i)`, not `T[i]` | `JOB/VS.X` `0x800B9644` |
| All loads of a rodata table before the stores, or no reload after stores | Declare the table `const` | Exe `0x8001D180`, `0x8001C25C` |
| A base and `0x2(base)`..`0xA(base)` loads, with `0x60` not folded | Put the index in a variable: `i = 6; D[i].unk0` | `JOB/VM.X` `0x8009DB30` |
| One saved register holds a base for two calls, and the second argument is `base + 0x6C` | `D_80092248 + 0x6C`, not the symbol at that address | `JOB/TM.X` `0x800A2F60` |
| A table index evaluated before the next base address | `(&T[idx])->f[0]`, not `T[idx].f[0]` | `JOB/DM.X` `0x800A06CC` |
| The record base added late, as `addu s2, v0, s8` | `d = &D_80084350; r = (Unk84350 *)((Rec *)d + arg0);` | `JOB/SM.X` `0x800A18AC`, `0x800A1E58` |
| A struct address kept in one register through an `if` chain and into a call | A pointer local: `rec = &D_80091DF8;` | `JOB/SM.X` `0x800D189C` |
| A `%hi` of its own for a field of a struct | A separate `extern` for that field | Exe `0x80014790`; `JOB/SM.X` `0x800C3144` |
| A struct passed by value: `lw a0`-`a3`, then block copies to the stack | `func_80018218(D_8008D800)`, with an 11-word struct | `JOB/DM.X` `0x800A0F84` |
| `lw`/`lh`/`lb` and `sw`/`sh`/`sb` stack copy of a string, not `lwl`/`lwr` | `memcpy(path, D_xxx, 7)`, with the `extern` declared `__attribute__((aligned(4)))` | Exe `0x80015DB8`, `0x80016234` |
| A dead `lhu` of a field before `+= 0x100` | Make that field `volatile` | Exe `0x8001A098` |
| Stride 80 for `GsCOORDINATE2` | The struct is 0x50 bytes: it has `param`, `super` and `sub` after `workm` | Exe `0x80019B74` |

**Types, locals and registers**

| Asm shows | Write | Where |
|---|---|---|
| A value from a record lands in a saved register that is also a loop counter | Reuse the counter for it: `i = r->x; if (i >= 100) i = 99;` | `JOB/SM.X` `0x800A18AC`, `0x800A1E58` |
| One saved register holds a clear-loop counter, a loaded value and a later counter | One variable for all three | `JOB/O1.X` `0x8009D748` |
| Loop counters one saved register off | Try each way to share or split the counters with a script. 6 of 64 choices matched. | `JOB/CM.X` `0x8009D950`; `JOB/SM.X` `0x800B816C` |
| An address-taken stack variable used as each loop counter | One `s32 i`, passed as `&i`, used for all loops | `JOB/SM.X` `0x800A7800` |
| Temps `t1`/`t2`/`t3` in a different order in a leaf | A local copy of the parameter: `s32 q = arg1;` | `JOB/VM.X` `0x800A16EC`; `JOB/SM.X` `0x800C566C` |
| A value that only feeds a call is loaded into a saved register | It is another variable that lives across calls. Reuse that variable. | `JOB/DM.X` `0x8009F658` |
| An extra `andi` on an index | Declare the index `s32`, not `u8` | `JOB/DM.X` `0x8009DF50` |
| A stack argument read with `lw` and `sll`/`sra`, not `lh` | Declare the parameter `s16` in the definition and in the prototype | Exe `0x800514A4` |
| `a2`/`a3` not set before a `jal` | The callee has fewer parameters than the prototype | `JOB/SM.X` `0x800D189C` |
| An unused area in the frame | An unused local array, `s32 pad[N]` | `JOB/SM.X` `0x800D360C`, `0x800D39C8` |
| `x * 300` as `(x * 25) * 4`, then `* 8 + * 4` | `b = x * 100; ... b * 3` | `JOB/VM.X` `0x800A16EC` |
| A division result in a saved register | `i = r->x; i /= 10;`, not `i = r->x / 10` | `JOB/SM.X` `0x800A18AC` |
| A subterm such as `(x - 0xA0)` kept apart, not reassociated | An `(s16)` cast on the subterm. It costs no instruction before an `sh`. | `JOB/SM.X` `0x800D360C`; `JOB/TM.X` `0x800A5B94` |
| Register saves together at the top, not mixed with stores to a local array | An initializer, `s16 tail[2] = {0x5C6, 0x5B0};` | `JOB/SM.X` `0x800C3144` |

**Rodata, soft float and other tools**

| Asm shows | Write | Where |
|---|---|---|
| A jump table | The C rodata segment holds only the table. The next rodata segment starts at the table end, which can be before the next label. | `JOB/CM.X` `0x8009D950` (9 words, next segment at `0x34`) and 17 other functions |
| A local array copied from rodata (`lwl`/`lwr`, or 3 `lb`/`sb`) | A local array with an initializer, and a `.rodata` split for it | `JOB/SM.X` `0x800D6870`; exe `0x8001B5A4` |
| The link stops with "jump to a non-instruction-aligned address" after a string is used in C | A string literal makes rodata in the C object, and the text moves. Keep the string in asm rodata and declare it `extern`. | `JOB/CM.X` `0x8009D7D0` |
| `jal` to exe `0x8001E2E0`, `0x8001F150` and others, with `double` constants | Plain `float`/`double` C. With `-msoft-float`, GCC calls the libgcc helpers. Their US addresses are in `config/job/sm.symbol_addrs.us.txt`. This removes the round-1 soft-float blocker. | `JOB/SM.X` `0x800C8AEC` |
| `break 7`/`break 6` after a `div` | maspsx `--expand-div` for that file ([`toolchain.md`](toolchain.md), section 6) | Exe `0x80051090` |
| A `nop` in the epilogue before `jr ra`, in the LZSS file | GCC 2.7.2 and ASPSX 2.34 for that file | Exe `0x80016AE0`, `0x80016B78`, `0x80016E48` |
| Three copies of one search loop in a function | One `static inline` function, called three times | Exe `0x80015DB8`, `0x80016234` |
| A symbol that splat names as a scalar | Check if it is a member of a struct or an array. That spelling changes addressing and scheduling. | `JOB/VS.X` (near misses `0x800BD314`, `0x800BE254`) |

**Frost's BoF3 lessons in round 3.** Status: **measured**, but narrow. The
lanes used only the Frost rows that this file already holds. No lane tried
a row from Frost's guide itself. Of 77 matches, about 7 needed one of those
rows.

- "Index the global directly" worked at exe `0x8001E1E8`, VM `0x800A16EC`
  and VM `0x800A0D88`. The opposite, a pointer local, was needed at exe
  `0x800517A0` and `0x80051548`.
- "Give each loop its own counter" worked at exe `0x8001872C`. The
  opposite, one shared counter, was needed at CM `0x8009D950`, O1
  `0x8009D748` and SM `0x800B816C`. So the lesson here is "try each
  partition of the counters", not one direction.
- The division lesson applies to one file: exe `0x80051090` needs
  `--expand-div`.
- GCC 2.7.2, the BoF3 compiler, built the LZSS file. Frost's rows were not
  tried on it.

**Frost's BoF3 lessons that worked here** (rounds 1 and 2): index the
global directly, not through a pointer local; give each loop its own
counter; and the method (find the pass in the `.lreg` dump, then change
what it reads). The `$at` global spelling does not carry over: our `cc1`
never writes it for a symbol.

**Open blockers.** Each one stopped more than one function. All
addresses are US.

- Global allocation gives a saved register to the wrong value: a hoisted
  address, a constant or a short-lived temp gets a higher priority than a
  parameter or a counter, and no source order changes it. `JOB/SM.X`
  `0x800BF310` (9 differences), `0x800BCA04`, `0x800C9A44`; `JOB/DM.X`
  `0x8009E908` (30, one swap); `JOB/VS.X` `0x800BD314`, `0x800B1114` (7);
  `JOB/CM.X` `0x8009F43C`.
- A local that is set once to a constant gets a `REG_EQUIV` note and
  loses its register. Retail keeps it in a saved register for the whole
  function. `JOB/DM.X` `0x800A1624`; `JOB/CM.X` `0x800A03D8`, `0x800A0D18`.
- Loop-invariant hoisting, or a combined giv, that retail does not have.
  `JOB/VS.X` `0x800AC548`, `0x800AC724` (about 3 instructions),
  `0x800BAF20`, `0x800C250C`; `JOB/SM.X` `0x800ADDCC`, `0x800BC434`,
  `0x800C4228`; `JOB/DM.X` `0x800A5D00` (4 differences, a giv start value).
- The archive-header loaders: retail loads a header word into the
  register of its `%hi`, or keeps copies of base pointers. Exe
  `0x800187F4` (15), `0x8001B06C`, `0x80019130`, `0x800199AC`.
- A schedule that no statement order gives. `JOB/VS.X` `0x800BD9CC`,
  `0x800BDCD0`; `JOB/SM.X` `0x800BBD68` (5), `0x800C37BC`; exe
  `0x8001D454` (12), `0x8001C654`.
- Cross-jumping that merges the tails of four cases but not their equal
  call bodies. Exe `0x80018218`.
- A 24-byte stride as `((v<<1)+(v<<2))<<2`, where ours is
  `((v<<1)+v)<<3`. `JOB/SM.X` `0x800C2A50`; exe `0x8001D990`.
- `x + 0x80000000` folded into a `subu`. `JOB/SM.X` `0x800CC338` (1).
- Delay slots that ASPSX filled and maspsx does not. `JOB/DM.X`
  `0x800A8DDC`, `0x800A8FE8`, `0x800A907C` match in all other
  instructions ([`toolchain.md`](toolchain.md), section 6).
- Hand-written asm, not C: `JOB/DM.X` `0x800A91AC`, `0x800A91DC`.

Round 3 removed these blockers: `x |= A; x &= ~B` (the volatile store),
the `lui 0x8012` load loop (`dst` set twice), the loop that is not
reversed (bound in a local), soft float (plain `float` C), and the jump
tables (18 functions matched with the rodata split). Rounds 1 and 2
removed two more: the `%hi` that is not tied to its load register
(`-mno-split-addresses`), and the hoisting in TM `0x800A58EC` (term order).

**Near misses after round 3** (US, difference count; a count from a
compare script can be about two times the number of instructions):

| Image | Function (differences) |
|---|---|
| Exe | `0x80016780` (1), `0x8001D454` (12), `0x8001C954` (13), `0x800187F4` (15), `0x8001C654` (25), `0x80018CC4` (33), `0x8001B06C` (36), `0x80015388` (37), `0x8001B1A4` (37), `0x8001365C` (38), `0x80019130` (40), `0x800199AC` (41), `0x80018218` (56), `0x8001D990` (83), `0x8001A1E4` (180) |
| `JOB/CM.X` | `0x800A0D18` (75), `0x8009F43C` (77), `0x800A03D8` (209) |
| `JOB/DM.X` | `0x800A8468` (1), `0x800A5D00` (4), `0x800A9128` (12), `0x8009E908` (30), `0x800A1624` (about 60 groups) |
| `JOB/SM.X` | `0x800CC338` (1), `0x800D3F18` (3), `0x800BBD68` (5), `0x800CCD78` (7), `0x800BF310` (9), `0x800B8558` (10), `0x800A15A4` (12), `0x800C2A50` (14), `0x800C6A84` (17), `0x800C0E80` (21), `0x800C37BC` (21), `0x800BCA04` (24), `0x800ADDCC` (29), `0x800D9344` (69), `0x800A24F4` (87), `0x800BC434` (202) |
| `JOB/VS.X` | `0x800C4680` (3), `0x800AC724` (about 3), `0x800BDCD0` (about 5), `0x800B1114` (7), `0x800AC548` (about 12), `0x800BD9CC` (15), `0x800B7C54` (26), `0x800B9F70` (30), `0x800BD314` (37), `0x800BF9E8` (45), `0x800C3608` (50), `0x800C250C` (60), `0x800BE254` (96) |

The near-miss C files of round 3 are in WSL on the owner's machine, at
`~/ds-r3/<lane>/nearmiss/<ADDR>.c`. The first line of each file gives the
count and the first difference. They are not in the repo.

Notes for the next try:

- Exe `0x80016780` matches with egcs 2.91.66, and its inlined copy in
  `0x80016234` matches with GCC 2.8.1. So the right C form is not found yet.
- Exe `0x80018218` and `0x8001C954` also need a rodata split when they
  match. SM `0x800A6804`, `0x800B8558`, `0x800C7BFC` and `0x800D3F18` need
  one too, next to an existing split.
- Not tried in round 3: exe `0x80012F08`, `0x80013B54`, `0x80017104`; CM
  `0x8009DF18`, `0x8009F830`; TM `0x800A0E18`, `0x800A20F8`, `0x800A35E8`
  (the same code as VM `0x800A5FB4`); VM `0x800A45D0`; SM `0x800A0040`,
  `0x800B4E2C`, `0x800BCF50`, `0x800BE048`, `0x800C010C`, `0x800C1D68`,
  `0x800C490C`, `0x800C7BFC`, `0x800CD6C4`, `0x800CE924`, `0x800D9680`,
  `0x800D9EA4`, `0x800DAE4C` and the SM functions above 1200 instructions;
  VS `0x800AFE8C`, `0x800B1B58`, `0x800B278C`, `0x800B6B44`, `0x800B7264`,
  `0x800BA3B4`, `0x800BC248`, `0x800BEA9C`, `0x800C0508`, `0x800C276C` and
  the VS functions above 990 instructions.

## Porting to JP

A US match is ported to JP with the same C file. Status: **measured**, JP
round 1 (2026-12-18), 167 functions. Rounds 2 and 3 added rows to the
table below.

1. Find the JP twin of the US function. Check it by what it calls and what
   it writes. A twin found only by position can be wrong.
2. Add a `c` segment at the JP offset in the JP config, with the same name
   as the US segment.
3. Map each symbol that the C uses to its JP address. Read the addresses
   from the relocations of the **JP-compiled** object, not the US one: the
   two compilers order the instructions differently. Map the function's
   own name too.
   - A name of an exe object goes in `config/symbol_addrs.jp.txt`.
   - A name of an overlay object goes in
     `config/job/<name>.symbol_addrs.jp.txt`. Two overlays can need one US
     name at two JP addresses (US `D_800A82BC` in CM and TM).
   - If splat already uses the US name for a different JP object, add a
     JP-only alias, `<name>_jp`, for that object.
4. Build both regions. If JP does not match, find the first difference.
   Add the smallest `#ifdef VERSION_JP` that makes JP match and keeps US
   matching. Say what kind of difference it is: constant, text, data or
   logic.

| JP shows | Write | Where (US) |
|---|---|---|
| A statement is missing | `#ifndef VERSION_JP` around it | Exe `0x8001A938`, `JOB/TM.X` `0x800A6118` |
| Only a number differs | A macro with a value for each region | `JOB/DM.X` `0x800A7564`, `JOB/SM.X` `0x800CBCDC` |
| The body of a US-only function, inside the caller | A `static inline` copy of that function under `VERSION_JP` | `JOB/VS.X` `0x800AF640` |
| Stack slots in a different order | Move a local into the block that uses it. US code stays the same. | `JOB/DM.X` `0x800A8594` |
| A number that differs in many files of one overlay (button masks) | One macro for each value in the overlay's header, with a value for each region | `JOB/SM.X`: `SM_PAD_OK` and others in `src/job/sm/sm.h` |
| A struct of the exe with a different layout (shorter name fields) | The struct under `#ifdef VERSION_JP`, with a padding array of the JP size | `JOB/VS.X` `0x800C32E8`, `JOB/SM.X` `0x800C5CC8` |
| A JP function that is mostly different | The whole JP body under `#ifdef VERSION_JP`, and the US body unchanged under `#else` | `JOB/TM.X` `0x800A58EC`, `JOB/SM.X` `0x800CD150`, `JOB/DM.X` `0x800A32A4` |
| A JP stack slot for a scalar local whose address the code takes | Declare it as an array of two, before the struct local. Cygnus gives a slot when an array is declared, and to a scalar only when its address is first taken. | Exe `0x80015A44` |
| splat stops: two names at one address | A round-1 `_jp` alias holds the address. If no C uses the alias, remove it, or rename it to the US name. | Exe `0x80017064`, `JOB/SM.X` `0x800A8198` |
| The archive load loop (`lui 0x8012` in each pass) | No change. The US C matches with the JP compiler. | `JOB/DM.X` `0x800A55F8`, `JOB/CM.X` `0x8009D7D0`, `JOB/SM.X` `0x8009FEB8` and four more |
| No test of `D_8005ACA8` | `#ifndef VERSION_JP` around the `if` line only, with the braces kept. Where JP only adds to a frame count, put that statement under `#ifdef VERSION_JP`. | `JOB/CM.X` `0x8009D950`, `JOB/TM.X` `0x8009DB38`, exe `0x80014790` |
| A scalar global read as base and offset of its neighbor | Read it as the array or struct member | `JOB/DM.X` `0x8009F658` |
| A loop counter and its pointer giv in swapped saved registers | Give the inner loops a different variable from the outer loop. Check that US still matches. | `JOB/DM.X` `0x800A06CC` |
| An index add in another order (`base + b*6`, then `+ a`) | A 2D array, `D[b][a]` | `JOB/DM.X` `0x800A06CC` |
| A `%hi` register used again for a store after an `if`/`else`, where one store after the join gives a new `lui` | Put the store in both branches. Cygnus merges the tails. | `JOB/VS.X` `0x800BE954` |
| A compare with a register that holds 1 (`bne x, s3`), not `beqz` | Test the stored copy (`A[0] == 1`), not `(a & 1) == 1` | `JOB/VS.X` `0x800BE954` |
| A branch delay slot filled with a store to a plain field of a struct that has volatile fields | On JP, make the fields plain, and reach the volatile ones through `*(volatile T *)&` | Exe `0x8001A098` |
| A US parameter replaced by a JP-only global | A macro for the argument with a value for each region, and the global as `D_<JP address>_jp` | Exe `0x80051548`, `0x800514A4` |
| One element of a US array is a separate JP object | A macro for that element with a value for each region | Exe `0x80051090`, `0x800512F0` |
| A wider type on JP (`lw`/`sltu` where US has `lbu`/`slt`) | The `extern` under `#ifdef VERSION_JP` with the JP type | Exe `0x80051548`, `0x800517A0` |
| An extra copy of an argument decides the temp registers | A JP-only `s32 p = arg0;` | `JOB/VM.X` `0x800A16EC` |
| "jump to a non-instruction-aligned address" after a C rodata of 6 or 10 bytes | A 2-byte `[off, pad]` subsegment before the next rodata split | `JOB/SM.X` `0x800C3144` |
| A rodata object that two functions read, and one is still asm | No local initializer and no rodata split. Use an `extern` struct and copy it. | `JOB/SM.X` `0x800C8AEC` |
| "symbol already defined": a JP-only object is at the address of a US name | Map the US name to its real JP address, and give the JP object a `_jp` name | `JOB/SM.X` `0x800A18AC`, `0x800B816C` |
| `jal` to exe functions with no name in soft-float code | The libgcc names in the overlay's JP map. Confirm each helper by its first words against US. | `JOB/SM.X` `0x800C8AEC` |
| A new `c` segment in the middle of an `asm` range hides the asm after it | Add an `[end, asm]` segment after the new `c` segment | Exe JP `0x8004F818`, `0x80014C98` |
| Two lanes map one exe name | Keep one line. A repeated line stops splat. Check also that no JP address has two names: a "JP-only" name can be the twin of a US name that another lane mapped. | `D_80088690` (JP `0x80095D28`), round 3 merge |

Not solved, JP round 3: `JOB/TM.X` `0x800A5B94` (JP `0x800A3D88`). The JP
body is written. 12 differences are left, all in register choice: retail
keeps an index in `a0`, and ours puts it in `s2`. The loops that share a
counter decide the order of `s0`-`s2`. A search of about 1,000 ways to
share the counters gave 12 at best. The file is in WSL on the owner's
machine, at `~/ds-r3/jp-tmvm/open/800A5B94.c`.

## Traps

| Symptom | Cause | Fix |
|---|---|---|
| The text moves by a few bytes after a config change | splat aligns each section end to 16 bytes by default | Keep `ld_align_section_vram_end: False` in the config |
| A function matches in a side-by-side diff but `make` fails | The diff masks relocations | Trust only `make`. Check the symbols that the relocations name. |
| `cc1` fails with `Value too large for defined data type` | The 32-bit `cc1` opened a file on `/mnt/c` | Use a pipe into `cc1`, as the `Makefile` does |
| A side-by-side diff shows false shifts near a `mult` | `objdump -d` hides runs of zero words (`nop`) as `...` | Use `objdump -z` |
| The asm of a function is gone after it becomes a `c` segment | splat writes no asm for a `c` range | Split the original config again into a scratch folder, and compare against that |
| A JP port seems to need `A[i]` written as `*(A + i)` | The JP C was compiled with GCC 2.8.1 | Use the JP compiler (`make VERSION=jp`). The plain US C matches. |
| `include/include_asm.h` changes after a splat run | splat run with an absolute `base_path` rewrites it | Run splat with the tracked config, or restore the file with `git checkout` |
| The link fails with "jump to a non-instruction-aligned address" | A C file that does not match was left in `src/` and is in a segment | Keep work-in-progress C in a scratch folder |
| The SHA-1 check fails after a config edit, and the config looks correct | Windows Python wrote the YAML with CRLF line ends | Edit the YAML with WSL `python3`, or open the file with `newline=''` |
| `wsl -e ... /mnt/c/...` from Git Bash cannot find a file | Git Bash rewrites the `/mnt/c` path | Put `MSYS_NO_PATHCONV=1` before the command |
| A symbol inside an array (US `D_8008D618`) is undefined after its last asm user becomes C | splat writes `undefined_syms_auto` only for symbols that asm uses | Use the array that holds it, or add the symbol to the region map |
| A compare script shows 0 differences, but `make` fails | The script compares symbol names, not offsets: `D[7].unk1C` at the wrong offset looked equal | Read the `make` result before each commit (US `JOB/SM.X` `0x800C73E8`) |

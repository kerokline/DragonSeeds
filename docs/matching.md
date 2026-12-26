# Matching

How to match one function, and what we learned while doing it. The retail
bytes decide. A score or a side-by-side diff is only a lead: `make` must
print `OK`.

## The loop

1. Read the function in `asm/us/`, its callers and its callees.
2. Write the C in a file under `src/`. Make that range a `c` segment in
   `config/slus_007.34.yaml` (example: `src/main/80017F34.c`).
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

The sections of the table are in the file at commit `73f88f8b` only. Later
commits of the upstream repo changed the section names. In a local clone,
read the pinned file with `git show 73f88f8b:docs/matching.md`.

### What carries over to Dragon Seeds

Status: **inferred**, 2026-12-18. BoF3 was built with GCC 2.7.2. Dragon
Seeds was built with GCC 2.8.0 ([`toolchain.md`](toolchain.md)). So read
each lesson as a lead, not as a fact about this game.

- **The pass rules probably carry over.** GCC 2.8.1 writes the same pass
  dumps as 2.7.2. Measured: `cc1 -dl -dg -dL -dS -dc -ds -dj` on
  `src/main/80017F34.c` writes `.lreg`, `.greg`, `.loop`, `.sched`,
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
| A store kept before the load of a scalar global | Read the scalar as an array member (`gBattleState[2]`, not `D_8008D618`). Through a struct or array, GCC 2.8.1 treats the two as not aliased. Measured: 136 differences went to 47, and then to 0. | `JOB/VS.X` `0x800C32E8`, `JOB/SM.X` `0x800C73E8` |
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
| The same loop, with the string call's `lui a1` in the delay slot | Call `File_Load(str, (void *)0x80160000)` before `i = 0; base = ...;` | `JOB/CM.X` `0x8009D7D0`, `JOB/TM.X` `0x8009D9AC`, `JOB/VM.X` `0x8009D9A4`, `JOB/O1.X` `0x8009D748` |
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
| `return -1` after the open test, and the read error branches back to it | `if (fd < 0) { err: return -1; }` and `goto err`. Since 2026-12-26 the C has two plain returns in `0x80016780`, and `-O3` puts that body here | Exe `0x80016234` |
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
| The record base added late, as `addu s2, v0, s8` | `d = &gSave; r = (Unk84350 *)((Rec *)d + arg0);` (`gSave` is `0x80084350`) | `JOB/SM.X` `0x800A18AC`, `0x800A1E58` |
| A struct address kept in one register through an `if` chain and into a call | A pointer local: `rec = &gModelCoords;` (`gModelCoords` is `0x80091DF8`) | `JOB/SM.X` `0x800D189C` |
| A `%hi` of its own for a field of a struct | A separate `extern` for that field | Exe `0x80014790`; `JOB/SM.X` `0x800C3144` |
| A struct passed by value: `lw a0`-`a3`, then block copies to the stack | `Card_Update(gCardRequest)` (`gCardRequest` is `0x8008D800`), with an 11-word struct | `JOB/DM.X` `0x800A0F84` |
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
| `jal` to exe `0x8001E2E0`, `0x8001F150` and others, with `double` constants | Plain `float`/`double` C. With `-msoft-float`, GCC calls the libgcc helpers. They are PsyQ LIBMATH, and their US addresses are in `config/symbol_addrs.us.txt`. This removes the round-1 soft-float blocker. | `JOB/SM.X` `0x800C8AEC` |
| `break 7`/`break 6` after a `div` | maspsx `--expand-div` for that file ([`toolchain.md`](toolchain.md), section 6) | Exe `0x80051090` |
| A `nop` in the epilogue before `jr ra`, in the LZSS file | GCC 2.7.2 and ASPSX 2.34 for that file | Exe `0x80016AE0`, `0x80016B78`, `0x80016E48` |
| Three copies of one search loop in a function | One function before its callers in the same file. `-O3` puts its body in each caller (`Str_Find`, `0x80016874`) | Exe `0x80015DB8`, `0x80016234` |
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

### Round 4 (US, 2026-12-19)

Round 4 added 45 functions and the rows below. Each row comes from a
matched function, unless it says "near miss". All addresses are US.

**How global allocation ranks a variable.** Status: **measured** on GCC
2.8.1, in five lanes. The priority of a pseudo is
`floor_log2(refs) * refs / life`. `refs` is the weighted count of its
references, and `life` is the number of insns that it lives through. Both
numbers are in the `.lreg` and `.greg` dumps (`cc1 -dl -dg`). The formula
predicted each saved-register swap that the lanes examined. So for a swap,
read the two priorities first, and then change a count or a life:

| To change | Write | Where |
|---|---|---|
| One more reference | Split a statement: `p += 4; p += 4;` for `p += 8;`, or `flags \|= 1; flags \|= 4;` for `flags \|= 5;`. The references are counted before combine joins them. | `JOB/DM.X` `0x8009E908`; `JOB/TM.X` `0x800A35E8` |
| One more reference | Write two equal `case` bodies, not `case 1: case 7:`. Cross-jumping keeps one copy, but both are counted. | `JOB/VM.X` `0x800A5FB4`; `JOB/TM.X` `0x8009E1E8` |
| A shorter life for a parameter | Copy it to a local at the top, and use only the local: `slot = arg1;`. With two parameters, write the copies in the order that the registers need. | `JOB/SM.X` `0x800BF310`, `0x800BCA04`, `0x800C490C`; `JOB/TM.X` `0x800A35E8` |
| A longer life for a counter | Use the counter variable again for a later value | Exe `0x80012F08`; `JOB/SM.X` `0x800C1D68`, `0x800C490C` |
| A value out of a long-lived pseudo | Give it a new local in its block | `JOB/TM.X` `0x800A35E8`, `0x8009E1E8` |
| A tie between two constants | The lower pseudo number wins. Move the stores, so that one life is not longer than the other. | `JOB/SM.X` `0x800C010C` |
| One more reference, when no plain form does it | A weight block: `do { i = 0; } while (0);`. Each level adds about one reference. Exe `0x8001B1A4` needs four levels. | `JOB/SM.X` `0x800B8558`, `0x800ADDCC`; `JOB/VS.X` `0x800AC548`, `0x800BEA9C`; exe `0x8001B1A4` |

A weight block is the last choice. Try the plain forms first. The owner
accepts a weight block in a match (2026-12-19). Each one has a
`REFACTOR(weight)` comment in the C, and
[`refactor-targets.md`](refactor-targets.md) lists it. A weight block also
puts loop notes around its statement. The scheduler does not move an insn
across them, so the block can fix or break a schedule (`JOB/SM.X`
`0x800ADDCC`; near miss `JOB/VS.X` `0x800BF9E8`).

**Scheduling and statement order**

| Asm shows | Write | Where |
|---|---|---|
| A table base (`lui`/`addiu`) after the index math, where retail has it first | Expand the base first: `tbl = D; p = &tbl[n];`. sched1 breaks a tie by insn order. | `JOB/VS.X` `0x800B6B44` |
| A call argument after a table base and its multiply | Index the table directly at each use (`D[i].unk2`), with no `st = &tbl[i]` pointer | `JOB/SM.X` `0x800A24F4` |
| A giv increment before `i++`, where retail has it after | A second counter for the second index: `for (i = 0, j = 1; i < 7; i++, j++)` with `D[j]` | Exe `0x8001C654`, `0x8001D990` |
| `andi` in the `jal` delay slot, before the call that uses the other half of the value | Read the global two times before the call: `i = T[k] >= 2; v = T[k] & 1;` | Exe `0x8001D454` |
| The `%hi` of a store target first in the block, before the loads of the value | Compute the value in a `u8` block local, then store it: `{ u8 t = a \| (b << 4); G[0] = t; }` | Exe `0x8001C954` |
| One load, then one multiply chain two times | Two plain reads of the global. Then try each order of the stores around them with a script. One order of seven matched. | Exe `0x80018CC4` |
| Two schedule differences in an init block | Try each order of the field stores of each record with a script | `JOB/SM.X` `0x800C010C`, `0x800C1D68`; `JOB/VS.X` `0x800BEA9C`; exe `0x8001C654` |
| A load scheduled before a group of stores | Put the store that needs the load first | `JOB/TM.X` `0x8009E1E8` |
| A copy of a value just read, before `x = x == 0` | Keep the struct copy between the read and the store: `id = G.f; rect = G.r; G.f = G.f == 0;` | `JOB/DM.X` `0x800A8468` |
| A constant kept in `a2` after a call | `f++; f &= 7;` as two statements after the call | `JOB/SM.X` `0x800BBD68` |
| `v1 = x + 8`, then `x = v1` in the `jal` delay slot | `f(..., x + 8, ...); x += 8;` | `JOB/SM.X` `0x800CD6C4` |
| `j` with a `nop` slot, not a filled slot | `D[k] = ...; k++;`, not `D[k++]` | `JOB/SM.X` `0x800C010C` |
| A load into `v0`, then `addiu a0, v0, 1` in the delay slot | `r = *p; r = f(r + 1);` | `JOB/SM.X` `0x800ADDCC` |

**Loops**

| Asm shows | Write | Where |
|---|---|---|
| A constant set up after the hoisted loop invariants | Make the value a giv of the counter, set in the loop: `w = j * 16 - j * 2 + 0x86;`. `j * 14` joins another giv, and `w += 14` puts the constant first. | `JOB/DM.X` `0x800A5D00` |
| A loop-invariant product folded into the giv base | Put the constant beside the giv and the invariant last: `j * 8 + 0x28 + arg1 * 160` | `JOB/TM.X` `0x8009E1E8` |
| The wrong setup order with an indexed array | Walk a pointer that is set before the `for`: `p = D; for (...) *p++ = 0;` | Exe `0x80012F08` |
| A wait loop on a volatile status bit, with the test at the top and at the bottom | `volatile s32 cnt = N; while (*REG & BIT) { if (--cnt == -1) { f(msg); return -1; } } return 0;` | `JOB/DM.X` `0x800A8FE8`, `0x800A907C` |
| A loop with a result that no code reads | Write the loop. GCC 2.8.1 does not delete it: `t = D & 7; while (t >= 2) t -= 2;` | `JOB/SM.X` `0x800CD6C4` |
| Loop counters one saved register off | Swap which variable is the outer counter and which is the inner one | `JOB/SM.X` `0x800CE924` |
| One saved register for two limits, where retail has two | Split the limit from the count: `rows = 4; if (t < 5) rows = t;` | `JOB/TM.X` `0x8009E1E8` |
| A loop with a jump to its test, and a shared call tail | Put the call inside each branch, after its own `while`. Cross-jumping joins the tails. | `JOB/SM.X` `0x800C490C` |
| A global load hoisted before the table bases | Copy the global to a local before the loop | `JOB/VS.X` `0x800AFE8C` |
| A constant multiplier in a saved register, also passed to a call | One `s16` variable for the constant, used again for a later constant: `a = 3000; ...; a = 31;` | `JOB/VS.X` `0x800AFE8C` |

**Constants and arithmetic**

| Asm shows | Write | Where |
|---|---|---|
| A 72-byte or 24-byte step as `((x<<4)+(x<<1))<<2` or `((v<<1)+(v<<2))<<2` | The index is a product of two factors. Put the doubled index in a variable first: `j = D.v[2] * 2; f(&D[j + 1]);`, or assign it in the subscript: `T[idx = (a + b) * 2][0]`. This removes the round-3 "24-byte stride" blocker. | Exe `0x8001D990`; `JOB/SM.X` `0x800C2A50`, `0x800C37BC` |
| A copy in a delay slot before `andi 1` | `x % 2`, not `x & 1` | `JOB/SM.X` `0x800C7BFC` |
| `lbu a1; addiu a1, a1, 1` in one register | `len = p[1]; len += 1;`, not `len = p[1] + 1;` | Exe `0x8001B1A4` |
| A field update through a copy, with `sra` | `v = p[2]; u = v; v &= M; v \|= f(u >> 16); p[2] = v;`. A bitfield gives `srl`. | Exe `0x8001B1A4` |
| `lh` and `lhu` of one field | Two locals: `s32 a = x.unk0; s16 ang = x.unk0;` | `JOB/VS.X` `0x800B6B44` |
| A row index `(a*5+b)<<2` before the base is added | A 1-D table, `T[a * 5 + b]`. A 2-D table computes the two parts apart. | `JOB/VS.X` `0x800BEA9C` |
| A row computed one time into a saved register | Declare the row index `s16`, and index a 2-D table `T[k][i]` | `JOB/SM.X` `0x800CD6C4` |
| `addu` with the index first, for byte tables | Round 16: use a plain array in a real loop, with the invariants set in the inner loop. (Before: bases as `s32` locals.) | `JOB/SM.X` `0x800ADDCC` |
| `addu v0, v0, a0` with the call result first | A temp: `r = f(q[1]) + q[0]; p->b1 = r;` | `JOB/SM.X` `0x800ADDCC` |
| `sll a0, t2, 16` before a call, and no `sra` | The callee takes `void`. The `sll` is left from the loop exit. | `JOB/SM.X` `0x800C010C` |
| Two libcalls with the same product, registers in the wrong order | Write the product two times. cse joins the calls. | `JOB/SM.X` `0x800C2A50` |

**Control flow**

| Asm shows | Write | Where |
|---|---|---|
| `beq v1, 1` with `a0 = 1` in the delay slot, then a shared call | Two arms: `if (x == 1) f(1, ...); else if (x == 2) f(0, ...);` | `JOB/SM.X` `0x800CE924` |
| The `%hi` of a global kept in a saved register across calls | `if (x != 0) { f(2); } else { f(3); }`, not `f(x != 0 ? 2 : 3)` | Exe `0x80012F08` |
| Two cases load a table address and jump to one shared tail | A base local for each case, and `goto set;` to the shared load | `JOB/VS.X` `0x800BEA9C` |
| A `beqz`/`beq` chain for an inner switch, with the wrong branch sense | Order the cases: `case 0: {...} break; case 8: break; default: ...` | `JOB/TM.X` `0x8009E1E8`; `JOB/VM.X` `0x8009E290` |
| A read-error return that is not moved out of the entry tests | Put the last `close(fd); return n;` inside the loop, not after a `goto done`. It replaced a `do { ... } while (0);` block (2026-12-26). | Exe `0x80016780` |

**Globals, arrays and structs**

| Asm shows | Write | Where |
|---|---|---|
| A byte field read again after other stores | Make the field `volatile`, and read it one time into a local | `JOB/SM.X` `0x800C0E80` |
| One base register and two copies of it | Three pointer locals to the same record, set after the direct stores | `JOB/SM.X` `0x800C1D68` |
| Saved registers swapped on stack parameters | Store through the element (`qp[i].code = c;`), and take `q = &qp[i]` only after the stores | `JOB/VS.X` `0x800B1114` |
| `(q+1)<<3` plus the base, with the 8 not folded | Index directly, `D[i * 4 + 1].vy`, with no pointer local | `JOB/VS.X` `0x800AFE8C` |
| A pointer that steps by 2, for `D[4 + i]` | A new pointer in each pass: `q = &D[i]; ... q[4]` | `JOB/VS.X` `0x800BEA9C` |
| A struct reached as `sym+0x362`, then `addiu v0, a0, -0x362` | Pass the members: `f(D.unk35A[2], D.unk36E[2][0], ...)` | `JOB/SM.X` `0x800C7BFC` |
| `lwl`/`lwr` block copies, and a copy loop that tests alignment | `memcpy` with a constant size on `u8` arrays | `JOB/TM.X` `0x800A35E8` |
| A scalar global load before a store to a struct array | `extern s32 X[];` and `X[0]` (the round-2 row, measured again) | `JOB/TM.X` `0x800A35E8`; `JOB/VS.X` `0x800BE254`, `0x800BDCD0` |
| All loads of a rodata table before the stores | Declare the table `const` (the round-3 row, measured again four times) | `JOB/VS.X` `0x800BD314`, `0x800BE254`, `0x800BDCD0`, `0x800BD9CC` |

**Rodata and tools**

| Asm shows | Write | Where |
|---|---|---|
| A jump table after strings that asm owns | Keep the strings in asm rodata, and split only the table. If the C object owns the strings, the image is 4 bytes short. | `JOB/TM.X` `0x800A35E8`; `JOB/VM.X` `0x800A5FB4` |
| The image is 4 bytes short after a C jump table | A `[offset, pad]` subsegment after the `.rodata` entry | `JOB/TM.X` `0x8009E1E8`; `JOB/VM.X` `0x8009E290`; `JOB/SM.X` `0x800D3F18` |
| A jump table at 4 mod 8, after a local initializer | GNU `as` aligns the table to 8 inside the object. Keep the initial values in asm rodata, and copy them as a struct: `Off8 off = gBreedSpeciesIdOffsets;`. | `JOB/SM.X` `0x800CE924` |
| `jal` to exe `0x8001E710`, `0x8001F550`, `0x8001F690` in float code | `__addsf3`, `__mulsf3` and `__nesf2`. Plain `float` C calls them. | `JOB/SM.X` `0x800C7BFC`, `0x800C2A50` |
| `lui a0; jal; addiu a0`, or `jal; sw` with a volatile store in the slot | The file was assembled in reorder mode. Use `REORDER_FILES` ([`toolchain.md`](toolchain.md), section 6). | `JOB/DM.X` `0x800A8DDC`, `0x800A8FE8`, `0x800A907C` |
| A compare script counts `s8` against `fp` | They are one register. Map one to the other. A round-3 count of 24 for `JOB/SM.X` `0x800BCA04` was 18. | Round-3 scripts in `~/ds-r3/` |

**Measured, and different from what we thought**

- A variable that is set two times to constants still gets a `REG_EQUIV`
  note on GCC 2.8.1. Only a source that is not constant keeps it in a
  register, for example a sign extension that the loop pass hoists
  (`JOB/VS.X` `0x800AFE8C`).
- The exe file offset is the address minus `0x8000F800`.
- A rodata block with the name of the first text function stops a `c`
  segment of that name. Name the block by its own address
  (exe `0x80012F08`, as at `0x800100C0` in round 2).
- When a basic block has exactly three local quantities, local allocation
  can swap `v0` and `v1` for an address and its value. A fourth quantity,
  or a call in another block, changes it. Status: **inferred** from
  experiments on `JOB/SM.X` `0x800A15A4` (near miss). No lane read
  `local-alloc.c`.

**Frost's BoF3 lessons and our BoF3 notes in round 4.** Status:
**measured**. The lanes read Frost's guide at the pinned commit, and the
owner's private notes from the BoF3 rounds.

- The allocation priority formula is from Frost's guide. It is the most
  useful lesson of the round (the table above).
- "sched1 breaks a tie by insn order" worked at `JOB/VS.X` `0x800B6B44`
  and `JOB/SM.X` `0x800A24F4`.
- "A cached local deleted, and the expression written in place" worked at
  `JOB/VS.X` `0x800B1114`.
- "Index the global directly" worked again at `JOB/VS.X` `0x800BE254` and
  `0x800C250C`.
- "Copy a parameter to a local", "a new local for each block" and "change
  a count with real source" are from the owner's notes. They closed five
  functions (the table above).
- The weight block is in both sources. It closed five functions here.
- "A value set two times keeps its register" did not work on GCC 2.8.1
  (see above).
- No GCC 2.7.2 setting helped a function outside the LZSS file. Lane
  exe-b tried six compilers and 13 flags on seven near misses.

**Open blockers.** Each one stopped more than one function. All
addresses are US.

- The archive-header loaders: retail loads a header word into the
  register of its `%hi`, or keeps copies of base pointers. Exe
  `0x800187F4` (10), `0x8001B06C` (28), `0x80019130` (37), `0x800199AC`
  (37). In the retail exe, `%hi(D_80160004)` and `*(s32 *)0x80160004`
  give the same bytes, so the constant address is a valid spelling. A
  `static inline` loader helper made `0x80019130` worse.
- Loop-invariant hoisting, or a combined giv, that retail does not have.
  `JOB/VS.X` `0x800AC724` (about 3 instructions: retail hoists only the
  `sll 16`), `0x800B7264`, `0x800BAF20`; `JOB/SM.X` `0x800BC434`,
  `0x800C4228`; `JOB/CM.X` `0x800A0D18`.
- A local that is set once to a constant gets a `REG_EQUIV` note and
  loses its register. `JOB/DM.X` `0x800A1624`; `JOB/CM.X` `0x800A03D8`.
- A sched1 or sched2 order that no statement order gives. Exe
  `0x8001365C` (2: two `lui` with priority 1); `JOB/VS.X` `0x800C4680`
  (4), `0x800B7C54` (2), `0x800B9F70`; `JOB/SM.X` `0x800D9344` (7),
  `0x800A15A4` (2).
- A rank in global allocation that no count change gives without a side
  effect. `JOB/CM.X` `0x8009F43C` (2); `JOB/VS.X` `0x800BF9E8` (5),
  `0x800C3608` (49); `JOB/SM.X` `0x800C9A44`.
- Cross-jumping that merges the tails of four cases but not their equal
  call bodies. Exe `0x80018218` (14).
- `x + 0x80000000` folded into a `subu`. `JOB/SM.X` `0x800CC338` (1).
- `return 0` live in `v0` before a volatile read. `JOB/DM.X`
  `0x800A9128` (12).
- Hand-written asm, not C: `JOB/DM.X` `0x800A91AC`, `0x800A91DC`.

Round 4 removed these blockers: the delay slots that the assembler filled
(`REORDER_FILES`), the 24-byte stride (a doubled index in a variable), the
exe schedules at `0x8001D454` and `0x8001C654`, and most cases of "global
allocation gives a saved register to the wrong value" (the priority
table). Round 3 removed these: `x |= A; x &= ~B` (the volatile store), the
`lui 0x8012` load loop (`dst` set twice), the loop that is not reversed
(bound in a local), soft float (plain `float` C), and the jump tables.
Rounds 1 and 2 removed two more: the `%hi` that is not tied to its load
register (`-mno-split-addresses`), and the hoisting in TM `0x800A58EC`
(term order).

**Near misses after round 4** (US, difference count from the lane's
compare script; the scripts differ, so compare a count only with counts of
the same lane):

| Image | Function (differences) |
|---|---|
| Exe | `0x8001365C` (2), `0x800187F4` (10), `0x80018218` (14), `0x80015388` (20), `0x8001B06C` (28), `0x80019130` (37), `0x800199AC` (37), `0x8001A1E4` (179), `0x80017104` (367, first draft) |
| `JOB/CM.X` | `0x8009F43C` (2), `0x800A0D18` (75), `0x800A03D8` (209) |
| `JOB/DM.X` | `0x800A9128` (12), `0x800A1624` (about 173 groups; the round-3 count of 60 was from a script that was not aligned) |
| `JOB/SM.X` | `0x800CC338` (1), `0x800A15A4` (2), `0x800BCF50` (2 aligned), `0x800D9344` (7), `0x800CCD78` (7), `0x800D6158` (25 aligned), `0x800BE048` (56 aligned), `0x800C4228` (84 aligned), `0x800A32D4` (174), `0x800BC434` (202), `0x800A6804` (about 325), `0x800CAC94` (337) |
| `JOB/VS.X` | `0x800B7C54` (2), `0x800C4680` (4), `0x800BF9E8` (5), `0x800AC724` (7, about 3 instructions), `0x800B9F70` (30), `0x800C3608` (49), `0x800B98B4` (139), `0x800C0508` (140), `0x800B7264` (258), `0x800BAF20` (256) |

The near-miss C files of round 4 are in WSL on the owner's machine, at
`~/ds-r4/<lane>/nearmiss/<ADDR>.c`. The first line of each file gives the
count and the first difference. They are not in the repo. The lanes are
`exe-a`, `exe-b`, `small` (CM, TM, VM), `dm`, `sm-a`, `sm-b`, `sm-c`,
`vs-a` and `vs-b`. The round-3 files are in `~/ds-r3/`.

Notes for the next try:

- `JOB/SM.X` `0x800A32D4` and `0x800A4D80` are 95% the same by opcode.
  The stats block at the end differs. A match of one gives most of the
  other.
- `JOB/TM.X` `0x800A0E18` and `JOB/VM.X` `0x800A195C` are partly the same
  (0.53). No other twin pair is left in CM, TM and VM.
- `JOB/SM.X` `0x800DAE4C`, `0x800D9680` and `0x800D9EA4` are sequences of
  stores, like `0x800D9344`. The field order and priority lesson of
  `0x800D9344` probably applies.
- Exe `0x80017104` is built with GCC 2.8.1 and the default settings. It
  is not part of the LZSS file (four settings compared, 393 to 1079
  differences).
- Rodata splits that a match will need: exe `0x80018218`; `JOB/SM.X`
  `0x800A15A4` (`[0x1F0, .rodata, 800A15A4]`), `0x800A6804`, `0x800A32D4`;
  `JOB/VS.X` `0x800C0508` (`[0xD50, .rodata, 800C0508]`).
- `JOB/SM.X` `0x800BCF50` has one difference left: retail sets the row
  counter after the hoisted loop values, and an explicit `for` init puts
  it before them. `0x800BE048` needs a rodata split for its jump table,
  inside `sm_rodata_838`.
- m2c needs the rodata file that holds the jump table of the function.
  Without it, m2c stops with "jump table is not provided".
- `JOB/VS.X` `0x800B7264` needs a `gte_avsz3()` macro in `include/gte.h`.
  Add it in the commit that matches the function.
- Not tried in round 4: exe `0x80013B54`; CM `0x8009DF18`, `0x8009F830`
  (m2c draft only); DM `0x800A35B4`; TM `0x800A0E18`, `0x800A20F8`; VM
  `0x800A195C`, `0x800A45D0`; SM `0x800A0040`, `0x800A4D80`, `0x800A82FC`,
  `0x800AAFC0`, `0x800ADF18`, `0x800B4E2C`, `0x800B5EDC`, `0x800B8EF0`,
  `0x800C9A44`, `0x800CFCA4`, `0x800D1F18`,
  `0x800D49EC`, `0x800D71EC`, `0x800D9680`, `0x800D9EA4`, `0x800DAE4C`,
  `0x800DB6F4`; VS `0x8009E698`, `0x8009FCE0`, `0x800B1B58`, `0x800B278C`
  (m2c draft only), `0x800B31A0`, `0x800B4364`, `0x800B82C0`, `0x800BA3B4`,
  `0x800BC248` (m2c draft only), `0x800C1594`, `0x800C276C`.
- The lane scripts that helped most are in scratch folders only: a
  priority reader (`~/ds-r4/small/pri.py`), a statement-order permuter
  (`~/ds-r4/exe-b/perm.py`), a source-variant runner
  (`~/ds-r4/sm-a/forms.py`) and compare scripts that mask relocations.

### Round 5 (US, 2026-12-20)

Round 5 added 8 functions and the rows below. Seven lanes ran one time
each. Only the tail was left: each open function is a near miss with a
known blocker, or it has more than 500 instructions. Each row comes from a
matched function, unless it says "near miss". All addresses are US.

**Register allocation**

| Asm shows | Write | Where |
|---|---|---|
| A pointer one saved register off, 55 references where 64 are needed | Step the pointer in its own statement before each call: `tmd += 2; f(tmd, ...);`, not `f(tmd + 2, ...)`. `floor_log2(refs)` goes from 5 to 6. This replaced six weight levels of the round-4 near miss. | `JOB/VS.X` `0x800BF9E8` |
| `v0` and `v1` swapped for a parameter copy and a table load | One more reference on the pointer: `a = *e++; b = *e;`, not `e[0]` and `e[1]` (local allocation) | `JOB/VS.X` `0x800C4680` |
| The loop entry test compares the wrong one of two variables that hold 0 | cse2 puts both in one quantity. The one whose last use is later becomes its head. Give the right one a later last use. Here only a dead `n = i;` did it (round 17: a later use of `i` as an index does it too). Then combine folds `i = 0` into the test (`blez`). | `JOB/CM.X` `0x8009F43C` |
| A constant placed after another constant, where both go to temp registers | A weight block around the first constant: `do { c = K; } while (0); z = ...;`. The loop notes hold the sched1 order. This use is a schedule barrier, not a count change. | `JOB/VS.X` `0x800B7C54` |

**Loops**

| Asm shows | Write | Where |
|---|---|---|
| Only the `sll 16` of a parameter hoisted out of the outer loop | The outer loop with a label and `goto`, and the inner `for` in a weight block. Before the label: `tbl = D; t = arg0 << 16;`. Index with `tbl[(t >> 15) + i][j]`. | `JOB/VS.X` `0x800AC724` (sibling of `0x800AC548`) |
| A row counter set after the hoisted loop values | Make it a reduced giv, set in the outer body: `ky = j * 16 - j * 2 + 0x86;`. A plain `j * 14` makes a `j * 8` part, and `loop.c` joins that with a `j * 8` index giv. | `JOB/SM.X` `0x800BCF50` (the row of `JOB/DM.X` `0x800A5D00`, measured again) |

**Constants and arithmetic**

| Asm shows | Write | Where |
|---|---|---|
| `lui v1, 0x8000; addu` for `x + 0x80000000`, where our build has `subu` | The plain sum. The `subu` was a fault in our `cc1`, and `tools/setup.sh` corrects it since round 16 ([`toolchain.md`](toolchain.md), section 9). Run `make setup`. | `JOB/SM.X` `0x800CC338` |
| Constants in an index moved to another place by `fold()` | Assign the subterm inside the expression: `tail[(t = i - 4) - D]`, `(x >> 1) - (t = k * 39 - 0x37)` | `JOB/SM.X` `0x800C9A44` |
| A field with its own `%hi` | A separate `extern` for the field (the round-3 row, measured again) | `JOB/SM.X` `0x800C9A44` |

`JOB/SM.X` `0x800C9A44` is a sibling of `0x800C3144`. The lane started
from that C file. Round 4 had it in the blocker list with no try.

**Corrected in round 16:** the C of `JOB/SM.X` `0x800CC338` read a local with
no value on one path, as a workaround. The cause was a fault in our `cc1`. The C
has the plain sum now, and a native build needs no seam
([`toolchain.md`](toolchain.md), section 9).

**Measured, and different from what we thought**

- sched2 runs after reload. There, a load depends on each earlier store,
  also a store to another symbol. sched1 decides where a load goes among
  the stores, and sched2 keeps that order. Read the `.sched` dump, not
  `.sched2` (`JOB/SM.X` `0x800D9344`, near miss).
- Before reload, a `%hi` insn gets priority `0x7f000001` when its
  consumers are scheduled. It then goes just before its first consumer,
  and a tie goes by insn order (exe `0x8001365C`, near miss).
- A temp that lives in one block and a temp that lives in several blocks
  give different sched1 orders. A sum in a function-wide variable that
  another `case` also uses kept the loads below an earlier store
  (`JOB/VS.X` `0x800B9F70`, near miss, case 0).
- A pseudo with one set to a constant and one use gets the constant at
  its use in local allocation. A pseudo with more uses keeps its
  `REG_EQUIV` note (`JOB/CM.X` `0x800A0D18`, near miss).
- `loop.c` hoists a constant into a local that is set one time in the
  loop and used after it. A `do`, `for` or `while` loop hoists each
  constant with a life of 1. A `goto` loop hoists none. Retail hoists
  some, so neither form matches (`JOB/SM.X` `0x800D9680`, near miss).
- Each invariant that `loop.c` moves lowers the threshold for the next
  one. So the number of movables before a value decides if it is
  hoisted. Round 7 measured the rule: the step is exactly 3 (see
  "Round 7").
- `fold()` changes `a + (b + C)` into `(a + C) + b` at expand time, and
  then `loop.c` hoists `a + C` (`JOB/SM.X` `0x800B4E2C`, near miss).
- cse changes `(plus base word)` into `(plus word base)` when `base` has
  a constant value. A pointer local does not stop it. Round 5 named this
  as the cause of the archive-header loader blocker. That was wrong:
  retail has the same operand order. The cause is a register hint in
  local allocation (see "Round 7").
- A weight block inside a real loop stops `loop.c` from seeing a simple
  loop, and the counter decrement moves. Put a weight block outside the
  loops (exe `0x8001B06C`, near miss).
- `volatile` on a scalar store does not stop sched1 from moving later
  loads over it (`JOB/VS.X` `0x800B9F70`).
- `register asm("$N")` on a local has no effect (`JOB/SM.X` `0x800A15A4`).
- `-fno-delayed-branch` with `-mno-split-addresses` gives the retail
  epilogue of `JOB/DM.X` `0x800A9128` (8 left). No `Makefile` setting has
  that flag yet.
- Exe `0x800168F4` takes a second argument, `(u8 *)0x80160000`, in `a1`.
  The loader at `0x8001B06C` gets its pointer from that value.

**Frost's BoF3 lessons and our BoF3 notes in round 5.** Status:
**measured**.

- The priority formula predicted each saved-register swap again, in five
  lanes. It closed `JOB/VS.X` `0x800BF9E8` with plain source.
- "Write the loop with a label and `goto` to stop hoisting" closed
  `JOB/VS.X` `0x800AC724`. It is too strong for `JOB/SM.X` `0x800D9680`.
- "Loop notes stop the scheduler" closed `JOB/VS.X` `0x800B7C54`.
- "Copy the C of a matched sibling" closed `JOB/SM.X` `0x800C9A44`.
- The statement-order permuter closed no function in this round
  (`0x800D9344`, `0x800B9F70`, `0x8001365C`, `0x8009F43C`).
- "Copy a parameter to a local" failed on `JOB/SM.X` `0x800BE048`: cse
  joins the copy with the parameter.

**Open blockers after round 5.** The round-4 list is still correct, with
these changes. All addresses are US.

- Closed: `JOB/CM.X` `0x8009F43C`; `JOB/VS.X` `0x800AC724`, `0x800B7C54`,
  `0x800C4680`, `0x800BF9E8`; `JOB/SM.X` `0x800CC338`, `0x800C9A44`.
- The archive-header loaders have a cause now (the cse operand swap
  above). The C form that hides the constant from cse is not found.
- Exe `0x80018218`: `jump2` cross-jumping joins equal `MemCardAccept`
  (`0x8004BAA8`) bodies. A `default` with its own call and a `case 0x31`
  give four bodies again. One `state = 0` store is still joined.
- New: a dead address load that retail keeps. `JOB/SM.X` `0x800CCD78`
  (4): flow must keep the set, and a later pass must remove its use.
- New: a parameter that prefers its own argument register pushes a
  counter out of it (`prune_preferences`). `JOB/SM.X` `0x800BE048` (56).

**Near misses after round 5** (US; the count is from the lane's compare
script, so compare a count only with counts of the same lane). This table
replaces the round-4 table.

| Image | Function (differences) |
|---|---|
| Exe | `0x8001365C` (2), `0x8001B06C` (3 real), `0x80018218` (2 real), `0x800187F4` (12), `0x80015388` (23), `0x80019130` (37), `0x800199AC` (37), `0x8001A1E4` (179), `0x80017104` (367) |
| `JOB/CM.X` | `0x800A0D18` (75), `0x800A03D8` (209) |
| `JOB/DM.X` | `0x800A9128` (8, with a flag that no setting has), `0x800A1624` (about 173 groups) |
| `JOB/SM.X` | `0x800A15A4` (4, the same two instructions as before), `0x800CCD78` (4), `0x800D9344` (7), `0x800B4E2C` (12), `0x800D6158` (25), `0x800BE048` (56), `0x800C4228` (77), `0x800A32D4` (174), `0x800BC434` (202), `0x800A6804` (about 325), `0x800CAC94` (337), `0x800D9680` (501, first draft) |
| `JOB/VS.X` | `0x800B9F70` (12), `0x800C3608` (49), `0x800B98B4` (139), `0x800C0508` (140), `0x800B278C` (163), `0x800B7264` (256), `0x800BAF20` (256) |

The newest draft of each open function is now in
[`drafts/`](../drafts/README.md), with the notes of each lane in
`drafts/notes/`. The round-5 files came from WSL on the owner's machine:
`~/ds-r5/<lane>/nearmiss/<ADDR>.c` and `~/ds-r5/<lane>/NOTES.md`. The lanes are `exe`, `small` (CM, DM, TM, VM),
`sm-a`, `sm-b`, `sm-c`, `vs-a` and `vs-b`. A function that round 5 did not
work on has its file in `~/ds-r4/` or `~/ds-r3/` only.

Notes for the next try:

- `JOB/SM.X` `0x800B4E2C` went from 666 to 12 in one lane-run. One value
  too many is hoisted out of the digit loop, and it takes `s1`. The file
  has three weight or count forms that need a tag if it lands. The split
  is `[0x17714, c, 800B4E2C]`, then `[0x187C4, asm]`. `D_80092224` is an
  exe symbol, so check the link when its last asm user becomes C.
- `JOB/SM.X` `0x800D9680` and `0x800DAE4C` share one loop over
  `gMiniGameBackSprites[0..1]` (`gMiniGameBackSprites` is `0x8010DF60`).
  `0x800D9EA4` and `0x800D9344` do not have it
  ([`training.md`](training.md), measured in the trace pass). The round-5
  note said that three functions share it: Retail hoists the base, `0x2C0`
  and two flag constants, and keeps four other constants in the loop. Find
  that loop form one time for all three.
- `JOB/SM.X` `0x800D9344`: the retail store order of the `D_8010DDF0`
  block is `0xC`, 4, 6, `0x10`, `0x12`, `0x1E`, `0x1C`.
- `JOB/VS.X` `0x800B278C` has `s0`-`s4` correct. Loop 2 is left.
- `JOB/VS.X` `0x8009FCE0` covers 12,386 instructions up to `0x800ABE68`.
  It is one function: 27 effect blocks, each behind a flag
  ([`vs-split.md`](vs-split.md)). The split is correct. Match it one
  block at a time.
- A twin search by opcode found no built twin for DM `0x800A1624`,
  `0x800A35B4`; TM `0x800A0E18`, `0x800A20F8`; VM `0x800A195C`,
  `0x800A45D0`; CM `0x8009DF18`, `0x8009F830`.
- Not tried in round 5: exe `0x80013B54`, `0x80019130`, `0x800199AC`,
  `0x8001A1E4`, `0x80017104`; the eight functions of the line above; SM
  `0x800A0040`, `0x800A32D4`, `0x800A4D80`, `0x800A6804`, `0x800A82FC`,
  `0x800AAFC0`, `0x800ADF18`, `0x800B5EDC`, `0x800B8EF0`, `0x800BC434`,
  `0x800CAC94`, `0x800CFCA4`, `0x800D1F18`, `0x800D49EC`, `0x800D71EC`,
  `0x800D9EA4`, `0x800DAE4C`, `0x800DB6F4`; VS `0x8009E698`, `0x8009FCE0`,
  `0x800B1B58`, `0x800B31A0`, `0x800B4364`, `0x800B82C0`, `0x800BA3B4`,
  `0x800BAF20`, `0x800BC248`, `0x800C0508`, `0x800C1594`, `0x800C276C`.
  Each of the not-tried SM and VS functions has 570 to 2,850
  instructions.
- `include/gte.h` does not include `common.h`. Include `common.h` first.
- [`tools/match/`](../tools/match/README.md) now has one tool for each
  of these jobs. The scratch scripts were: `~/ds-r5/vs-b/rgn.sh` (differences in
  one range of a switch function), `~/ds-r5/sm-a/who.py` (pseudos of an
  insn range with priority and register), `~/ds-r5/sm-b/pria.py` and
  `~/ds-r5/vs-b/priall.py` (priority of each pseudo),
  `~/ds-r5/exe/perm2.py` (permutes several line blocks),
  `~/ds-r5/small/sigs.py` (twin search).

**Round 6** (2026-12-20, US, then JP). Status: **measured**. Two lanes,
two matches: `JOB/SM.X` `0x800BE048` (`Dragon_ApplyGrowth`, 56 before) and
`0x800D1F18` (`Nursery_MakeDragon`, 1,469 instructions, first try). Both
functions had a name and a traced logic ([`breeding.md`](breeding.md))
before the try. The near-miss table and the not-tried list above still
show them: remove them at the next full round.

- A counter can take the argument register that a parameter prefers, if
  the counter prefers it too. Use the counter again for a value that the
  code then passes in that register to a call. This closed the
  `prune_preferences` blocker of `0x800BE048`. The copy of the parameter
  to a local, which failed alone in round 5, then works.
- A local with many references keeps its register for the whole
  function. A later block that needs that register for a pointer gets it
  when the block has a new local of its own (`0x800BE048`, 37 to 5).
- A call can pass a variable that is always 0 at that place, where plain
  source passes 0. Retail then passes the register and not `$zero`
  (`0x800D1F18`).
- The type of a result variable matters: `Menu_DrawChoices` returns `u8`,
  and the variable that holds it is `s32` (`0x800D1F18`, part of 600 to
  35).
- One store that both arms of a `switch` have can be in each arm in the
  source (`0x800D1F18`).
- A statement-order search on equal blocks closed the last 16 differences
  of `0x800D1F18`: the script applies one order to all copies of a block
  (WSL `~/ds-r6/nursery/perm.py`, scratch only).
- Two jump tables of one function go in one `.rodata` split.
- The lane scripts and notes are in WSL `~/ds-r6/` on the owner's
  machine: `growth`, `nursery`, `growth-jp` and `nursery-jp`.

**Round 7** (2026-12-20, US, then JP). Status: **measured**. A short
round that tested one method: give a lane one blocker and the source of
the compiler pass, not a list of functions. The GNU GCC 2.8.1 and 2.7.2
sources are in WSL on the owner's machine, at `~/gcc-src/`. They are GPL:
read them and cite function names, and copy nothing. Two US lanes gave
two matches: exe `0x800187F4` (8 before) and `JOB/SM.X` `0x800B4E2C`
(`Tournament_DrawPanel`, 12 before). The lane notes are in
[`drafts/notes/`](../drafts/notes/): `r7-cse.md`, `r7-loop.md` and
`r7-jp.md`. The near-miss tables above still show the two functions.

The rule of `loop.c` (`scan_loop`, `move_movables`, `force_movables`),
checked on about 35 `-dL` dumps:

- `n` is the number of real insns in the loop, counted after cse1.
- The start threshold `T` is 29 for a loop with a call, and 58 for a
  loop with no call. (It is 1 or 2 times 1 plus the 28 non-fixed
  registers of this target.)
- `move_movables` reads the movables in insn order. It moves one when
  `T` x savings x life is `n` or more. Each move lowers `T` by 3. A
  movable that does not move leaves `T` unchanged.
- The life is the distance from the first reference of the register to
  its last one, in the whole function. An address is two movables, and
  both count. An address used next to its set has a life of 2 and a
  savings of 2.
- A local set at the top of the loop body, and used later in the loop,
  has a long life. It always moves, and it lowers `T` by 3.
- A local set after a conditional jump inside the loop does not move.

The rule of the loader blocker (`local-alloc.c`: `block_alloc`,
`combine_regs`, `local_alloc`; `cse.c`: `make_regs_eqv`):

- For a sum that goes to `a0`, the word operand gets `a0` as a hint,
  because the output is a hard register. Retail has the word in `v0`.
- Local allocation takes a pseudo only when it is in one basic block and
  dies one time. A variable that is set three times dies three times. It
  then gets no hint, and global allocation gives it `v0`.
- In cse, a pseudo becomes the head of its class when it lives outside
  the block and its last use is later. A local set at the top, and set
  again in a later block, meets this. cse then keeps its constant set.

| Asm shows | Write | Where |
|---|---|---|
| An archive header word in `v0` (the register of its `%hi`), and the sum in `a0` | One variable for all the header words, set again before each call | Exe `0x800187F4` |
| `move a0,s0` before `addu a0,v0,a0`, where `s0` holds a constant | A local set to the constant at the top, and set again just before the use | Exe `0x800187F4` |
| A loop-invariant address hoisted where retail keeps it in the loop | Add a move before it: at the top of the loop body, set a local to a value that the code already has before the loop (`yy = y + 0x18;`). `T` falls by 3, and cse2 deletes the copy. Round 16: this function does not need it. Put the constant first: `y + 0x18 + n * 16`. | `JOB/SM.X` `0x800B4E2C` |
| A value that retail does not have (`arg1 + C`) hoisted out of a loop | Assign the variable part inside the expression: `arg1 + (x = n * 16 + C)`. Round 16: `arg1 + C + n * 16` is the plain form. | `JOB/SM.X` `0x800B4E2C` |
| `ori 0x40`, then `or` with two hoisted `lui` constants | Flags in locals, and `v = x \| 0x40; x = v \| f1 \| f2;`. Literal flags fold into one constant. | `JOB/SM.X` `0x800D9680` (near miss) |

Not matched in round 7, US, with counts from `tools/match/try.py`:

- Exe `0x8001B06C` (5). The plain form, with no weight block, gives the
  retail order in the `if` block and leaves only the `p`/`n` register
  swap (14). `p` needs about 6 more references, with no loop notes.
- Exe `0x80019130` (35). Retail keeps two copies of the base and of the
  entry pointer, and computes the address of the header again for each
  load. Our cse follows the path around each `if` and uses the pseudo
  again. No form made the copies appear.
- Exe `0x800199AC` (39). Retail keeps `p = arc + 4; p += 4` as two
  instructions. Ours folds them.
- So the four loaders do not share one cause, which round 5 assumed.
- `JOB/SM.X` `0x800D9680` (`MuscleGame_Init`, 420, was 453). The loop
  has no call, so `T` is 58, and every plain form gives `n` = 42. Retail
  moves 5 values and keeps 4 constants in the loop. That needs `n` of 44
  to 46, or a sixth move that leaves no trace. What gives it is not
  found. `0x800DAE4C` shares the loop: do the `n` and `T` arithmetic
  there first, because it can have a call or another `n`.
- Not reached: `JOB/SM.X` `0x800DAE4C`, `0x800D9EA4`, `0x800D9344`.

What the test showed: each lane found the exact rule in the source in
one run, and each prediction from the rule agreed with the measurement.
Each rule closed one function. It also showed where a blocker was named
wrongly, which three rounds of form searches did not.

**Round 8** (2026-12-20, US, then JP). Status: **measured**. Three US lanes
and one JP lane, six lane-runs. Three matches, all `JOB/SM.X`:
`Records_Run` `0x800A6804` (201 before), `TownMap_Run` `0x800A0040` (no
draft before, written from the trace in [`town.md`](town.md)) and
`WeaponStorage_Run` `0x800A32D4` (180 before). The lane notes are in
[`drafts/notes/`](../drafts/notes/): `r8-storage.md`, `r8-scenes.md`,
`r8-vs.md` and `r8-jp.md`.

The rule that closed `WeaponStorage_Run` (`cse.c`,
`cse_end_of_basic_block`): cse1 ends a path at a loop-end note, and cse2
does not. Without the note, cse1 joins the two uses of a global address
on both sides of a call, and the full address lives across the call in a
saved register. With a loop end between them, cse1 does not join them,
and cse2 shares only the `high` part. A loop that holds references also
changes priorities, so the loop must be empty. No plain C form gives a
loop-end note with no loop. The original is probably a macro that is
empty in the release build: this is a guess.

| Asm shows | Write | Where |
|---|---|---|
| The `%hi` of a global in a saved register across a call, and the `%lo` added again before a load after the call. Ours keeps the full address. | An empty `do { } while (0);` after the call (`REFACTOR(weight)`). Round 17: an `else` arm for the limit after the call is the plain form. | `JOB/SM.X` `0x800A32D4` |
| Two calls to one function that differ only in constants, cross-jumped | A call in each arm of the `if`, not a variable for the constant | `JOB/SM.X` `0x800A32D4`, `0x800A0040` |
| A loop store with a stepped value, made as a giv | Write the product in the store (`i * 0x20 - 0x10`), with no step variable | `JOB/SM.X` `0x800A32D4` |
| A saved register that spreads from an index temporary to other blocks | A new index variable for that block. Do not use a variable again that has copies to other pseudos. | `JOB/SM.X` `0x800A32D4` |
| An outer giv `C + 5i` with a copy, where ours puts the constant in the inner loop | The constant in a local: `k = 0xF0;` and `l + (i * 5 + k)`. Round 16: `l + 0xF0 + i * 5` is the plain form. | `JOB/SM.X` `0x800A6804` |
| `a * K + C` made before the add to x or y | Assign the term in the argument: `x + (t = a * 0x38 + 0x20)`. Round 16: `x + 0x20 + a * 0x38` is the plain form. | `JOB/SM.X` `0x800A6804` |
| A byte store that shares an address with a halfword store, and a memory variable loaded again | The halfword store first. A byte store invalidates the memory variable, and a halfword store does not. | `JOB/SM.X` `0x800A6804` |
| A clamp with `li` in the delay slot | `m = 8; if (a - b < 9) m = a - b;` | `JOB/SM.X` `0x800A6804` |
| A compare tree `== 0`, `< 3`, `< 11`, `< 9` for four values | A `switch` with four cases. An `if` with two range tests folds into one. | `JOB/SM.X` `0x800A0040` |
| Two key tests that each have their own store of 0 | Two `if`/`else if` statements. An `\|\|` joins them into one mask. | `JOB/SM.X` `0x800A0040` |
| An ordering-table link with the masks `0xFF000000` and `0xFFFFFF` | The PsyQ `addPrim(ot, p)` macro on a `P_TAG` bit field | `JOB/SM.X` `0x800A0040` |
| A loop counter in memory in each loop | One counter for all loops, whose address a call takes | `JOB/SM.X` `0x800A0040` |

Not matched in round 8, US:

- `ReflectorStorage_Run` `0x800A4D80` (4, new draft). The empty loop
  removes the 3 differences that it shares with the weapon scene. The 4
  left are one variable in `s0` where retail has `s2`. Retail probably
  has one variable `k` with a priority below 1.5714: 33 references or
  fewer at a life of 107, or a life of 115 or more at 36 references. Ours
  has 36 and 107.
- `TownMap_Enter` `0x800A15A4` (2, not changed). It is a sched1 order.
- `JOB/VS.X` `0x8009FCE0` has a skeleton draft and a plan
  ([`vs-split.md`](vs-split.md), "Corrections and additions of round
  8"). A block of it can not match alone. `tools/match/try.py` has the
  new options `--block A:B` and `--loose` to compare the shape of one
  block.

What the round showed: two of the three matches came from a trace and a
careful first draft, with no compiler research. The third needed the
pass-research method for its last 3 differences, after a search of 72
forms did not move them.

**Round 9** (2026-12-20, US, then JP). Status: **measured**. Two US lanes
and one JP lane, five lane-runs. Two matches, both `JOB/SM.X`:
`ReflectorStorage_Run` `0x800A4D80` (4 before) and `TownMap_Enter`
`0x800A15A4` (2 before, open since round 4). The lane notes are in
[`drafts/notes/`](../drafts/notes/): `r9-reflector.md`, `r9-townmap.md`
and `r9-jp.md`.

The rule that closed `ReflectorStorage_Run` (`flow.c`, then `global.c`):
flow adds the loop depth of an insn to the reference count of each
register in it. The depth comes from the loop notes, and a
`do { } while (0);` gives notes. So a block around an inner loop adds
one reference for each use in the loop and in its preheader, where
`loop.c` puts the giv starts. The two givs of the name loop went from
11 to 15 references and above `k` in global allocation.

The rules that closed `TownMap_Enter` (`sched.c`, then `reload1.c`):

- In `schedule_insn`, `adjust_priority` gives the launch priority to a
  predecessor that sets a live register with one set only. So the
  constant set of a pointer that is set once goes down to its first use
  in sched1. A hard register has many sets, so an argument load is not
  raised.
- A loop note makes the next insn a barrier. Each later insn depends on
  it. So a weight block can not put an insn below one that must go
  above it.
- A second set of the pointer stops the raise. The two insns then tie,
  and the insn order decides.
- Post-reload cse (`reload_cse_regs`) deletes a copy into a hard
  register that already holds the value. So `p = (s32 *)base;
  base = (u8 *)p;` is a second set that makes no code.

| Asm shows | Write | Where |
|---|---|---|
| One variable a saved register off from two givs of an inner loop, and the givs have fewer references | A `do { } while (0);` around the inner loop and the load before it (`REFACTOR(weight)`). Round 17: a call in each arm of the later sign tests is the plain form. | `JOB/SM.X` `0x800A4D80` |
| The constant set of a pointer just above its first use, where retail has it earlier in the block | A second set of the pointer after its uses, as a copy back from another local (`REFACTOR(weight)`) | `JOB/SM.X` `0x800A15A4` |
| A row of a scene that uses a new variable, where the twin scene uses one variable for all rows | One variable, as in the twin. `find_reg` could not give the new variable the retail register. | `JOB/SM.X` `0x800A4D80` |

Not matched in round 9, US (each a bounded try after a match):

- Exe `0x8001365C` (2, not changed). 577 single-line moves and 16
  combinations of store orders did not close it. Next idea: a form where
  the first user of the `%hi` of `gDrawWidths` in sched1 is the address
  of `gDrawWidths[1]`, not a store.
- `Breed_Menu` `0x800CCD78` (7, not changed). Seven loop forms for the
  dead address load. Next idea: the dead set can be one whose only use a
  later pass deleted, as post-reload cse does in `TownMap_Enter`.

What the round showed: both matches came from the method of round 7.
Each lane read one pass and measured the priorities before it changed
the C. Each match also needed a weight form, so `refactor-targets.md`
has six more rows.

**First-draft pilot** (2026-12-21, US). Status: **measured**. A lighter
model wrote three first drafts of each of three targets, and one Opus
lane took the best draft of each. One match: exe `Pad_DisconnectPause`
`0x80013B54` (no draft before, 58 after the first stage). It has no JP
twin. `JOB/SM.X` `Biobank_Cells` `0x800CFCA4` went from no draft to 143,
and then to 50. Effects 8 and 9 of `JOB/VS.X` `0x8009FCE0` are written in
the skeleton. The counts, the steps and the rules are in
[`drafts/notes/pilot-sonnet.md`](../drafts/notes/pilot-sonnet.md).

What the pilot showed:

- Three first drafts differ a lot (58 to 92, and 143 to 321). Take the
  best of three.
- A first draft gives the structure. The Opus lane then uses all of its
  run on the tail.
- A difference that looks like a register swap came from the shape of
  the C in each case of `Pad_DisconnectPause`: where a variable is set,
  how long it lives, and which branch holds a statement.
- `try.py` does not show a wrong symbol. Check the symbols of a draft
  against the asm.

**Round 10** (2026-12-21, US). Status: **measured**. The round used the
shape of the pilot on six functions that had a trace and no draft: three
first drafts each from a lighter model, then one Opus lane on the best
draft. Four matches:

- `JOB/SM.X` `MuscleTraining_Run` `0x800D71EC` (1,401 instructions). All
  three first drafts matched.
- `JOB/SM.X` `SpecialTraining_Run` `0x800DB6F4` (1,287 instructions). Two
  of three first drafts matched.
- `JOB/VS.X` `0x800BA3B4`, battle phase 3 (731 instructions). The best
  draft had 126 differences, and one Opus lane closed it.
- `JOB/VS.X` `0x800C276C`, the arena draw (683 instructions). The best
  draft had 369 differences, and one Opus lane closed it. It has one
  tagged form (`refactor-targets.md`).

Three drafts are closer: `JOB/TM.X` `0x800A20F8` (199 to 35), `JOB/CM.X`
`0x8009F830` (42 to 22) and `JOB/SM.X` `Biobank_Cells` (50 to 27). The
counts and the cost are in
[`drafts/notes/r10-round.md`](../drafts/notes/r10-round.md), and each
Opus lane has a note beside it.

What round 10 showed:

- A first draft of a state machine with jump tables can match with no
  tail work, if its trace gives the states and the tables.
- The draft count does not tell how hard the tail is. The function that
  started at 369 matched. The one that started at 42 did not.
- Retail uses one C variable for many jobs (`i`, `j`, `k`, `x`). GCC
  2.8.1 makes one pseudo for one variable, so the register and the
  caller-save choice come from the sum of the uses. Try this form first
  when a draft has the right code in the wrong registers
  (`r10-va.md`, `r10-tm.md`, `r10-vc.md`).
- `extern const` on a table lets its loads move above stores: a read of
  a const object does not conflict with a store in `true_dependence`
  (`sched.c`). An array-element read at a fixed address does conflict
  (`r10-vc.md`).
- A ternary that selects a value keeps one cse path, so a constant is
  shared and `loop.c` hoists it into a saved register. An if/else with
  the stores in each arm ends the path (`r10-tm.md`).
- A record copy of `0x82` bytes is open in two drafts with the same
  cause: local-alloc gives the alignment temp the lowest free register
  (`v0`), and retail has it in `v1` (`r10-bio.md`, `r10-tm.md`). A
  weight block cannot move a local-alloc choice. Round 14 closed this:
  the cause is the compiler version, GCC 2.8.0, and no C form is
  necessary ([`toolchain.md`](toolchain.md), section 7).

**Round 11** (2026-12-21, US, then JP). Status: **measured**. The round
used the shape of round 10 on seven functions that had no draft. Two
matches:

- `JOB/VS.X` `0x8009E698`, which starts the battle effects (1,290
  instructions). All three first drafts matched.
- `JOB/VS.X` `0x800B82C0`, the set-up of the battle effects (1,042
  instructions). The best draft had 96 differences, and one Opus lane
  closed it.

Five drafts are new: `JOB/SM.X` `Forest_Run` (105 to 4), `JOB/VS.X`
`0x800C1594` (192 to 4), `JOB/SM.X` `0x800D49EC` (44 to 6), `JOB/VS.X`
`0x800BC248` (66 to 16) and `JOB/VS.X` `0x800B31A0` (534 to 377). The
counts, the cost and the cause of each open difference are in
[`drafts/notes/r11-round.md`](../drafts/notes/r11-round.md), and each
Opus lane has a note beside it.

What round 11 showed:

- The draft stage works on a function of 2,212 instructions
  (`Forest_Run`). So it can do the other large scene functions of
  `JOB/SM.X`.
- A best draft can have a wrong symbol after the draft lane reports a
  clean check (`0x800B31A0`). The Opus lane must check each symbol again.
- A shared loop counter has a high priority and takes the register of
  an induction variable. A block-scope counter for each loop gives the
  retail registers (`r11-vu.md`, measured with `pri.py`).
- `move_movables` (`loop.c`) doubles its count for each candidate that
  moved before, so only the first candidates of an outer loop move. An
  `s32` copy of an `s16` index uses fewer candidates, and a constant
  that is next in the list then moves (`r11-vu.md`). The same count
  decides a hoist in `Forest_Run` (`r11-fr.md`).
- `a + (s16)(b + 0x10)` keeps the add of the constant first. Without the
  cast, GCC makes `(a + b) + 16` (`r11-d4.md`).
- A call that passes more arguments than the other calls of the same
  function needs a K&R declaration (`r11-vh.md`).
- A local that holds a constant address or a constant value gets no hard
  register, and reload loads it at each use (`r11-vr.md`, `r11-fr.md`).
  `0x800CC338` had this form before round 16.
- The last rows of four drafts come from the order of CSE and
  scheduling, and no plain C form is known for them. A second run of the
  same lane found the cause and no form.

**Round 12** (2026-12-21, US, then JP). Status: **measured**. The round
used the shape of rounds 10 and 11 on six functions that had no draft,
and gave two near misses of round 11 a lane with one cause each. Four
matches, all in `JOB/SM.X`:

- `Save_Run` `0x800A82FC` (2,669 instructions). The best draft had 146
  differences.
- `Wager_Run` `0x800AAFC0` (2,947 instructions). The best draft had 162.
- `Training_Run` `0x800B8EF0` (2,974 instructions). The best draft had
  180.
- `0x800D9EA4`, the sprites of the muscle game (675 instructions). The
  best draft had 126.

One Opus lane closed each of them. Two drafts are new: `JOB/VS.X`
`0x800B1B58` (312 to 49) and `0x800B4364` (357 to 93). The lanes with
one cause took `JOB/VS.X` `0x800BC248` from 16 to 10 and left
`JOB/SM.X` `0x800D49EC` at 6. The counts, the cost and the cause of each
open difference are in
[`drafts/notes/r12-round.md`](../drafts/notes/r12-round.md), and each
Opus lane has a note beside it.

What round 12 showed:

- The draft stage and one Opus lane-run can match a scene function of
  nearly 3,000 instructions.
- `x % 24` written at each use gives other registers than `r = x % 24`.
  With the variable, the quotient and the remainder share its register.
  With the expression, local-alloc ties the remainder to the register of
  `x` (`r12-ms.md`, read in the sched1 dump).
- In a function that is one basic block, the order of the stores to the
  fields of one record decides the last rows. `perm.py` finds it
  (`r12-ms.md`).
- `base + (i - 1)` is its own induction variable, and `base + i - 1` is
  not. One more pseudo that lives across a call can move another
  variable out of the saved registers and change the frame size
  (`r12-vb.md`).
- The loop pass reduces `i * 0x50 + 0x18` when the `i * 4` step combines
  with an address step of the same loop. A counter that adds `0x50` is
  not the same code (`r12-wg.md`, read in the loop dump).
- A variable with one set gets `REG_EQUIV`, and reload loads its
  constant at each use. A variable with more than one set keeps a
  register (`r12-tr.md`).
- A store to an `s32[]` or to a union member is a store "in a
  structure" for the alias test of sched1. A store to a plain `s32` is
  not, and sched1 can then move it above other stores (`r12-tr.md`,
  `r12-wg.md`).
- A `break` at the end of a case that could fall through gives the next
  case its own jump-table entry (`r12-sv.md`).
- The second CSE pass merges two loads that the first pass keeps, when
  the first pass has made the address of a store between them a fixed
  `lo_sum`: `invalidate_skipped_block` then drops nothing (`r12-vd.md`,
  `cse.c`).
- A match can correct a trace. `Training_Run` stores the SPECIAL gain to
  `D_8010D230 + 0x2C` and the SPEED gain to `+0x30`. The trace had the
  other order and reported a bug in the game
  ([`training.md`](training.md)).

**Round 14** (2026-12-21, US). Status: **measured**. Each open function
had a draft, so the round had no draft stage: seven Opus lanes took nine
drafts, and all nine matched.

- `JOB/SM.X` `Tournament_Run` `0x800ADF18` (7,109 instructions), from 374.
- `JOB/SM.X` `MuscleGame_Init` `0x800D9680`, from 64.
- `JOB/SM.X` `Forest_Run` `0x800B5EDC`, from 4.
- `JOB/SM.X` `Biobank_Cells` `0x800CFCA4`, from 27, and `JOB/TM.X`
  `0x800A20F8`, from 35. Each matches only with GCC 2.8.0.
- `JOB/CM.X` `0x8009DF18`, from 31.
- `JOB/VS.X` `0x800B1B58` (from 49), `0x800BC248` (from 10) and
  `0x800C1594` (from 4).

The counts, the cost and the forms are in
[`drafts/notes/r14-round.md`](../drafts/notes/r14-round.md), and each
lane has a note beside it.

What round 14 showed:

- The US compiler is GCC 2.8.0, not 2.8.1. A struct copy of `0x82` bytes
  separates the two versions: 2.8.0 puts the alignment temp in `v1`, as
  retail, and 2.8.1 puts it in `v0`. All other matched files give the same
  objects with the two versions ([`toolchain.md`](toolchain.md), section
  7, `r14-rc.md`). So when two lanes find the same cause in the compiler
  and no C form moves it, test the other compiler versions.
- The source tree of the lanes is GCC 2.8.1. A rule that a lane reads in
  `combine.c` can differ in 2.8.0.
- A block of store-order rows can come from one local-alloc choice. Find
  the first register that differs and compare the priorities with
  `pri.py` before a search of store orders. In `MuscleGame_Init`, a
  constant with a short life took `v0` before the base of the record. A
  longer life for the constant closed all 64 rows (`r14-mg.md`).
- A load with no use in retail can be `x += 0` on a memory field. The
  load and the store stay until reload. `reload_cse_regs` then deletes the
  store, and no pass deletes the load. Look for this before you add an
  argument to a call (`r14-vh.md`, `reload1.c`).
- `strength_reduce` puts the start of a reduced giv after the insns that
  `move_movables` moved. So a `li` after a hoisted base in retail means a
  giv of the loop counter (`y + n * 0x10`), not a variable that the code
  steps. With a register addend, the shift of the sum is not a giv and
  stays in the loop (`r14-fr.md`, `loop.c`).
- An `(s16)` cast on the counter term, `y + (s16)(j * 16 + N)`, keeps `y`
  out of the giv (`r14-cd.md`).
- `jump.c` changes `if (c) x = 1; else x = 0;` to a store-flag
  (`xor`/`sltiu`) only when the set is the one insn of the arm. A second
  set in each arm keeps the branch (`r14-cd.md`).
- A store through a cast to another type (`*(u32 *)&prim.r0 = ...`) is a
  `mem` with no `/s` flag. `output_dependence` in `sched.c` then keeps a
  later store of a stack scalar after it. A store to a `u32` field does
  not (`r14-vb.md`).
- A dead statement with a branch (`sc = age / 8;` with `sc` set again
  below) leaves no code, but it splits the basic block. A value that then
  lives in two blocks gets its register from global-alloc. When a value
  is in a global register in retail and has one block in our dump, look
  for a dead branch (`r14-vb.md`).
- A dead write of a local at the end of a skipped block removes the local
  from the class of a memory value in the second CSE pass, so the next
  test loads again (`r14-vh.md`, `invalidate_skipped_block` in `cse.c`).
- A function-wide variable for a call result lives in two blocks, so
  global-alloc places it. A block-scope variable does not (`r14-rc.md`).
- The cause in an old note can be wrong when the place is right. Three
  leads of rounds 10 to 13 were wrong: the "fourth argument" of
  `0x800C1594`, the store-order search of `MuscleGame_Init`, and a C form
  for the record copy.
- Five of the nine matches have a tagged form
  ([`refactor-targets.md`](refactor-targets.md)).

**Round 14, second pass** (2026-12-21, US). Status: **measured**. One
Opus lane took each of the 30 functions that were open after the first
pass. 29 matched, and `make` prints `OK` for all eight US images. The
table of each function, its start count and its note is in
[`drafts/notes/r14-round.md`](../drafts/notes/r14-round.md). The 29:

- Exe: `0x8001365C`, `Pad_Update` `0x80015388`, `Model_PoseAndDraw`
  `0x80017104`, `0x80018218`, `0x80019130`, `0x800199AC`,
  `Menu_DrawChoiceBox` `0x8001A1E4` and `0x8001B06C`.
- `JOB/CM.X`: `0x8009F830`, `0x800A03D8` and `0x800A0D18`.
- `JOB/DM.X`: `0x800A1624` and `0x800A9128`.
- `JOB/SM.X`: `Dlg_DrawText` `0x800BC434`, `WeaponShop_DrawStock`
  `0x800C4228`, `JunkShop_DrawItems` `0x800CAC94`, `Breed_Menu`
  `0x800CCD78`, `0x800D49EC`, `0x800D6158` and `MuscleGame_ResetRound`
  `0x800D9344`.
- `JOB/VS.X`: `0x800B278C`, `0x800B31A0`, `0x800B4364`, `0x800B7264`,
  `0x800B98B4`, `0x800B9F70`, `0x800BAF20`, `0x800C0508` and
  `0x800C3608`.

So each row of the near-miss tables and of the open-blocker lists of
rounds 4 to 13 in this doc is closed. `JOB/VS.X` `0x8009FCE0` closed
last, after two more passes (see "Round 14, VS `0x8009FCE0`" below).
Those tables stay as a record. Where one gives a cause, the lane note of
round 14 can give another: read the note before you use an old cause.

No US game function is open. `JOB/VS.X` `0x8009FCE0` was at 1,281
differences after lane `v0` of the second pass (from 6,247).

What the second pass showed:

- **Check each callee declaration before a register search.** A `void` callee
  that returns `s32` moved the set of `v0` for the return in DM `0x800A9128`.
  When retail sets `v0` early and our code sets it at the end, look at the
  calls before it (`r14-d2.md`). A missing second argument looked like a
  shared load in CM `0x8009F830` (`r14-c1.md`). `rsin` and `rcos` (US
  `0x800340D0`, `0x800341A0`) return `s32`: the `s16` declaration cost 188
  rows in VS `0x800B7264` (`r14-v4.md`).
- **Check the type of each table.** `s32 gShotSounds[][3]` in place of one
  dimension and a hand-made index closed all 50 rows of VS `0x800C3608`.
  A constant load offset in retail is the sign (`r14-v9.md`).
- **Index a table at each use, with no pointer variable.** A pointer to a
  record is one pseudo with many references. Without it, `loop.c` sees
  the index products and moves them, which sets the spill slots and the
  frame (VS `0x800B31A0`, `0x800BAF20`, `0x800B4364`).
- **Read the "not desirable" lines of the `.loop` dump** when a constant
  or an address is on the wrong side of a loop. The test is
  `threshold * savings * life >= insn count`, and each moved set lowers
  the threshold by 3. One more movable set (a second variable with the
  same constant, an extra sign extension) can keep another value in the
  loop (`r14-v2.md`, `r14-jp-cd.md`).
- **Write the tail of an `if` in each arm** when retail has the tail two
  times, or when the last store uses a value that each arm loads.
  Cross-jump merges what it can (`Pad_Update`, `r14-x2.md`).
- **A second insn before a store keeps an arm out of a cross-jump.**
  Round 5 said that only a non-zero source does that (`r14-x4.md`).
- **A copy of a parameter to a local halves its life** in the priority
  (`Dlg_DrawText`, `r14-s1.md`). The declaration order of the locals sets
  the order of the spill slots.
- **A variable that gets a second value makes cse forget what was
  computed from it.** Look for this where retail computes an address
  again or keeps two adds (exe `0x800199AC`, `r14-x6.md`).
- **`*++p` puts the pointer step first in the loop body**, where reorg
  takes it for the delay slot of the loop branch (exe `0x800199AC`,
  `0x8001B06C`).
- **A `static inline` helper has its own locals.** Where retail computes
  `&local` again for each use, the source had a helper or a block scope,
  not a macro (exe `0x80019130`, `0x8001A1E4`). Round 5 said that a
  helper made `0x80019130` worse: it needs the other two forms with it.
- **A dead address load in retail can be two dead tests on one value.**
  jump2 deletes the tests and the load stays (`Breed_Menu`, `r14-s4.md`).
  The pass is jump2, not the post-reload cse that rounds 5 and 9 named.
- **Stores in field order first.** Before a search of store orders, try
  the order of the struct. It closed VS `0x800B9F70`, where round 5
  found "no statement order": that search kept two stores together.
- **Use the PsyQ macros for the ordering table** (`setaddr`/`getaddr`,
  `addPrim` on a `P_TAG` bit field) before a search on scheduler rows
  (`r14-v3.md`).
- **`try.py` does not compare `.rodata` or relocation targets.** Each
  lane resolved the relocations of its object against the retail words
  with a script. Do that before a draft is called 0.
- Eight of the 29 have a tagged form
  ([`refactor-targets.md`](refactor-targets.md)).

**Round 14, VS `0x8009FCE0`** (2026-12-21, US). Status: **measured**.
The function of 27 effect blocks has 12,386 instructions. It matched in
four steps: 6,247 to 1,281 (one lane on the frame and the structure), to
87 (four lanes on groups of blocks), to 4 (three lanes on the rows
left), and to 0 with a patch for maspsx
([`toolchain.md`](toolchain.md), section 8). `make` prints `OK` for all
16 images. The record is in
[`drafts/notes/r14-round.md`](../drafts/notes/r14-round.md), "Third
pass", and the JP port (JP `0x8009E11C`) is in `r14-jp-v0.md`.

How to work on a function of this size:

- Use a fixed-window compare for each block. The whole-function count
  of a far draft moves when the aligner pairs rows in a new way.
- Find the function-wide variables first. The frame follows from the
  register choices, so it closes as the blocks close. Do not force it
  with a dummy local.
- Give each lane a group of like blocks and its own copy. A change is a
  gain only if no closed block opens again, because the blocks share
  variables.
- Send each lead to the other lanes at once, and let each lane that ends
  later take the newest copy as its base.

What it showed about the compiler (GCC 2.8.0; each cause is from the
dumps unless the line says not):

- **One variable can serve many blocks.** Retail has the same saved
  register for values with no relation in different effects. One
  function-wide `s16` holds them (`r14-v0.md`, `r14-bb.md`).
- **A `void` callee that returns a value changes reload.** With the
  return type, the call sets `v0` in the RTL. Reload then puts `v0` in
  its forbidden registers, and the values that it moves out of `hi`/`lo`
  cannot get `v0` (`r14-bc.md`).
- **A missing stack slot can be a shared variable.** When a factor is in
  a variable that has other sets, the high word of the product finds no
  free register and goes to memory (`r14-bc.md`).
- **`loop.c` adds two equal sets in different cse blocks.** It moves a
  value when threshold x savings x life is at least the number of
  instructions in the loop, and each move lowers the threshold by 3. A
  second read of an array element after a label with more than one jump
  to it is a second set, and `combine_movables` adds its life and
  savings. Reads in one cse block do not help (`r14-cb.md`).
- **A local for a shifted product can break a priority tie.** It moved a
  `lui` in the first scheduler pass, a life changed by 1, and on a tie
  the lower pseudo number is allocated first (`r14-cc.md`).
- **`find_reg` skips a register that a conflicting pseudo prefers.** A
  value was kept out of `a2` by an argument value. A shared variable
  that also prefers `a2` was not. The last step of this cause is read
  from the compiler source, not traced (`r14-ca.md`).
- **`gte_ldv0`, `gte_ldv1`, `gte_ldv2` against `gte_ldv3`.** `lui` and
  `addiu` between the `lwc2` lines show three separate macros
  (`r14-bc.md`).
- **One `nop` was not ours.** When one instruction is missing and no C
  form adds it, test the assembler step: here maspsx took a `lui` for a
  load through `$at` (`r14-ba.md`, `r14-cc.md`).

### Round 16 (US and JP, 2026-12-25): the source of the tagged forms

This round looked for the real source of the forms in
[`refactor-targets.md`](refactor-targets.md). Each form below gives 0
differences on both discs, unless the row gives a disc. Try these forms before
a weight block or a local copy.

| Old form | Real form | Where |
|---|---|---|
| A local for a base, a constant or a product in a sum | Put the constant before the scaled index: `x + 0x54 + i * 14`. `fold` joins the constant of `i * 14 + 0x54` with other terms, and `loop.c` then makes other givs. | `JOB/SM.X` `0x800A6804`, `0x800B4E2C`, `0x800BCF50` (JP) |
| A cast, a pointer or a volatile read to index a table of pairs | A flat table: `u8 T[10][6]` with `T[a][b * 2 + 1]`, not `u8 T[10][3][2]` | `JOB/SM.X` `0x800B4E2C` |
| Two arms, `T[p][k]` on JP and `T[0][p * 4 + k]` on US | The flat index matches on both discs | `JOB/CM.X` `0x8009DF18`; `JOB/TM.X` `0x8009E1E8`, `0x800A35E8`; `JOB/VM.X` `0x800A5FB4` |
| A `goto` loop, or a weight block, to keep an address in a loop | A real `for` loop. Set the values that do not change in the inner loop. `loop.c` moves them first, and each move lowers its threshold by 3. The addresses then stay. | `JOB/SM.X` `0x800ADDCC`; `JOB/VS.X` `0x800AC548`, `0x800AC724` |
| A weight block on a counter that two loops share | A full `for (i = 0; ...)` in each arm. `jump2` joins the two starts, but both count. | `JOB/SM.X` `0x800BCF50`, `JOB/DM.X` `0x800A5D00` (JP) |
| A weight block, or base locals, before a shared tail | Write the full body in each case. Cross-jumping joins them. | `JOB/VS.X` `0x800BEA9C` |
| A weight block that changes `v0` and `v1` in one case | End that case with its own store and `return;`, as other cases of the switch do | `JOB/SM.X` `0x800A15A4` |
| A weight block as a schedule barrier for a constant | Try all orders of the stores. Here the colour goes before the tag. | `JOB/VS.X` `0x800B7C54` |
| Three pointers to one record | `D.r = D.g = D.b = (t & 0x80) ? A : B;` | `JOB/SM.X` `0x800C1D68` |
| A dead statement after a divide | Write the full divide in each expression: `8000 / (z / 4 + 500)`, then `32000 / (z / 4 + 500)`. cse joins the two, but the branch of the signed `z / 4` still ends a block. | `JOB/VS.X` `0x800B1B58` |
| A dead load | The start value of a block local that is not used. The block before it has the same local. The source is inferred. | `JOB/VS.X` `0x800B4364` |

Compare twins first. `NameEntry_Run` (`JOB/DM.X`) and `NameEntry_Update`
(`JOB/SM.X`) are one function on JP. Each file had the plain form of a part
that the other file had as a tagged form.

**A fault in our GCC 2.8.0 and 2.8.1.** `x + 0x80000000` gave `subu`, and retail US
has `addu` (`JOB/SM.X` `0x800CC338`). The setup corrects the two `cc1` files, and the
C has the plain sum. [`toolchain.md`](toolchain.md), section 9, has the evidence. The
lesson: when a plain form differs in one instruction, and the GCC source says that it
must not, look at the machine code of our `cc1` too.

### Round 17 (US and JP, 2026-12-26): the storage scenes and the card twins

Status: **measured**. Each form gives 0 differences on both discs, and `make`
prints `OK` for all images. This round removed four tag lines. The empty loop of round 8 was not a
macro, and no function of this round needs a loop that runs one time.

| Old form | Real form | Where |
|---|---|---|
| An empty `do { } while (0);` after a call, so that a full address does not live across the call | An `if` with an `else` for the limit that comes after the call: `if (a < 100) { lim = a; } else { lim = 100; }`, not `lim = 100;` and then an `if`. The conditional operator gives the same code. The first cse pass then does not join the address on the two sides of the call. | `JOB/SM.X` `0x800A32D4`, `0x800A4D80` |
| A weight block around a loop, to put its givs before a variable of other blocks | A full call in each arm: `if (k < 0) { k = -k; f(A, ...); } else { f(B, ...); }`, with no variable for `A` and `B`. Cross-jumping joins the calls after register allocation, so `k` has a longer life and a lower priority. | `JOB/SM.X` `0x800A4D80` (US) |
| A weight block on a sum, to rank it above a parameter | Fewer copies of an equal `case` body. Each copy gives the parameter two more references. Here two or three bodies for `case 0`, `2`, `3`, `4` and `default` match, and four or five do not. With too few case groups, GCC makes no jump table. | `JOB/CM.X` `0x8009F43C` |
| A dead `n = i;`, or a weight block on `i` | One later use of `i` as an index with a known value: `i = 2; T[i] = ...;`. This one is **inferred**, and it has the count tag. | `JOB/CM.X` `0x8009F43C`, `JOB/SM.X` `0x800B8558` |

Lessons:

- **Write twins as one body.** Each of the two card functions had a tag that the
  other did not need. A script made both functions from one template, and gave
  one sum for the two discs. The forms that both accept were then easy to see.
- **A tag can hide a second fault.** In CM, the weight block on `total` made up
  for the copies of the `case` body. Look for a parameter with too many
  references before you give more to the variable that loses.
- **Try the statement after the call too.** The tries of rounds 8 and 16 changed
  the code before the address and at the call. The cause was in the code
  after it.

### Round 18 (US and JP, 2026-12-26): VS `0x8009FCE0`

Status: **measured**. `make` prints `OK` for all 16 images, and `reloc.py` gives
0 on both discs. The two tags of the function stay, so the number of tag lines did
not change. Two forms went or became smaller.

| Old form | Real form | Where |
|---|---|---|
| Two local tables with a struct copy from `extern` objects, and a call of `memset` on a local `s16[2]` | Local initializers: `s16 big[2] = {0, 0};` and `Tbl30 tblA = {...};`. The compiler makes the `memset` call and the two copies from `.rodata`. The type has two dimensions, and the code reads `tblA.v[j][n]`. The variable for the first index of a row then goes too. | `JOB/VS.X` `0x8009FCE0` |
| Two `s16` locals for eight products | One `s16` for the first product. The other seven go directly to the vertices. This one can still be a form for the count. | `JOB/VS.X` `0x8009FCE0`, effect 2 |

Lessons:

- **A copy from `.rodata` at the start of a function is an initializer.** So is a
  `memset` of a small local with zeros. Write the initializer first, before the copy.
- **Measure a shared variable.** A script can change the variable at each place, one
  place at a time, and compile each result. If only one variable gives 0, the merge
  has evidence. Here that is so at 130 of 155 places on US and 124 on JP.
- **A place with a different variable on each disc is not an error of the lane.** For the
  four macros, no choice is in the lists of both discs. Look for a different
  statement there, not for one more variable.
- **A tie can explain a weight block.** In effect 2, two pseudos have the same number
  of references and the same life, so the lower number goes first. A plain form must
  change one of the two counts. None of about 170 did.

### Round 19 (US and JP, 2026-12-26): `Portrait_Load` and `Battle_PlayRound`

Status: **measured**, unless a line says other. Each form gives 0 differences on both discs,
and `make` prints `OK` for all 16 images. This round removed three tag lines.

| Old form | Real form | Where |
|---|---|---|
| An empty `do { } while (0);` before each `DrawSync`, with two names for the archive base and two for the entry pointer | Set the archive pointer again before each load: `arc = PS1_ADDR(0x80160000);`, then `(u8 *)PS1_ADDR(0x80160000) + arc[idx + 1]`. There is no second name and no loop. | Exe `0x80019130` |
| A dead `h = 0;` at the end of a skipped block, so that the next test loads again | Two plain tests of `gFighterStatus[0].unk0`, with no local. The store in the skipped block must be a store to an array or a struct member (`gBattleCtx[8]`), not to a scalar. | `JOB/VS.X` `0x800BC248` |

`Portrait_Load` (exe US `0x80019130`, JP `0x80018538`):

- One cause explains both tags. The variable has a set before each load, so its life goes over
  the loads. Retail has two registers for the base and two for the entry pointer. Loads 1 to 3 use
  the later copies, and load 4 uses the first ones.
- Two parts are necessary: the second set, and the constant as the base of the source address.
  With one set of `arc`, the count is 43. With a set before each load and `(u8 *)arc` as the base, it is
  also 43. Sets before loads 1 and 2 only give 0 too.
- A local of a block or of a `static inline` helper gives 43 or more. About 75 forms with no loop (a
  helper, a return value, an early return in the TIM part) gave no less. cse joins a copy that lives in
  one load only.
- Other files have the same statement in their loops: `base = PS1_ADDR(0x80160000);` before each
  `Lzss_Decode` (`src/job/o1/8009D748.c`, `src/job/dm/800A55F8.c`). So the source form is
  **inferred** from its neighbors, and not only from the count.
- The round 17 cause (the code after the call) does not apply here.

`Battle_PlayRound` (`JOB/VS.X` US `0x800BC248`, JP `0x800BA450`):

- In round 14, the draft had `D_8008A9B8 = 1;`, a store to a scalar. The name `gBattleCtx[8]`
  replaced it. Nobody compiled the plain form again after that.
- A scalar store in that place (`*(s32 *)&gBattleCtx[8] = 1;`) gives 12 on US. That is the count of
  round 14. On JP it gives 0, but there a scalar store to `gVibration[1]` gives 51.
- The pass is **inferred** from `cse.c` (GCC 2.8.1). `true_dependence` says that a scalar at a fixed
  address cannot change a struct member at a varying address. For a store to an array element, it cannot
  say that, so cse forgets the value and the code loads it again.

Lessons:

- **Test the old tags again after a change of types.** A second name, or a scalar in place of
  an array element, can be the only cause of a tag.
- **Declare an object with its real type before you search for a form.** An `extern s32` in the middle
  of an array gives the compiler alias facts that the source did not give.
- **Put the set of the pointer in each copy of a block.** Pasted code sets it again each time.

### Round 20 (US and JP, 2026-12-26): each tag against its plain form

Status: **measured**. Each form below gives 0 differences on both discs with `try.py` and `reloc.py`,
and `make` prints `OK` for all 16 images. A script compiled the plain form of each row of
[`refactor-targets.md`](refactor-targets.md), and then about 700 variants. This round removed 27 tag
lines (97 to 70) and five second names of `exe.h`. The rows that stay have the new counts.

| Old form | Real form | Where |
|---|---|---|
| `gActiveBuffer` read as a struct member, so that each pass of a loop loads it again | The PsyQ `POLY_*` types, with a word store through a cast: `*(u32 *)&p->x0 = sxy[i];` and `*(u32 *)&p->r0 = color;`. The store then has no struct type, so it can change `gActiveBuffer`. A cast to the type of the member itself does not work: the compiler folds it back to the member. | `JOB/VS.X` `0x800B06F4`, `0x800B0918`, `0x800B1114`, `0x800B15B4` |
| A `goto` loop, two half steps of a pointer, and a second name for `gSprites[6]` | One plain loop: `for (i = 0; i < 6; i++) { p = &T[i * 8]; ... gSprites[6].b = 0xA0; ... }` | `JOB/DM.X` `Title_Menu` |
| A second name for `gSprites[9]` | A pointer: `q = &gSprites[9];`, then `q->attribute = ...` | `JOB/SM.X` `Shop_DrawFace` |
| Three second names for members of `gFade` | A `case` that falls through to `default`. The two equal stores were in two `case` bodies, and only the second name kept them apart. | Exe `Fade_Update` |
| A volatile struct for a dead load | `gTextures[i].x += 0;`. The compiler removes the store and keeps the load. The source is **inferred**: it can be a macro that adds an offset to `x` and to `y`. | Exe `Tex_Load` |
| A volatile read, so that a test loads a byte again | A `switch` with `case 1` and `default`, in place of an `if` | `JOB/SM.X` `WeaponShop_Greet` |
| A first value of a pointer that no code reads | Set the pointer again before each load, as in `Portrait_Load` (round 19). `File_Load` reads the first value. The first of the three loads has the constant and not the pointer. | Exe `Snd_LoadBgm` `0x800187F4` |
| A struct copy through a cast, `*(W32 *)a = *(W32 *)b;` | `memcpy(a, b, sizeof(a));`. GCC makes the same block copy. | `JOB/SM.X` `Save_Run`; `JOB/DM.X` `0x800A1624`, `0x800A35B4` |
| `*(u16 *)&word` in a `switch` | `switch (word & 0xFFFF)` | `JOB/VS.X` `0x800B9F70` |
| A cast of an argument to `u8` | The real types in the prototype of the function: `u8` for the colors, and `s16` for the sizes | `JOB/SM.X` `Ending_DrawPoster` |
| A cast of an object to another sign or pointer type | The declaration with the correct type: `u32 gShopFrameCount`, `POLY_FT3 *gShotStormBallTriPrims[4]` | `JOB/SM.X` `Breed_DrawTanks`; `JOB/VS.X` `0x800AF0EC` |
| A cast that removes `const` | An object that is not `const` but is in `.rodata`: the mark `DISC_RODATA` of `include/disc_types.h`. With `const`, JP moves the load across a store. How the source put it in `.rodata` is not known. | `JOB/VS.X` `0x800C0264` (JP) |
| A pointer set in the test of a loop (JP) | `gSave[0].unkFD4[j][n]`, on both discs | `JOB/SM.X` `0x800A6804` |

These tags went with the plain form that the tag named, and no other change: `JOB/SM.X`
`0x800D1F18` (`0` in place of `ok`, two tags), `JOB/VS.X` `0x800BCDE0` and `0x800BEA9C`, and one of the two tags of exe
`0x80012F08`.

Lessons:

- **Remove all odd forms of a loop in one step.** In `Title_Menu`, each plain form alone gave 30 or more
  differences. All of them together gave 0. A row that says "the member gives N" is true only
  for the other forms that were in the C then.
- **A joint grid is cheap.** 132 variants of `Title_Menu` compiled on both discs in 12 seconds. The
  same method on the panels of TM and VM (64 forms) gave 0 only for the form in the C.
- **When a global is loaded again, look at the stores before it.** A store to a struct member does not make
  the compiler forget a scalar global. A store through a cast to another type, or to
  an array element (round 19), does.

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
| No test of `gPadPaused` (`0x8005ACA8`) | `#ifndef VERSION_JP` around the `if` line only, with the braces kept. Where JP only adds to a frame count, put that statement under `#ifdef VERSION_JP`. | `JOB/CM.X` `0x8009D950`, `JOB/TM.X` `0x8009DB38`, exe `0x80014790` |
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
| `jal` to exe functions with no name in soft-float code | The libgcc names. Since 2026-12-22 they are in `config/symbol_addrs.jp.txt`, measured from PsyQ signatures ([`sdk.md`](sdk.md)). | `JOB/SM.X` `0x800C8AEC` |
| A new `c` segment in the middle of an `asm` range hides the asm after it | Add an `[end, asm]` segment after the new `c` segment | Exe JP `0x8004F818`, `0x80014C98` |
| Two lanes map one exe name | Keep one line. A repeated line stops splat. Check also that no JP address has two names: a "JP-only" name can be the twin of a US name that another lane mapped. | `gOptions` (`0x80088690`, JP `0x80095D28`), round 3 merge |
| `(&S.v[k])[i]`: the base is offset before the index, where US has `S.v[i + k]` | A macro for each region. JP writes `(&S.v[k])[i]` | Exe `0x8001C954`, `0x8001D990` |
| A multiply by 72 built from two shifts of the index | Write the index as `v << 1`, not `v * 2` (JP-only block) | Exe `0x8001D990` |
| A loop bound in a temp register, where US keeps it in a saved register | Set the bound variable just before the loop on JP, and use the plain constants later | Exe `0x80012F08` |
| A US screen with no JP code and no JP rodata | No port. List it as US-only | Exe `0x8001D180`, `0x8001D454` |
| The JP twins of the US `REORDER_FILES` | The same list in the JP block of the `Makefile`. Do not change the US list. | `JOB/DM.X` `0x800A8DDC`, `0x800A8FE8`, `0x800A907C` |
| An older JP screen (other rows, lengths and pages) | The whole body under `#ifdef VERSION_JP`, with the US body under `#else` | `JOB/DM.X` `0x8009E908`, `0x800A5D00` |
| `default:` placed first in the code of a switch | Put `default:` first in the JP switch | `JOB/DM.X` `0x800A5D00` |
| An index register one rank too low | Weight blocks. Nested blocks add more weight. Tag each one. | `JOB/DM.X` `0x800A5D00` |
| Two counters in different registers where US uses one variable | A different variable for one of them on JP | `JOB/TM.X` `0x8009E1E8` |
| An `ori` of a flag word placed late in a block | Put `flags \|= X` after the call that comes next. The scheduler can move it over the call. | `JOB/TM.X` `0x8009E1E8` |
| A multiply by `0x72` where US has `0x82` | The JP save slot is `0x72` bytes, and the JP save block is `0xD80` bytes (6-character names) | `JOB/TM.X` `0x8009E1E8`, `JOB/VS.X` `0x800BEA9C` |
| A `sll` of a parameter moved out of a `goto` loop, with the `sra` kept in the loop | A JP-only shifted copy before the label | `JOB/VS.X` `0x800AC548` |
| Address `base + a*N`, then `+ b`, where US adds `a*N + b` first. A cast to a 2D type does not give it. | Declare the `extern` as a real 2D array under `#ifdef VERSION_JP` | `JOB/VS.X` `0x800BDCD0`, `0x800BEA9C` |
| The skip-button test reads another pad word with another mask | One macro for each region | `JOB/VS.X` `0x800BD9CC`, `0x800BD314`, `0x800BDCD0`, `0x800BE254` |
| Each `case` loads its value, then jumps to a shared tail | Under JP, put `x = ...` in each case and the label after it | `JOB/VS.X` `0x800BEA9C` |
| `lhu` where US has `lw` of the same global | `*(u16 *)&D_...` under JP | `JOB/VS.X` `0x800B6B44` |
| An index `(x-k)*2` that is not folded; byte pairs indexed separately | An array of 2-byte pair structs in the JP struct | `JOB/SM.X` `0x800C2A50`, `0x800C37BC` |
| A row offset folded into the symbol address (`%hi(sym+N)`) | `*(A[1] + x)`, not `A[1][x]` | `JOB/SM.X` `0x800C2A50` |
| An `lwl`/`lwr` copy from a rodata object that another function also reads | A file-scope `const` struct, copied by struct assignment. The C file must define the object. | `JOB/SM.X` `0x800C7BFC` |
| An `lwl`/`lwr` copy of a rodata object that only this function reads | A local array initializer | `JOB/SM.X` `0x800C7BFC` |
| A button branch that US has and JP does not | Write the button tests again under `#ifdef VERSION_JP` | `JOB/SM.X` `0x800CE924` |
| A shifted row index computed before a `goto` loop, and the table address loaded in each pass, where US hoists the table | A JP-only copy of the index, set before the label. Use the global directly in the loop. | `JOB/VS.X` `0x800AC724` |
| `addiu D, -1; subu ..., i` where our build has `addiu i, 1; subu D, ...` | `D - (i + 1)` | `JOB/SM.X` `0x800C9A44` |
| `subu` of `0x80000000`, where the US C needs a local that holds the constant | Write the constant at the add under JP. Cygnus gives the `subu`. | `JOB/SM.X` `0x800CC338` |
| A record address as `(i*40 + row) + base`, then `+ n` with an offset of 7. A 2D or 3D `extern` does not give it. | An `extern` array of 40-byte record structs: `D[arg0][i].unk0[n + 7]` | `JOB/CM.X` `0x8009F43C` |
| The code has numbers where US reads elements of a local copy of a rodata table | Keep the `extern` copy, and write the numbers in those places. A local initializer would put the table in the rodata of this object, at the wrong place. | `JOB/SM.X` `0x800D1F18` |
| A `%hi` of a global loaded again in each pass of a loop, where our build keeps it in a saved register | Read the global as `*(volatile T *)&` in the loop. Tag it `REFACTOR(volatile)`. | `JOB/SM.X` `0x800D1F18` |
| In a run of stores, the constant 1 and a `%hi` in swapped temp registers | Change the order of the plain stores | `JOB/SM.X` `0x800D1F18` |
| Only the save structs differ (shorter names) | The struct members under `#ifdef VERSION_JP`. The code has no conditional. | `JOB/SM.X` `0x800BE048` |

Not solved, JP round 3: `JOB/TM.X` `0x800A5B94` (JP `0x800A3D88`). The JP
body is written. 12 differences are left, all in register choice: retail
keeps an index in `a0`, and ours puts it in `s2`. The loops that share a
counter decide the order of `s0`-`s2`. A search of about 1,000 ways to
share the counters gave 12 at best. The file is in WSL on the owner's
machine, at `~/ds-r3/jp-tmvm/open/800A5B94.c`.

Not solved, JP round 4 (JP disc). Each file is in WSL on the owner's
machine, under `~/ds-r4/`:

| US | JP | Left | First difference | File |
|---|---|---|---|---|
| `JOB/SM.X` `0x800C1D68` | `0x800BF694` | 1 | Retail tests `D_8010D29C` again at the branch target. Our build threads the jump past that test. | `jp-sm/open/800C1D68.c` |
| `JOB/SM.X` `0x800CD6C4` | `0x800CAE80` | 3 | A sum goes to `a1` and is stored late. Retail has it in `v0` and stores it at once. JP has a different screen here. | `jp-sm/open/800CD6C4.c` |
| `JOB/VM.X` `0x8009E290` | `0x8009C718` | 3 | Retail computes `arg1*4` before it loads the address of `gCardPanels` (`0x800AB290`). When it lands, name JP `0x800A8734` as `gCardRemovedText`. | `jp-dmtmvm/open/8009E290.c` |
| `JOB/TM.X` `0x800A35E8` | `0x800A190C` | 12 | Retail keeps `player<<2` and adds `player` in each row. Ours keeps `player*5`. | `jp-dmtmvm/open/800A35E8.c` |
| `JOB/VM.X` `0x800A5FB4` | `0x800A4584` | 11 hunks | The two blockers above together | `jp-dmtmvm/open/800A5FB4.c` |

JP round 5 (2026-12-20, JP disc) ported 7 of the 8 round-5 US matches.
`JOB/VS.X` US `0x800BF9E8` and `0x800C4680` needed no change. The JP port
of `JOB/SM.X` US `0x800C9A44` has a rodata split,
`[0xC8C, .rodata, 800C9A44]`, and `JOB/CM.X` US `0x8009F43C` has
`[0x58, .rodata, 8009F43C]`. No JP port needed a weight block.

Not solved, JP round 5:

| US | JP | Left | First difference | File |
|---|---|---|---|---|
| `JOB/SM.X` `0x800BCF50` | `0x800BAE08` | 2 | At JP `0x800BB824`, retail loads `arg2` from the stack before it sets the `kx` start. Ours has them the other way. JP has an older screen, so the file holds a whole JP body. Its `w` local is a register-order form: tag it when it lands. | `~/ds-r5/jp/open/800BCF50.c` |
| `JOB/SM.X` `0x800C1D68` | `0x800BF694` | 1 | A `volatile` read of `D_8010D29C` at the first test stops the jump threading. The load is then `lhu`, and retail has `lh`. | `~/ds-r4/jp-sm/open/800C1D68.c` |

The other four open ports of JP round 4 had no try in round 5.

JP round 7 (2026-12-20, JP disc) ported exe US `0x800187F4` (JP
`0x80017990`) and `JOB/SM.X` US `0x800C1D68` (`WeaponShop_Buy`, JP
`0x800BF694`), which was open since JP round 4. The JP loader lacks the
statement that updates `gSndActive` (`0x800884DC`). The rules below are from
the GNU GCC 2.7.2 source, which is near the Cygnus compiler and not the
same.

- `jump.c`, `thread_jumps`: threading stops at a code label between the
  target and the second branch, at a volatile memory read, and at a user
  variable. So a block local for the first test keeps the second test.
- `sched.c`, `rank_for_schedule`: priority first, then the dependence
  class, then the original insn order. That last tie decides the open
  ports `0x8009E290` and `0x800BCF50`.
- `calls.c`, `expand_call`: only an argument that contains a call is
  computed early. An assignment in an argument does not change the order.
- The `loop.c` threshold rule of round 7 holds in 2.7.2 too.

| JP shows | Write | Where (US) |
|---|---|---|
| A global tested again at an if/else join, where our build threads the jump past the test | A block local for the first test: `s16 on = global;` | `JOB/SM.X` `0x800C1D68` |
| A missing statement that updates `gSndActive` | `#ifndef VERSION_JP` around it | Exe `0x800187F4` |
| A row address, then the column offset added first, where `fold` joins the two | One row local for each use, set inside an integer sum | `JOB/SM.X` `0x800B4E2C` (draft) |

Open JP ports after round 7. All of them are matched since round 15, so
[`drafts/`](../drafts/README.md) has no draft now.

| US | JP | Left | First difference |
|---|---|---|---|
| `JOB/SM.X` `0x800B4E2C` | `0x800B2E78` | 2 | Retail stores the zero fifth argument before it loads `D_8010D230[8]`. Ours loads first. JP has another layout in two blocks. |
| `JOB/VM.X` `0x8009E290` | `0x8009C718` | 2 | The scheduler tie above |
| `JOB/SM.X` `0x800BCF50` | `0x800BAE08` | 2 | The scheduler tie above |
| `JOB/SM.X` `0x800CD6C4` | `0x800CAE80` | 3 | Not changed |
| `JOB/TM.X` `0x800A5B94` | `0x800A3D88` | 12 | No try in round 7 |
| `JOB/TM.X` `0x800A35E8` | `0x800A190C` | 157 rows | Retail keeps `player` in `s4`, and ours in `s5`. 137 of 145 changed rows differ only in a register or an offset. The older count of 12 was of structure only. |
| `JOB/VM.X` `0x800A5FB4` | `0x800A4584` | 171 rows | The same: 158 of 164 changed rows are register-only |

JP round 8 (2026-12-20, JP disc) ported `TownMap_Run` (US `0x800A0040`, JP
`0x8009EE30`), `WeaponStorage_Run` (US `0x800A32D4`, JP `0x800A1CC8`) and
`JOB/VM.X` US `0x8009E290` (JP `0x8009C718`), which was open since JP
round 4. JP `0x800A8734` of `JOB/VM.X` now has the name of its US twin,
`gCardRemovedText`. The JP weapon scene has no confirm dialog and no jump
table, so its segment has no `.rodata` split.

- `cse.c`, `cse_end_of_basic_block` and `cse_basic_block` (GCC 2.7.2): a
  block that several jumps reach starts with an empty table. A copy of
  the block for each test, each a fall-through of its own test, keeps the
  values that cse knows from the `switch`. jump2 then joins the copies.
- `expr.c`, `expand_expr`: for a global, the base goes into a register
  before the variable offset, in each pointer and integer form. A comma
  expression that sets the offset first changes the order.
- `loop.c`, `simplify_giv_expr`: a giv can not start from a register that
  loop optimization made. This keeps the JP `Records_Run` 1 off.

| JP shows | Write | Where (US) |
|---|---|---|
| After a call, the index shift before the base address, where ours loads the base first | `(o = arg1 * 4, p = BASE, p[arg1].f ...)` | `JOB/VM.X` `0x8009E290` |
| A refusal that stores through the address register of the `switch`, where ours makes a new address | One copy of the refusal for each failed test, each with its own `break` | `JOB/SM.X` `0x800A32D4` |
| A `switch` with no jump table, and an object with no `.rodata` | No `.rodata` split for the JP segment | `JOB/SM.X` `0x800A32D4` |
| A screen with a date that `Rest_Run` also draws | The JP date block of `Rest_Run` | `JOB/SM.X` `0x800A0040` |

Open JP ports after round 8. This table replaces the one above.

| US | JP | Left | First difference |
|---|---|---|---|
| `JOB/SM.X` `0x800A6804` | `0x800A4CF4` | 1 | Retail starts the giv of the grid loop at `gSave` and adds `0xD64` in each outer pass. Ours starts it at `gSave + 0xD64`. About 30 forms did not close it. |
| `JOB/SM.X` `0x800B4E2C` | `0x800B2E78` | 2 | Not changed. `sched.c` `true_dependence` lets the load move before the zero store. |
| `JOB/SM.X` `0x800BCF50` | `0x800BAE08` | 2 | The order can be fixed, but then a shift stays in the loop (5) |
| `JOB/SM.X` `0x800CD6C4` | `0x800CAE80` | 3 | No try in round 8 |
| `JOB/TM.X` `0x800A5B94` | `0x800A3D88` | 12 | No try in round 8 |
| `JOB/TM.X` `0x800A35E8` | `0x800A190C` | 157 rows | One saved-register swap |
| `JOB/VM.X` `0x800A5FB4` | `0x800A4584` | 171 rows | The same |

JP round 9 (2026-12-20, JP disc) ported five functions of `JOB/SM.X` in
three lane-runs. Three were open: `Records_Run` (US `0x800A6804`, JP
`0x800A4CF4`), `Tournament_DrawPanel` (US `0x800B4E2C`, JP `0x800B2E78`)
and `NameEntry_Update` (US `0x800BCF50`, JP `0x800BAE08`). Two are the
new US matches of round 9: `ReflectorStorage_Run` (US `0x800A4D80`, JP
`0x800A34F0`) and `TownMap_Enter` (US `0x800A15A4`, JP `0x800A0090`).
The notes are in `drafts/notes/r9-jp.md`.

- `loop.c`, `move_movables` (GCC 2.7.2): the threshold falls by 3 for
  each moved insn. A set that is added to an inner loop can keep a later
  sum in that loop.
- `loop.c`, `strength_reduce`: the start of a reduced giv is emitted
  after the moved insns. A counter that is written as a giv of the loop
  index gets its start after the hoisted values.
- `loop.c`: a user variable that is set in more than one place is never
  a giv. An add into such a variable stays out of the giv start.
- `sched.c`, `init_alias_analysis` and `memrefs_conflict_p`: a base
  pseudo that is set once from a symbol is a known constant. A load
  through it does not conflict with a store of a stack argument.
- `sched.c`: sched1 schedules backwards and fills a load delay with a
  ready insn. sched2 keeps the order of a store and a load that sched1
  made.

| JP shows | Write | Where (US) |
|---|---|---|
| A counter start after a hoisted sum, where ours puts it before | The counter as a giv in the argument: `arg1 + (kx = i * 14 + 0x54)` | `JOB/SM.X` `0x800BCF50` |
| A store of a zero argument before a load, where ours loads first | The table address in a local, set before the index chain: `tb = TABLE;`, then `row = tb + INDEX` | `JOB/SM.X` `0x800B4E2C` |
| An outer giv that starts at a symbol, and a constant added in each pass, where ours starts the giv at symbol plus constant | A pointer local set in the inner loop test, and the sum in a variable that has other sets: `(v = (s32)((p = (u8 *)&gSave) + j * 5) + 0xD64) + n` | `JOB/SM.X` `0x800A6804` |
| A case with no loop, where the US case has one | A JP arm for the case. The US weight forms of that case are then not in the JP body. | `JOB/SM.X` `0x800A15A4` |
| Rows of 5 in a label table that has rows of 9 on US | The table type in a `VERSION_JP` conditional | `JOB/SM.X` `0x800A4D80` |

The JP twin of `ReflectorStorage_Run` does not need the weight block
around the name loop: JP gives 0 with it and without it. It does need
the empty block after the call (3 without it). The JP twin of
`TownMap_Enter` needs the weight blocks of cases 1 and 7 (10 without
them).

Open JP ports after round 9. This table replaces the one above.

| US | JP | Left | First difference |
|---|---|---|---|
| `JOB/SM.X` `0x800CD6C4` | `0x800CAE80` | 3 | No try in round 9 |
| `JOB/TM.X` `0x800A5B94` | `0x800A3D88` | 12 | No try in round 9 |
| `JOB/TM.X` `0x800A35E8` | `0x800A190C` | 157 rows | One saved-register swap |
| `JOB/VM.X` `0x800A5FB4` | `0x800A4584` | 171 rows | The same |

JP round 10 (2026-12-21) ported three of the four round-10 matches:
`MuscleTraining_Run` (JP `0x800D448C`), `SpecialTraining_Run` (JP
`0x800D876C`) and VS `0x800BA3B4` (JP `0x800B84B0`). The JP code of the
first and the third differs so much that each file has a full JP body in
a `VERSION_JP` conditional. `SpecialTraining_Run` uses macros for the
masks and one constant. No port needed a weight form. The open ports are
the four rows above and this one
([`drafts/notes/r10-jp.md`](../drafts/notes/r10-jp.md)):

| US | JP | Left | First difference |
|---|---|---|---|
| `JOB/VS.X` `0x800C276C` | `0x800C0BA8` | 289 rows | The frame is `0x118` in retail and `0x110` in ours. Retail keeps two row pointers of the strip loop on the stack. |

JP round 11 (2026-12-21) ported both round-11 matches: VS `0x8009E698`
(JP `0x8009CAA0`) and VS `0x800B82C0` (JP `0x800B671C`). The C of each
is the same for US and JP.

JP round 12 (2026-12-21) ported two of the four round-12 matches, both
in `JOB/SM.X`: `0x800D9EA4` (JP `0x800D6F38`) and `Wager_Run` (JP
`0x800A945C`). `Wager_Run` has small `VERSION_JP` conditionals: no
`gPadPaused` test, other offsets in the save block, names of 6 glyphs
and no panel calls in two states. Two are open:

- `Training_Run` (JP `0x800B6C74`) is 4 rows off: one order of three
  loads before a `Dlg_DrawText` call. About 120 forms did not move it.
  Round 14 ported it.
- `Save_Run` (JP `0x800A68EC`) is an older screen. The US C has 1,009
  differences at the JP address, so it needs a JP body of its own. It
  has no draft.

JP round 14 (2026-12-21) ported 48 functions in two passes, all with the
Cygnus compiler. `make VERSION=jp` prints `OK` for all eight JP images.
[`drafts/notes/r14-round.md`](../drafts/notes/r14-round.md) has the
table of the JP addresses.

- The first pass ported the nine matches of the first US pass and the
  five matches of round 13.
- The second pass ported the 29 matches of the second US pass. It also
  closed five rows of the tables above: TM `0x800A5B94`, TM `0x800A35E8`,
  VM `0x800A5FB4`, SM `0x800CD6C4` and `Training_Run`.

JP round 15 (2026-12-22). Status: **measured**. No JP port is open. One
Opus lane for each of the last two functions, and both matched. A full
`make` and `make VERSION=jp` print `OK` for all eight images.

| US | JP | Start | What closed it |
|---|---|---|---|
| `JOB/VS.X` `Battle_DrawArena` `0x800C276C` | `0x800C0BA8` | 33 | The macro `ARENA_ROW(n)`: on JP a statement expression puts the row address in a local before the column is added. Note `drafts/notes/r15-jp-vs.md`. |
| `JOB/SM.X` `Save_Run` `0x800A82FC` | `0x800A68EC` | no draft | JP has the same 30 states as US, so one body with `SV_*` macros and small `VERSION_JP` blocks is sufficient. The first JP body gave 118. Note `drafts/notes/r15-jp-save.md`. |

What JP round 15 showed:

- The place in the round-14 note on `0x800C276C` was correct, and its
  order was wrong. `loop.c` makes the reduced values in the opposite
  order to the source. The retail slots are row j + 1, row j, `j * 88`,
  so the source uses row j first.
- A count that stays high across all loops of one function can be one
  shared variable. In `Save_Run`, `rows` shared with `n` swapped `s3`
  and `s4` in each draw loop (113 to 16 with a variable of its own).
- Read the structure before you write a new body. The note said that
  `Save_Run` needs a JP body of its own. It does not.
- `jpport.py seg` refuses after `rodata` has added the name of the
  file. The round-9 trap below gives the other order, which fails too.
  Add the `c` line by hand.

Open JP ports after round 14 (closed by round 15):

What JP round 14 showed:

- In TM `0x800A35E8` and VM `0x800A5FB4`, the saved-register swap and the
  hoisted `player * 5` were one problem. `loop.c` lowers its threshold by
  3 for each set that it moves. One more movable set in the row loop
  (`s32 font = 3;`) keeps the add in the loop, and `player` then has the
  references to get `s4`. US gives 76 with the form, so it is JP only
  (`r14-jp-cd.md`).
- In TM `0x800A5B94`, `i` needed a priority between 2.36 and 2.54.
  `floor_log2` steps up at 32 references, and a weight block takes `i`
  from 29 to 33.
- A wrong register at one place can come from a variable that is missing
  at another place. Search the retail code for the other uses of that
  register (`Training_Run`, `r14-jp-sm2.md`).
- When retail computes a value first but adds it second, give the value a
  local of its own (SM `0x800CD6C4`).
- Try a form that is 0 on both discs before a conditional. Four ports
  closed that way.
- The exe name `func_800B9644` (`Battle_RunFrame` now) of the round-12 trap below is still in
  `config/symbol_addrs.jp.txt`, and its address is inside the JP
  `Training_Run`. The port landed with it, and the build prints `OK`.
  `try.py` still needs a wrapper for that function
  (`drafts/notes/r14-jp-sm2.md`). What the name must point at is not
  found.
- For parallel JP lanes: an edit of `config/symbol_addrs.jp.txt` makes
  the next `make` split the exe again, which deletes `asm/jp/`. Give the
  exe map to one lane ([`HANDOFF.md`](HANDOFF.md), "Traps").

Trap of JP round 12: the exe name `func_800B9644 = 0x800B7810` in
`config/symbol_addrs.jp.txt` is an address inside the JP `Training_Run`.
The name is `Battle_RunFrame` now.
`try.py` then compares only the first 743 instructions of that function.
Find what the name must point at before `Training_Run` lands on JP
([`drafts/notes/r12-jp.md`](../drafts/notes/r12-jp.md)).

Trap of JP round 9: `tools/match/jpport.py rodata` refuses after `seg`
has added the name of the file. Run `rodata` first, or add the rodata
lines by hand.

Traps of JP round 7: a `volatile` `s16` read gives `lhu`, also inside a
statement expression. `tools/match/jpport.py syms` gave a wrong JP address
for `gTournamentClassPlaces` while the body did not match: check each address that it
proposes against the retail code.

No JP twin: exe `0x8001D454`. The JP text and rodata have no space for it
between the twins of `0x8001C954` and `0x8001D990`. Exe `0x8001D180` is
US-only for the same reason.

Names corrected in JP round 4: `D_800EB690_jp` is the twin of US
`gBattleOptions` (`JOB/VS.X`). `D_800F7A38_jp`, `D_800F8468_jp` and
`D_800F48E0_jp` are the twins of US `D_801067A8`, `D_80107DA4` and
`D_8010095C` (`JOB/SM.X`). The relocations of the ported twins prove each
one.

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

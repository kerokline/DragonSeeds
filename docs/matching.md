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
- **Division lessons do not carry over.** BoF3 uses `--expand-div`. This
  game does not.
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

**Frost's BoF3 lessons that worked here:** index the global directly, not
through a pointer local; give each loop its own counter; and the method
(find the pass in the `.lreg` dump, then change what it reads). The
`$at` global spelling does not carry over: our `cc1` never writes it for a
symbol.

**Open blockers.** Each one stopped more than one function.

- A `%hi` that is not tied to its load register: retail `lui v1; lw v1,
  %lo(v1)`, and ours `lui v0; lw v1, 0(v0)`. US `JOB/DM.X` `0x800A8B50`,
  `0x800A8ECC`.
- `x |= A; x &= ~B;` on one global: retail keeps both stores, and ours
  merges them. US `JOB/VS.X` `0x800BE954`, `0x800B9644`.
- Loop-invariant hoisting that retail does not do. US `JOB/TM.X`
  `0x800A58EC`, `JOB/VS.X` `0x800AE018`.
- A loop that retail does not reverse, with the bound kept in a register.
  US `JOB/SM.X` `0x800BFCF8`.

## Porting to JP

A US match is ported to JP with the same C file. Status: **measured**, JP
round 1 (2026-12-18), 167 functions.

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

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

## Traps

| Symptom | Cause | Fix |
|---|---|---|
| The text moves by a few bytes after a config change | splat aligns each section end to 16 bytes by default | Keep `ld_align_section_vram_end: False` in the config |
| A function matches in a side-by-side diff but `make` fails | The diff masks relocations | Trust only `make`. Check the symbols that the relocations name. |
| `cc1` fails with `Value too large for defined data type` | The 32-bit `cc1` opened a file on `/mnt/c` | Use a pipe into `cc1`, as the `Makefile` does |

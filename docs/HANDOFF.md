# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Identify the code in `JOB/*.X`.** Disassemble the start of each file
   and look for MIPS prologues (`addiu sp, sp, -N`) and for pointers into a
   load range. Record in [`discs.md`](discs.md) which files are code and
   where they load. Search the boot exe for the file names to find the
   loader.
2. **Identify the compiler.** Compare prologue and epilogue shapes, delay
   slot filling and `gp` use against known PsyQ GCC builds (the
   `decomp.me` presets for PS1 are a good start). `gp=0` in both exe
   headers suggests that the game does not use `$gp`-relative data.
3. **Set up the split.** Choose the build system (CMake or Make, with
   `splat`, `maspsx` and a pinned GCC). Then make a `config/slus_007.34.yaml`
   that rebuilds `SLUS_007.34` to its SHA-1 from asm. That is the first
   CI check that needs a disc. CI without a disc checks only tools and
   docs.
4. **Confirm the twin.** With both exes split, pair the functions in order
   and replace the `jr ra` estimate in `discs.md` with a real count.

## Traps

- The dumps are `.chd` in the owner's `discImages/`. `tools/disc.py` reads
  `.cue`/`.bin`. Convert with `chdman extractcd`, or unzip the Redump
  `.zip`, into `discImages/` or a scratch folder. Never put the result in
  a tracked path.

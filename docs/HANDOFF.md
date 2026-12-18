# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Set up the split and match one function.** Choose the build system
   (CMake or Make, with `splat`, `maspsx` and GCC 2.8.1 from
   decompals/old-gcc, flags in [`toolchain.md`](toolchain.md)). Pin every
   tool first (toolchain.md, "Pinning"): one setup script fetches them at
   fixed versions and checks their SHA-256. splat writes into the ignored
   `asm/` and `assets/`, never a tracked path. Match one
   small function byte for byte first. `0x80014BAC` and `0x8001A938`
   already match with addresses masked. Then make a `config/slus_007.34.yaml`
   that rebuilds `SLUS_007.34` to its SHA-1 from asm, with the seven JOB
   overlays as their own segments at `0x8009D718`
   ([`overlays.md`](overlays.md)). The US image stores its BSS as zeros,
   so the build must too. That is the first CI check that needs a disc.
   CI without a disc checks only tools and docs.
2. **Confirm the twin.** With both exes split, pair the functions in order
   and replace the `jr ra` estimate in `discs.md` with a real count.
3. **Name the overlays.** Find out which game mode loads each `JOB/*.X`.
   Read the loader (`0x8001501C`-`0x80015348` on the US disc) and its
   callers.

## Traps

- The dumps are in the ignored `inputs/discs/`. `tools/disc.py` reads
  `.cue`/`.bin`. Convert a `.chd` with `chdman extractcd`, or unzip the
  Redump `.zip`, into `inputs/discs/` or a scratch folder. Never put the
  result in a tracked path.
- The 32-bit GCC 2.8+ builds cannot read a source file on `/mnt/c` in
  WSL (`cpp: Value too large for defined data type`). Copy the source to
  the WSL file system first.
- The US exe file is 250 KB bigger than the JP one only because of stored
  BSS zeros. Do not read the size difference as content.

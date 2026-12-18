# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Add a CI job that builds from a disc.** The overlays are split and
   `make` checks all eight US images. CI has no disc, so it checks only
   tools and docs. A disc job needs a runner that holds a disc, such as a
   self-hosted runner. The owner decides where that runner is.
2. **Find the file boundaries in the exe.** The text is one asm file now.
   splat suggests rodata splits at `0x80010174` and `0x800117A8` (jump
   tables). The library starts at `0x8001E2E0` ([`toolchain.md`](toolchain.md)).
   The game code before it is about 57 KB.
3. **Match more functions.** `0x80014BAC` matched with masked addresses in
   the sample. It uses strings in `.rodata`, so its C file needs its rodata
   in the same file. Read [`matching.md`](matching.md) first. When a BoF3
   lesson works here, record it there.
4. **Confirm the twin.** With both exes split, pair the functions in order
   and replace the `jr ra` estimate in `discs.md` with a real count.
5. **Name the overlays.** Find out which game mode loads each `JOB/*.X`.
   Read the loader (`0x8001501C`-`0x80015348` on the US disc) and its
   callers.

## Traps

- `make` runs in WSL or Linux. The pinned `cpp` reads the C and writes to
  `cc1` on a pipe, so the 32-bit `cc1` never opens a file. This is why the
  build works from a checkout on `/mnt/c`.
- splat aligns each section end to 16 bytes by default. This exe has no
  padding between sections, so the config turns that off. If the text
  moves by a few bytes after a config change, look there first.
- maspsx reads stdin and writes stdout. With a file name and no
  `--run-assembler` it waits for stdin.
- The dumps are in the ignored `inputs/discs/`. `tools/disc.py` reads
  `.cue`/`.bin`. Convert a `.chd` with `chdman extractcd`, or unzip the
  Redump `.zip`, into `inputs/discs/` or a scratch folder. Never put the
  result in a tracked path.
- The 32-bit GCC 2.8+ builds cannot open a file on `/mnt/c` in WSL
  (`cpp: Value too large for defined data type`). The `Makefile` avoids
  this with the pipe above. If you run `cc1` by hand, use a pipe too.
- The US exe file is 250 KB bigger than the JP one only because of stored
  BSS zeros. Do not read the size difference as content.

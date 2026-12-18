# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Add a CI job that builds from a disc.** The overlays are split and
   `make` checks all eight US images. CI has no disc, so it checks only
   tools and docs. A disc job needs a runner that holds a disc, such as a
   self-hosted runner. The owner decides where that runner is.
2. **Decide how JP is covered (owner).** Round 1 measured the twin
   ([`discs.md`](discs.md)). The SDK is shared, but most game and overlay
   functions changed. PLAN section 2 assumes region conditionals. The
   owner decides if that still holds. The changed counts are an upper
   bound: localization (text lengths, positions, Shift-JIS handling) also
   counts as a change. As functions match, record which differences are
   language and which are logic.
3. **Match more functions.** Read [`matching.md`](matching.md) first,
   including the round-1 lessons and open blockers. Leads, all US:
   - Near misses with 2 to 7 differences: exe `0x80014B58`, `0x8001A654`,
     `0x8001AFEC`, `0x80017064`; `JOB/O1.X` `0x8009E39C`; `JOB/DM.X`
     `0x800A8468` (one instruction).
   - Functions that need their rodata in the same file: exe `0x80014BAC`
     and `0x80014FE8` (their rodata edges are now in the config);
     `JOB/CM.X` `0x8009F43C` and `JOB/TM.X` `0x800A09C8` (one jump table
     each); `JOB/CM.X` `0x8009D7D0` and `JOB/TM.X` `0x8009D9AC` (their
     rodata splits cleanly).
   - Not tried yet: the larger functions in every image.
4. **Prove the file edges in `0x80018218`-`0x8001BF7C`** (US,
   [`exe-files.md`](exe-files.md)). Then split the library at `0x8001E2E0`
   into PsyQ objects.
5. **Fix the counts in `tools/progress.py`.** Skip symbols of size 0, and
   count the 8 false splits and the missed stub as STATUS says.
6. **Add a C header for GTE inline asm.** `JOB/VS.X` `0x800B06F4` and
   `0x800B0918` (US) need it. Only `include/gte_macros.inc` exists.
7. **Name the overlays.** Find out which game mode loads each `JOB/*.X`.
   Read the loader (`0x8001501C`-`0x80015348` on the US disc) and its
   callers.
8. **When C files get more than one function, compile with `-O3`.**
   One-function files are the same at `-O2` and `-O3`. A file with several
   functions is not ([`toolchain.md`](toolchain.md)).

## Traps

- **Never `make -j`.** The exe split deletes `asm/us/`, which also holds
  the overlay asm, so parallel splits race and the link fails.
- In a git worktree on `/mnt/c`, run git from Windows, not from WSL. The
  worktree's `.git` file holds a Windows path.
- `tools/disc.py` run by Windows Python cannot follow an `inputs/discs`
  link that WSL made. Give it the real path.
- One block of US `JOB/DM.X` (`0x800A8C74`-`0x800A91DC`) has unfilled
  `jal` and `jr ra` delay slots. It may need its own flags
  ([`toolchain.md`](toolchain.md)).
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

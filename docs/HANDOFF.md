# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Add a CI job that builds from a disc.** The overlays are split and
   `make` checks all eight US images. CI has no disc, so it checks only
   tools and docs. A disc job needs a runner that holds a disc, such as a
   self-hosted runner. The owner decides where that runner is.
2. **Port the round-2 US matches to JP.** Round 2 matched 179 US
   functions and ported none of them. Use the method in
   [`matching.md`](matching.md) ("Porting to JP"). Check first whether the
   JP twins of the US files with other settings use the same settings
   ([`toolchain.md`](toolchain.md), section 6). These are the US MDEC block
   in `JOB/DM.X` and the US LZSS file in the exe. Then each US match is done
   when its JP twin builds too, or when it has no JP twin.
3. **Match more functions.** Read [`matching.md`](matching.md) first,
   including the round-2 lessons, the open blockers and the near misses
   after round 2. Leads, all US:
   - The near-miss table in `matching.md`. DM `0x800A8468` and SM
     `0x800CC338` are 1 instruction off.
   - Functions with a jump table: use the TM `0x800A09C8` method. SM
     `0x800A15A4`, `0x800B8558`, `0x800C566C`, `0x800D6158`, `0x800B88F8`;
     CM `0x8009F43C`; VS `0x800C1184`.
   - The delay slots that ASPSX filled (`toolchain.md`, section 6). This
     needs a change to maspsx or a way to tell it about the slot.
   - Not tried yet: most functions above 250 instructions in every image.
4. **Prove the file edges in `0x80018218`-`0x8001BF7C`** (US,
   [`exe-files.md`](exe-files.md)). Then split the library at `0x8001E2E0`
   into PsyQ objects.
5. **Fix the counts in `tools/progress.py`.** Skip symbols of size 0, and
   count the 8 false splits and the missed stub as STATUS says.
6. **Name the overlays.** Find out which game mode loads each `JOB/*.X`.
   Read the loader (`0x8001501C`-`0x80015348` on the US disc) and its
   callers.
7. **Put the JP porting tools in `tools/`.** The scripts that find a JP
   twin, map the symbols and add the segment are in a scratch folder
   only. The pairing of US and JP functions is not in the repo either.
   Round 2 also used a script that compares the opcodes of unmatched
   functions with all built objects to find copies. It is in a scratch
   folder only.
   Three pairs that were "paired by position only" were wrong.
8. **Find out what `D_800884DC` and `D_8005ACA8` (US) are.** The US code
   updates and tests them, and the JP code does not. They are probably
   US-only.
9. **Decompress the `DT/*.DAT` files.** 13 of them differ between the
    discs, and they can hold text. The decompressor is probably the LZSS
    file at US `0x80016AE0` ([`exe-files.md`](exe-files.md)).
10. **When C files get more than one function, compile with `-O3`.**
   One-function files are the same at `-O2` and `-O3`. A file with several
   functions is not ([`toolchain.md`](toolchain.md)).

## Traps

- **Never `make -k`, and run `make` with a time limit in scripts.** If a
  split fails, the linker script is empty, and `link-objects-%` calls
  `make` with no target. That runs the default target again, without end.
- **A region-map name must be in one file only, once.** splat stops on a
  repeated line, even an identical one. A name of an overlay object goes
  in that overlay's file, because all overlays load at one address.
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

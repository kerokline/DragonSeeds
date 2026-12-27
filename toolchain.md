---
title: Toolchain
nav_order: 5
---

# Toolchain

*Summary of [`docs/toolchain.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/toolchain.md),
measured from 2026-12-18 to 2026-12-25 on both discs. That file has the method and the full
numbers.*

| | Finding |
|---|---|
| Compiler, North American disc | **GCC 2.8.0**. Two functions match only with 2.8.0. All other files compile the same with 2.8.0 and 2.8.1. |
| Compiler, Japanese disc | **Cygnus GCC `cygnus-2.7.2-970404`**, the SN Systems build for PS1 |
| Flags | `-O3 -G0`. A file with one function compiles the same at `-O2`. The build uses `-O3` for all C since 2026-12-25. |
| Assembler | Sony's ASPSX, version 2.56 or later. The build emulates it with maspsx, with one patch of the project (see below). |
| Division | No divide-by-zero checks, except in one file (see below) |
| SDK libraries | PsyQ **4.3** on the North American disc, **4.2** on the Japanese disc |

## How it was found

- **SDK:** the game's library code was matched against signatures of every
  PsyQ release. Some library functions changed between releases, and those
  give the version. The two discs were linked against different releases.
- **Compiler family:** GCC 2.6 and 2.7 address global variables through
  the assembler's scratch register (`$at`). GCC 2.8 and later write the two
  halves of the address themselves. The game's overlays never use `$at`
  for a global access (0 of more than 11,000), while *Breath of Fire III*,
  built with GCC 2.7.2, does so 29% of the time.
- **Version:** 68 game functions were decompiled automatically and rebuilt
  with GCC 2.7.2, 2.8.0, 2.8.1, 2.91.66 and 2.95.2. GCC 2.8.x came
  closest to the retail code, and two functions matched it exactly apart
  from addresses.

- **2.8.0, not 2.8.1:** the first sample did not tell the two versions
  apart, and the build used 2.8.1 until round 14. Two functions copy a
  record through a temporary register. GCC 2.8.1 always selects the same
  register for it, and GCC 2.8.0 selects the registers of the retail code.
- **The Japanese compiler:** the Japanese game code puts the stack restore
  before `jr ra`, and GCC 2.8.1 never does. Cygnus GCC 2.7.2-970404 writes
  that form. With the same C files, it gives 143 of 167 Japanese functions,
  and GCC 2.8.1 gives 42. The two discs were built with different
  compilers.
- **`-O3`:** in two places, the order of the read-only data is not the
  order of the code. GCC 2.8.1 makes this only at `-O3`, where it moves
  small functions to the end of the file.
- **Confirmation:** the function at `0x8001A938` builds from C, byte for
  byte. With it in place, the whole North American exe rebuilds to its
  retail SHA-1. So the toolchain is confirmed.

## Files built with other settings

Most game code uses the settings in the table. Some files match only
with other settings, and the build gives each of these files its own
compiler or flags. The same settings match on both discs. The likely
cause is that these files were compiled once, earlier, and linked in
again without a new build. That cause is a guess.

| Code | Settings |
|---|---|
| The LZSS decompressor in the exe, seven functions | GCC 2.7.2, with ASPSX 2.34 |
| One camera function after the library in the exe | Division with divide-by-zero checks |
| The video decode block in `JOB/DM.X` | Three parts: Cygnus GCC 2.7.2, GCC 2.8.1 with `-mno-split-addresses`, and Cygnus GCC 2.7.2 with `-fpic` and a different assembler mode |
| A small number of functions on the Japanese disc | GCC 2.8.1. Their code is the same as on the North American disc. |

Some game code is floating-point code. The compiler turns it into calls
to nine soft-float helper functions of libgcc in the exe. These helpers
now have names on both discs.

## The maspsx patch

ASPSX keeps two instructions between a read of a multiply result and the
next multiply or divide. When only one instruction is between them, it
adds a `nop`. maspsx has this rule, but it left out the `nop` when the
one instruction was a `lui`. It took the `lui` for a load that becomes
two instructions.

The game has this case one time on each disc, in the largest function of
`JOB/VS.X`. The project corrects it with a patch of one line, and
`tools/setup.sh` applies the patch. With the patch, no other object file
of the two discs changes, and the 165 unit tests of maspsx pass.

The setup needs the host tool `patch`.

## The compiler correction

The pinned copies of GCC 2.8.0 and 2.8.1 have a small fault. For one
constant, `0x80000000`, they subtract where the retail code adds. The
result is the same number, but the machine code is different. The game
has this case one time, in `JOB/SM.X`.

The GCC source has a test that prevents this. The test does not work in
the pinned copies. The likely cause is the modern compiler that built
them. That cause is inferred.

`tools/fix_cc1.py` corrects the two files, and `tools/setup.sh` runs it.
With the correction, all 16 program files of the two discs still match.
If your setup is older, the build stops and tells you to run
`make setup` again.

## Pinned tools

The build gets each tool at a fixed version and checks its hash. The
versions are in `docs/toolchain.md` on `main`.

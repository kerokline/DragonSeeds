---
title: Toolchain
nav_order: 5
---

# Toolchain

*Summary of [`docs/toolchain.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/toolchain.md),
measured 2026-12-18 on the North American disc. That file has the method
and the full numbers.*

| | Finding |
|---|---|
| Compiler | **GCC 2.8.x**. The build uses 2.8.1. No function tells 2.8.0 and 2.8.1 apart yet. |
| Flags | `-O2 -G0` |
| Assembler | Sony's ASPSX, version 2.56 or later. The build emulates it with maspsx. |
| Division | No divide-by-zero checks |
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

- **Confirmation:** the function at `0x8001A938` builds from C, byte for
  byte. With it in place, the whole North American exe rebuilds to its
  retail SHA-1. So the toolchain is confirmed.

The build gets each tool at a fixed version and checks its hash. The
versions are in `docs/toolchain.md` on `main`.

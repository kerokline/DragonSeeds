---
title: The retail discs
nav_order: 3
---

# The retail discs

*Summary of [`docs/discs.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/discs.md),
measured 2026-12-18. That file has the method and the full numbers.*

| | North America | Japan |
|---|---|---|
| Boot executable | `SLUS_007.34` | `SLPS_015.14` |
| Dump (Redump name) | `Dragon Seeds (USA)` | `Dragon Seeds - Saishuu Shinka Keitai (Japan)` |
| `.bin` SHA-1 | `227f9922f3aa78dde0b89c7a1e47910f1879616a` | `9bc6191d8fc844188626077188ccb17560113d5b` |
| Tracks | 1 data track | 1 data track |

Check your dump against the SHA-1 above. A different hash means a
different dump or revision, and the project's numbers may not apply to it.

## How close are the two releases?

- **288 of 315 files are byte-identical.** 97 % of the bytes of the files
  that both discs have are the same.
- The files that differ are the boot executable, the seven `JOB/*.X` files,
  about half of the `DT/*.DAT` files, two XA streams and one sound bank. This is
  what a localization changes.
- In the boot executable, **about three quarters of the functions are the
  same** once addresses are masked. The US executable file is 250 KB
  larger only because it stores its zero-filled BSS region. The content
  differs by about 7.3 KB.
- The seven `JOB/*.X` files are code overlays. See
  [The JOB overlays](overlays.html).

The working assumption is that the two discs are one code base, so one
decomp can build both. The first split of both executables will confirm
or reject that.

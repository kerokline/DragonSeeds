---
title: The JOB overlays
nav_order: 3
---

# The JOB overlays

*Summary of [`docs/overlays.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/overlays.md),
measured 2026-12-18. That file has the method and the evidence.*

The game's main executable is not all of its code. Seven more files in the
disc's `JOB` folder are **code overlays**: `CM.X`, `DM.X`, `O1.X`, `SM.X`,
`TM.X`, `VM.X` and `VS.X`. The game loads one of them at a time into the
same place in memory.

| | North America | Japan |
|---|---|---|
| Overlay load address | `0x8009D718` | `0x8009BB38` |
| Smallest overlay | `O1.X`, 4,188 bytes | `O1.X`, 3,980 bytes |
| Largest overlay | `SM.X`, 461,016 bytes | `SM.X`, 396,408 bytes |

The load address is the end of the main program's zero-initialized memory
(its BSS). The PlayStation start-up code clears that region and starts the
heap there.

Four overlays begin with the name of a data file in `DT` and a table of
entry points. Three begin with a data block before their code.

Which game mode each overlay runs is not known yet.

## For the decomp

Each disc has eight code images: the main executable and the seven
overlays. Each overlay is split and matched on its own, at the shared load
address.

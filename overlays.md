---
title: The JOB overlays
nav_order: 4
---

# The JOB overlays

*Summary of [`docs/overlays.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/overlays.md),
measured 2026-12-18, and of [`docs/text.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/text.md),
measured 2026-12-20. Those files have the method and the evidence.*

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

## What each overlay does

The game text is in the overlays, as tables of 16-bit glyph codes. The
subject of the text in an overlay shows what the overlay is for. This is
measured on the North American disc.

| Overlay | Text tables | What it does |
|---|---|---|
| `DM.X` | 72 | The start of a game: memory-card check, load, name entry and the first scenes |
| `O1.X` | 21 | One story scene |
| `SM.X` | 78 | The town: all places of the single-player game |
| `CM.X` | 6 | The setup of a two-player team battle |
| `TM.X` | 8 | A trade between two memory cards |
| `VM.X` | 8 | The setup of a two-player battle with a wager |
| `VS.X` | 0 | Probably the 3D battle. It has no text |

The code that loads the overlays is not read yet, so the game mode that
loads each file is not measured.

## The town overlay

`SM.X` holds most of the game. It runs one **scene** at a time from a
table of 20 scenes. Eight scenes have a name now: the save screen, the
wager battles, the tournament, the forest, the Training Center, the
weapon shop, the junk shop and the Clone Lab.

A scene has **steps**, for example a greeting, a menu and a purchase. A
state number selects the step. The Clone Lab has four rooms, and each room
has its own steps: the reception, the breeding room, the Biobank and the
Nursery. [Breeding](breeding.html) shows what the breeding room and the
Nursery calculate.

## For the decomp

Each disc has eight code images: the main executable and the seven
overlays. Each overlay is split and matched on its own, at the shared load
address.

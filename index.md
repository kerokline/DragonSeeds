---
title: Home
nav_order: 1
---

# Dragon Seeds decomp

A decompilation and preservation project for Jaleco's 1998 PlayStation game
*Dragon Seeds* (*Dragon Seeds: Saishū Shinka Keitai* in Japan).

The project makes two things:

1. **A matching decompilation**: readable C that compiles back to the
   retail machine code, byte for byte. It is the record of the game as it
   shipped.
2. **A native build**: the same C, built for modern PCs with its own
   executable and launcher. *Dragon Seeds* never had a PC release.

**No game data is hosted here.** To build anything, you need your own disc.

## Where things are

| | |
|---|---|
| Source code and working notes | [github.com/kerokline/DragonSeeds](https://github.com/kerokline/DragonSeeds) |
| Current status | [Status](status.html), from [`docs/STATUS.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/STATUS.md) |
| The plan | [`docs/PLAN.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/PLAN.md) |
| This wiki's source | the [`wiki` branch](https://github.com/kerokline/DragonSeeds/tree/wiki) |

## Pages

- [Status](status.html): how much of the game is matched, and where
  each phase of the project is.
- [The retail discs](discs.html): the North American and Japanese
  releases, and how closely they match.
- [The JOB overlays](overlays.html): the seven code overlays, where
  they load, and what each one does.
- [Toolchain](toolchain.html): the compiler and SDK that built the game.
- [The native build](native.html): the PC program, its launcher and its
  rules, and how far that work is.
- [Breeding](breeding.html): the arithmetic that makes a new dragon from
  a species, a phrase and a name.
- [Battle](battle.html): the turns, the commands, the damage rules and
  the type rule.
- [Training Center](training.html): the fee, the two minigames and the
  virtual battle.
- [Tournament and wager battles](tournament.html): the divisions, the
  prizes and the opponents.
- [The forest and the Biobank](forest.html): where wild dragons come
  from, and the storage of dragons.
- [The town](town.html): the map, the home, the shops and the save file.
- [Two-player modes](two-player.html): the team battle, the trade and
  the wager battle.
- [How the two versions differ](versions.html): what is different in play
  between the North American game and the Japanese game.
- [Community research](community.html): the GameFAQs guide and breeding
  research by players.
- [Editing this wiki](editing.html)

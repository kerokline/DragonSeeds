---
title: The native build
nav_order: 15
---

# The native build

The native build is the second product of the project: the matching C,
built as a 64-bit program for a modern PC. *Dragon Seeds* never had a PC
release. This page summarizes these files on the `main` branch, which have
the measurements:
[`native-plan.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/native-plan.md),
[`native-data.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/native-data.md),
[`launcher.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/launcher.md),
[`regions.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/regions.md) and
[`widescreen.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/widescreen.md).

**One program plays the North American game and the Japanese game, from its
own launcher.** Each place of the town and each two-player mode has a test
run that agrees with an emulator. There is no download yet. To try it, you
build it from the source, with your own disc.

## How it works

- **One source.** The native program is built from the same C files as
  the PlayStation build. The PlayStation build must still give the retail
  bytes after each change.
- **A platform layer.** On the PlayStation, the game calls Sony's PsyQ
  library for the picture, the sound, the disc and the controller. The
  native program has our own code in place of that library.
- **No game data in the program.** The C defines each data object with
  its name and its type, and with no value. The program reads the values
  from your disc. It writes them, and a copy of the game files, to a folder
  on your computer.
- **Complete, or it stops.** A function of the platform layer does its
  full work, or it stops the program and prints its name. It never gives
  an empty result.

## The launcher

The program opens a title page with Play, Configure and Exit.

1. Select the `.cue` file of your disc. The program checks the disc, and
   makes the game data one time.
2. Select Play. The game does not need the disc file after this.

Configure has these pages:

| Page | What it has |
|---|---|
| Display | The language, the filter, the shape of the picture, whole multiples and the full screen |
| Controls | The keys, and the buttons of the controller |
| Rules | The original rules or the recommended rules |
| Extras | Nothing yet |
| Data | The list of your discs, and the folder of the saves and the settings |

The **language** selects the full North American game or the full Japanese
game. The list shows only the games whose disc you added. Each game shows
only its own saves. [How the two versions differ](versions.html) shows what
else changes with the language.

Each save is one file in the folder `saves`. An option of the program can
use a memory card file in place of the folder.

## The recommended rules

The launcher uses the recommended rules if you do not change them. With
the original rules, each game plays as on its disc.

| Rule | Game | What it does |
|---|---|---|
| Caught dragon | Japanese | Gives a caught dragon the correct division and rank. The Biobank does not remake a wild dragon |
| Skip the logo | Japanese | START or Circle ends the logo movie |
| Skip the demo | Japanese | Each button ends the demo battle |
| Skip the ending | Japanese | Circle goes to the last picture, and START ends the scene |
| Title defense lines | Japanese | A lost title defense shows one of three lines, not always the same line |
| Trade music | North American | The music continues after a controller-disconnect pause in a trade |
| Dragon names | North American | The 432 dragons with only `WDC` and a number for a name get real names. The other 32 names are not all in capitals |
| Random dragons | The two games | The forest and the team battle have random dragons when no memory card has a save of another game |

The first five rules bring a behavior of the North American game to the
Japanese game. The original game reads the saves of *other games* to
select wild dragons ([The forest](forest.html)). Most players of the
native build have no such saves, so the last rule selects two usual
dragons and one special dragon at random.

## The wide picture and the filters

The shape of the picture is 4:3, 16:10, 16:9 or 21:9. The default is 4:3.

- **The battles** show more of the arena at the two sides. The center of
  the picture is the same as with 4:3.
- **The town** keeps its background in the center, with black sides. The
  persons, the menus and the texts go to the edges. In the North American
  game, the rows of the dialogue are longer.
- **The title, the movies and some menus** keep the 4:3 picture.

A filter changes how the window makes the picture larger. **Sharp** keeps
the edges of each pixel. **Smooth** makes them soft. **CRT** looks like an
old television, and it has its own options. The CRT filter needs Vulkan.

## Where the work is

Measured from 2026-12-23 to 2026-12-26, on the North American disc
(`SLUS_007.34`) and the Japanese disc (`SLPS_015.14`).

| Step | State |
|---|---|
| The game data in C | Done, for all eight program files of each disc. |
| One program for the two discs | Done. |
| The platform layer: picture, files, input, 3D, memory card, sound, movies | Done for all that the test runs use. Four file functions of the PlayStation BIOS are not ready, and they stop the program. |
| The compare with an emulator | 80 test runs agree, except for differences with a known cause. More runs are planned. |
| The launcher | Works. It has no page for the saves yet. |
| The Windows build | A tool makes and checks a `.zip` file for players. No build is published. |

### What has a test run

- The title, the demo battle, and a new game up to the town.
- All places of the town: the home, the shops, the Clone Lab, the
  Training Center, the forest, the wager place and the tournament, with
  the WDC and the ending.
- The team battle, the trade and the wager battle.
- The memory card: a new save, a full card, and a card that goes out
  during a save.

### What is not tested

- A long play with the wide picture or the filters. Only test runs and
  pictures of single scenes were checked.
- A memory card that goes out during a trade or a two-player battle.
- A Windows computer without the tools of the project, and Windows 10.
- The launcher in a window on Linux.

## Decisions

The owner decided these from 2026-12-23 to 2026-12-26.

- **Compiler:** clang, for 64-bit Windows first. GCC and clang on Linux
  check the same source.
- **Picture:** a software model of the PlayStation GPU, with its full
  video memory. SDL3 gives the window, the input and the audio device. A
  renderer for the graphics card can come later.
- **Sound:** a full model of the PlayStation sound chip.
- **Movies:** the platform layer decodes them. The movie library of the
  retail game is not part of the native program.
- **Launcher:** it is a part of the same program, with our own buttons and
  letters.
- **Rules:** the player selects the original or the recommended rules.

## The check against the retail game

Each step has a check, so that the native program stays tied to the
retail game.

- The PlayStation build gives the retail SHA-1 of each program file.
- The data files change back to the bytes of the disc.
- The retail game in an emulator and the native program get the same
  inputs. A tool compares the objects of the game one by one, in up to
  2,101 objects for each run.
- A second tool compares the picture and the sound. In the first 54 runs,
  it compared 25,684 pictures, and no picture was outside the limits. One
  run had a sound that was different, for 1.5 seconds.
- The emulator is PCSX-Redux. It is not a PlayStation, and it has small
  differences of its own.
- The test runs use the original rules and the 4:3 picture.

A difference from the retail game is permitted only with an entry in
[`docs/DIVERGENCE.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/DIVERGENCE.md).

## Try it

You need your own disc ([The retail discs](discs.html)).
[`docs/windows-build.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/windows-build.md)
gives the three commands for Windows. For Linux, the commands are at the
start of
[`native/CMakeLists.txt`](https://github.com/kerokline/DragonSeeds/blob/main/native/CMakeLists.txt).

---
title: The native build
nav_order: 14
---

# The native build

The native build is the second product of the project: the matching C,
built as a 64-bit program for a modern PC. *Dragon Seeds* never had a PC
release. This page summarizes
[`docs/native-plan.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/native-plan.md)
and
[`docs/native-data.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/native-data.md)
on the `main` branch. Those files have the measurements.

**The program runs the game in a window, with picture, sound and input.**
It is not ready for players. You build it from the source, and most of the
game is not tested in it. There is no download and no launcher.

## How it works

- **One source.** The native program is built from the same C files as
  the PlayStation build. The PlayStation build must still give the retail
  bytes after each change.
- **A platform layer.** On the PlayStation, the game calls Sony's PsyQ
  library for the picture, the sound, the disc and the controller. The
  native program has our own code in place of that library.
- **No game data in the program.** The C defines each data object with
  its name and its type, and with no value. A tool reads the values from
  your disc and writes them as JSON files on your computer. The program
  loads those files when it starts.
- **Complete, or it stops.** A function of the platform layer does its
  full work, or it stops the program and prints its name. It never gives
  an empty result.

## Where the work is

Measured on 2026-12-23 and 2026-12-24, on the North American disc
(`SLUS_007.34`) and the Japanese disc (`SLPS_015.14`).

| Step | State |
|---|---|
| The game data in C | Done. All eight program files of each disc have their data in C. |
| The link | Done. 580 C files (North American) or 572 (Japanese) link as one program, with GCC, with clang, and with clang on Windows. |
| The data load | Done. The program loads the data of the disc and writes each object back. The result agrees for all 2,082 North American objects and all 2,062 Japanese objects. |
| Pointer size and PlayStation addresses | Done. |
| The platform layer: picture, files, input, 3D, memory card, sound, movies | Done for the parts of the game that ran. Four file functions of the PlayStation BIOS are not ready, and they stop the program. |
| A compare with an emulator | Started. The menus, the demo battle, a new game and the Lab agree. |
| One program for the two discs | Not started. Each disc has its own program. |

The program plays the logo movie and the prologue, and it shows the title.
It runs the demo battle, and a new game goes to its first battle and then
to the Lab. The game can save to a memory card file and load from it.

### What is not tested

- The shops, the breeding, the training and the tournament.
- The two-player modes.
- The forest with the cards of other games.

## Decisions

The owner decided these on 2026-12-23.

- **Compiler:** clang, for 64-bit Windows first. GCC and clang on Linux
  check that the C compiles there.
- **Picture:** a software model of the PlayStation GPU, with its full
  video memory. SDL3 gives the window, the input and the audio device. A
  renderer for the graphics card can come later.
- **Movies:** the platform layer decodes them. The movie library of the
  retail game is not part of the native program.
- **Pointers:** each place that puts a pointer in 32 bits gets a correct
  fix. The program does not use a shortcut for this.

## The check against the retail game

Each step has a check, so that the native program stays tied to the
retail game.

- The PlayStation build gives the retail SHA-1 of each program file.
- The data files change back to the bytes of the disc.
- The native program writes its loaded objects back, and a tool compares
  them with the data files.
- The retail game in an emulator and the native program get the same
  inputs, and a tool compares their objects one by one. The longest run
  compares up to 2,101 objects at 250 points. Each difference that remains
  has a known cause.
- The emulator is PCSX-Redux. It is not a PlayStation, and it has small
  differences of its own.

A difference from the retail game is permitted only with an entry in
[`docs/DIVERGENCE.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/DIVERGENCE.md).

## Try it

You need your own disc, and the tools of the matching build
([Toolchain](toolchain.html)). The commands are at the start of
[`native/CMakeLists.txt`](https://github.com/kerokline/DragonSeeds/blob/main/native/CMakeLists.txt).

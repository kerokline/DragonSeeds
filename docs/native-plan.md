# The plan for the first native program

Status: **a plan**, written 2026-12-23. It is not a measurement. Each number
comes from the doc that the line names. A line that says **guess** has no
measurement.

This is step 3 of "The order of work" in [`native-data.md`](native-data.md):
one native program for each disc that runs. The US disc (`SLUS_007.34`) comes
first. The JP disc (`SLPS_015.14`) follows when the US program shows the
title.

## What "runs" means

The program is the matching C, compiled for x86-64, with a platform layer in
place of the PsyQ library (PLAN, section 4). Step 3 is done when the program
shows the title, starts a game, plays a battle and saves, with picture, input
and sound.

Step 3 does not prove that the program does what the retail game does. Step 4
proves that, with a compare against the emulator. So step 3 must leave the
program ready for that compare (milestone 5).

## The milestones

Each milestone has a check of its own. Do them in this order. The lane counts
are a **guess**.

### 1. The link

Build the US game C as one x86-64 program with CMake.

- Each PsyQ library function is complete, or it stops the program and prints
  its name (CLAUDE.md, rule 4).
- The PsyQ names get a prefix on a host. The game calls `open`, `read`, `rand`
  and `printf` as PsyQ functions, and these names must not go to the C
  library of the host.
- A generated header gives each image a prefix for its names. 56 names are in
  two or more overlays ([`native-spike.md`](native-spike.md)). The same
  method later gives each disc a prefix, for one program for the two discs.
- The GTE macros and the asm statements of six VS files get a host form
  behind seam macros. The PS1 form must keep the match.
- The four objects at fixed file addresses use `PS1_ADDR`.

**Check:** the link has no undefined symbol with GCC and with clang. The
program stops at the first library call that is not complete. `make` and
`make VERSION=jp` print `OK` for all eight images.

**Size:** 1 to 2 lanes.

### 2. The data load

Put the loader of the contract ([`native-data.md`](native-data.md), "The
contract of the loader") in the program. Start from the test program of the
O1 pilot. Use the pinned json-c. The loader fills the exe objects at start,
and the objects of an overlay at each load of that overlay. This milestone
adds the seam at the overlay loader ([`modes.md`](modes.md), "The loaders").

**Check:** the program writes each object back as JSON, and the result
agrees with the input for all 52 data files.

**Size:** 1 lane.

### 3. Pointer size and addresses

- Put the 245 PS1 address constants (50 files) behind `PS1_ADDR`.
- Add one macro for the 24-bit link of a GPU packet. It corrects 43 casts.
- Correct the other casts that cut a pointer to 32 bits (101 in total), and
  the 36 integers that the C uses as pointers.
- Check the 17 struct types that have another size on x86-64. Correct
  `GsOT_TAG` for the Windows layout.

The numbers are from [`native-spike.md`](native-spike.md), section 3.

**Check:** each changed function still matches on both discs. The host build
has no warning about a cast between a pointer and an integer.

**Size:** 2 to 3 lanes. Each change is matching work.

### 4. The platform layer

Write the library functions in the order that the boot reaches them
([`modes.md`](modes.md): mode 0, mode 1, then mode 2 with the title in
`JOB/DM.X`). [`sdk.md`](sdk.md) has the list: 171 functions without the float
helpers.

| Part | Libraries | Check |
|---|---|---|
| Base | LIBC2, LIBAPI, LIBETC: strings, `rand`, `VSync`, callbacks | `rand` gives the sequence of the PS1 library, from a run of the emulator |
| Picture, 2D | LIBGPU (23 functions), the 2D functions of LIBGS, a GPU model with the full VRAM | The VRAM of one fixed frame of the title agrees with the VRAM of the emulator |
| Files | LIBCD, LIBDS: file reads from the disc of the player | The SHA-1 of each file that the program reads |
| Input | LIBPAD | A recorded input gives the same menu states |
| 3D | LIBGTE (17 functions), the GTE operations, the model functions of LIBGS | Vectors from PCSX-Redux for each GTE operation. The VRAM of one battle frame |
| Memory card | LIBMCRD, and the BIOS file functions of LIBAPI | A save file that the emulator loads, and the reverse |
| Sound | LIBSND (28 functions): a sequence player and an SPU model | Not designed yet |
| Streams | The XA streams, and the movies of `JOB/DM.X` (MDEC) | Not designed yet |

The files for a compare (VRAM, vectors, saves) come from the disc of the
player or from a run of the game. They stay in `build/` (CLAUDE.md, rule 1).

**Size:** the largest part of step 3. No estimate before milestone 1 shows
the first results.

### 5. Ready for the compare

Step 4 gives the same inputs to the retail game in the emulator and to the
native program. So the program needs these properties from the start of
milestone 4:

- One frame is one fixed step. The time of the host does not change a result.
- A mode with no window.
- Input from a file.
- The `rand` of the PS1 library.

### 6. JP

Do milestones 1 to 4 again for the JP set. The platform layer is the same.
The JP C has its own BSS files and its own text.

## Decisions for the owner

**Not decided.** Each line has the recommendation, the cost, and the effect
on the check against the retail game.

| Point | Recommendation | Cost and effect |
|---|---|---|
| Host compiler | clang for Windows x64 first. GCC and clang on Linux as compile checks. | MSVC is not tested. It rejects a statement expression in one JP file ([`native-spike.md`](native-spike.md)). No effect on the check. |
| Renderer | A software model of the PS1 GPU with the full VRAM. SDL3 for the window, the input and the audio device. | More work than a quick hardware renderer. In return, a VRAM compare with the emulator is direct. A hardware renderer can come later, checked against this one. |
| Rule 4 and sound | Permit an audio backend with no device until the sound part. It logs each call, and a tracked list names each function that has no effect yet. | The boot calls the sound setup in mode 1, before the title. With no such backend, sound must come first. The backend bends rule 4, so the owner decides. The list keeps the gap visible. |
| Pointer casts | Do the correct fix (milestone 3). Do not keep the process below 2 GB as a shortcut. | The shortcut moves the same work to a later time, and it hides errors until step 4. |

## What this plan does not have

- The design of the sound and of the movies.
- The launcher and its cache (PLAN, phase 6).
- One program for the two discs, and the groups of objects. They are step 5
  of "The order of work".

# Plan

Status: **proposal**, 2026-12-18. The owner decides. Change this file when a
decision changes. Do not fork it into a second plan.

## 1. What this project is

*Dragon Seeds* is a 1998 PlayStation game by Jaleco. It had no PC release.
The project has two products, and they have different invariants:

| | Matching decomp | Native build |
|---|---|---|
| Nature | **Archival**: the retail program as it was | **Living**: plays on modern machines |
| Correct means | Compiles to the retail bytes | Plays as the retail game does, unless a change is recorded |
| A difference is | A defect | Allowed only with a ledger entry |

The matching C comes first, and the native build is made from it. The
native build never changes the matching C silently. A change it needs
goes behind a seam (section 4), and every change in behavior gets an entry
in [`DIVERGENCE.md`](DIVERGENCE.md).

This is the model of the community *Breath of Fire III* decomp, where one
`main` branch stays byte-matching on PS1 and also builds as portable 64-bit
C. Its layout is a reference, not a base. Nothing is vendored.

## 2. Targets

- **First target: the North American disc** (`SLUS_007.34`).
- **Second: the Japanese disc** (`SLPS_015.14`), from the same source with
  region conditionals.

[`discs.md`](discs.md) measured that about three quarters of the boot exe's
functions are the same on both discs once addresses are masked, and 288 of
314 files are byte-identical. If the first split confirms it, the two
discs are one code base and get one source tree, as with BoF3's twins. If
it does not, the JP disc gets its own config and shares only what matches.

**Decided (owner, 2026-12-18): the source layout follows the US exe.** Files,
function names and the order of the C follow `SLUS_007.34`. JP is expressed
as a region map against it: a `symbol_addrs` file for each disc, and
`VERSION_US` / `VERSION_JP` conditionals only where the code differs. We
expect that map to be small (`discs.md`). If the first JP split shows it is
not, the fallback above applies.

## 3. Phases

| Phase | Done when |
|---|---|
| **0. Disc inventory** | Both discs listed and compared. Which `JOB/*.X` files are code, and their load addresses. *(Done: `discs.md`, `overlays.md`.)* |
| **1. Toolchain** | The compiler and flags are identified (GCC version, `-O` level, assembler, `maspsx` or not), and one small function builds byte-identical. *(Done: `toolchain.md`.)* |
| **2. Split** | A `splat` config splits `SLUS_007.34` into asm and data, and it rebuilds to the retail SHA-1 from asm alone (the "shiftable" build). Then the overlays. *(Done for both exes and all 14 overlays: `STATUS.md`.)* |
| **3. Matching** | Functions are moved from asm to C one at a time, and each must still rebuild the retail bytes. Progress is measured per image and published. *(US game code: done in round 14, 2026-12-21. The SDK is asm: see "Open questions". The tagged forms in `refactor-targets.md` are the next work on this C.)* |
| **4. JP** | The JP exe builds from the same tree with region conditionals. *(The JP exe and the seven JP overlays build. Each JP game function is C since round 15, 2026-12-22: `STATUS.md`.)* |
| **5. Native build** | The same C builds as a 64-bit host program, with a platform layer for the PS1 hardware: GPU, SPU, CD and pad. The first target is Windows x64. *(One program runs the game of both discs since 2026-12-24. The compare with the emulator continues: [`native-plan.md`](native-plan.md).)* |
| **6. Launcher** | A launcher finds the player's disc, checks its hash against `discs.md`, extracts what the native build needs into a local cache (never into the repo), and starts the game. *(The native program checks the disc and makes the data since 2026-12-24: [`native-data.md`](native-data.md), "The home folder". The window is there since 2026-12-24: [`launcher.md`](launcher.md).)* |

Phases 3 and 5 overlap. Portability seams are cheapest when they are added
as each function is matched.

## 4. Seams for the native build

The matching C talks to the hardware only through the PsyQ library calls it
already makes (`LoadImage`, `DrawOTag`, `SpuSetKey`, `CdRead`, and so on). On
PS1 those link to the real library. On a host they link to our platform
layer. Pointer-size and endian assumptions are fixed in the C so that
they still match on PS1.

**Decided (owner, 2026-12-18): the seam rules.** They follow the model that
took the BoF3 decomp to a full match and a 64-bit build
([raulcorreia7/bof3-decomp](https://github.com/raulcorreia7/bof3-decomp),
`docs/portability.md`). We follow the rules and write our own code.

- Game code reads as the 1998 source did. It has no platform `#ifdef`.
  Every difference between the PS1 compiler and a modern host lives in seam
  headers, and each seam macro has a matching form and a portable form.
- One conditional is allowed in game code: `AVOID_UB`, for a retail defect
  with no fix that keeps the bytes. The `#else` keeps the retail lines, and
  the defect gets a `DIVERGENCE.md` entry.
- Game code uses fixed-width types (`s8`...`u32`). Never cast a pointer
  through `u32` or `s32`. One exception (owner, 2026-12-23): where no
  pointer form matches, an address can be in a variable of the type `sptr`,
  which has the size of a pointer on a host. Each use has a row in
  [`refactor-targets.md`](refactor-targets.md).
- A struct the game reads from the disc or from hardware has its size and
  member offsets checked at compile time on both targets.
- PS1 addresses (scratchpad, hardware registers) are reached through one
  macro that a host build maps elsewhere. Game files are never edited to
  port them.
- Every change builds both ways before it lands: the PS1 build matches
  byte for byte, and the native build compiles and passes its smoke test.

**Decided (owner, 2026-12-22): the data of the native build.** The native
program holds no game data. An install step writes the data of the
player's disc as JSON files, one for each group of objects, with text as
decoded text. The program reads them with json-c and fills its objects,
again at each load of an overlay. One native program serves the two
discs. [`native-data.md`](native-data.md) has the method and the work
that these decisions add, and the order of the work. The order keeps a
check against the retail game at each step. One program for each disc
comes first, and a compare with the emulator comes before the two
programs become one.

**Decided (owner, 2026-12-23): the first native program.** The host
compiler is clang, for Windows x64 first. The renderer is a software
model of the PS1 GPU with the full VRAM, and SDL3 gives the window, the
input and the audio device. A renderer for the graphics card can come
later, checked against the software model.
[`native-plan.md`](native-plan.md) has these decisions with their cost,
and the milestones.

## 5. Open questions

- Which ASPSX version? The compiler is GCC 2.8.0 on US (`toolchain.md`, section 7). ASPSX is 2.56 or later: 2.56 to 2.86 give the same result, so the exact version is not known.
- **Decided (owner, 2026-12-22): the SDK stays asm.** The PS1 build keeps the library functions as asm. The native build replaces them with the platform layer (section 4). We do not match them now.
- **Answered:** the game mode that loads each `JOB/*.X` overlay is in [`modes.md`](modes.md).
- **Answered:** the US and JP game code is one code base. One source tree builds both discs, and each of the 534 JP game functions has a US twin ([`regions.md`](regions.md)).
- Where should native builds be distributed, and in what form? This is a
  decision for the owner. Builds never include game data. The Windows `.zip` file is ready and
  not published ([`windows-build.md`](windows-build.md)).

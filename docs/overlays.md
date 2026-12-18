# The JOB overlays

Status: **measured** 2026-12-18 on both discs (hashes in
[`discs.md`](discs.md)). Load addresses are **inferred** from call targets
and the start-up code, and are not yet confirmed by a split that rebuilds.

## Summary

All seven `JOB/*.X` files are **code overlays**. On each disc, all seven
load at the same address, one at a time:

| | US (`SLUS_007.34`) | JP (`SLPS_015.14`) |
|---|---|---|
| Overlay base | `0x8009D718` | `0x8009BB38` |
| Is the main exe's | end of BSS (`_end`) | end of BSS (presumably, see below) |
| Name strings | `0x800100C0`-`0x80010118` | `0x80010058`-`0x800100B0` |
| Loader code (name references) | `0x8001501C`-`0x80015348` | `0x80013D00`-`0x800140FC` |

| File | US bytes | US end | JP bytes | JP end | Starts with |
|---|---|---|---|---|---|
| `CM.X` | 44,588 | `0x800A8544` | 38,556 | `0x800A51D4` | a `DT\C0.DAT` name and a 9-entry table |
| `DM.X` | 152,092 | `0x800C2934` | 144,724 | `0x800BF08C` | a Shift-JIS code table (data) |
| `O1.X` | 4,188 | `0x8009E774` | 3,980 | `0x8009CAC4` | a `DT\S2.DAT` name and an 8-entry table |
| `SM.X` | 461,016 | `0x8010DFF0` | 396,408 | `0x800FC7B0` | a Shift-JIS code table (data) |
| `TM.X` | 46,288 | `0x800A8BE8` | 42,624 | `0x800A61B8` | a `DT\V0.DAT` name and an 11-entry table |
| `VM.X` | 56,324 | `0x800AB31C` | 53,404 | `0x800A8BD4` | a `DT\V0.DAT` name and an 11-entry table |
| `VS.X` | 385,820 | `0x800FBA34` | 384,952 | `0x800F9AF0` | 16-bit value pairs (data) |

What the overlays *do* (which game mode each one is) is not measured. The
names (`CM`, `DM`, `SM`, `VS`...) suggest modes, but that is a guess.

## How it was measured

1. **Code or data.** Each file was scanned for `jr ra` (`0x03E00008`), stack
   frame prologues (`addiu sp, sp, -N`) and `jal` instructions. Every file
   has all three, and most `jal` targets fall inside the main exe's text
   range. So every file holds code, and three of them (`DM`, `SM`, `VS`)
   start with a data block before their code.
2. **Base address.** For each `jal` target outside the main exe, and each
   prologue offset in the file, the vote went to `target - offset`. In all
   14 files (7 on each disc) one base won clearly: 2 to 74 votes, against
   at most 9 for any other value. All seven files on a disc gave the same
   base.
3. **Why that base.** The US entry point (`0x8002BBD0`) is the standard
   PsyQ start-up. It zeroes memory from `0x8005AC30` up to `0x8009D718`
   (`lui v1, 0x800A; addiu v1, v1, -0x28E8`), then passes the same
   address to the heap setup. So `0x8009D718` is the main program's end
   of BSS, and the overlays are linked to load there. The JP entry
   (`0x8002A4B8`) builds its own base at `0x8002A4C0` and `0x8002A4F4` the
   same way. Its BSS bounds were not read.
4. **Pointer tables.** In `CM`, `O1`, `TM` and `VM`, the words after the
   `DT\...` name point back into the file with the base above (offsets
   such as `+0x328`). The one target that was disassembled (`CM.X +0x328`)
   is a leaf function with no stack frame. So the tables are probably
   entry points into the overlay. That is an inference from one sample.

The scripts were throwaway (scratchpad). The method is short enough to
repeat from this description, and the split in phase 2 replaces it.

## A correction to the exe size

`discs.md` first said that the US exe's extra 250 KB was "mostly data,
probably English text." That was wrong. The US exe's content ends at
`0x8005AC20`. From there to the end of the image (`0x8009D800`) every byte
is zero. That is the BSS region, written out to the file. The JP exe stops
at the end of its content (`0x80058F7C`, padded to `0x80060800`) and leaves
BSS to the start-up code.

The real difference in content is therefore about 7.3 KB
(`0x4AC20` against `0x48F7C` bytes from `0x80010000`), not 250 KB.

## What it means for the split

- The main exe and the seven overlays are eight images on each disc.
  Each overlay gets its own `splat` segment with its own `vram`, and all
  seven share one base.
- The US build must reproduce the stored BSS zeros to match the file's
  SHA-1. The JP build must not. That is a linker-script difference between
  the regions, not a code difference.

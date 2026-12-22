# The JOB overlays

Status: **measured** 2026-12-18 on both discs (hashes in
[`discs.md`](discs.md)). Load addresses were first **inferred** from call
targets and the start-up code. The US split (section "Split") confirms the
US base. The JP split confirms the JP base (section "JP split").

## Summary

All seven `JOB/*.X` files are **code overlays**. On each disc, all seven
load at the same address, one at a time:

| | US (`SLUS_007.34`) | JP (`SLPS_015.14`) |
|---|---|---|
| Overlay base | `0x8009D718` | `0x8009BB38` |
| Is the main exe's | end of BSS (`_end`) | end of BSS |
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

What the overlays *do* is measured on US: [`modes.md`](modes.md) gives the
game mode that loads each one, and who sets the mode.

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
3. **Why that base.** The US entry point (`0x8002BBD0`) is the standard PsyQ
   start-up, `__SN_ENTRY_POINT` of LIBSN ([`sdk.md`](sdk.md)). It zeroes
   memory from `0x8005AC30` up to `0x8009D718` (`lui v1, 0x800A; addiu v1, v1,
   -0x28E8`), then passes the same address to the heap setup, `InitHeap`. So
   `0x8009D718` is the main program's end of BSS, and the overlays are linked
   to load there. The JP entry (`0x8002A4B8`) zeroes memory from `0x80058F88`
   up to `0x8009BB38` (`lui v1, 0x800A; addiu v1, v1, -0x44C8`). It then
   passes the same address to the heap setup at `0x8002A4F4`. So `0x8009BB38`
   is the JP end of BSS.
4. **Pointer tables.** In `CM`, `O1`, `TM` and `VM`, the words after the
   `DT\...` name point back into the file with the base above (offsets
   such as `+0x328`). These are **switch jump tables** in `.rodata`, not
   entry points. An earlier version of this file guessed entry points.
   The split corrected it: splat names each table `jtbl_...` because the
   overlay's own code loads it and jumps through it (`jr`). One table in
   `CM` has the same target (`+0x20C4`) four times, which is a `default:`.

The scripts were throwaway (scratchpad). The method is short enough to
repeat from this description, and the split in phase 2 replaces it.

## Split

Status: **measured** 2026-12-18, US disc. `make` rebuilds all seven files
to their retail SHA-1 from asm alone.

Each overlay has a splat config at `config/job/<name>.us.yaml`, with
`vram: 0x8009D718`. An overlay has no header. Its layout is the same as
the main exe's: `.rodata`, then `.text`, then `.data`.

| File | SHA-1 | `.text` from | `.data` from | Functions |
|---|---|---|---|---|
| `CM.X` | `27c7fc6a9039a7ee4a86cb2217acd46f5d195e14` | `+0xB8` | `+0x43E8` | 16 |
| `DM.X` | `ba78168badd1ee6ebd3350a23f20980501fac5f7` | `+0x66C` | `+0xBE28` | 70 |
| `O1.X` | `db8d39e30a7a46ff7222fb5ba76d7de12f02af0c` | `+0x30` | `+0xD48` | 5 |
| `SM.X` | `fff65533dfea79904802fb5314d6d9e3b71c9fdf` | `+0x26BC` | `+0x40250` | 165 |
| `TM.X` | `b5d6eb367b51fb0d4e155b710d8c93455a2fc6f4` | `+0x294` | `+0x8AFC` | 18 |
| `VM.X` | `35d329bf9e0f33df2023932e914c7c92ec7c60b7` | `+0x28C` | `+0xAFE4` | 19 |
| `VS.X` | `852ba4366a1e58a6b63daf4d5c896aa0d4fd3b10` | `+0xF80` | `+0x27034` | 106 |

Offsets are from the start of the file. Add `0x8009D718` for the address.
The function counts are from `tools/progress.py`.

How the edges were found:

- **Start of `.text`.** The first function in every overlay starts
  with `lui`, then a load, then `addiu sp, sp, -N`, except `VS`, which
  starts with `addiu sp`. The words before it are jump-table entries or
  strings. In `DM`, a string ends at `+0x664` and one more zero word
  follows at `+0x668`. That word was put in `.rodata` as padding. A later
  C match can move that edge.
- **End of `.text`.** The edge is after the delay slot of the last
  `jr ra`. In `DM`, two `0x03E00008` words at `+0x247B8` are data, not
  returns: the data block around them repeats a `XXXX0008` pattern. The
  real last return is at `+0xBE20`.
- **Check.** No `.text` file holds a `.word`, so every word in it decodes
  as an instruction. Every call target inside an overlay's own range is
  a function that splat found in that overlay.

Why this confirms the US base: splat found the jump tables at the base
above, from the code that uses them. At any other base, those loads would
point outside the tables. A matching rebuild alone does not prove a
base, because splat makes a symbol for any address.

Some data words in `DM`, `SM`, `VM` and `VS` fall inside the overlay's
range at odd addresses. splat makes a `D_...` symbol for each one. They
are probably 16-bit value pairs, not pointers. They rebuild to the same
bytes, so they do no harm now. Remove them when the data gets types.

## A correction to the exe size

`discs.md` first said that the US exe's extra 250 KB was "mostly data,
probably English text." That was wrong. The US exe's content ends at
`0x8005AC20`. From there to the end of the image (`0x8009D800`) every byte
is zero. That is the BSS region, written out to the file. The JP exe stops
at the end of its content (`0x80058F7C`, padded to `0x80060800`) and leaves
BSS to the start-up code.

The real difference in content is therefore about 7.3 KB
(`0x4AC20` against `0x48F7C` bytes from `0x80010000`), not 250 KB.

## JP split

Status: **measured** 2026-12-18, JP disc. `make VERSION=jp` rebuilds the JP
exe and all seven JP overlays to their retail SHA-1. Each overlay has
`config/job/<name>.jp.yaml`, with `vram: 0x8009BB38`. The edges were found
as for US, and each one is confirmed by the rebuild SHA-1.

| File | SHA-1 | `.text` from | `.data` from | Functions |
|---|---|---|---|---|
| `CM.X` | `3c8ddf28e6378245f55b4ef2a0ff738edf58a300` | `+0xC0` | `+0x42E0` | 16 |
| `DM.X` | `dd86aba2709ca69fcc716a04debc687edd1bd61e` | `+0x8AC` | `+0xBB68` | 70 |
| `O1.X` | `05b1335a6a5d18be8f11d6ae4bad2c188bf94b6e` | `+0x30` | `+0xCEC` | 5 |
| `SM.X` | `242cb2481a6de1dc56e4a9e5d2502e9414b4aa5e` | `+0x3088` | `+0x3EE3C` | 164 |
| `TM.X` | `6cb285cc105884c1d3ce4bbfd88626dc0740a2d8` | `+0x294` | `+0x8790` | 18 |
| `VM.X` | `3ebc2c887e15113c33b2dacfc0c812e2a2da5330` | `+0x28C` | `+0xAF88` | 19 |
| `VS.X` | `e944256eb310230340faf119a140330174a828a5` | `+0xF68` | `+0x26D3C` | 104 |

In CM, the word at `+0xBC` is the end of a string, not code. In DM, two
`0x03E00008` words at `+0x22BAC` are data, as on the US disc.

JP BSS is `0x80058F88` to `0x8009BB38`. The JP file stores zeros only up
to `0x80060800`, the size in its header. `tools/pad_exe.py` writes these
zeros for both discs.

## What it means for the split

- The main exe and the seven overlays are eight images on each disc.
  Each overlay has its own splat config and linker script, and all seven
  share one base. This is done for the US disc (section "Split").
- The US build must reproduce the stored BSS zeros to match the file's
  SHA-1. The JP build must not. That is a linker-script difference between
  the regions, not a code difference.

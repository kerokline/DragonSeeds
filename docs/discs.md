# The retail discs

Status: **measured** 2026-12-18 with `tools/disc.py` and a masked
function hash (method below). Preliminary: no code has been disassembled
or split yet.

## The dumps

Both are single-track `MODE2/2352` dumps (one data track, no CD audio
tracks). The ISO9660 volume ID is `JALECO` on both.

| | North America | Japan |
|---|---|---|
| Dump name | `Dragon Seeds (USA)` | `Dragon Seeds - Saishuu Shinka Keitai (Japan)` |
| `.bin` bytes | 257,748,624 | 257,769,792 |
| `.bin` SHA-1 | `227f9922f3aa78dde0b89c7a1e47910f1879616a` | `9bc6191d8fc844188626077188ccb17560113d5b` |
| `.bin` CRC32 (measured 2026-12-24) | `53594d54` | `f44294fe` |
| Boot exe | `SLUS_007.34` | `SLPS_015.14` |
| Boot exe bytes | 581,632 | 331,776 |
| Boot exe SHA-1 | `d0e439bd5c4b85c906bb5635dbe9e3dba486c9db` | `e04ef5f1b35bb87cfa2393b4f84cd3c8852bc3f6` |
| Entry point | `0x8002BBD0` | `0x8002A4B8` |
| Load address | `0x80010000` | `0x80010000` |
| Text size (header) | `0x8D800` | `0x50800` |
| Content ends (last nonzero byte + 1) | `0x8005AC20` | `0x80058F7C` |
| JOB overlay base (end of BSS) | `0x8009D718` | `0x8009BB38` |

A dump with other hashes is a different dump or a different revision.
Record it here before you measure against it.

## How close are they?

```
python tools/disc.py compare "<US>.cue" "<JP>.cue"
```

| Result | Files |
|---|---|
| Byte-identical | 288 |
| Different | 25 (the boot exe paired by role) |
| US only | 1 (`CD/EC.DAT`) |
| JP only | 1 (`CD/EC/EC.DAT`, probably the same file moved) |

**97.2 %** of the bytes of paired files are identical. Each disc holds 314
files, in the folders `AV` (1), `CD` (158), `DT` (26), `JOB` (7),
`SND` (114), `XA` (4) and the root (4) (counted again 2026-12-23 with
`tools/disc.py ls`).

The files that differ:

- **Both boot exes.** See the next section.
- **All seven `JOB/*.X` files** (`CM`, `DM`, `O1`, `SM`, `TM`, `VM`,
  `VS`). They are code overlays that share one load address on each disc.
  See [`overlays.md`](overlays.md).
- **11 of 26 `DT/` files** (counted again 2026-12-25), the root `DRATOC.TBL`, `SYSTEM.CNF`
  (the boot name), two `XA` streams and the scene sound bank
  (`SND/SE/SCENE.VB`/`.VH`). This is what a localization would change.

### The boot executables

Both link the same PsyQ library generation (embedded `$Id` strings:
`sys.c` 1.140 of 1998-01-12 and `bios.c` 1.86 in both). They differ in
`intr.c`: US 1.75 (1997-02-07), JP 1.76 (1997-02-12). So the two were not
linked against the same library build, and the US exe has the *older*
`intr.c`.

Function comparison (measured 2026-12-18, matching round 1, `counts` unit).
Both exes were split with splat (`config/slus_007.34.yaml`,
`config/slps_015.14.yaml`). The functions were paired in order, then by
similarity. For "same code", `jal` and `j` targets and the address halves of
`lui`, `addiu`, `ori`, loads and stores were masked.

| | US | JP |
|---|---|---|
| Functions | 1,073 | 1,059 |
| Same bytes | 182 | 182 |
| Same code, addresses differ | 583 | 583 |
| Changed | 281 | 281 |
| Only in this exe | 27 | 13 |

About 72 % of the exe functions are unchanged, but nearly all of them are
SDK. In that count, the SDK (US `0x8001E2E0`-`0x80051090`) has 927 US
functions, and 744 of them are unchanged. The game code has 146 US
functions, and only 21 of them are unchanged. That count gave JP 137 game
functions: it put three of the JP functions after the library in the SDK.
The measured counts are in the next section. The table above is not
measured again.

### The SDK count

Measured 2026-12-22 on both discs, from the builds and from PsyQ object
signatures (4.3 for US, 4.2 for JP). The signatures cover each library
range fully: 416 objects and 208,304 bytes on US, 415 objects and 209,120
bytes on JP.

| | US | JP |
|---|---|---|
| SDK functions | 926 | 918 |
| SDK function bytes | 205,728 | 206,520 |
| Zero bytes between functions | 2,460 | 2,484 |
| Other bytes that are not functions | 116 | 116 |
| Game functions in the exe | 146 | 140 |

The game functions are 139 before the library and 7 after it on US
(`0x80051090`-`0x8005186C`), and 133 and 7 on JP (the 7 start at
`0x8004F598`).

The splat output was wrong in the places below. The symbol files of both discs
correct each place since 2026-12-22 ([`sdk.md`](sdk.md), "Corrections to the
split"). `SPLIT_FIXES` in `tools/progress.py` held the same list, and it is
empty now. The counts did not change.

- **8 false splits on each disc**, in LIBGTE (`DIVF3A.OBJ` to `DIVGT4A.OBJ`).
  Each function has two entries, 8 bytes apart. The first entry has two
  instructions and no return, and no `jal` goes to it. All calls go to the
  second entry, so splat started a function there. The second entry has the
  name of the first and an `A` (`RCpolyF3A`).

  | Function | US | JP | Size |
  |---|---|---|---|
  | `RCpolyF3` | `0x80041DC0` | `0x800403B8` | `0x320` |
  | `RCpolyFT3` | `0x80042130` | `0x80040728` | `0x37C` |
  | `RCpolyG3` | `0x80042530` | `0x80040B28` | `0x3AC` |
  | `RCpolyGT3` | `0x80042940` | `0x80040F38` | `0x40C` |
  | `RCpolyF4` | `0x80042DE0` | `0x800413D8` | `0x428` |
  | `RCpolyFT4` | `0x80043260` | `0x80041858` | `0x490` |
  | `RCpolyG4` | `0x80043780` | `0x80041D78` | `0x4DC` |
  | `RCpolyGT4` | `0x80043CD0` | `0x800422C8` | `0x56C` |

- **3 more false splits on JP only.** Three `_jp` names in
  `config/symbol_addrs.jp.txt` made them. The names are removed. JP
  `0x80035610` is the delay slot of the return of `MulMatrix` (JP
  `0x80035508`). JP `0x8004B5B0` and `0x8004B5F0` are inside the LIBMCRD
  function `MemCardUnformat` (JP `0x8004B588`): branches cross both edges.
- **2 functions with no symbol of their own on each disc.** `GPU_cw` (US
  `0x8004B4C0`, JP `0x80049AB8`, `0xC` bytes) is a BIOS stub that splat wrote
  as data. The first routine of `LIBCARD` `PATCH.OBJ` (US `0x8004DD20`, JP
  `0x8004C398`, `0x2C` bytes) was joined to the BIOS stub before it,
  `StopCARD2` (US `0x8004DD10`, JP `0x8004C388`). The routine is static, so it
  has no PsyQ name.
- **2 blocks on each disc that are not functions.** The library reads
  them as data and writes them into the kernel. They have no entry and no
  return: US `0x80037CBC` (JP `0x800362B4`, `0x30` bytes) and US
  `0x8004DD90` (JP `0x8004C408`, `0x24` bytes). The count of 927 in older
  notes joined the 8 false splits and added `GPU_cw`. It did not have the
  `PATCH.OBJ` routine, and it counted these two blocks.

The overlays (`JOB/*.X`) are not near twins. 51 of the 399 US overlay
functions are unchanged. 292 of the changed ones have a different length.

| Overlay | US | JP | Same bytes | Addresses differ | Changed | US only | JP only |
|---|---|---|---|---|---|---|---|
| CM | 16 | 16 | 2 | 0 | 14 | 0 | 0 |
| DM | 70 | 70 | 7 | 19 | 44 | 0 | 0 |
| O1 | 5 | 5 | 0 | 1 | 4 | 0 | 0 |
| SM | 165 | 164 | 3 | 8 | 153 | 1 | 0 |
| TM | 18 | 18 | 0 | 1 | 16 | 1 | 1 |
| VM | 19 | 19 | 0 | 1 | 17 | 1 | 1 |
| VS | 106 | 104 | 0 | 9 | 94 | 3 | 1 |

The US exe file is 250 KB larger, but that is **BSS written out as
zeros**, not content: the US image is all zero from `0x8005AC20` to its
end. The content differs by only about 7.3 KB. (An earlier version of this
file guessed "English text". [`overlays.md`](overlays.md) has the
measurement that corrected it.)

Caveats: the JP overlay base (`0x8009BB38`) and the JP overlay text edges
come from a heuristic. The heuristic finds all seven US edges correctly. 56
of the 281 changed exe pairs are out of order, and some of them can be
wrong pairs. The function counts are corrected splat counts (see
[`STATUS.md`](STATUS.md)). They count entry points, not source functions.
An earlier `jr ra` estimate gave 804 identical pieces (75 %).

The comparison masks addresses only. It counts a compiler difference and a
localization change as "changed". JP round 1 measured both (next section).

### Why the functions differ (JP round 1)

[`regions.md`](regions.md) tells what the differences do in the game.

Status: **measured** 2026-12-18, both discs.

**The compiler.** JP game code was built with Cygnus GCC
`cygnus-2.7.2-970404`, and US game code with GCC 2.8.0
([`toolchain.md`](toolchain.md), section 5). Most "changed" functions
differ only because of this.

**The source.** Each of the 167 US-matched functions that has a JP twin
now builds for both discs from one C file. Only 19 files need a
`VERSION_JP` conditional:

| Kind of difference | Functions | Examples (US addresses) |
|---|---|---|
| None | 148 | |
| Constant: positions, sizes, counts, limits | 5 | `JOB/DM.X` `0x800A7564`: 12 rows on JP, 17 on US |
| Logic | 13 | Exe `0x8001A938`: a US-only update of `gSndActive` (`0x800884DC`). `JOB/SM.X` `0x800C62E8`: a US-only test of `gPadPaused` (`0x8005ACA8`) |
| Constant and logic | 1 | `JOB/VS.X` `0x800BFEB8`: JP skips on the Start button only |
| Text | 0 | |
| Data | 0 | |

Most logic differences are small US additions. The US code updates
`gSndActive` and tests `gPadPaused`, and the JP code does neither. Neither
global has a known JP twin, so both are probably US-only. One JP change
inlines a helper: JP `JOB/VS.X` `0x800AD694` holds the body of US
`0x800AE9E0`.

**Where the text is.** The game text is not in strings in the code.

- It is in the `.data` sections of the overlays, as tables of 16-bit glyph
  codes. US uses codes `0x05xx` for Latin glyphs. JP uses codes from
  `0x0001` to `0x04FF`.
- US has about 102.7 KB of these tables and JP about 84.3 KB. SM holds
  most of them. The growth of each overlay's `.data` matches its tables.
- The exe holds the glyph draw routines (US `0x8001B490`, `0x8001B7A4`),
  not text. Its ASCII strings are file paths and debug messages, and they
  are almost the same on both discs. Neither exe has Shift-JIS text.
- 11 `DT/*.DAT` files and two `XA` streams also differ. The DT files hold
  pictures, and many of them have words ([`dt-files.md`](dt-files.md)).

The text tables are counted by a heuristic (the `classify` unit). The
US count is exact. The JP count can include other data.

**JP round 2.** Status: **measured** 2026-12-18. JP round 2 ported the 176
round-2 US matches that have a JP twin. 108 needed no conditional, and 68
needed one. Most of the 68 are of the kinds above: US-only updates and tests
of `gPadPaused`, `gPadCheckMode` (`0x8008A948`) and `gSndActive`. Round 2
also found text differences in code, which round 1 did not:

- JP glyphs are 12 or 16 pixels wide, and US glyphs are 8. So JP lines
  and names hold fewer glyphs (US `JOB/TM.X` `0x800A09C8`: 13 glyphs on
  JP, 24 on US).
- The exe struct at US `gSave` (`0x80084350`) has shorter name fields on JP. Its
  records of names are `0x72` bytes on JP and `0x82` on US.
- The US exe glyph routines (US `0x8001B490`, `0x8001B7A4`) skip glyph
  `0xFA0` and move higher codes down by 2. JP draws each glyph directly.
- `JOB/SM.X` uses other button masks on JP (for example `0x20` on JP and
  `0x40` on US). The names in `src/job/sm/sm.h` are guesses.

Six pairs in the round-1 pairing table were wrong. Their right JP twins,
from the strings and globals that each function uses: US `0x80014FE8` is
JP `0x80013CCC`, `0x800150E8` is `0x80013EBC`, `0x80015188` is
`0x80013F54`, `0x8001520C` is `0x80013FD0`, `0x80015290` is `0x8001404C`,
and `0x8001B25C` is `0x80019C7C`.

### JP round 3 (2026-12-19)

Status: **measured**, JP round 3. It ported 75 of the 77 round-3 US
matches. 32 needed no conditional, and 43 needed one.

- **US exe `0x8001D180` has no JP twin.** The menu handler table (US
  `gOptMenuPageFuncs`, JP `0x8005082C`) has 6 entries on US and 4 on JP. US
  `0x8001D180` and `0x8001D454` are the two that JP does not have.
- **The JP menus differ.** The JP twins of US exe `0x8001BF7C` and
  `0x8001C25C` (JP `0x8001ACAC`, `0x8001AF44`) are mostly different code.
  The JP main menu has 3 items. JP `0x8001ACAC` has no jump table.
- **The camera and model module differs in logic and data**, not only in
  the compiler (US `0x80051090`-`0x800517A0`). JP has a frame counter
  that US does not have, and the three JP functions before the twin of US
  `0x80051090` are the twins of US `0x800514A4`, `0x80051548` and
  `0x80051688`.
- **Text**: JP names are 6 glyphs, and US names are 10. JP glyphs are 12
  to 16 pixels wide. The exe struct `gSave` has its fields `0x10`
  lower after the name on JP, in DM, O1, SM, TM and VM.
- **Button masks differ in CM, DM, TM and VM too**, as in SM: `0x10`
  on US is `0x40` on JP.
- **JP does not test `gPadPaused`** in any function of this round. This
  supports the guess that it is US-only (HANDOFF).
- **VS**: JP `0x800AD03C` (US `0x800AF0EC`) holds the body of US
  `0x800AE9E0`, which has no JP twin.
- **Not ported**: TM `0x800A5B94` (JP `0x800A3D88`).

## What it means for the plan

The two discs are one code base with localization, as
[`PLAN.md`](PLAN.md) section 2 assumes. JP round 1 put every US match that
has a JP twin into the JP build from the same C, and JP round 2 did the
same for round 2. 87 of 343 files need a conditional. The JP build needs its own compiler, and a region map for
the exe and one for each overlay (`config/symbol_addrs.jp.txt`,
`config/job/<name>.symbol_addrs.jp.txt`).

Next measurements: see [`HANDOFF.md`](HANDOFF.md).

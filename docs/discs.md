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

**97.2 %** of the bytes of paired files are identical. Each disc holds 315
files, in the folders `AV` (1), `CD` (157), `DT` (26), `JOB` (7),
`SND` (114), `XA` (4) and the root (6).

The files that differ:

- **Both boot exes.** See the next section.
- **All seven `JOB/*.X` files** (`CM`, `DM`, `O1`, `SM`, `TM`, `VM`,
  `VS`). They are code overlays that share one load address on each disc.
  See [`overlays.md`](overlays.md).
- **13 of 26 `DT/*.DAT` files**, the root `DRATOC.TBL`, `SYSTEM.CNF`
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
SDK. The SDK (US `0x8001E2E0`-`0x80051090`) has 927 US functions, and 744
of them are unchanged. The game code has 146 US functions, and only 21 of
them are unchanged. JP has 137 game functions.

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

The comparison masks addresses only. It cannot tell a localization change
from a logic change. Text lengths, window sizes, text positions, and
two-byte (Shift-JIS) against one-byte text handling all count as
"changed". So the changed counts are an upper bound on real code changes.
Open: how much of the language is in script files on the disc, and how
much is in the code. Matched C in both regions will show this.

## What it means for the plan

The working assumption in [`PLAN.md`](PLAN.md) was the shape of *Breath of
Fire III*'s US and JP discs: one code base, most functions unchanged, and
region conditionals where the code differs. The function comparison
supports this for the SDK only. The game code and the overlays changed in
most functions, so region conditionals can be too many. **Open: the owner
decides how JP is covered.**

Next measurements: see [`HANDOFF.md`](HANDOFF.md).

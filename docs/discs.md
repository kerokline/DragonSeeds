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

Function comparison: each exe is split at every `jr ra` (plus its delay
slot), and each piece is hashed with jump targets and 16-bit immediates
masked, so code that moved but did not change still hashes the same.

| | US | JP |
|---|---|---|
| Pieces (roughly functions) | 1,070 | 1,057 |
| Identical to a piece in the other exe | 804 (75 %) | 804 (76 %) |

The US exe file is 250 KB larger, but that is **BSS written out as
zeros**, not content: the US image is all zero from `0x8005AC20` to its
end. The content differs by only about 7.3 KB. (An earlier version of this
file guessed "English text". [`overlays.md`](overlays.md) has the
measurement that corrected it.)

Caveats: splitting at `jr ra` is a heuristic. Functions with more than one
return, or with no `jr ra`, are split wrong, and data in the text section
counts as pieces. Treat the numbers as "about three quarters," not as
exact counts.

## What it means for the plan

The shape is like *Breath of Fire III*'s US and JP discs: one code base,
with most functions unchanged and the differences in localization and some
code. One decomp can then cover both discs, with region conditionals where
the code differs. That is the working assumption in
[`PLAN.md`](PLAN.md). It is confirmed only when the first split of both
exes shows the matched functions in the same order.

Next measurements: see [`HANDOFF.md`](HANDOFF.md).

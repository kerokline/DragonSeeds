# Toolchain: what built the game

Status: **measured** 2026-12-18, US disc (`SLUS_007.34` and its `JOB`
overlays). The JP disc was checked with the fingerprint only (step 2). Not
yet confirmed by a byte-identical function. That is the phase-1 test
(PLAN section 3).

## Result

| | Finding | Confidence |
|---|---|---|
| SDK libraries | **PsyQ 4.3** on the US disc, **PsyQ 4.2** on the JP disc | measured (signatures) |
| Compiler | **GCC 2.8.x** (2.8.0 and 2.8.1 gave identical results) | measured, sample of 47 functions |
| Not the compiler | GCC 2.6.3, 2.7.2 (they never split addresses); 2.91.66 and 2.95.2 (further from retail) | measured |
| Optimization | `-O2` (`-O3` gave the same results; `-O1` was further from retail) | measured |
| Small data | `-G0`: no `$gp`-based access in game code, and `gp=0` in both exe headers | measured |
| Assembler | ASPSX, version 2.56 or later. 2.56 to 2.86 gave the same results; 2.21 and 2.34 were worse | measured, version open |
| Division | No divide-by-zero traps. **Do not** pass `--expand-div` to `maspsx` | measured |
| `char` sign | Not decided: `-funsigned-char` made no difference in the sample | open |

Proposed build line, to be confirmed by the first byte-identical function:

```
gcc-2.8.1-psx -O2 -G0 -msoft-float  ->  maspsx --aspsx-version=2.56  ->  GNU as -EL -march=r3000 -G0
```

The compilers are the PS1 builds of
[decompals/old-gcc](https://github.com/decompals/old-gcc) (release 0.17).
`maspsx` is [mkst/maspsx](https://github.com/mkst/maspsx). The build fetches
them. The repo never stores them.

### Pinning

**Decided (owner, 2026-12-18).** A build is only evidence if the next person
gets the same tools. So:

- One setup script fetches every tool: the old-gcc release, maspsx, splat,
  binutils and any Python packages. Nobody installs them by hand.
- Each tool is pinned to an exact version: a release tag, or a commit for
  a git checkout. Never `latest` or a branch.
- Each download is checked against a SHA-256 recorded in the repo. A
  mismatch stops the setup.
- Python packages are pinned in a `requirements.txt` with exact versions.
- The toolchain runs in WSL or Linux, on the Linux file system (HANDOFF trap).

Upgrading a tool is a commit of its own. It changes the pin and the hash,
and it shows the matched functions still match.

## 1. SDK version (library signatures)

Each exe was matched against the PsyQ library signatures of every SDK
version from 2.6 to 4.7 ([psx_psyq_signatures](https://github.com/lab313ru/psx_psyq_signatures)).
The useful objects are those whose code changed between versions:

| | Objects found | Objects that match only one version |
|---|---|---|
| US `SLUS_007.34` | 446 | 16 match **only 4.3** (for example `LIBCD:CDREAD`, `LIBSND:VS_VH`, `LIBAPI:C114`) |
| JP `SLPS_015.14` | 445 | 8 match **only 4.2** (for example `LIBDS:DSSYS_1`, `LIBMCRD:LIBMCRD`, `LIBAPI:C114`) |

So the two releases were linked against different SDK releases. This
explains part of the 25% of exe functions that differ between the discs
([`discs.md`](discs.md)): some of them are library code.

On the US disc the library is one block, `0x8001E2E0`-`0x80051090`. The
game's own code in the exe is only `0x80010000`-`0x8001E2E0` (about 57 KB).
Most of the game is in the overlays ([`overlays.md`](overlays.md)).

An SDK version does not fix the compiler: a developer could use a newer
library with an older compiler. Steps 2 and 3 decide the compiler.

## 2. Fingerprint: how globals are addressed

`tools/codegen_fingerprint.py` counts each `lui` of a global address
and the first access that uses it.

GCC 2.6.3 and 2.7.2 write a global access as one assembler macro
(`sw $2, ga`). The assembler expands it, for a store, to
`lui $at, %hi(ga); sw $2, %lo(ga)($at)`. GCC 2.8.0 and later write the
`%hi`/`%lo` pair themselves. They can keep the `%hi` in a saved register
across calls and reuse it. This was checked with a two-line probe compiled
with each version: 2.6.3 and 2.7.2 emit 4 macro accesses, and 2.8.0,
2.8.1, 2.91.66 and 2.95.2 emit 5 explicit `%hi`/`%lo` and no macros.

| Code | Global accesses through `lui $at` | Divisions with a trap after them |
|---|---|---|
| *Breath of Fire III* US exe (GCC 2.7.2 + ASPSX, for comparison) | 1,545 of 5,328 (29%) | 50 of 53 |
| Dragon Seeds US exe, game code | 29 of 968 (3%) | 0 of 3 |
| Dragon Seeds US overlays, all seven | **0** of 11,328 | **0** of 217 |
| Dragon Seeds JP overlays, all seven | **0** of 10,780 | not counted |

Not one global access in the overlays goes through `$at`. That rules out
GCC 2.6.3 and 2.7.2 with any assembler. The 29 in the exe are probably
library or start-up code that the signatures did not cover. That was not
checked.

## 3. Rebuilding sample functions

68 functions were taken from the US disc: 64 from the exe's game code and 4
from the overlays. Each one started with `addiu sp, sp, -N`, had 16 to 90
instructions, and had no jump table. Each was decompiled automatically
with [m2c](https://github.com/matt-kempster/m2c), with the global addresses
symbolized, and was not edited by hand. The C was then built with each
compiler and compared word by word with retail, with relocated fields
masked. 47 of the 68 compiled. The other 21 failed on `m2c` output that is
not valid C and are the same 21 for every compiler.

| Compiler (`-O2 -G0`, ASPSX 2.56) | Words different from retail (47 functions) | Functions matching (masked) | Same size as retail |
|---|---|---|---|
| GCC 2.7.2 | 1,077 | 0 | 6 |
| **GCC 2.8.0** | **676** | **2** | **13** |
| **GCC 2.8.1** | **676** | **2** | **13** |
| GCC 2.91.66 | 870 | 1 | 9 |
| GCC 2.95.2 | 859 | 1 | 5 |

With GNU `as` in place of ASPSX, every compiler scores worse (GCC 2.8.1:
756 words, 0 matches). With GCC 2.8.1 and ASPSX 2.56, the other settings
compare like this:

| Change | Words different | Matches |
|---|---|---|
| (baseline above) | 676 | 2 |
| `-O1` | 819 | 0 |
| `-O3` | 676 | 2 |
| ASPSX 2.21 / 2.34 | 1,034 / 734 | 0 / 0 |
| ASPSX 2.67, 2.77, 2.79, 2.81, 2.86 | 676 each | 2 each |
| without `--expand-div` | **667** | 2 |
| without `-funsigned-char` | 676 | 2 |

The two functions that match at `0x80014BAC` (54 words) and `0x8001A938`
(26 words) do so straight from `m2c`. Unedited `m2c` C rarely matches.
So the absolute numbers say little, and the ranking between compilers is
the result.

### Division

All 217 `div`/`divu` in the US overlays have no `break` trap in the five
words after them. The two sites that were read in full (`CM.X` at
`0x8009F1AC` and `0x8009F6A8`) are bare `div $zero, a, b`, with no check
before them either.
BoF3's code has the ASPSX trap after 50 of its 53. So this game's
divisions were not expanded with checks, and the matching build must not
add them.

## Reproducing

- Steps 1 and 3 used throwaway scripts in a session scratchpad, together
  with frost's [bof3-decomp](https://github.com/raulcorreia7/bof3-decomp)
  checkout for `m2c`, `maspsx` and the signatures. The method above is the
  record. The phase-2 build replaces the scripts.
- Step 2 is `tools/codegen_fingerprint.py`:

  ```
  python tools/disc.py extract DISC.cue JOB/CM.X --out build/x
  python tools/codegen_fingerprint.py build/x/JOB/CM.X --raw --base 0x8009D718
  ```

## Open

- **2.8.0 or 2.8.1?** Not one sample function told them apart. A
  difference may show in functions that are hand-matched later.
- **The ASPSX version.** 2.56 or later. The sample cannot tell those
  versions apart.
- **`char` signedness.** It needs a function that loads a `char` and widens
  it.
- **The JP disc's compiler** is assumed the same (same fingerprint, step 2),
  but step 3 was not run on it.

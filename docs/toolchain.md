# Toolchain: what built the game

Status: **measured** 2026-12-18, US disc (`SLUS_007.34` and its `JOB`
overlays). The JP disc was checked with the fingerprint only (step 2).
**Confirmed** 2026-12-18 by a byte-identical function: US `0x8001A938`,
built from C and linked into the full exe, which rebuilds to the retail
SHA-1 (section 4).

## Result

| | Finding | Confidence |
|---|---|---|
| SDK libraries | **PsyQ 4.3** on the US disc, **PsyQ 4.2** on the JP disc | measured (signatures) |
| Compiler | **GCC 2.8.0** for the US game code. The sample of 47 functions gave identical results for 2.8.0 and 2.8.1. Two record copies match only with 2.8.0 (section 7) | measured, US round 14 |
| Compiler, JP disc | **Cygnus GCC `cygnus-2.7.2-970404`**, the SN Systems build for PS1 (old-gcc `gcc-2.7.2-cdk`), with the same flags and ASPSX 2.56 (section 5) | measured, 167 function pairs |
| Not the compiler | GCC 2.6.3, 2.7.2 (they never split addresses); 2.91.66 and 2.95.2 (further from retail) | measured |
| Optimization | **`-O3`** (`-O2 -finline-functions`). A file with one function compiles the same at `-O2` and `-O3`, so the sample did not decide it. The file layout decides it: in US `0x80014BAC`/`0x80013B54` and `0x80014FE8`/`0x80014E6C`, the rodata order is not the text order. GCC 2.8.1 `-O2` cannot make this, and `-O3` makes it (it writes small functions at the end of the file). `-O1` was further from retail | measured (round 1, `bounds` unit); the `Makefile` uses `-O3` for all C since 2026-12-25 ([`exe-files.md`](exe-files.md)) |
| Small data | `-G0`: no `$gp`-based access in game code, and `gp=0` in both exe headers | measured |
| Assembler | ASPSX, version 2.56 or later, for the game code. The US LZSS file needs 2.34 (section 6). 2.56 to 2.86 gave the same results; 2.21 and 2.34 were worse | measured, version open |
| Division | No divide-by-zero traps. **Do not** pass `--expand-div` to `maspsx` | measured |
| `char` sign | Not decided: `-funsigned-char` made no difference in the sample. No round-1 match (154 functions) used a plain `char` | open |
| Delay slots | Filled, except in some files that were built with other settings (section 6) | measured, US round 2 |

The build line. The first byte-identical function confirmed it (section 4):

```
cpp -P -undef -nostdinc  |  cc1 (GCC 2.8.0) -O3 -G0 -mcpu=3000 -mgas -msoft-float -fgnu-linker
  ->  maspsx --aspsx-version=2.56  ->  as -EL -march=r3000 -mtune=r3000 -no-pad-sections -G0
```

The `Makefile` holds the exact flags.

The compilers are the PS1 builds of
[decompals/old-gcc](https://github.com/decompals/old-gcc) (release 0.17).
`maspsx` is [mkst/maspsx](https://github.com/mkst/maspsx). `tools/setup.sh`
fetches them. The repo never stores them.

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

The pins. `tools/setup.sh` holds the URLs and hashes, and
`tools/requirements.txt` holds the Python packages with their hashes.

| Tool | Pin | Used for |
|---|---|---|
| GCC 2.8.0 (old-gcc) | release `0.17`, `gcc-2.8.0-psx.tar.gz` | `cc1` for the US game code (section 7), with one correction (section 9) |
| GCC 2.8.1 (old-gcc) | release `0.17`, `gcc-2.8.1-psx.tar.gz` | `cc1` for the JP files of `GCC281_FILES` (section 5), with one correction (section 9) |
| GCC 2.7.2 (old-gcc) | release `0.17`, `gcc-2.7.2-psx.tar.gz` | `cc1` for the US LZSS file (section 6) |
| PSn00bSDK toolchain | release `v0.24`, `gcc-mipsel-none-elf-12.3.0-linux.zip` | `cpp` 12.3.0; `as`, `ld`, `objcopy` from binutils 2.40 |
| maspsx | commit `670417cf5bd5d9dae4a962b18f400363670da5c5`, plus `tools/patches/maspsx-lui.patch` (section 8) | ASPSX emulation |
| m2c | commit `c632946b8cfbe8fce442b522dba92dfa72f1f317` | first-draft C (not part of the build) |
| json-c | release tag `json-c-0.19-20260627`, plus `tools/patches/json-c-put.patch` ([`native-data.md`](native-data.md), "json-c") | the JSON reader of the native build (not part of the PS1 build) |
| SDL3 | release `3.4.22`, the source archive | the window and the controllers of the native build (not part of the PS1 build) |
| uv | release `0.14.0` | installs Python and the packages |
| Python | 3.14.4, installed by uv | splat |
| splat64 | 0.50.1, with spimdisasm 1.42.4 and rabbitizer 1.16.2 | the split |

These are the versions that built the first match (section 4). The
preprocessor is the pinned GCC 12.3.0 `cpp`, not the host's, so the host
compiler does not change the build.

## 1. SDK version (library signatures)

Each exe was matched against the PsyQ library signatures of every SDK
version from 2.6 to 4.7 ([psx_psyq_signatures](https://github.com/lab313ru/psx_psyq_signatures)).
The useful objects are those whose code changed between versions:

| | Objects found | Objects that match only one version |
|---|---|---|
| US `SLUS_007.34` | 446 | 16 match **only 4.3** (for example `LIBCD:CDREAD`, `LIBSND:VS_VH`, `LIBAPI:C114`) |
| JP `SLPS_015.14` | 445 | 8 match **only 4.2** (for example `LIBDS:DSSYS_1`, `LIBMCRD:LIBMCRD`, `LIBAPI:C114`) |

These counts are of signatures that were found. The split of 2026-12-22 has
416 library objects on US and 415 on JP, with one object for each place
([`sdk.md`](sdk.md)).

So the two releases were linked against different SDK releases. This
explains part of the 25% of exe functions that differ between the discs
([`discs.md`](discs.md)): some of them are library code.

On the US disc the library is one block, `0x8001E2E0`-`0x80051090` (JP
`0x8001C4B8`-`0x8004F598`). [`sdk.md`](sdk.md) has its objects and names. The
US game's own code in the exe is `0x80010000`-`0x8001E2E0` (about 57 KB) and
seven functions after the library, `0x80051090`-`0x8005186C`. Most of the game
is in the overlays ([`overlays.md`](overlays.md)).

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

Not one global access in the overlays goes through `$at`. That rules out GCC
2.6.3 and 2.7.2 with any assembler. The 29 in the exe are all in the LZSS
code, `0x80016AE0`-`0x80017104` (measured 2026-12-22 with the same tool on
each part of the range). They are not library code: the library and the
start-up code are in `0x8001E2E0`-`0x80051090`, outside this range
([`sdk.md`](sdk.md)). Section 6 has the compiler of that file.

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

One exception, **measured** 2026-12-19 (US round 3): exe `0x80051090`
(US), in the module after the library, has the checks. It matches only
with maspsx `--expand-div` (section 6). The count above covers the
overlays only.

## 4. The first byte-identical function

US `0x8001A938` (26 words) was a C file of its own then (now in `src/main/80017F34.c`). The config put it in
the split as a `c` segment between two `asm` segments. `make` builds the
whole exe with it, and the result has the retail SHA-1
(`d0e439bd5c4b85c906bb5635dbe9e3dba486c9db`). So the build line above makes
the retail bytes, with real relocations, not with masked addresses.

The first `m2c` C for it did not match. Two changes were necessary:

- The first call takes the cleared 4-byte buffer as its argument. Without
  that argument, GCC does not keep the buffer address in `$a0`, and the
  store order changes.
- With the argument, every instruction matches. The call order and the
  constants stayed as `m2c` wrote them.

The exe layout that the rebuild measured (US):

| Range | Holds |
|---|---|
| `0x80010000`-`0x80012F08` | `.rodata`. Strings and jump tables. The text starts at `0x80012F08`, the first function prologue. |
| `0x80012F08`-`0x800518C0` | `.text`. The `.data` start is splat's estimate. The bytes match, but the boundary is not confirmed. |
| `0x800518C0`-`0x8005AC30` | `.data` |
| `0x8005AC30`-`0x8009D718` | `.bss`. The start-up code zeroes this range. |
| to `0x8009D800` | Zeros. The file stores BSS and pads to 2,048 bytes. `tools/pad_exe.py` pads to the size in the header. |

The sections have no padding between them. splat aligns each section end
to 16 bytes by default, and that moved the text 8 bytes. The config turns
that off (`ld_align_section_vram_end: False`).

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

## 5. JP compiler

Status: **measured** 2026-12-18, JP disc (`SLPS_015.14` and its `JOB`
overlays), JP round 1.

The JP game code was built with a different compiler from the US game
code. It is Cygnus GCC `cygnus-2.7.2-970404` (`SN32.3.7.0004 (SonyPSX)`).
old-gcc release 0.17 ships it as `gcc-2.7.2-cdk.tar.gz`, and
`tools/setup.sh` pins it. The flags and the assembler are the same as on
the US disc. The `Makefile` selects the compiler from `VERSION`.

This compiler writes global addresses as `%hi`/`%lo` pairs, as GCC 2.8
does. So the fingerprint in section 2 does not separate it from GCC 2.8.
The epilogue separates them:

- GCC 2.8.1 always puts the stack restore in the `jr ra` delay slot.
- The Cygnus compiler writes the epilogue as text. It puts the restore
  before `jr ra`, and the assembler adds a `nop`. When it has an
  instruction to fill the slot, it fills it.

The 170 US C files were compiled with each compiler. Relocated fields were
masked. 167 of the 170 have a JP twin.

| Compiler | Equal to the JP twin (of 167) | Equal to the US function (of 170) |
|---|---|---|
| GCC 2.8.1 | 42 | 170 |
| Cygnus `cygnus-2.7.2-970404` | 143 | 45 |

No ASPSX version (1.07 to 2.86) gives the JP epilogue with GCC 2.8.1.
GCC 2.5.7, 2.6.0, 2.6.3, FSF 2.7.2, 2.8.0, 2.91.66 and 2.95.2 do not match.

Two JP functions match only with GCC 2.8.1: JP `JOB/DM.X` `0x800A6C7C` and
JP `JOB/VS.X` `0x800BB360` (US `0x800A8B1C` and `0x800C4478`). Their code
is the same on both discs. `GCC281_FILES` in the `Makefile` builds them
with GCC 2.8.1.

## 6. Files built with other settings (US)

Status: **measured** 2026-12-18 (US round 2), 2026-12-19 (US rounds 3
and 4) and 2026-12-21 (US round 14), US disc. Each row is proved by functions that rebuild to the retail SHA-1.

Most US game code uses the build line above. Some files do not. The
`Makefile` gives each of these files its own compiler or flags, with a
list of file names for each setting.

| Range (US) | What it is | Settings | Matched with them | `Makefile` list |
|---|---|---|---|---|
| `JOB/DM.X` `0x800A8C80`-`0x800A8DDC` | MDEC decode code | Cygnus `cygnus-2.7.2-970404`, default flags | `0x800A8C80`, `0x800A8CFC`, `0x800A8D1C`, `0x800A8D58`, `0x800A8D94`, `0x800A8DB8` | `CDK_FILES` |
| `JOB/DM.X` `0x800A8B50`-`0x800A8FE8` | The same block | GCC 2.8.1 with `-mno-split-addresses` | `0x800A8B50`, `0x800A8BDC`, `0x800A8ECC`, `0x800A8F5C` | `NOSPLIT_FILES` |
| `JOB/DM.X` `0x800A8DDC`-`0x800A91A4` | The same block | Cygnus `cygnus-2.7.2-970404` with `-fpic`, and GNU `as` in reorder mode (see below) | `0x800A8DDC`, `0x800A8FE8`, `0x800A907C`, `0x800A9128` | `REORDER_FILES` |
| Exe `0x80016AE0`-`0x80017104` | The LZSS file | GCC 2.7.2 (`gcc-2.7.2-psx` from old-gcc), ASPSX 2.34 | `0x80016AE0`, `0x80016B78`, `0x80016E48`, `0x80017064`, `0x80017088`, `0x800170AC`, `0x800170BC` | `GCC272_FILES` |
| Exe `0x80051090` | Camera and model code after the library | GCC 2.8.1, maspsx `--expand-div` | `0x80051090` | `EXPANDDIV_FILES` |

GCC 2.8.1 writes the epilogue and one delay slot of the three large LZSS
functions differently from retail. GCC 2.7.2 matches them. The four small
LZSS functions give the same objects with the GCC 2.7.2 settings, so the
whole file was probably built with GCC 2.7.2. Since US round 4, all seven
are in `GCC272_FILES` on both discs, and the `ASPSX234_FILES` list is
gone. The function after the file, exe `0x80017104`, uses the default
settings (measured on a first draft: 393 differences with the default
settings, and more than 1000 with each GCC 2.7.2 setting).

Exe `0x80051090` (US) has the divide-by-zero and overflow checks of an
expanded `div` (`break 7`, `break 6`). The six other functions of that
module, `0x800512F0`-`0x800517A0`, have no division and match with the
default settings. See "Division" in section 3.

`-mno-split-addresses` makes GCC 2.8.1 write a `lui` for each global
access, in the register of the load: `lui v1; lw v1, %lo(sym)(v1)`. The
Cygnus compiler rejects this flag.

**The reorder files.** Status: **measured**, US round 4. In `JOB/DM.X`
`0x800A8DDC`, `0x800A8FE8` and `0x800A907C` (US), retail moves the
instruction before a `j` or `jal` into its delay slot. Examples are
`lui a0; jal; addiu a0`, and `jal; sw` with a volatile store in the slot.
This is what GNU `as` does in `.set reorder` mode. The rule, measured on
the four functions of the block:

- The assembler moves the instruction before a jump or a branch into the
  slot.
- It does not move an instruction that writes a register that the jump
  reads. For `jal`, it does not move one that reads or writes `$31`.
- It does not move an instruction that is in a delay slot already.
- On the R3000, it does not fill the slot when the jump reads a register
  that was loaded two instructions before (`lw $31; addu $sp; j $31`
  gives `addiu sp; jr ra; nop`).

The last half of a macro counts as the instruction before the jump. So
`la $4, sym; jal` gives `lui; jal; addiu`. GCC cannot fill these slots
itself: it does not move a volatile store, and with `-fpic` the Cygnus
compiler writes `la` and `lw reg, sym` as macros.

ASPSX 2.56 and 2.34 do not do this. Matched objects have the same
patterns with a `nop` (JP `JOB/CM.X`, US `0x8009F1DC`; the LZSS file). So
this block had a different assembler from the rest of the game. maspsx
always writes a `nop` after a jump in reorder mode.

The build does this with tools that it has already. For each file in
`REORDER_FILES`, the `Makefile` uses the Cygnus `cc1` with `-fpic`, gives
maspsx `--passthrough`, and lets GNU `as` assemble in reorder mode. GNU
`as` writes `move` as `or`, and ASPSX writes it as `addu`. The file
`include/reorder.inc` holds a `move` macro for that. The `Makefile` gives
it to `as` before the source (`AS_PRELUDE`). No pinned tool is changed. A
maspsx option that does the same is a possible later change. The rule
above is its specification.

Solved in round 14 (2026-12-21): `JOB/DM.X` `0x800A9128` (US, JP `0x800A7288`)
is in the same block and uses the same settings. It is the fourth file of
`REORDER_FILES` on both discs. It needs no other flag. The 12 differences of
round 4 had one cause in the C: the draft declared the callee `printf` (US
`0x8004A140`) as `void`, and it returns `s32`. With the correct type, `cc1`
sets `v0 = 0` before the volatile read, as retail does
(`drafts/notes/r14-d2.md`). The `-fno-delayed-branch` idea of round 5 is
closed: it is not a setting of this file.

Not C:

- `JOB/DM.X` `0x800A91AC` and `0x800A91DC` (US) use `addi` forms that GCC
  does not write, and `$at` as a plain register. They are hand-written
  asm, and `tools/progress.py` counts them apart (JP `0x800A730C` and
  `0x800A733C`).

Why these files differ is a guess: they were compiled once, earlier, and
linked in again without a rebuild. The JP disc has the same kind of mix
(section 5).

**JP twins.** Status: **measured** 2026-12-18, JP round 2. Each JP twin of
these files matches with the same settings as its US file. Its code is the
same as the US code, except for addresses. This supports the guess.

| JP twins (JP disc) | Settings that match | `Makefile` (JP block) |
|---|---|---|
| `JOB/DM.X` `0x800A6DE0`-`0x800A6F18` (6) | Cygnus, default flags | None: Cygnus is the JP default |
| `JOB/DM.X` `0x800A6CB0`, `0x800A6D3C`, `0x800A702C`, `0x800A70BC` | GCC 2.8.1 with `-mno-split-addresses`. Cygnus with `-fpic` matches only `0x800A6CB0`. | `NOSPLIT_FILES` |
| Exe `0x80015E48`, `0x80015E6C`, `0x80015E90`, `0x80015EA0` (LZSS) | GCC 2.7.2 and ASPSX 2.34, as on US (since US round 4). GCC 2.8.1 with `-mno-split-addresses` and ASPSX 2.34 also matches, and so does Cygnus with `-fpic` and ASPSX 2.34. | `GCC272_FILES` |

JP round 3 (**measured** 2026-12-19) adds two rows. The JP block of the
`Makefile` has the same two lists as the US block.

| JP twins (JP disc) | Settings that match | `Makefile` (JP block) |
|---|---|---|
| Exe `0x800158C4`, `0x8001595C`, `0x80015C2C` (LZSS, US `0x80016AE0`, `0x80016B78`, `0x80016E48`) | GCC 2.7.2 and ASPSX 2.34: 0 differences. GCC 2.8.1 with `-mno-split-addresses` and ASPSX 2.34 leaves 2, 7 and 7. | `GCC272_FILES` |
| Exe `0x8004F818` (US `0x80051090`) | The JP default compiler, with maspsx `--expand-div` | `EXPANDDIV_FILES` |

One more JP function matches only with GCC 2.8.1: JP `JOB/VS.X`
`0x800AF0FC` (US `0x800B0B68`). `GCC281_FILES` lists it.

## 7. GCC 2.8.0, not 2.8.1 (US round 14)

Status: **measured** (2026-12-21, US disc).

The first sample did not separate GCC 2.8.0 from 2.8.1, and the build used
2.8.1 until round 14. A struct copy of `0x82` bytes separates them.

- For a block move, the compiler makes an alignment temp. In the retail
  code of `JOB/SM.X` `0x800CFCA4` (`Biobank_Cells`) and `JOB/TM.X`
  `0x800A20F8`, that temp is in `v1` and the base is in `v0`. GCC 2.8.1
  always gives the temp `v0`. GCC 2.8.0 gives the retail registers.
- With GCC 2.8.1 the two files have 50 and 23 differences
  (`tools/match/try.py --aligned -q`). With GCC 2.8.0 each has 0. The lane
  measured this, and the count was made a second time after the lane
  stopped.
- The lane compiled all 506 C files of `src/` with the two versions. The
  objects are the same.
- A full US build from clean objects with GCC 2.8.0 gives the retail SHA-1
  for the exe and the seven overlays.
- The archive is `gcc-2.8.0-psx.tar.gz` of old-gcc release `0.17`. Its
  SHA-256 in `tools/setup.sh` is the one in the release metadata.

The GCC `ChangeLog` has one `combine.c` change between the versions that
fits the result: `try_combine` passes `elim_i2` and `elim_i1` to
`distribute_notes` for the `REG_DEAD` note of `i3dest_killed`. No one read
the RTL dumps of 2.8.0 to confirm that this change is the cause. That part
is a guess.

The same retail pattern is at the start of `JOB/VS.X` `0x8009FCE0` (US
`0x8009FD28` and `0x8009FDC8`). Its draft goes from 6,260 to 6,247 with
2.8.0 ([`../drafts/notes/r14-rc.md`](../drafts/notes/r14-rc.md)).

The statements in these docs that give a behavior of "GCC 2.8.1" were
measured with 2.8.1. No matched file shows a difference between the two
versions for them.

## 8. The maspsx patch: `lui` is not a load through `$at` (round 14)

Status: **measured** 2026-12-21, on both discs. **Decided (owner,
2026-12-21):** the patch is part of the setup.

**The ASPSX rule.** ASPSX 2.30 and later keep two instructions between
an `mflo` or `mfhi` and the next `mult` or `div`. When only one
instruction is between them, the assembler adds a `nop`. maspsx has this
rule (its fixture `aspsx/fixtures/mflomt.yaml` and its README record it).

**The error.** maspsx does not add the `nop` when the one instruction
between them is a load that the assembler expands to two instructions
through `$at`. Its pattern for such a load, in `uses_at()` of
`maspsx/__init__.py`, also matched `lui reg,%hi(sym)`. A `lui` is one
instruction, so the `nop` is necessary there.

**Where the game has it.** `JOB/VS.X` `0x8009FCE0` (US), effect 5, at
instruction index 7207: `lui`, `nop`, `mult` after an `mflo`. The JP
twin (JP `0x8009E11C`) has the same three instructions at index 6919.
Without the patch, the US function had one instruction too few and
counted 4 differences.

**The evidence** (`drafts/notes/r14-ba.md`, `drafts/notes/r14-cc.md`):

- A scan of all known functions in the 16 images found no `mult` or
  `div` less than two instructions after an `mflo` or `mfhi`.
- The 542 C files of each disc were compiled with both maspsx copies,
  with the settings that the `Makefile` gives each file: ASPSX 2.34,
  `--expand-div`, `--passthrough`, `-mno-split-addresses`, the Cygnus
  compiler and the JP `GCC281_FILES`. No object differs.
- The 165 unit tests of maspsx pass with the patch, which adds one test.
- `make` and `make VERSION=jp` from clean objects print `OK` for all 16
  images with the patched maspsx.

**How the build gets it.** Upstream has no fix, in the pinned commit or
in the newest one of 2026-11-27. So the pin stays, and `tools/setup.sh`
applies `tools/patches/maspsx-lui.patch` after it unpacks maspsx. The
step tests the installed file, so it also patches an install that is
already there. The setup needs the host tool `patch`. Run `make setup`
again on each machine.

A report to the maspsx project is the owner's decision (`HANDOFF.md`).
When upstream has the fix, pin that commit and remove the patch step.

## 9. The correction of `cc1`: `x + 0x80000000` (round 16)

Status: **measured** 2026-12-25, on both discs. **Decided (owner,
2026-12-25):** the correction is part of the setup.

**The fault.** For `x + 0x80000000`, retail US has `lui; addu`. The `cc1` files of
GCC 2.8.0 and 2.8.1 in the old-gcc release give `lui; subu`. The two results are
the same number, but the code is not the same. The game has it in `JOB/SM.X`
`0x800CC338` (US). Before round 16, the C had a workaround there: a local
that one path read with no value.

**The source.** `fold_rtx` in `cse.c` (2.8.1, line 5661) changes `x + C` to a MINUS
of `-C` for a negative constant. These are its conditions on the constant:

```
INTVAL (const_arg1) < 0  &&  - INTVAL (const_arg1) >= 0
```

The second one excludes `0x80000000`, because its negative is the same number. The
comment in the source gives this reason.

**The machine code.** Read with `objdump`. The instructions follow the source one by
one in the two `cc1` files. But the second condition is `test eax,eax; jg`, which
is `INTVAL <= 0`. After the first condition, it is always true.

**The cause is inferred.** The `cc1` files have the mark of GCC 9.4.0 (Ubuntu) in
`.comment`. In C, signed overflow is not defined, so a modern compiler can change
`-x >= 0` to `x <= 0`. GCC 15.2 does this for a test function, also with `-O0`, and
does not do it with `-fwrapv` (measured). No one compiled `cse.c` with GCC 9.4.0 to
confirm the cause.

**The correction.** `tools/fix_cc1.py` replaces 4 bytes in each file (3 of them change):

| File | Offset (decimal) | Address | Before | After |
|---|---|---|---|---|
| `gcc-2.8.0/cc1` | 861178 | `0x811A3FA` | `85 C0 0F 8F` (`test eax,eax; jg`) | `F7 D8 0F 88` (`neg eax; js`) |
| `gcc-2.8.1/cc1` | 864595 | `0x811B153` | the same | the same |

The jump goes to the same place as before. `eax` is loaded again before its next
use, on the two paths. So the change adds the missing condition, and does nothing
else. A search of each file for the pair of tests found one place only. The 2.8.1
source has one such condition too.

The 2.8.0 source is not on the owner's machine. The machine code of 2.8.0 has the
same instructions at this place as 2.8.1, in the same order. So the 2.8.1 source is
good evidence for this one place, and not for the rest of 2.8.0.

**The evidence**

- With the corrected files and the plain sum in the C, `make` from clean objects
  prints `OK` for all 8 images on US and on JP.
- With the corrected files and the C from before the change (`main`, `f5e24fe`),
  the two builds also print `OK` for all images. So the correction is safe for a
  checkout that does not have the new C.
- Retail JP has `subu` at this place. Its compiler, Cygnus 2.7.2, does not have the second
  condition (read in the source of GCC 2.7.2). That `cc1` needs no correction.

**How the build gets it.** `tools/setup.sh` runs the tool after it unpacks the two
compilers. It compares the SHA-256 of each file before and after the change, and
stops at an unknown file. It also corrects an install that is already there. The
`Makefile` runs the tool with `--check` before it compiles. With an old install, it
stops and tells you to run `make setup`. The files `cc1plus` of the same archives
were not examined, because the build does not use them.

## Open

- **The JP files of `GCC281_FILES`.** A lane of US round 14 reports that the
  7 files give the same objects with GCC 2.8.0. The JP build still uses
  2.8.1 for them, and no one measured this again.
- **The GCC 2.8.0 source.** The source tree on the owner's machine is 2.8.1.
  A rule that a lane reads in `combine.c` there can differ in 2.8.0. For the
  one test of section 9, the machine code of 2.8.0 agrees with the 2.8.1 source.
- **The correction of `cc1` is not upstream** (section 9). A report to old-gcc is
  the owner's decision.
- **The maspsx patch is not upstream** (section 8).
- **The ASPSX version.** 2.56 or later. The sample cannot tell those
  versions apart.
- **`char` signedness.** It needs a function that loads a `char` and widens
  it.
- **Three JP functions outside the modules of section 6 match only with GCC 2.8.1** (sections 5 and 6). Perhaps they
  were compiled once and linked into both discs. That is a guess.

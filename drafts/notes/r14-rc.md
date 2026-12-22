# r14-rc: the record copy of 0x82 bytes (US)

The two drafts have 0 differences with **GCC 2.8.0**. The cause of the
shared problem was the compiler version, not the C.

| Draft | Start (2.8.1) | End (2.8.1) | End (2.8.0) |
|---|---|---|---|
| `JOB/SM.X` `Biobank_Cells` `0x800CFCA4` | 27 | 50 | **0** |
| `JOB/TM.X` `0x800A20F8` | 35 | 23 | **0** |

The drafts now need GCC 2.8.0. The build uses 2.8.1. Do not land a draft
before the build has 2.8.0.

## How to compile with 2.8.0

`tools/match/` reads `CC1` from the environment:

```sh
CC1=~/ds-toolchains/gcc-2.8.0/cc1 python3 tools/match/try.py drafts/us/tm/800A20F8.c --aligned -q
```

The compiler is `gcc-2.8.0-psx.tar.gz` of decompals/old-gcc. This machine
has it in `~/ds-toolchains/` from the first toolchain test.
`tools/setup.sh` does not install it.

- SHA-256 of the local archive:
  `1a3c956fe8aea5ebdb251749d95de2c84f023530584d7bd663744b5ec24050b7`.
  It is not compared with the release metadata.

## Evidence for 2.8.0

1. A test file with record copies was compiled with both versions, before
   any change to a draft. 2.8.0 gives the retail temp in all the copies
   that were compared. 2.8.1 gives `v0` in all of them.
   - The exchange case of `Biobank_Cells`: copies 1 and 3 get `v1`, and
     the two copies between records get `v0`, as in retail.
   - Two initialized local arrays, as at the start of VS `0x8009FCE0`:
     the first copy gets `v0` and the second gets `v1`. Retail does the
     same at `0x8009FD28` and `0x8009FDC8`. One plain form gives both.
2. All 506 files of `src/` were compiled with the two versions, with the
   settings of the `Makefile`. The files that name another compiler keep
   it. The 506 objects are the same, byte for byte. So the matched
   functions agree with both versions, and none needs 2.8.1.
3. The 7 JP files that name GCC 2.8.1 also give the same objects with
   2.8.0.
4. VS `0x8009FCE0` goes from 6,260 to 6,247. No other draft of the sweep
   changed. (CM `0x8009DF18` showed 11 and 0, but another lane changed the
   file between the two runs. It is 0 with both versions.)

The two functions and the VS copy are the first code that separates the
versions. They are in SM, TM and VS. For the exe and the other overlays,
no code separates them yet.

## The rule in the compiler

- `expand_block_move` (`mips.c`) makes `temp = src | dst` and
  `temp = temp & 3`. When one address is on the stack, combine removes the
  `or`.
- Combine then has a death note for the temp to place. The rule that
  `r10-bio.md` found in the Cygnus compiler puts a `USE` of the temp at the
  start of the block. The temp then dies two times, local-alloc does not
  take it, and global-alloc gives it `v1`.
- The GCC `ChangeLog` has the change between 2.8.0 and 2.8.1: "combine.c
  (try_combine): Pass elim_i2 and elim_i1 to distribute_notes for
  i3dest_killed REG_DEAD note." In 2.8.1 the note is dropped.
- The change fits the measured result. The dumps of 2.8.0 were not read,
  so the link between the two is not measured step by step.

## Forms that closed rows

1. TM cases 3 and 9 (12 rows to 0, the "8 more rows"): one function-wide
   `s32 t` holds the shifted value in the two cases:
   `t = (func_800340D0(...) << 10) >> 12; D_80091E10 = t;`. The variable
   lives in two blocks, so global-alloc places it. The `lui` has `v0`, so
   `t` gets `v1`. A block-scope `t` did not close the rows in round 10.
   - `t = func(...); t = (t << 10) >> 12; D = t;` is also 0.
   - `D = t = ...` is also 0.
   - `t = func(...); D = (t << 10) >> 12;` stays at 12.
   - `j` or `k` in place of `t`: 4.
2. `Biobank_Cells`: the `goto clear` of round 10 is gone. A plain
   `gBiobankLastCell = 0; break;` in cases 2 and 3 is 0 with 2.8.0. GCC
   shares the tail by itself, as `r10-bio.md` predicted.

## Weight blocks

TM keeps its two `REFACTOR(weight)` blocks, both on `k`. Without the first,
the second, or both, the count is 48. `Biobank_Cells` has none.

## Symbols

A script compared the address of each relocated field with the retail word.
TM: 200 relocations, 0 wrong. `Biobank_Cells`: 428 relocations, 0 wrong.
It skipped the relocations to local sections (jump tables and strings
in the file).

`Biobank_Cells` uses `D_8010D3D7` and `D_8010D3DB`. A landing needs these
two names (`r10-bio.md`).

## Wrong in the docs

- `docs/toolchain.md` ("2.8.0 or 2.8.1?") and the comment in the `Makefile`:
  2.8.1 cannot build these functions. The US compiler is 2.8.0, at least
  for the code above.
- `docs/matching.md` (round 10) and `docs/HANDOFF.md` give the record copy
  as an open problem of the C form. It is closed.
- `r10-bio.md` and `r10-tm.md` look for a C form that makes the temp live
  in two blocks. No such form is necessary.

## Next

1. Add 2.8.0 to `tools/setup.sh`, set the US `CC1` to it, and run `make`.
2. Read notes on a 2.8.1 pass with care: a rule in `combine.c` can differ
   in 2.8.0. The WSL source tree is 2.8.1.

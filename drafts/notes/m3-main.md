# M3, lane main: pointer size and addresses (22 exe files)

Measured 2026-12-23 on US `SLUS_007.34` and JP `SLPS_015.14`. The exe code is
common to both discs, so each address below belongs to both. One exception:
only US reads `0x80160008` in `80012F08.c`.

## Result

- All 22 files: `try.py` 0 and `reloc.py` 0 on US and JP.
- The casts between a pointer and an integer: 103 rows on US and 99 on JP
  before, 0 after (`spike.py`, clang).
- `spike.py` counts the number in `PS1_ADDR(...)` as "address constant, no
  cast". That kind is now 75 rows on US and 71 on JP. Each one is in the macro.
- Clang for Windows and for Linux, and GCC for Linux, give no cast warning.

## Forms that keep the match

- **Offset first in the `addu`** (`(u8 *)(n + (s32)p)` in retail form).
  `p + n` puts the pointer first. `p + (n + 4) - 4` puts the offset first and
  changes no value. Tag: `REFACTOR(order)`. `JOB/VS.X` `800C0508.c` has the same
  form.
  - `80016B78.c`, `80016E48.c`: the ring store.
  - `80017104.c`: 7 sites. The sum must be a value of its own before the next
    add. One shared local for all sites does not match, and a local for each
    site does. An inline function (`Model_At`) gives a new local at each call.
  - Forms that failed for the ring store: `r + ring`, `ring[r]`, `(*ring)[r]`
    with an array pointer, `*(ring - -r)`, `a[r + 3]`, a union of the integer
    and the pointer, an inline function with that union, `D_8008AA9C[r]`.
- **`800199AC.c`.** `t` held an address and then a count. Now `t` is a `u32 *`,
  and its second value is `arc + 1`. The second set is necessary: without it
  the function is 3 instructions shorter.
- **`800187F4.c`.** `base + off` matches with no help.
- **`80015A44.c`.** The call of `Cd_FindTocEntry` now has the prototype of its
  definition: it returns a `CdlFILE`. The local `f` is gone.

## Defect: the ring of the LZSS code

`80016B78.c` and `80016E48.c` make the ring pointer as `&D_8008AA99 + 3`. On PS1
that is `D_8008AA9C`. On a host the two are separate objects, so the write goes
outside `D_8008AA99`. GCC warns about it. `ring = D_8008AA9C` does not match
(10 rows in `80016E48.c`).

Tested correction, 0 rows in both files on both discs: one struct at
`D_8008AA98` with `u8 chunk; u8 active; s16 r; u8 ring[]`, and
`ring = work.ring`. `D_8008BAAD` and `D_8008BAAE` must stay separate objects:
with them in the struct, the two files do not match. The change needs
`include/exe.h`, `bss.c`, `bss_jp.c` and the other files that use the names.

## Addresses

| Address | Use |
|---|---|
| `0x8010B008`, `0x80119008`, `0x80119A88`, `0x8011A008` | 8 bytes into the model buffers of player 1: `D_80051EF4[1]`, `D_80051F04[1]`, `D_80051F04[3]`, `D_80051F14[1]` (US data) |
| `0x80120000`, `0x80128100`, `0x80130200` | Unpacked images, font pages |
| `0x80150000` | Unpacked texture |
| `0x80160000`, `0x80170000` | Loaded archives |
| `0x801F8000`, `0x801FC000` | Head of the sound bank, sequence |
| `0x80600000`, `0x80700000` | RAM above 2 MB: screenshot, host file reads |
| `0x1F800000` | Scratchpad for `GsSortObject4` |

`native/platform/ps1_addr.c` maps all but the two above 2 MB. It stops the
program for those. No file here reads the same memory by a lower address.

## Struct types

- `GsOT_TAG` is 4 bytes with clang for Windows (GNU and MSVC layouts) and for
  Linux.
- No file here reads file data through a struct that holds a pointer.
  `GsIMAGE` holds two pointers, but `GsGetTimInfo` fills it.

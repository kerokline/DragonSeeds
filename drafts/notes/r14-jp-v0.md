# Round 14, lane jp-v0 (JP disc, 2026-12-21)

Overlay `JOB/VS.X`, one function. The counts come from a block compare with
the Cygnus compiler. It gives the rows that differ in each effect block.

## func_8009FCE0 (27 effects), US 0x8009FCE0, JP 0x8009E11C: ported

- Twin: the JP map had the name, and the 27 blocks are in the same order.
  JP has 12,011 instructions and a frame of `0x2E0` (US: 12,386 and `0x310`).
- The US C at JP: 5,775. The sum of the block compare was 2,499.
- Result: 0 on JP and 0 on US.
- Segment `[0x25E4, c, 8009FCE0]`. No rodata split: the two local tables stay
  asm, and the C reads them through externs, as on US.

## JP differences

| Place | JP | US |
|---|---|---|
| All effects | No pause test (`NOT_PAUSED` is 1), and no write of `D_800EDAD0`. | Tests `D_800EDAD0`. |
| Effect 1 | `D_800ED798` moves at the place that reads it. | It moves earlier, after a pause test. |
| Effect 2, third loop | `D_800ECB50[i][K]++` in the read. The cosine goes through a copy `c_2d`. | The write is after the sine and cosine reads. |
| Effect 17 | No last-frame array `D_800C6D1C`. | Has the array. |
| Frame | `otz` is at `0xB8`, and the arrays follow it. | The arrays come first, and `otz` is last. |

Four values are in a different shared variable on each disc: `R_2D`, `R_5A`,
`R_5B` and `N_16A`. The macros are near `NOT_PAUSED`. They change registers
only. No common variable was found: each JP choice breaks US, and the US
choice breaks JP.

## Changed for both discs (US stays 0)

The numbers are the sum of the block compare at JP after each change.

1. The pause macro: 1,839.
2. The arrays of effects 14 to 17 are local to their blocks: 1,687. Both
   compilers then give the frame order of their disc.
3. One shared `N2` for the counts of effects 1, 4 and 5, with no copies: 1,508.
4. `gte_ldv0`, `gte_ldv1` and `gte_ldv2` in place of `gte_ldv3`: 515. The one
   insn of `gte_ldv3` needs three reload registers at the same time. This
   takes `$s7` away from the allocator in the whole function.
5. Effect 3 reads its three tables as flat `u16` rows of 120. Effect 6 uses
   `N2`. Effect 9 has a local `n_9a`. With the JP forms of effects 2 and 16,
   and a second variable for `0x320` in effect 2: 130.
6. The radius variables of effect 5: 6.
7. A `do { } while (0)` around the write of `D_800EC320` in effect 2: 0. It
   has the tag `REFACTOR(count)`. The sign-extended `i` and the address of
   `D_800EC320` have the same priority without it, and `i` goes first.

## New JP names

- `config/symbol_addrs.jp.txt`: `func_80049D40` 0x80048338 and `D_8005509C`
  0x800533F8.
- `config/job/vs.symbol_addrs.jp.txt`: 100 US names, which include the tables
  `D_8009D718` 0x8009BB38 and `D_8009D748` 0x8009BB68. All 223 symbols of the
  function have one JP address each, with no conflict.
- Four `_jp` names now have their US names: `D_800C689C`, `D_800C6944`,
  `D_800EEE80` and `D_800EDAE0`. No C file used the `_jp` names. The note
  `r14-jp-vs.md` still has the old name `D_800C4A6C_jp`.
- `D_800C5A8C_jp` and `D_800EC248_jp` are new. They are JP objects at the
  addresses of two US names.

## Lessons

- Measure a very large function by block. A total from a sequence compare
  can jump when one register changes.
- An `asm` with three register inputs can change the registers of the whole
  function. Look for it first when all blocks differ in registers.
- Do not rename a local to the name of a shared variable in a test. The local
  declaration then hides the shared variable, and the result is false.
- After a change to `config/symbol_addrs.jp.txt`, the split of the exe deletes
  `asm/jp`, and an overlay split that is already done loses its files. Delete
  the `.split-job_<img>` stamp of that overlay and build again.

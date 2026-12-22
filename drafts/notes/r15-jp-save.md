# Round 15, lane jp-save: Save_Run on JP (2026-12-22)

`JOB/SM.X`, US `0x800A82FC`, JP `0x800A68EC` (2,594 instructions). Compiler:
Cygnus GCC, the JP default. Counts from
`tools/match/try.py --version jp --aligned -q`.

Result: ported, count 0. US is still 0. `make VERSION=jp check-job_sm` and
`make check-job_sm` both print `OK`. JP SM has no `asm` text segment left.

## Method

The m2c draft of the JP function showed the same 30 states as US. The C is
the US C with JP conditionals (`SV_*` macros and blocks), not a whole JP body.
The first JP body, made from the US C and the m2c draft, had 118 differences.

## Steps

1. 118 -> 113. `gOptions` is a 4-byte copy on JP (US 8 bytes).
2. 113 -> 16. `rows` is a variable of its own in the file list, as on US.
   With `n` for both, `n` had priority 0.973 and `i` 1.078 (`pri.py`), and
   `s3` and `s4` were swapped in all the draw loops. Alone, `n` has 1.313.
3. 16 -> 0. State 37 sets `j = 2;` before `Box_Set` and draws
   `&gBoxes[j]`, as the US tail does. `&gBoxes[2]` folds the offset into the
   symbol, and retail adds it.

No new weight block. The US `REFACTOR(count)` form (`cpo` and `cp`) is in
the shared code. See "The count form" below.

## The block map

| Part | JP against US |
|---|---|
| Set-up | Same, but `D_8010D100` has two words (US four), and 4 option bytes |
| States 0-6 | Same states. Pad masks differ |
| State 7 | Same tests in the same order. No pause test |
| States 8-13 | Same. Title in three parts, size `0xD80` |
| States 20, 21 | Same. No pause test |
| States 30-36 | Same. No pause test |
| State 37 | JP also draws the file list, the info box and the help here. On US the tail draws the info box, and has the list code behind `D_8010D10C` |
| States 38, 39 | JP draws the info box with the pulse and the delete help here. State 38 only counts up |
| States 40, 41 | Same. JP sets message `0xC` in state 40, US in each frame of state 41 |
| State 42 | Same. No pause test |
| State 100, default | Different exit (below) |
| Tail | JP draws only the message, the title rows and the background |

## Behavior differences on JP

All are read in the matched C.

- Buttons: circle (`0x20`) is OK and cross (`0x40`) is back. A message
  closes with either (`0x60`, US `0x50`). The button names are guesses, as
  in `sm.h`.
- The JP function does not read `gPadPaused`.
- Exit: state 100 calls `Fade_Start(0x10001, 0x20, 0x60000000, 2)` and shows
  message `0xE`. No button is necessary. US waits for `0xC0` and then plays
  sound 1 and sets `D_8008A778` to `0x10002`.
- The file list is drawn: 6 rows, names of 6 glyphs, 12 apart, from x 0x20.
  The four label glyphs start at x 0x30 (US 0x28). The arrows have `0x40`
  where US has `0x3C`. The cursor box is `0x48` wide (US `0x58`) and starts at
  -0x80 (US -0x8C).
- On US, every store to `D_8010D10C` in this function is 0, so the US function
  itself does not turn its list block on.
- Texts: help rows of 15 glyphs, messages of 17 (US 22 and 24), 12 apart (US 8).
- The save block is `0xD80` bytes. The checksum is the sum of bytes 0 to
  `0xD7E`, in byte `0xD7F`.
- The second copy still goes to file offset `0x1000`. So the file has a gap
  from `0xD80` to `0xFFF`, which this function does not write.
- The sound options (4 bytes) are at `0xD73`. The options are at `0xD77`, and
  only the first 4 bytes are saved (US 8).
- The file name starts with `BISLPS-01514`. The rest of the name is made as on US.
- The card title is a 19-byte prefix, a second JP-only text
  (`D_8009C07C_jp`), and the player's name. US has one prefix and the name.

## Landing

- `config/job/sm.jp.yaml`: `[0xADB4, c, 800A82FC]`,
  `[0x598, .rodata, 800A82FC]` (the jump table, 0x194 bytes) and
  `[0x72C, rodata, sm_rodata_72C]`.
- `config/job/sm.symbol_addrs.jp.txt`: 40 lines. `D_8009DA48_jp` is new,
  because another JP object is at the address of the US name `D_8009DA48`.
  Without it the link stops with "multiple definition".
- Five of the names are exe objects: `D_80084450`, `D_800844D0`,
  `D_80086360`, `D_8008D790` and `func_80049F60`. The orchestrator moved them to
  `config/symbol_addrs.jp.txt` at the landing.

## The count form

JP needs the pointer form of the name loop too. Without `cpo` and `cp`
(plain `gCardPort` in all places), JP gives 17. So the form stays in the
shared code, with no conditional.

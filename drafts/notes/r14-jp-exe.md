# Round 14, lane jp-exe (JP disc, 2026-12-21)

Image: the JP exe `SLPS_015.14`. Counts from `tools/match/try.py --version
jp --aligned -q`. Compiler: Cygnus GCC, the JP default, for all eight
functions. All eight have a JP twin, and all eight are ported (count 0). US
is still 0 for each file. This lane did not run `make`.

| US | JP | US C at JP | Now | c segment |
|---|---|---|---|---|
| `0x800199AC` | `0x80019398` | 0 | 0 | `[0x9B98, c, main/800199AC]` |
| `0x8001B06C` | `0x80019220` | 0 | 0 | `[0x9A20, c, main/8001B06C]` |
| `0x80019130` | `0x80018538` | 0 | 0 | `[0x8D38, c, main/80019130]` |
| `0x8001365C` | `0x80013284` | 0 | 0 | `[0x3A84, c, main/8001365C]` |
| `0x80018218` | `0x80017044` | 0 | 0 | `[0x7844, c, main/80018218]` |
| `Menu_DrawChoiceBox` `0x8001A1E4` | `0x80019D24` | 24 | 0 | `[0xA524, c, main/8001A1E4]` |
| `Pad_Update` `0x80015388` | `0x80014140` | 0 | 0 | `[0x4940, c, main/80015388]` |
| `Model_PoseAndDraw` `0x80017104` | `0x80016004` | 0 | 0 | `[0x6804, c, main/80017104]` |

- Twins: each JP address was already in the exe map. Each function fills its
  `asm` range from the first word to the last word. These were the last
  `asm` ranges before the library in the JP config.
- `Pad_Update` has no JP difference. The pause logic of US is in
  `Pad_DisconnectPause`, a different function.

## 0x80018218: rodata

The rodata (strings and two jump tables) is JP `0x800100EC` to `0x8001032C`
(0x240 bytes, the US size). Lines: `[0x8EC, .rodata, main/80018218]` and
`[0xB2C, rodata, main_rodata_B2C]` after `[0x800, rodata, main_rodata]`.

## Menu_DrawChoiceBox: two changes

- 24 to 9: JP does not test `gPadPaused` before it adds to the step index
  (`#ifndef VERSION_JP` around the `if` line).
- 9 to 0: read `scale` before `h` from `D_800522AC[]`. US is also 0 with this
  order, so it has no conditional.

## Model_PoseAndDraw: a name of JOB/VS.X

The function reads `D_800EE5B8`, an object of `JOB/VS.X` (JP `0x800EC130`).
That name is in `config/job/vs.symbol_addrs.jp.txt`, and a name must be in
one map only. A line in the exe map would also give the name to an address
inside `JOB/SM.X`. Thus the C has a JP macro, `D_800EE5B8` to `D_800EC130`.
splat writes `D_800EC130` in `build/jp/undefined_syms_auto.txt`.

## Symbols

55 new lines in `config/symbol_addrs.jp.txt`, after the comment
`// r14-jp-exe`. `jpport.py syms` read them from the JP words.

## Checks

- A script relocated each JP object with the addresses of the exe map, and
  compared each word with the retail exe. No word differs, in `.text` and in
  the rodata of `0x80018218` (657 relocations).
- The exe was split again with the new config, by the `make` of another lane.
  In that split, each symbol of the 140 C files and of the asm has one
  definition.
- The exe was not linked, and its SHA-1 was not checked in this lane.

## Lesson

An edit of the JP exe config or of `config/symbol_addrs.jp.txt` makes the
stamp `build/jp/.split` old. The next `make VERSION=jp check-job_<img>` of
any lane then splits the exe again and removes `asm/jp/`. While other lanes
build, write these edits in one batch.

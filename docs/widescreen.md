# The wide picture

**Status:** measured (2026-12-26, US and JP), except where a line says something else. The battles have
a wide picture of 16:10, 16:9 or 21:9. The player selects it in the launcher (Configure, Screen), or with an
option:

```sh
dragon-seeds --home HOME --window --ratio 21:9
```

- The setting is `ratio` in `settings.txt`, and 4:3 is the default. `--ratio` has priority over it.
- Only `--window` with no `--input` uses the setting. So a compare with the PS1 game stays 4:3 if it does not
  ask for another ratio.

## The size of the picture

The game draws 320 x 240 with square pixels, as BoF3 does. In three US runs (the demo battle, the menus
and the shops), the GPU got only the modes `0x01` and `0x11`: 320 columns and 240 lines. The C sets
`gScreenMode` only to 1, which is 320 x 240 in `gScreenSizes`.

**Decided (owner, 2026-12-26):** the sizes of the owner's BoF3 PC port, and the battles at 16:9 first.

| Ratio | Picture | More columns at each side | State |
|---|---|---|---|
| 4:3 | 320 x 240 | 0 | The default |
| 16:10 | 384 x 240 | 32 | Ready, in the battles |
| 16:9 | 426 x 240 | 53 | Ready, in the battles |
| 21:9 | 560 x 240 | 120 | Ready, in the battles |

`native/platform/wide_select.c` has this table.

Only numbers and ideas come from the PC port. No code is copied.

**Decided (owner, 2026-12-26):** the health bars, the clock and the texts of a battle stay in the center 320
columns, with each ratio.

## How it works

- **The sides have their own memory.** The game keeps textures in the VRAM from column 320, so the picture
  cannot grow there. `gGpuSides` (`native/platform/gpu.c`) holds the columns at the left of the picture and at
  its right, 120 at most for each side. A drawing command goes there too if the drawing area has the columns 0 to 319.
- **A box over all of the picture goes over the sides too.** This is a rule of the GPU model. It covers the
  fades, the flash and the dim picture, with no change of the game C. A clear of the full width clears the
  sides.
- **The sides are on only while `JOB/VS.X` is loaded** (`native/platform/wide.c`). The other scenes are
  pictures of 320 columns, and some panels wait outside the picture. There the sides are black.
- **The floor.** `Battle_DrawArena` (US `0x800C276C`) drops each floor quad outside the picture.
  `WIDE_COLUMNS` (`include/wide.h`) moves the two limits. It is 0 on the PS1.
- **The background.** `Battle_DrawArenaStrip` (US `0x800C4318`) cuts its quads at the two edges. The retail
  quads stay as they are, and `Wide_SortStrip` adds quads for the sides only. A longer retail quad would
  move some texels in the center by one. The picture has 512 columns and repeats, so no side is empty.
- **The end of the floor.** The floor is a grid that ends near the horizon. With 21:9, a black space was
  between the background and the floor at the two edges: 16 columns and 4 lines at most, in the pictures that
  we measured. Now the last line of the background goes on for 16 lines behind the floor, only in the sides
  (`WIDE_STRIP_MORE`). The near strip of arena 1 has the same. We saw no such space with 16:10 and 16:9.
- The models and the effects need no change: they have no test of the left and the right edge.

## The size in the window

- **The full height** is the default: the picture fills the window as much as its ratio permits.
- **Whole multiples** (`whole-multiples = yes`, a checkbox on the page "Screen"): each pixel of the game has
  the same size on the screen, and the picture can have a black border. A window that is smaller than the
  picture has no whole multiple, and SDL then cuts the picture.
- **The first size of the window** is the largest whole multiple that goes on the screen, 4 at most. Before
  2026-12-26 it was always 4, and a 21:9 window (2240 columns) is too wide for a screen of 1920.

## The check against the retail game

The 320 columns in the center must not change. So the compares with PCSX-Redux are also a check of the
wide picture.

- The same input with 4:3 and 16:9: all 3,495 compared pictures have the same center, bit for bit. The
  times of the passes and the sound calls are the same. The runs were US `demo`, `tournament`, `final`,
  `pause`, `team` and `wager`, and JP `demo`, on Windows.
- The GPU words differ, because there are more polygons. The most words in one pass went from 9,873 to
  9,970. That is 40 KB, and the packet area has 84,000 bytes (`gPacketAreas`).
- `native/tests/wide_test.py` does this with the demo battle of each disc and the three ratios. In the 725 US
  and 600 JP compared pictures of each ratio, the center is the same as with 4:3.
  With 21:9, the most GPU words in one pass went from 8,572 to 9,622 (US) and from 8,600 to 9,464 (JP). The
  packet area has room for 21,000.
- `picture-test state` and `window-test` (`wide RATIO`, `whole` and `full`) need no disc.
- The longer runs above used only 16:9.
- 2026-12-26: all 226 tests pass on Windows with the two discs. All 185 tests that need no disc and no numpy
  pass in WSL with GCC, and with clang and its checks for memory and undefined behavior. The first 3,300
  vertical blanks of the demo battle of each disc have no message of these checks with 21:9.
- The 16 PS1 images still match (`tools/disc-build.sh`).

## Not done

- The scene after a battle can start with a copy of the last picture (`MoveImage`, US `0x800BD314`). The
  copy has 320 columns, so the sides go black there.

**Not checked.** The two sizes on a real screen, arena 2 with 21:9, the WDC before its last match, and most weapons and effects by eye. Nobody has played with it yet.

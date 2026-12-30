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
- **The sides are on only while `JOB/VS.X` is loaded, and in the scenes of the
  town that ask for them** (`native/platform/wide.c`). In all other parts, the sides are black.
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

## The town: persons, menus and texts at the edges

**Decided (owner, 2026-12-26):** outside the battles, the persons, the menus and the texts go to the edges of
the wide picture. The background stays 320 columns, and the sides behind them are black. No picture is
changed or added. The junk shop was the trial, and then the owner selected the other scenes.

- **A scene asks for the sides in each pass** with `WIDE_SCENE()` in its `_Run` function. In a pass with no
  such call, the sides are off.
- **An anchor moves what the game draws next.** `WIDE_ANCHOR(WIDE_LEFT)` moves the lines, boxes, polygons and
  sprites of LIBGS by the columns of one side (`Gs_MoveDrawing`, `native/platform/libgs_2d.c`). The numbers of
  the game do not change, because the scenes test them: the shop waits for `gSprites[7].x == 0`.
- **The program stops if an anchor stays set** at the end of a pass.
- **A panel that comes in from its own edge needs nothing more.** It starts outside the wide picture, as it
  starts outside the picture on the PS1.

| Scene | Goes to the left | Goes to the right | Stays in the center |
|---|---|---|---|
| All scenes with a dialogue | The text and its arrow, the menu, the help for the buttons | The person, the money, YES and NO | The background. The blue band goes over the full width. |
| Junk shop | The offered gear and its numbers, the old gear, the first item | The second item | |
| Weapon shop | The list and the numbers of the gear | The picture of the gear | |
| Clone Lab | The species, the words, the panels of the dragon, the cells of the Biobank, the name | The keyboard, the gear panel of the Biobank | The tanks, the remake |
| Training Center, muscle and special games | The text | The trainer | The games |
| Tournament | The panels of the class, the rank and the opponent | | |
| Forest | The list of the wild dragons | The numbers of a wild dragon | |
| Wager Place | The card of the selected opponent | The bet, the numbers of the opponent | The three cards |
| Home | The menu | The help for the buttons | |
| Map | The dragon and its picture, the help for the buttons | The date, the two panels with the data of the dragon | The map, its marks, the names of the places, the text at the bottom. The blue band behind this text goes over the full width. |
| Opening of a new game, and the scene after the first battle | The text | The guard and the count, YES and NO | The name entry, the dragon. The field goes on in the sides (below). |
| Storages of the home | The list, the first numbers | The picture, the other numbers, the money | EQUIP and DISCARD |

These parts keep the picture of 320 columns and black sides: the records, the options, the rest
menu, the save, the title and the movies. Their boxes are in the center, or their art fills the picture.

- **The tanks and the candles.** The game takes a tank away at the left edge of the retail picture, and the
  candles come in from the right edge. `Wide_CoverSides` draws the two sides black over them.
- **The name entry** (owner, 2026-12-26) stays in the center. Its two panels come in from the left edge and go out
  there, so they slide by the columns of one side more.
- **The picture of a training program** comes in from behind the trainer. It moves by the columns of one side
  more, so it starts behind the trainer at the new place too.
- **The dragon of the map** (owner, 2026-12-26) is a model. An anchor also moves the center of the GTE, so the
  dragon has the same shape at its new place. The game cuts it at the edges of its picture with a drawing
  area. That area now starts in the left side: `GPU_AREA_LEFT` (`native/platform/gpu.h`).
- **The blue panels of the map** are blue over the black sides too. `Wide_SortPanelSides` adds the blue of the
  first line of the dialogue band there. The light of the hour stays on the map: `Wide_CoverSides` keeps the
  sides black.
- **Some other blue panels are not visible over black.** The PS1 game subtracts red and green from the background
  there (the storages, the data of the Biobank and the list of the wild dragons). Black stays black. The texts are easy to read.

### The field of the first battle

The owner asked for this (2026-12-26): the field goes on in the sides before and after the first battle. In all other
scenes, the sides behind the persons stay black.

- **After the battle** (`JOB/O1.X`), the game shows a copy of the last picture of the battle. `Battle_EndOnePlayer`
  (US `0x800BD314`) makes the copy with `MoveImage`, and it has 320 columns. `WIDE_KEEP_SIDES` keeps the sides at
  the same time. `Load_O1` (US `0x80014E6C`) asks for them too, so they stay during the load.
- **Before the battle** (`JOB/DM.X`), the field is a flat picture of 320 columns, `DT/S0.DAT` entry 9. It was made
  from the pictures of the arena, `CD/BG/BG2.DAT`. The backdrop (entry 3) starts at column 96 and line 80. The trees
  (entry 2) start at column 180, at line 86. The mean difference is less than 1 of 31 for each color, from the top to
  line 151, on the US disc. The backdrop is at the same place on the JP disc.
- `native/platform/wide_field.c` makes the sides from these two pictures. **The grass**, from line 152, has no wider
  picture on the disc that we know of. Each side shows the grass next to it, mirrored. The program reads the disc
  of the player for this, and does not use LIBCD. So the memory and the clock of the game do not change.
- **The GPU model shows them.** `Gpu_ShowKeptSides` gives the sides these pixels at the clear of each pass, in place
  of the color of the clear. So all that the game draws goes over them, and also the fades.

**The way to the map.** Three functions run between that scene and the map: `StoryMode_EnterTown` (US `0x8001BAD0`),
`Load_Sm` (US `0x800150E8`) and `Town_Load` (US `JOB/SM.X` `0x8009FEB8`). They ask for the sides too. Without this, the
white picture had black sides for some passes, and then the map came in.

**21:9 has the places of 16:9** (owner, 2026-12-26). With the full 120 columns, the person stood over black
and the picture was not in balance. So a scene has at most 53 columns at each side (`SetSides`), and the window
shows black columns next to it. Panels come in from the edge of this 16:9 scene. The battles use all of 21:9.

**The rows of the dialogue are longer on the US disc** (owner, 2026-12-26). One half of the more columns makes
the rows longer, in full glyphs of 8 columns. The other half is free space between the text and the person.

| Ratio | More columns | Glyphs in a row |
|---|---|---|
| 4:3 | 0 | 19 |
| 16:10 | 64 | 23 |
| 16:9 and 21:9 | 106 | 25 |

- **The words of one page flow into the longer rows** when the game draws them (`WIDE_TEXT` in `Dlg_DrawText`,
  US `0x800BC434`, and `native/platform/wide_text.c`). The stored texts and the state of the dialogue do not
  change. So each page has the same words, the same time and the same button as on the PS1.
- **A page never has more rows than before**, because no row is shorter. Many pages now have two rows and not
  three. A sentence that the PS1 game cuts at the end of a page still has that cut.
- **The arrow** goes to the right with the end of the rows (`Dlg_DrawNextIcon`).
- **The JP disc keeps its rows.** They have no spaces and often no full stop between two sentences, and some
  rows cut a word. The game cannot know where to put a space.

**A button in a text.** Some US texts have free cells, and the game draws the picture of a button there: the
help of the Biobank and the two games of the training. These cells have a place in the longer rows, and the
button uses it (`WIDE_TEXT_X`).

`native/tests/wide_shops_test.py` compares each word for the GPU with 4:3, for eleven inputs on each disc. It
passes for all of them (2026-12-26, on Windows). `shops` uses the three ratios, and the other inputs use 16:9. An input with a
battle ends before the battle. The input `lab` has the scenes before and after the first battle, and the test does
not compare the words of that battle. The number of words is the same, except for the black boxes of
`Wide_CoverSides` and the blue boxes of `Wide_SortPanelSides`. Each word that differs is a place that moves by
one side, the width of a box that goes to the two edges, a glyph or a button in a longer row (US), or the
picture of a training program. The passes, their times, the sound calls and the memory card are the same.
`native/tests/wide_text_test.c` tests the flow of the words with invented texts, and it needs no disc.

We looked at each scene in the table with 16:9 on US. We looked at the training and the junk shop with 21:9.
On JP, we looked at the junk shop, the Clone Lab, the training and the tournament with 16:9.
`--picture FILE --picture-passes FIRST-LAST/STEP` writes the pictures of a run.

**The fades.** The map and the scenes fade with their sides. The load picture and the scenes of the center keep
black sides, so the sides change between black and white in one pass there.

## The size in the window

- **The full height** is the default: the picture fills the window as much as its ratio permits.
- **Whole multiples** (`whole-multiples = yes`, a checkbox on the page "Display"): each pixel of the game has
  the same size on the screen, and the picture can have a black border. A window that is smaller than the
  picture has no whole multiple, and SDL then cuts the picture.
- **The first size of the window** is the largest whole multiple that goes on the screen, 4 at most. Before
  2026-12-26 it was always 4, and a 21:9 window (2240 columns) is too wide for a screen of 1920.

### A drag of the window

Since 2026-12-28, the window always has the shape of the picture while the player drags an edge of it. The rule is
that of the owner's BoF3 PC port (DIV-0042 there). The code is `native/platform/window_drag.c`.

- **With whole multiples**, the size of the window goes from one multiple of the picture to the next. It uses the
  nearest one, so the window has no black border.
- **Without them**, the window can have each size, but it keeps the ratio of the picture.
- A side of the window gives the width. The top, the bottom and the corners give the height. The edges that the
  player does not drag stay in their place.
- The smallest size is 1x. The largest size is the one that goes on the screen without the taskbar. The BoF3 port
  has no such limit: its limit is 8x.
- A window that Windows puts on a half of the screen, a window of maximum size and the full screen do not use this
  rule. The picture is then in the center, with black borders.
- **On Linux**, SDL only keeps the shape (`SDL_SetWindowAspectRatio`). There are no steps, because the host gives no
  message for a drag. The picture still uses only whole multiples, with a black border.

**The check.** `window-test drag` checks the rule on each host. On Windows, `drag-steps` and `drag-shape` send the
message of a drag (`WM_SIZING`) to a real window, also after a new renderer. The owner
dragged the window by hand, and it is good (2026-12-30). **Not checked:** two
screens with different scales, and a window on Linux.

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
- 2026-12-26, with the wide map: all 247 tests pass on Windows with the two discs, and the 16 PS1 images match.
  We looked at the map with 16:9 on US and JP, and with 21:9 on US.
- 2026-12-26, with the opening and the field of the first battle: 254 of 256 tests pass on Windows with the two discs,
  and the 16 PS1 images match. The two tests of the CRT filter did not run: the Vulkan of the computer has no headless surface.

## Not done

- The title and its menus and the two-player menus (`JOB/DM.X`, `JOB/CM.X`, `JOB/VM.X`, `JOB/TM.X`). They stay as they are for now (owner, 2026-12-26).

**Checked by the owner, by eye.** The scenes of the town (2026-12-26). On 2026-12-30, all of these were good:

- The field before the first battle with 16:10.
- The map in the evening and at night, and with a cocoon.
- The pictures of the gift and of a title in the junk shop.
- Battles with each ratio, also arena 2 with 21:9, with the weapons and effects of these battles.
- The WDC before its last match.

**Not checked.** The two sizes on a real screen.

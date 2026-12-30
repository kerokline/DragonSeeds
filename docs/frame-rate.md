# The frame rate, and what to check before a change to the picture

Status: **measured** 2026-12-23 on the US disc (`SLUS_007.34`), in
PCSX-Redux with `tools/native/frame_rate.lua`, and from the matched C of
the main loop. Lines marked **inferred** or **guess** are not measured.
All addresses are US. JP is not measured.

## The answer

| State | Vblanks for each pass of the main loop | Rate |
|---|---|---|
| All scenes in the two runs, the battle included | 2 | 30 frames a second |
| The evade of a battle | 3 | 20 frames a second |

The game does one step of its logic for each pass. So the rate of the
logic is the same as the rate of the picture.

## The code

The main loop is `Game_Main` (`0x80012F08`, matched,
`src/main/80012F08.c`). Each pass ends with a wait, then
`GsSwapDispBuff`:

- `gNormalSpeed` (`0x800884A4`) is not 0: the loop calls `VSync(2)`, and `GsSortClear`
  clears the picture.
- `gNormalSpeed` is 0: the loop calls `VSync(3)`. It does not clear the
  picture. It sorts one box of 320 by 240 with the attribute `0x60000000`
  and the color `0x40`, `0x40`, `0x40`.

Only `Battle_EvadeCircle` (VS `0x800BCDE0`, matched) sets `gNormalSpeed`
to 0 in the matched C. It sets a count of 20 at the same time, and it
sets the word to -1 again when the count is below 0. That is 21 passes.

The meaning of the argument of `VSync` is from the PsyQ documents, as a
person remembers them (**guess**). The measurement below agrees with it.

## The measurement

The script counts the vblanks between two calls of `GsSwapDispBuff` from
`Game_Main`. The comment at the top of the script gives the two commands.

**Run 1: no window, no button, 30,000 vblanks.** The title and the demo.

- 12,435 passes took 2 vblanks. No pass took 3 or 4.
- 23 passes took more: from 8 to 1,201 vblanks, each one alone, at a
  change of scene. These are loads and movies (**inferred**: the movie
  code has its own loop, `VSync(3)` in `src/job/dm/800A89C4.c`).
- `gNormalSpeed` was not 0 in any pass.
- The same sequence came again after about 15,800 vblanks.

**Run 2: a window, a person played to a battle and one evade.**

| Passes | Vblanks | Where |
|---|---|---|
| 653 | 2 | the battle overlay in memory, `gNormalSpeed` not 0 |
| 21 | 3 | the battle overlay in memory, `gNormalSpeed` 0 |
| 2,419 | 2 | other scenes |
| 2 | 3 | other scenes, each pass alone |

The 21 passes are one run with no other pass between them. The number
agrees with the count in `Battle_EvadeCircle`. 21 passes of 3 vblanks
are 63 vblanks, about one second.

## Limits

- PCSX-Redux does not model the time of each instruction exactly. "No
  slow pass" is true for the emulator. A real console can be slower in a
  heavy frame. This is not measured.
- Run 2 has about 22 seconds of battle. The two single passes of 3
  vblanks in other scenes are not explained. The cause can be the game or
  the window of the emulator.
- The script does not know which scene is on the screen. It knows the
  mode word, one word of overlay code, and `gNormalSpeed`.
- The Training Center and the other scenes of `SM.X` are not measured.
  The open point in [`training.md`](training.md) (the unit of the muscle
  game) stays open.

## The smooth battles

Status: a trial (2026-12-26), off by default. The effects and the evade are new on 2026-12-27. The owner played
battles of the US disc with them, and they are good (2026-12-30). In the launcher, it is
"Show 60 pictures a second (trial)". The option is `--smooth-battles yes`, and the setting is
`smooth-battles = yes`.

**What it does.** The game keeps its 30 steps a second. The native build draws one more picture between two
pictures of a battle. The fighters, the effects, the camera and the arena are halfway there. In the evade it
draws two more pictures, at one third and at two thirds. The bar of a hit, the range marks, the flash of the
screen and the fade are halfway too.

**No more delay.** The game draws the picture N while the screen shows the picture N - 1 for two vertical
blanks. So the program knows N before the second one, and it shows the picture between the two there.

**How it works.**

- `include/smooth.h` has the marks in the game C: in `Battle_RunFrame`, in `Fighter_DrawBoth`, in the 12 files
  that draw the effects, in `Hud_Draw`, in `Fx_UpdateScreenFlash` and in `Fade_Update`. The PS1 build does not see them.
- `native/platform/smooth_battle.c` records the camera, each model of the fighters and the numbers of the
  arena. After `GsDrawOt`, it copies the list with no packets of these parts. The renderer draws the parts again
  halfway, and puts the new packets at the same places ("The record and the renderer", below).
- Each primitive of a fighter keeps the depth that it has in the later picture. The effects are those of
  that picture too, so a fighter does not go in front of an explosion for one picture (2026-12-27).
- Each part of an effect has a mark with its effect, its fighter, its number and its age. The program finds the
  same part in the picture before. The corners and the colors of its packet are then between the two. The part
  of the texture is that of the later picture.
- An age that is smaller than before is a new part, for example a spark that starts again. A new part stays at
  its place in the later picture.
- The shots that are models move as the fighters do.
- The flash and the fade are boxes of one color over all of the picture. Their color is halfway. If the way to
  mix changes from one picture to the next, the box stays as in the later picture.
- The bar of a hit goes one column shorter in each picture, so halfway its end is at a half of a column. The
  program gives this column half of the color of the bar. The green bar of the life jumps to its new length at
  the hit, as on the PS1.
- The renderer changes no object of the game, so there is nothing to put back (2026-12-27).

**When there is no picture between two others.**

| Case | Reason |
|---|---|
| The camera turns more than 20 degrees or moves more than 900 in one picture | It is a cut. |
| The scenes with no battle, but for those in "The smooth scenes" below | They have no marks. |

A model that moves more than 1,500 in one picture goes to its new place with no step between.

**The evade.** The game does not clear the picture there. It makes the old picture darker and draws the fighters
on it, so old positions stay as trails. Before the game draws N, the program keeps the VRAM. Each picture between
N - 1 and N starts from this copy, with one dark box, as N does. Then the VRAM of the game goes back. So
no trail changes and the count of the old positions stays the same.

**The limits of a cut** come from 4,110 steps of the camera in runs of the US disc. No turn is between 8 and 45
degrees. No distance is between 400 and 1,200.

**The evidence** (`native/tests/smooth_test.py`, both discs, the demo battle, with 4:3 and 16:9):

- With and without the option, the memory of the game, the GPU words, the pictures, the sound calls and
  the times are the same.
- 61 of 61 passes have a picture between two others, and each one is between its neighbors.
- One evade on each disc (US `story-us.txt`, passes 4,796 to 4,815, and JP `junior-jp.txt`, passes 3,013 to 3,032)
  has the same memory, GPU words, pictures, sound calls and times with and without the option. Of these 20
  passes, 19 (US) and 18 (JP) have two pictures between two others. The other three are cuts of the camera.
- The flash and the bar of a hit, in the demo battle on each disc: the gray of the picture goes 0, 66, 132, 198,
  255, 189, 123, where the game has 0, 132, 255, 123. The column at the end of the bar has a red of 82 or 99.
  The bar has 123, and the picture behind it is below 60 (`smooth_test.py`).
- The parts of the effects, in six runs with battles (demo US and JP, `junior` US and JP, `fighter-us.txt`,
  `story-us.txt`): for each kind of part, the median step in one picture is 1 to 18 pixels.

**The cost.** One more picture takes 2.5 ms, and at most 6.4 ms, on the computer of the owner (`story-us.txt`,
1,295 pictures). Each of the two pictures of an evade takes 2.0 ms, and at most 3.1 ms. For this,
`gpu.c` and `display.c` now compile with `-O2`. The demo battle with no window took 17.2 s before, and 9.4 s
now with the option off.

### The record and the renderer

Since 2026-12-27 (pilot D of [`picture-pilots.md`](picture-pilots.md)), the game and the pictures between two
others are two sides. They share only the records.

| Side | Files in `native/platform/` | Work |
|---|---|---|
| The game | `smooth_battle.c`, `arena_record.c` | It fills one record for each picture of a battle or of a smooth scene (`frame_record.h`). |
| The jobs | `picture_jobs.c` | It has the five records, the job that waits and the thread. |
| The renderer | `renderer.c`, `arena_render.c` | It draws a picture at any part of the way between two records. |

- **The record** has the camera, the models with their places, the parts of the effects, the numbers of the arena,
  the list of the packets, the VRAM, and the game RAM with the models. One record has 3.8 MB.
- **The renderer has its own library.** The build compiles the GPU, the GTE, LIBGS and the three arena functions
  of the game C one more time, with other names (`render_names.h`, `render_arena_names.h`). The code that the compares
  with the PS1 use does not change. `native/tests/renderer_test.py` reads the names in the object files. It fails if the
  renderer uses a function or an object of the game.
- **The thread.** With a window, the renderer has its own thread, and the game does not wait for it. If the renderer
  is late, the picture of the game stays, and the renderer goes on with the newest records. A run with `--input` has no
  thread. `--render-thread yes` or `no` selects it.
- **The rate.** `Renderer_Draw` takes any part of the way. But the window still shows 60 pictures a second, so a screen
  of 120 Hz or 144 Hz gets no more pictures.

**The evidence** (2026-12-27, the two discs):

- 18 runs with battles (4:3, 16:9 and 21:9) gave the same bytes as the program before this change, for each of the 5,525
  pictures between two others and for each picture of the game. The state files are the same, but for two words of
  `gPacketAreas` in two JP runs. These two words are different in each run of the old program too.
- With the thread and without it, the memory, the GPU words, the pictures, the sound calls and the times are the same,
  and so are the pictures between two others (`smooth_test.py`, the demo battle and one evade on each disc).
- ThreadSanitizer found no race in the demo battle of each disc (Linux, clang).

**The time for each picture** (US demo battle, 883 pictures, a debug build on the computer of the owner):

| | 4:3, mean | 21:9, mean | 21:9, most |
|---|---|---|---|
| The thread of the game, before this change | 2.6 ms | 3.6 ms | 6.3 ms |
| The thread of the game, with no thread for the renderer | 2.9 ms | 3.9 ms | 8.2 ms |
| The thread of the game, with a thread for the renderer | not measured | 0.15 ms | 0.35 ms |

With a window, 2 of the 883 pictures were not ready at their vertical blank. The count includes the cuts of the
camera, which have no picture.

**Not a defect of this.** The game sorts whole primitives, so a part of a dragon can show through another
part for some pictures. One example is the green neck in the orange spikes of a dragon in the demo battle.
The original pictures have it too. In 157 pictures it comes and goes 16 times, with and without the option.

**Not done.** The pictures of an animated texture change 30 times a second. The numbers do not move: the life, the
damage and the time only change their value, so there is nothing between two of them.

The plan for the other 2D scenes is in [`picture-pilots.md`](picture-pilots.md), "B. Smooth slides".

## The smooth scenes

Status: a trial (2026-12-27), off by default. It is a part of the smooth battles, and it uses the same option and the
same setting. The owner looked at the test build with the scenes of the
town (2026-12-28), and it is good. [`smooth-catalog.md`](smooth-catalog.md) lists what has no marks yet. The renderer draws these scenes from the records, as for the battles
("The record and the renderer", above). Only the GPU of the renderer has the fine picture. The GPU of the game is
compiled with no part of it.

| Scene | The function with `SMOOTH_SCENE` | What moves |
|---|---|---|
| The prologue | `src/job/dm/800A718C.c` | The text, the planet, the island and the tower |
| The special training | `src/job/sm/800D71EC.c` | The portraits, the dragon and its shot |
| The muscle training | `src/job/sm/800DB6F4.c` | The parts of the machine, the flames, the covers and the portraits |
| The row of tanks, after the player selects a dragon and a phrase | `src/job/sm/800D49EC.c` | The tanks, their creatures and their bubbles |
| The forest (2026-12-28) | `src/job/sm/800B5EDC.c` | The host, the wild dragon and its panel, the menus and the fade |
| The two shops (2026-12-28) | `src/job/sm/800C62E8.c`, `800CB25C.c` | The host, the stock, the pictures of the gear and the items, and the menus |
| The Clone Lab (2026-12-28) | `src/job/sm/800D7184.c` | The host, the numbers of the dragon, the name entry, the menus and the code of the remake |
| The new game (2026-12-28) | `src/job/dm/800A35B4.c`, `src/job/o1/8009D748.c` | The sky, the name entry, the host and the dragon |
| The tournament and the ending (2026-12-28) | `src/job/sm/800ADF18.c` | The host, the panels, the menus and the text of the ending |
| The wager place, the training menu, the home, the two storages, the map and the farewell (2026-12-28) | `src/job/sm/800AAFC0.c`, `800B8EF0.c`, `800A2C80.c`, `800A32D4.c`, `800A4D80.c`, `800A0040.c`, `800B88F8.c` | The hosts, the menus, the pictures of the fighters and the dragon of the map |
| The records (2026-12-28) | `src/job/sm/800A6804.c` | The full page, when it goes to the other page |
| The card panels of the two-player modes and of the teams (2026-12-28) | `src/job/vm/8009E290.c`, `src/job/tm/8009E1E8.c`, `src/job/cm/8009DF18.c` | The picture that waits for a card |
| The title, its menu and its options, the load of a game and the card check (2026-12-28) | `src/job/dm/8009E3A4.c`, `8009E908.c`, `8009F658.c`, `800A1624.c`, `800A0F84.c` | The fades and the pulses |
| The save (2026-12-28) | `src/job/sm/800A82FC.c` | The menu that opens, the fades and the pulses |
| The wager battle, the trade and the team battle (2026-12-28) | `src/job/vm/800A8698.c`, `src/job/tm/800A61B0.c`, `src/job/cm/800A1A94.c` | The prize of the wager battle, the fades and the pulses |

**Why these scenes need more pixels.** Most parts move by one pixel or less in a step of the game. In a picture of 320 by
240, a part that is halfway is then at the same pixel as before or after. So the program draws these scenes in a
picture with 4 times the width and 4 times the height (`Gpu_StartFine`, `native/platform/gpu.h`). Each pixel
of a texture is a square of 4 by 4 there, so the look stays the same. A part can be at a quarter of a pixel.

**Each vertical blank has a fine picture.** The game cuts the place of a slow part to a full pixel. If only each second
picture had the exact place, the part would shake. So the first vertical blank shows the picture of the game
again, with the exact places. The second one shows the picture halfway to the next one.

**The place of a part.** A place in a GPU command has 11 bits, and the other 5 bits are copies of the sign.
`Gpu_FinePlace` puts the part of a pixel, in 1/32, in these 5 bits.

**The special training has finer edges.** The program draws its dragon and its shot as models. In the fine picture, their
edges have 4 times the detail of the PS1. The battles do this only with a higher resolution ("The resolution", below).

**A thing with parts that come and go.** The face of a host is one large sprite. The game draws the open or closed eyes and
the mouth on it only in some pictures. A new part has no old place, so the eyes were 8 pixels away from the face in a halfway
picture. `SMOOTH_GROUP(x, y)` gives the place of the full thing, and each part moves by the step of that place. `Portrait_Draw` has
this mark, so it is ready for each scene that calls it.

**A panel.** A panel has a box, pictures and much text, and `Text_DrawGlyph` draws each letter with the same sprite.
`SMOOTH_SLIDE(number, x, y)` gives the place of the panel. Until `SMOOTH_SLIDE_END`, each part that the library draws is on
this panel, and it moves by the step of the panel. So the letters need no marks, and a text that changes stays on its panel. A
step of more than 40 pixels is a new place, and there the panel does not move.

**A menu that opens.** Each entry grows from a line to its full height. The corners of its packet are halfway, and
`SMOOTH_BOX` does the same for the size of a box. The last step has no halfway picture: the full entry is a sprite, and the
one before it is a polygon.

**A pulse.** A highlight goes brighter and darker at one place. `SMOOTH_PULSE(number, row)` gives the next part the color that is
halfway. When the highlight goes to another row, it has no halfway picture, so it jumps as on the PS1.

**The filters.** With the Sharp filter, the window shows all the pixels. The CRT and the Smooth filter make their look from
the lines of the PS1. For them, the window makes a picture of 240 lines: each pixel is the mean of 16.

**A late picture.** The renderer draws the halfway picture first, and then the picture N for the next step. If the
picture N is not ready when the screen needs it, the screen shows the last fine picture again ("The resolution", below).

**The threads.** The two pictures of a step have 32 times the pixels of one picture. The program keeps the commands, and up
to 16 threads draw them in 16 bands (`native/platform/workers.h`). Two cores stay free for the game and the system. The result does not depend on the number of threads.

**The cost** of the two pictures of a step, on the computer of the owner (US disc, a debug build, three runs at the same
time with a window that does not show, 2026-12-27). A step has 33 ms. The halfway picture must be ready in 16.7 ms:

| Run | The renderer, mean | The renderer, most | The thread of the game, mean | The thread of the game, most |
|---|---|---|---|---|
| `prologue-us.txt`, 4:3 | 3.2 ms | 10.6 ms | 0.14 ms | 0.53 ms |
| `training-us.txt`, 21:9 | 4.7 ms | 19.9 ms | 0.15 ms | 0.61 ms |
| `breeding-us.txt`, 21:9 | 5.8 ms | 9.9 ms | 0.17 ms | 0.87 ms |

No picture was late: 6,591 of 6,591 pictures N and 6,586 of 6,586 halfway pictures were ready at their vertical blank.

**The evidence** (`native/tests/smooth_scenes_test.py`, both discs, with 4:3 and 21:9, 2026-12-27):

- With and without the option, the memory of the game, the GPU words, the pictures, the sound calls and the times are
  the same.
- In 9 ranges of 8 passes on each disc, each picture of the game has two fine pictures.
- In each range, the step from a picture of the game to the halfway one is as large as the next step. The two medians
  differ by 19 % at most, in the row of tanks on JP. In the prologue and the shot of the special training, they
  differ by 3 % at most (US) and 5 % at most (JP).
- The threads and the faster drawing changed no pixel: 155 pictures of the prologue, the muscle training and the row
  of tanks are the same as before (US).
- With the renderer on its own thread, the pictures are the same. A run that is faster than real time can skip a
  picture N, but no picture is different.
- The first form of these scenes drew with the objects of the game. The renderer gives the same bytes for 2,508
  pictures of the game, whole and halfway (US and JP, 4:3 and 21:9).
- ThreadSanitizer found no race in the prologue (US), the row of tanks (US) and the muscle training (JP).
- The PS1 build still matches: 8 images of each disc.
- **The forest** (2026-12-28, the two discs, 4:3 and 21:9): in two slides of the host, its face moves by exactly 8 pixels from
  each picture to the next one. In the second slide, the picture of the eyes starts on the way (pass 3,814 on US, 3,374 on JP).
  With no `SMOOTH_GROUP`, the steps there are 16 and 0, and the test fails.

**The evidence for the town** (2026-12-28, the two discs, 4:3 and 21:9):

- The PS1 build still matches: 8 images of each disc.
- In the shops, the home and the name entry, the game does not change with the option. Its GPU words, its pictures, its sound
  calls and its times are the same.
- The memory is the same, but for 8 halfwords in the JP shops (pass 2,351). They are the last halfword of a `POLY_FT4`. The
  game does not write it, and the GPU does not use it. Its old value comes from the stack, and it also changes from one
  build to another with the option off. The test accepts only these halfwords (`FREE_HALVES` in `tools/native/state.py`).
- In 10 ranges of 8 passes, 5 on each disc, each picture of the game has two fine pictures. The two medians of the half steps
  differ by 8 % at most.
- The renderer took 2.0 ms for a picture in the shops and 1.8 ms in the home (US, 21:9, 4x, a debug build, no window). The most
  was 17.4 ms and 14.9 ms.

**The evidence for the last screens** (2026-12-28, the two discs, 4:3 and 21:9):

- The PS1 build still matches: 8 images of each disc.
- In the wager battle, from the title to the result, the memory of the game, its GPU words, its pictures, its sound calls and
  its times are the same with and without the option. The same is true for the training menu.
- The colors of the title pulse are halfway: the mean place is 0.52 (US) and 0.42 (JP) of the way from one picture to the next. One color can round to a neighbor.
- The prize of the wager battle and the picture of the training program move by even half steps.
- In 215 pictures of the wager battle, the trade, the team battle and the title menu, the fine picture differs from the picture
  of the game in 1.2 % of the pixels at most (16:9). The largest part is the edges of a dragon model.

**Not done.** The first picture of a host or a panel that comes in has no picture before it, so its first half step stays. The
cursors have no marks: they jump from one entry to the next one, and the owner keeps this (2026-12-29). The option menu of the town and the loading screens have no marks. The
pictures of an animated texture change 30 times a second.

## The resolution

Status: a trial (2026-12-27), 1x by default, which is the picture as before. In the launcher, it is "Resolution", from 1x to 9x.
The option is `--resolution 9`, and the setting is `resolution = 9`. 9 times 240 lines is 2,160 lines, the height of a 4K screen.

**What it does.** The renderer draws the battles and the smooth scenes with that many times the width and the height. The
game and its own picture do not change. The title, the option menu, the loads and the movies stay at 1x: they have no record. Since
2026-12-28, the town has the resolution too, because its scenes are smooth scenes. It
also works with no smooth battles. Then each step has only its whole picture. With the smooth battles, the scenes always have
4x or more, because their slow parts need it.

**The points have fractions.** The PS1 cuts each point to a full pixel. In the renderer, the GTE keeps the fraction of the last three points
(`gte_model.h`), and `ScreenPlace` of `libgs_3d.c` puts it in the packet, as for the smooth scenes. The models and the floor of the
arena use it. The effects do not. The test for the back of a triangle and the depth stay on whole numbers, as on the PS1.

**The filters.** CRT and Smooth make a picture of 240 lines first. So with them, a high number gives only softer edges. Use Sharp to
see it.

**A late picture.** If a picture is not ready, the window shows the last fine picture again, for 4 vertical blanks at most.
After that, it shows the picture of the game at 1x. An evade draws on its old pictures. If the
program skipped one of them, it starts from the picture of the game, and the trails have large pixels until they go away.

**The cost** on the computer of the owner (Ryzen 5 7600X, 6 cores, US disc, a debug build with `gpu.c` at `-O2`, no window, no other
program, 2026-12-27). A step of the game has 33.3 ms for its two pictures:

| Run | Size | One step, mean | One step, most | Steps of more than 33.3 ms |
|---|---|---|---|---|
| `demo-us.txt`, 16:9, 1x (only the halfway picture) | 426 x 240 | 3.4 ms | 6.2 ms | 0 of 1,012 |
| `demo-us.txt`, 16:9, 2x | 852 x 480 | 4.9 ms | 9.6 ms | 0 of 1,014 |
| `demo-us.txt`, 16:9, 4x | 1704 x 960 | 10.0 ms | 16.8 ms | 0 of 1,014 |
| `demo-us.txt`, 16:9, 6x | 2556 x 1440 | 19.2 ms | 32.9 ms | 0 of 1,014 |
| `demo-us.txt`, 4:3, 9x | 2880 x 2160 | 31.4 ms | 58.4 ms | 458 of 1,014 |
| `demo-us.txt`, 16:9, 9x | 3834 x 2160 | 39.1 ms | 66.9 ms | 840 of 1,014 |
| `demo-us.txt`, 21:9, 9x | 5040 x 2160 | 48.5 ms | 88.0 ms | 847 of 1,014 |
| `story-us.txt`, 16:9, 9x | 3834 x 2160 | 34.1 ms | 64.0 ms | 332 of 501 |
| `prologue-us.txt`, 16:9, 9x | 3834 x 2160 | 7.2 ms | 16.2 ms | 0 of 3,019 |
| `training-us.txt`, 21:9, 9x | 5040 x 2160 | 9.2 ms | 33.5 ms | 1 of 2,461 |
| `breeding-us.txt`, 21:9, 9x | 5040 x 2160 | 10.8 ms | 20.4 ms | 0 of 746 |

So this processor draws the scenes at 9x in time, and the battles up to 6x. It cannot draw the battles at 9x with 60 pictures a second.
The graphics card can ("The renderer on the graphics card", below).

**In a window, at the real speed** (US demo battle, 16:9, the renderer on its own thread, 60 Hz): at 6x, the window got 2,025 fine pictures of
2,028. At 9x it got only 483, and the battle changes between sharp and large pixels. So do not use 9x for battles with this processor alone.

**The evidence** (`native/tests/resolution_test.py`, both discs, 2026-12-27; the demo battle at 3x and 9x, and an evade at 5x):

- With 1x and with more, the memory of the game, the GPU words, the pictures, the sound calls and the times are the same.
- Each picture of the battle has its fine pictures, with the correct size. Made small again, they are near to the picture of the game,
  and they have no new dark lines.
- With the renderer on its own thread, the pictures are the same.

**The lines of the floor.** The first form of this had thin dark lines between the squares of the floor, which the PS1 does not show. A fine
pixel is so near to the edge of a triangle that it can round to the texel after its part of the texture. So a fine triangle now shows
only the texels of its own part (`TexelLimits`, `gpu.c`). `resolution_test.py` looks for such lines: before, 2.7 % of the pixels
were too dark (US, before the evade), and now it is 0.1 % at most.

## The renderer on the graphics card

Status: built (2026-12-27). In the launcher, it is "Draw it with". The option is `--graphics`, and the setting is `graphics`. The values are
`automatic` (the default), `processor`, `vulkan` and `direct3d12`. The code is `native/platform/fine_card.c`, on the GPU interface of SDL3.

**What it does.** The graphics card draws the fine pictures: the battles and the smooth scenes with 2x or more, or with 60 pictures a second. The
renderer sends it the same commands as to `gpu.c`, so the points, the order and the light are the same. The game and its own picture do not
use the card. The two interfaces give the same pixels.

**Automatic** takes Vulkan, then Direct3D 12, and then the processor: the first one that works. It does not take a Vulkan that runs on the
processor. A run with `--input` or `--data` and no `--graphics` uses the processor, so the compares do not depend on a driver.

**The parts of the PS1.**

- The four ways to mix, the palettes, the texture window, the dither and the texel limits of `TexelLimits` are in the shader (`native/shaders/fine.hlsl`).
- A line is a list of boxes, with one box for each pixel of the PS1, as in `gpu.c`.
- The mask bit is in a stencil. The card uses it only for a picture that tests the bit. The game does not do this.
- When a command changes the VRAM during a picture, the card gets the new VRAM before the next command.
- An evade starts from the older whole picture. This picture stays on the card.

**The limits.** The card rounds the edge of a triangle in another way than `gpu.c`, so some pixels are different. If a picture starts from an
older one and also tests the mask bit, it takes the old mask bits from the VRAM of the game. No picture of the game does this.

**The window.** The window uses the same device, so no pixel goes back to the memory of the program. For CRT and Smooth, the card first
makes the picture of 240 lines. The renderer thread draws and waits for the card. Only the thread of the window shows a picture, as
SDL asks.

**The fallback.** If the card cannot start, the processor draws. With a selected interface, the title of the window and stderr tell the player.
If the card has an error during the game, stderr tells it, the window gets a new renderer, and the processor draws the next pictures.
`gpu.c` stays the reference.

**The shaders.** `tools/native/shaders.py` compiles the HLSL files of `native/shaders/` to SPIR-V and to DXIL. It writes `fine_shaders.h` and
`crt_shaders.h`, which are in git. So the build needs no shader compiler, and a player needs no more DLL.

**In a window, at the real speed** (US disc, 2026-12-27, Ryzen 5 7600X and RTX 3060 Ti, 60 Hz, a debug build, 60 pictures a second, the
renderer on its own thread, one run for each row). "New" is the number of different fine pictures that the window showed. "One picture" is
the time of the renderer for one picture, with the wait for the card. A step has 33.3 ms for its two pictures:

| Run | Draws | Size | Pictures of the renderer | New | One picture, mean | One picture, most |
|---|---|---|---|---|---|---|
| `demo-us.txt`, 16:9, 9x | Processor | 3834 x 2160 | 1,279 | 365 | 19.2 ms | 35.9 ms |
| `demo-us.txt`, 16:9, 9x | Vulkan | 3834 x 2160 | 1,625 | 1,622 | 6.0 ms | 16.4 ms |
| `demo-us.txt`, 16:9, 9x | Direct3D 12 | 3834 x 2160 | 1,625 | 1,623 | 6.1 ms | 10.8 ms |
| `demo-us.txt`, 21:9, 9x | Vulkan | 5040 x 2160 | 1,625 | 1,622 | 5.8 ms | 10.2 ms |
| `demo-us.txt`, 16:9, 6x | Vulkan | 2556 x 1440 | 1,625 | 1,621 | 5.3 ms | 9.7 ms |
| `demo-us.txt`, 16:9, 6x | Direct3D 12 | 2556 x 1440 | 1,625 | 1,623 | 4.3 ms | 9.0 ms |
| The prologue, 16:9, 9x, CRT, full screen | Vulkan | 3834 x 2160 | 4,179 | 4,176 | 3.3 ms | 10.9 ms |
| The prologue, 16:9, 9x, CRT, full screen | Direct3D 12 | 3834 x 2160 | 4,179 | 4,177 | 3.0 ms | 11.8 ms |

- With the card, no battle went back to the large pixels of 1x after it started.
- One picture takes longer than the 0.6 ms of the pilot ([`picture-pilots.md`](picture-pilots.md)). The pilot draws one picture after the
  other. Here the card waits between two pictures, and it can then run at a lower clock (**guess**, not measured).
- The thread of the game needs 0.2 ms (Vulkan) and 0.4 ms (Direct3D 12) as the mean to give a picture to the window in the 16:9 battle.
- CRT was not measured in a battle. Its pictures of a battle were looked at, with both interfaces.

**The evidence** (2026-12-27):

- `native/tests/graphics_test.py`, both discs: the demo battle (16:9, 9x), an evade (21:9, 5x) and the row of tanks (21:9, 9x), with 60 pictures
  a second. With the card, the memory of the game, the GPU words, the pictures, the sound calls and the times are the same.
- In that test, a pixel is wrong if a color is more than 16 of 255 from the processor. At most, 0.02 % of the pixels were wrong in the
  demo battle and 0.10 % in the evade (US). In the row of tanks, it was less than 0.001 %. The two interfaces gave the same numbers.
- `fine-card-test` draws random commands with the card and with `gpu.c`: polygons, sprites, lines, mask bits, copies and older pictures. It
  needs no disc. It also makes an error of the card, and then the processor draws.
- `window-test card`, `card-smooth` and `card-crt` show a picture of the card, and then the picture after an error of the card. They pass on
  Windows in a window with both interfaces, and in WSL with Vulkan. On Windows with no window, they are skipped.
- The CRT filter gives the same bytes as before the change of its shaders (Vulkan, 15 pictures of `window-test`).
- ThreadSanitizer (Linux, clang) found no data race in the demo battle at 2x: with the processor (US), with the card (US), and with the
  card and a window (JP). It reports the order of some locks in the X11 and LLVM libraries at the start.

**Played.** The owner played several days of the game with this renderer, also with the CRT filter, and it is good
(Vulkan, RTX 3060 Ti, 2026-12-30).

**Not done.** No test on an AMD or an Intel card with this renderer, and no test on Linux with a real card (WSL draws with its processor).

## Do before a change to the picture

The smooth battles above keep the box and the old picture of the evade as they are, so they do not need item 1.
Do each item below before a change to the trails of the evade or to other scenes. None is done.

1. **Capture the VRAM for each pass of one evade.** In the evade the loop
   does not clear the picture, so the picture of each pass depends on the
   pictures before it. Three points are not known:
   - How the GPU mixes the box with the picture below it. The attribute
     `0x60000000` is read from the C. Its mix mode is a **guess**.
   - Which older picture is below the box. `GsSwapDispBuff` changes
     between two buffers, so it can be the picture of two passes before
     (**inferred**, not measured).
   - How many older positions of a fighter a person can see, and how
     fast they go away.

   A frame between two steps must not put the box on the picture again.
   If it does, the number of old positions goes up by three. The capture
   tells what the original picture is, so a new renderer has a reference.
2. **Find the code that draws with a width of 320.** Two places are
   known: the box above (`src/main/80012F08.c`) and the rectangles in
   `src/main/80017F34.c`. `Battle_DrawArena` and
   `Battle_ClipFloorToHorizon` (VS) are not read for this.
3. **Measure the frame rate of the scenes that are not measured** (the
   list in "Limits").

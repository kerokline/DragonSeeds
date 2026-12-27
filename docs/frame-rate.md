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

Status: a trial (2026-12-26), off by default. The effects and the evade are new on 2026-12-27. The owner looked
at the demo battles of the US disc before that. In the launcher, it is
"Battles at 60 pictures a second (trial)". The option is `--smooth-battles yes`, and the setting is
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
  arena. After `GsDrawOt`, it takes the packets of these parts out of the list. It draws the parts again
  halfway, and puts the new packets at the same places.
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
- It then puts back all objects of the game, the GTE, the GPU and the numbers of the packet links.

**When there is no picture between two others.**

| Case | Reason |
|---|---|
| The camera turns more than 20 degrees or moves more than 900 in one picture | It is a cut. |
| All scenes with no battle | They are 2D. |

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

**Not a defect of this.** The game sorts whole primitives, so a part of a dragon can show through another
part for some pictures. One example is the green neck in the orange spikes of a dragon in the demo battle.
The original pictures have it too. In 157 pictures it comes and goes 16 times, with and without the option.

**Not done.** The pictures of an animated texture change 30 times a second. The numbers do not move: the life, the
damage and the time only change their value, so there is nothing between two of them.

The plan for the 2D scenes is in [`picture-pilots.md`](picture-pilots.md), "B. Smooth slides".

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

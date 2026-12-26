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

## Do before a change to the picture

The native build can later draw more frames than the game makes (frames
between two steps of the logic) or a wider picture. Do each item below
before the design of such a change. None is done.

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

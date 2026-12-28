# Pilot plans: a sharper picture, smooth slides and a separate renderer

Status: **plan** (2026-12-27). Pilot D is built (see its "Status"). Four scenes have
smooth slides and a picture of 4 times the width and the height ([`frame-rate.md`](frame-rate.md), "The smooth scenes"). They
are a first part of pilots A, B and C. The owner asked for the plans, and selects a pilot for a
later session. Addresses are US. Facts about the code are read from the C in this repo, except where a line
says something else. No run was made for this page.

Pilots A and B are two features, and neither needs the other. Pilot D is the structure below them:

| Pilot | What the player gets | First step |
|---|---|---|
| A. Sharper picture | The models have more pixels: 640 x 480 in place of 320 x 240 | One battle picture at 2x |
| B. Smooth slides | The panels and persons of the 2D scenes move 60 times a second | A count of the parts that the program knows again, then the host of the forest |
| C. The two together | A slide can stop at a half of a retail pixel | After A and B |
| D. A frame record for the renderer | Nothing new at first. Then: any rate of pictures, a second thread, the graphics card | The record of a battle, on one thread |

## Rules for all pilots

1. **The retail picture stays.** The GPU model still draws 320 x 240 in `gGpuVram`, with the same words. The new
   picture is one more output. So the compares with PCSX-Redux stay valid.
2. **The game does not know.** Its steps, its numbers and its memory do not change. A mark in the game C is
   nothing in the PS1 build, as in `include/smooth.h`.
3. **Off by default.** A run with `--input` does not use the setting of the launcher. It needs the option, as
   for the wide picture.
4. A pilot that lands gets an entry in [`DIVERGENCE.md`](DIVERGENCE.md), and a test that shows rules 1 and 2.
   `native/tests/smooth_test.py` is the model for this test.

## A. Sharper picture

**Status: built for the battles and four scenes** (2026-12-27): A1 and way 1 of A2, in the renderer only, from 1x to 9x.
The graphics card draws them too ([`frame-rate.md`](frame-rate.md), "The renderer on the graphics card").
[`frame-rate.md`](frame-rate.md), "The resolution", has the design, the times and the evidence. The text below is the plan as it was
before. The points of the effects (way 2 of A2) have no fractions yet.

### What it can give

| Part | At 2x |
|---|---|
| Edges and small parts of a model | More detail. A model is points and triangles, and the pixels come last. |
| A texture that is small on the screen | More of its texels show. |
| A texture that is large on the screen | No more detail. Its texels have sharper edges. |
| Sprites, backgrounds and text | No more detail. Each pixel becomes a block of 2 x 2. |

The count of triangles does not change.

### The points have no fraction

`Project` (`native/platform/gte.c`) calculates each place on the screen with 16 bits after the point. Then
`sum >> 16` drops them, as the PS1 does. If only the grid is larger, the edges are finer, but each point still
goes from one retail pixel to the next. So the pilot has two steps, and the owner can compare them.

### Step A1: a larger grid

- Keep a second VRAM at the scale: 2048 x 1024 pixels at 2x, which is 4 MB. It holds both display buffers, and a
  copy in the VRAM works the same way there.
- Each command that writes to `gGpuVram` also writes to it: the fill, the copies, and all drawing commands.
- Read the textures and the CLUTs from `gGpuVram`. There is one exception, in "Traps".
- Pilot limits: 4:3 only, smooth battles off, and `--picture` for one pass of the demo battle.

**Check.** The retail picture and the GPU words are the same with and without the option. In a picture with only
sprites and boxes, each 2 x 2 block has one color, the color of the retail pixel. This needs no eye.

### Step A2: points with a fraction

- Keep the fraction next to each result of the GTE.
- Two ways bring points into packets:
  1. LIBGS: `native/platform/libgs_3d.c` reads `GTE_SXY0` to `GTE_SXY2` and builds the packet. All models go this way.
  2. The game C: `gte_stsxy` and the like store into a packet. 13 files of `JOB/VS.X` use the GTE themselves: the
     floor and the effects.
- Start with way 1. It is one file of ours, and the fighters are what the owner wants to see.
- A packet has no room for a fraction. Proposed: a table on the side. The key is the address of the word in the
  packet, and the entry has the whole number too. Use the fraction only if the word still has that whole number.
  `LibGpu_DrawOTag` knows the address of each word when it sends the packet.
- The retail decisions stay on whole numbers: the test for the back of a triangle (`GTE_NCLIP`) and the depth.

**Check.** Two pictures of one pass, A1 and A2, for the owner. Then a slow turn of the camera: the points must
move with less shake in A2.

### Traps

- **The game draws its own old picture.** At the end of the first battle, `Battle_EndOnePlayer` (`0x800BD314`)
  copies the picture to column `0x1C0`. `JOB/O1.X` then draws it as sprites (`src/job/o1/8009D748.c`). The sprites
  must read the second VRAM there, or the picture goes back to 1x. Proposed: a mark for each part of the VRAM that a
  drawing or a copy of a drawing made.
- **The evade** draws on the old picture. The second VRAM must keep it too.
- **The smooth battles** have a GPU of their own in the renderer (pilot D). The record gives it the VRAM of the game.
- **`DISPLAY_WIDTH_MAX` is 1024.** A picture of 21:9 at 2x has 1,120 columns.
- **`IsTooLarge` (`gpu.c`)** has the limits of the PS1. Test the retail places, not the larger ones.
- **Small triangles.** One that has no area on whole numbers is dropped, so A2 can show a small hole (**guess**).
- **Mixed points.** If one of two neighbors has fractions and the other does not, a thin line can open between
  them (**guess**). The feet of a fighter and the floor do not share points, so way 1 alone is a fair trial.
- **The CRT filter** makes its lines from the height of the picture (`crt.c`). It must still get 240 lines.
- **The dither pattern** can follow the retail pixels or the new ones. The owner selects by eye.

### Cost

Four times the pixels at 2x, and 16 times at 4x. The time is not measured. For comparison: one more picture of
the smooth battles takes 2.5 ms, and 6.4 ms at most, on the computer of the owner ([`frame-rate.md`](frame-rate.md)).
Measure A1 before any work on a higher scale.

## B. Smooth slides

**Status: B0 is done, and B1, B2 and the other scenes are built** (2026-12-28). "Step B0" below has the count, and [`frame-rate.md`](frame-rate.md),
"The smooth scenes", has the scenes. B3 was built with the row of tanks (2026-12-27).

### The rule

The game keeps its 30 steps a second. For the second vertical blank, the program draws each part that slides
halfway between its last two places. The art is the real art, and no pixels are mixed. This is the design of the
smooth battles, so there is no more delay ([`frame-rate.md`](frame-rate.md), "The smooth battles").

**Rejected: half steps in the game itself.** The idea was to move each slide by half of its distance, two times.

- Each count of frames would end in half of the time. The logic does one step for each picture.
- An odd step loses a pixel: half of 5, rounded down, is 2, and 2 + 2 is 4.
- Scenes wait for an exact place, for example `gSprites[7].x == 0` (`src/job/sm/800CBDB8.c`).
- The retail C must match.

The drawing at a halfway place gives the same picture for a slide with a constant speed.

### Which slides need 2x

| Slide | Step in retail pixels | At 1x | At 2x |
|---|---|---|---|
| Host of the forest | 16 | Exact | Exact |
| Host of the tournament ([`tournament.md`](tournament.md)) | 2 | Exact | Exact |
| Shops, `Shop_SlideDistance` (`0x800D7080`) | 29, 27, 25 ... 1: always odd | Half a pixel off | Exact on the grid |
| Tanks of the Clone Lab, `gTankScrollStep` | 1 | No step between | Exact |

- The shops use the square of the steps that remain. The point halfway is 1/4 pixel from that curve, always. Nobody
  can see this.
- The tanks are the case that the owner described: one pixel for each two vertical blanks at 1x, and one half of a
  pixel for each vertical blank at 2x.
- At 1x, round a half in the direction of the old place. So a step of 1 looks as it does on the PS1.

### How the program knows the same part again

The battles have marks that a person wrote (`include/smooth.h`). `JOB/SM.X` has more than 450 direct calls that draw a
sprite, a box or a polygon, so the scenes need an automatic way too.

**What the BoF3 PC port found.** The owner's port has the same feature: one picture between two others, with no more delay
(<https://github.com/kerokline/BreathOfFire3PCPort>, `docs/frame-interpolation.md` and `src/render/interp.cpp`, read at
`3ec1244`). We take only its ideas. Its license is not MIT, so no code is copied. Its measurements:

| Lesson | Its place in that document |
|---|---|
| The function that draws does not help. One function draws all figures, and it stays the same when the picture of a figure changes. | Section 6, item 20 |
| The object of the game helps. A figure moves by the step of the place of its object, whole, also if its texture and its box change. On one route, 127 of 3,090 draws were wrong without this and 0 with it. | Item 20 |
| The ground needs the same. As the camera turned, its look-alike tiles took the tile next to them. The number of the map item corrected this. | Item 22 |
| The memory of an object can get another figure. Then the pair is wrong, and the step can be below the limit. | Item 24 |
| Only the look is not sufficient. Letters, the rows of a list and rows of tiles took their neighbors. | Items 3, 15 and 21 |
| A line of letters moves as one, or not at all. | Section 3, rule 7 |
| A picture with too many parts without a pair is a cut. It is shown with no movement. | Section 3, rule 8 |

That port must find most pairs from the look. Here the C gives the names, so we do not need its rules for the look.

**The proposed rule**, in this order:

1. **A mark by hand** has priority.
2. **A group with a place.** A function that draws one thing from several sprites gives the thing and its place, and
   all its sprites move by the step of that place. One mark in `Portrait_Draw` (`src/main/80017F34.c`) is sufficient for
   each scene that calls it. It is also necessary: the function draws the eyes and the mouth with the same `gSprites[6]`,
   and the eyes are not in each picture.
3. **The address of the object**, for a `GsSPRITE` or `GsBOXF` that the game draws one time in the two pictures. Its texture
   and size can change. The macros in `native/platform/psyq_api.h` can also give the file and the line of the call. That
   is good for the report of B0, but it is not part of the name: the mouth comes from two lines for its two pictures.
4. **All other parts stay** as in the later picture. An object on the stack and an object that is drawn many times
   are here, until they have a mark.

A missed pair looks as the game does now. A wrong pair goes across the screen. So the rule must prefer a missed pair.
These checks refuse a pair:

- the step is too large,
- two objects changed their places with each other,
- the scene or its state is new, because all scenes use `gSprites` again (**inferred** from the C).

A mark by hand is necessary for the tanks, which change their place in the row, and for a list that loses an entry. Text
moves as one line.

The battles keep their marks. The frame record of pilot D holds the names too.

### Step B0: count the pairs

Record the names in the saved runs of the scenes, and draw nothing new. Report for each scene the pairs, the parts with no
pair, the objects that are drawn many times, and the large steps, with the line of each call. This shows which scenes need marks. The limit for a large step comes from this report.

**The result** (2026-12-28, 14 runs on each disc), before the marks of the town. The tool now has other columns, and
[`smooth-catalog.md`](smooth-catalog.md) has what is left. `tools/native/slide_report.py` made these rows. "Paired" is an object that the game draws one time in the two pictures. "Shared" is an object that it
draws more than one time, or one on the stack. These rows are of the US disc:

| Scene | Pictures | Paired parts that move | Shared parts that move | What moves |
|---|---|---|---|---|
| `Lab_Run` | 13,010 | 5,519 | 312,782 | The tanks (they have marks), the name entry, the panels |
| `NewGame_RunScenes` | 6,450 | 1,226 | 11,336 | The name entry, the host, the cursor |
| `WeaponShop_Run` | 3,557 | 521 | 9,431 | The host, the stock and its text, 29 pixels at most |
| `JunkShop_Run` | 3,286 | 482 | 4,565 | As the weapon shop |
| `Tournament_Run` | 4,430 | 586 | 4,094 | The host and three panels, by 2 pixels |
| `Home_Run` | 1,064 | 0 | 2,200 | The cursor only |
| `Forest_Run` | 3,245 | 45 | 1,825 | The host, and the panel of a wild dragon |
| `Wager_Run` | 1,394 | 77 | 284 | The host, by 16 pixels |

- **The address of the object is not sufficient.** Most parts that move are shared: `Text_DrawGlyph` draws each letter with
  the same sprite. A line of text and a panel need the mark of a group (`SMOOTH_GROUP`).
- **40 pixels is a good limit.** All slides of the town have steps of 1 to 32 pixels. The larger steps are new places, for
  example 176 pixels when the host goes away. The town map is the exception: its steps go up to 80.
- **JP has the same scenes and the same steps.** The counts differ, because the runs differ.
- **Limits.** The count has no part that the game gives to `AddPrim` itself, and no battle. A shared part has the number of
  its call as its name, so a line that gets one more letter is not in the count.

### Step B1: the host of the forest

**Status: built** (2026-12-28), with the renderer of pilot D and the marks of the smooth scenes. So the items 1 and 2 below were
not necessary: the renderer draws in a scene with no battle, and it uses the columns of the record. The eyes and the mouth
needed `SMOOTH_GROUP`: at the second visit, the picture of the eyes starts in the middle of the slide. The text below is the
plan as it was before.

The scene is `src/job/sm/800B5EDC.c`, state 1. The word `D_8010D230[0]` goes from `0xB0` to 0 by `0x10`, so the slide
has 11 steps. `Portrait_Draw` draws the host at that place.

1. Do the two open items of `frame-rate.md`, "Do before a change to the picture", for this scene: the rate, and the
   code with a width of 320.
2. Let `smooth_battle.c` work in a scene with no battle. Now `Smooth_LastPicture` gives a picture only while `vs` is
   loaded, and a record starts with the marks of a battle.
3. Put the mark of a group in `Portrait_Draw`. All other parts stay as in the later picture.
4. Test with `forest-us.txt` and `forest-jp.txt`.

**Check.** With and without the option, the memory, the GPU words, the pictures of the game, the sound calls and the
times are the same. In each step of the slide, the host is exactly 8 pixels from its two neighbors.
The mouth and the eyes stay at their place on the face.

### Steps after B1

**Status: built** (2026-12-28). The panels did not need the automatic names of rule 3. One mark for each panel
(`SMOOTH_SLIDE`) gives its place, and the library adds each part that it draws there. The list below is the plan as it was before.

- **B2, the shops.** Odd steps, and many parts that move together.
- **B3, the tanks.** They need C to look different.
- Then the other scenes, in the order that the report of B0 gives.

### Traps

- **The tanks change their place in the row.** At the left edge, the tank and its base jump by `0x82` (130 pixels), and
  each part then stands for the next tank. The part between two pictures must not go across the screen. An age in the
  mark can tell this, as for the sparks of a battle.
- **A new part has no old place.** It stays where the later picture has it.
- **Anchors of the wide picture** move the parts too. Compare the places after the anchor.
- **The CRT filter** has a trail and lines that move with each picture. In the BoF3 port, 60 pictures a second made the
  trail longer and the lines unsteady (its item 10). Look at this in B1.
- **A late picture.** The BoF3 port shows no picture between two others after a late one (its item 18).
- **Not smooth after this:** a face that talks, a flame, and text that comes letter by letter. They have no picture
  between two others.

## C. The two together

A place between two pictures then needs a fraction, in units of the larger grid. With A2, packets already have a
table for fractions, so the slides can use the same table. Test with the tanks: at 2x, each vertical blank moves them
by one pixel of the larger grid.

On a screen of 120 Hz, a step of 2 needs quarters, which are half pixels, so 2x is needed there too. This is not part
of the pilots.

## D. A frame record for the renderer

**Status: built for the battles and four scenes** (2026-12-27): D1, D3, and the part of D2 in the renderer. [`frame-rate.md`](frame-rate.md),
"The record and the renderer", has the design, the evidence and the times. The text below is the plan as it was before.

- The owner asked for the thread before the measurement that D3 names, so that pilots A and B can use the same renderer.
- **Not done:** more than 60 pictures a second in the window (D2), most of the scenes with no battle, and the graphics card.
- `MakePicture`, `Gpu_Save` and `Gpu_PutBack` are not there now. In A, the second VRAM goes in the renderer only.

### The idea

At the end of each step, the game side gives the renderer a **frame record**: a copy that does not change again. It
has the camera, the models with their places, the sprites, the order of the drawing, and the changes of the VRAM.
The renderer keeps the last two records and draws any moment between them. The game does not wait for the renderer and
does not read its result.

The record separates the rate of the pictures from the rate of the game. A thread does not do that. It only lets the
two sides work at the same time.

### What stays together

| Part | Place | Reason |
|---|---|---|
| The game C, the clock and the PsyQ functions | One thread, as now | The game C shares its objects with no locks, and the order is fixed. More threads would make runs that differ. |
| The retail picture | With the game | It is the reference, and the game copies parts of it. |
| The sound | As now | `frame_clock.c` runs it for each vertical blank, so each run gives the same sound. |
| The larger picture and the pictures between two others | The renderer | They need only the records. |

`frame_clock.c` is the only time of the game now. It stays so.

### What is in the way

`MakePicture` (`native/platform/smooth_battle.c`) draws a picture between two others with the objects of the game. It
changes the arena objects, the state of LIBGS, the GTE, the GPU and the packets, and it calls the draw functions of the
arena in the game C again. Then it puts all back. On one thread this is safe. With two threads, the game can use the same
objects at the same time.

So the record must hold the arena as finished geometry, or the numbers and the code to make it with no object of the game.
This is the difficult part of the pilot. The pictures of the evade also start from an old picture, so the record must
name it.

### Steps

1. **D1, the record on one thread.** Put the data of a battle picture in one record, and draw the picture between two
   others from two records only. **Check:** the pictures of `smooth_test.py` are the same bytes as before. The renderer
   writes no object of the game.
2. **D2, any moment.** Draw at any part between two records, not only at one half or one third. This allows 120 Hz and
   144 Hz.
3. **D3, a thread.** Move the renderer to its own thread. If it is late, it skips a picture, and the game does not wait.
   A run with `--input` uses one thread, so a test always gives the same result. **Check:** the memory, the GPU words,
   the sound and the times of the game are the same with and without the thread.

**Do D3 only if a measurement asks for it.** One picture between two others takes 2.5 ms now, and a vertical blank has
16.7 ms. At 2x it can be about 10 ms (**guess**: four times the pixels). That is near the limit at 60 Hz, and too much
at 120 Hz (8.3 ms).

### The graphics card

**Status: level 1 is built** (2026-12-27, `native/platform/fine_card.c`). [`frame-rate.md`](frame-rate.md), "The renderer on the graphics
card", has the design, the times and the evidence. The text below is the plan and the pilot, as they were before that work.

The CPU did all of the game and all of the drawing: the points (`gte.c`) and the pixels (`gpu.c`). The graphics
card only showed the finished picture in the window, and it ran the CRT filter (`window.c`, `crt.c`).

The record is also the first step to a renderer on the graphics card. The card then gets the same record in place of
the software renderer. There are two levels:

| Level | The CPU does | The card does | Gives |
|---|---|---|---|
| 1. Triangles | The points, with their fractions (step A2) | The pixels | High scales at a low cost |
| 2. Models | The game only | The points, the light and the pixels | Also many pictures a second. The correct perspective is easier. |

Level 1 is first. It keeps the light, the fog and the order of the game. The record of D1 should keep the models
and their matrices too, so level 2 stays possible.

What the card must copy from the PS1, at each level:

- **The order.** The game sorts whole primitives and has no depth for each pixel. The card draws in the order of the list.
- **The four ways to mix.** A bit in each texel turns the mix on, so one textured triangle can need two passes.
- **The palettes.** The shader reads the index and then the CLUT. A normal filter for textures gives wrong colors.
- **The copies in the VRAM**, and the old picture of the evade.

The software model stays the reference on each computer, and the fallback if the card cannot do the work. The pictures of
two cards can differ in some pixels, so a test of the card needs limits and not the same bytes.

SDL3 has a GPU interface, and the CRT filter uses it already. So no new library is necessary.

**A pilot of level 1** (2026-12-27, `tools/native/gpu_bench`). It takes the commands of the renderer from a run, draws them with the card,
and compares each picture with the CPU. The game does not use it. The two interfaces use one shader source.

The time for one picture at 9x, as mean and most, on the computer of the owner (US disc, 70 pictures: each fourth or eighth one of the
capture). The card is an RTX 3060 Ti:

| Capture | Size | CPU, 6 cores | Vulkan | Direct3D 12 | Pixels that differ, most |
|---|---|---|---|---|---|
| The demo battle | 5040 x 2160 | 20 / 35 ms | 0.63 / 1.24 ms | 0.69 / 1.32 ms | 0.14 % |
| The story battle | 3834 x 2160 | 11 / 20 ms | 0.37 / 0.47 ms | 0.45 / 0.58 ms | 0.08 % |
| The training | 5040 x 2160 | 2.6 / 6.8 ms | 0.38 / 0.48 ms | 0.41 / 0.54 ms | 0.01 % |
| The row of tanks | 5040 x 2160 | 2.6 / 5.5 ms | 0.44 / 0.55 ms | 0.49 / 0.63 ms | 0.01 % |
| The prologue | 2880 x 2160 | 1.7 / 5.5 ms | 0.28 / 0.32 ms | 0.33 / 0.40 ms | 0.02 % |

- **The card is about 30 times as fast as the CPU in a battle.** The time has the copy of the whole VRAM to the card. Add 0.2 ms
  on the CPU to make the triangles.
- **Vulkan is 7 to 18 % faster than Direct3D 12.** That is less than 0.1 ms, so the choice is not about speed.
- **The graphics part of the processor** (AMD Radeon) draws the demo battle at 9x in 10.5 ms (Vulkan) and 9.8 ms (Direct3D 12), and
  in 16 ms and 15 ms at most.
- **The pictures of the two interfaces have the same bytes** in the picture of the demo battle that was compared. The pixels that differ
  from the CPU are lines of one pixel at the edges of texels.
- **Not in the pilot:** lines, the mask bits, and the picture of an evade that stays on the card. None of the 70 pictures has a line or a mask bit.

**OpenGL.** The GPU interface of SDL3 has Vulkan, Direct3D 12 and Metal, and no OpenGL. A drawing side for OpenGL needs its own code and
its own shaders. SDL can use OpenGL to show a finished picture, and that is a different job.

**To show a finished picture.** Now the CPU draws, and SDL copies the picture to the card. The time of this copy with a picture of
3834 x 2160 in a window (US demo battle, as the mean): Direct3D 11, the default on Windows, 1.3 ms, Direct3D 12 2.7 ms, OpenGL 7.7 ms and
Vulkan 22 ms. The last one can contain a wait for the screen (not measured apart). A renderer on the card has no such copy.

**Next step, now built:** a renderer on the card for the game, with Vulkan and Direct3D 12 as one choice, "Automatic" by default. The CPU
renderer stays as the reference and the fallback.

## The order of the pilots

Proposed: B0, B1, A1, D1, A2, and then the rest. B1 and A1 are small, and they show if the look is good. Do D1 before the smooth
slides go into many scenes, so that no more code draws with the objects of the game. After A1, the measured time tells
if D3 or the graphics card is next.

## Open decisions for the owner

1. Which pilot is first. Proposed: B0 and B1, because they use code that is there, and the result is easy to see.
2. The name of each setting in the launcher, and one switch or two for the battles and the scenes at 60.
3. After A1: is the look good with sharp models on 2D art of the retail size?
4. After A2: the dither pattern.
5. After A1: a thread (D3), the graphics card, or none of the two.

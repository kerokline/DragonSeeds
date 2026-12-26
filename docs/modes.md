# Game modes, the overlay that each mode loads, and four exe functions

Status: **measured** 2026-12-20 on the US disc (`SLUS_007.34`), from the
matched C in `src/main/` and the disassembly in `asm/us/` (splat output,
not in git). Lines marked **inferred** or **guess** are not measured.
All addresses are US. An overlay address is valid in its own overlay
only. JP is not checked, except where a line says so.

This doc answers the open question of [`text.md`](text.md) ("which game
mode loads each `JOB/*.X`").

## The answer

| Mode | Overlay | Who sets the mode |
|---|---|---|
| 2 | `DM.X` (title, load, new game) | the exe at start (mode 0, then 1, then 2), and every "back to title" |
| 3 | `DM.X`, then `VS.X`, `O1.X`, `SM.X`, and `VS.X` for each town battle | DM `0x800A1624` (load a game) and DM `0x800A0F84` (new game) |
| 4 | `VM.X`, and `VS.X` for each battle | the DM title menu `0x8009E908`, item 2 |
| 5 | `CM.X`, and `VS.X` for each battle | the DM title menu `0x8009E908`, item 3 |
| 6 | `TM.X` | the DM title menu `0x8009E908`, item 4 |

The mode numbers 4, 5 and 6 are in the DM data words `0x800AFCAC`,
`0x800AFCB0` and `0x800AFCB4` (each `0x10000 + mode`). Mode 3 is in
`0x800AFCA4`.

## The mode word and the mode table

The mode is the s16 at `0x8008A780` (exe). The s16 after it
(`0x8008A782`) is 1 when the mode starts, and the mode clears it after
its setup. The code writes both at one time, as `0x10000 + mode`.
Each other state word in this doc has the same shape.

The main loop (`0x80012F08`, matched) calls `gModeFuncs[mode]` each
frame. The table has 8 entries:

| Mode | Function (exe) | What it does |
|---|---|---|
| 0 | `0x8001BDA4` | Clears the two words at `0x80093858`, then sets mode 1 |
| 1 | `0x80015068` | Sound setup (`SsUtSetReverbType(5)` `0x80026F50`, `SsUtReverbOn` `0x80027130`, volumes), then mode 2 |
| 2 | `0x8001B878` | Runs the DM table by the DM state word (below) |
| 3 | `0x8001BDC8` | Runs the story table by `0x8008A960` |
| 4 | `0x8001BE2C` | Runs the VM table by `0x8008A988` |
| 5 | `0x8001BE90` | Runs the CM table by `0x8008A94C` |
| 6 | `0x8001BEF4` | Runs the TM table by `0x8008A970` |
| 7 | `0x8001BF58` | Clears its start flag and does nothing else. No store of 7 to the mode word was found |

The main loop writes `0x10000` (mode 0) at start. On US only, it also
writes mode 0 when `0x8008648C` is not 0 (a soft reset, see
`0x80013B54` below).

## The loaders

Each loader is a state of a mode table. It reads one file to the overlay
base (`File_Load` `0x800168F4`, with the name and `gOverlayBase` (`0x80010140`)). `File_Load`
returns only when the read is done. Then the loader tests
`File_ReadSync(1) == 0` (`0x80016A98`), which is true at once, and sets the
next state (read in the matched C, 2026-12-21). On US
only, each loader also writes a number to `0x8008A948`. Only
`0x80013B54` reads that number.

| Loader (exe) | File | Name string | Next state | Writes `0x8008A948` (US) |
|---|---|---|---|---|
| `0x80014FE8` | `JOB\DM.X` | `0x800100C0` | DM state 1 | 0 |
| `0x80014E6C` | `JOB\O1.X` | `0x800100CC` | story state 5 | 1 |
| `0x800150E8` | `JOB\SM.X` | `0x800100D8` | story state 8 | 1 |
| `0x80015188` | `JOB\VM.X` | `0x800100F4` | VM state 2 | 2 |
| `0x8001520C` | `JOB\CM.X` | `0x80010100` | CM state 2 | 3 |
| `0x80015290` | `JOB\TM.X` | `0x8001010C` | TM state 1 | 4 |
| `0x80015314` | `JOB\VS.X` | `0x80010118` | (returns 1 when done) | not written |

`0x80014E6C` also draws two full-screen sprites, after the read. The
`0x800150E8` loader prints a debug line (`0x800100E4`) when the read is
done.

The VS loader is a function that returns a value. Four small states call
it: `0x8001B948` (DM), `0x8001BA18` and `0x8001BAFC` (story),
`0x8001BBF0` (VM) and `0x8001BCE0` (CM). Each sets `0x8008A748 = 1` on
its first frame, and goes on when the loader returns 1.

The battle runs in a state that calls VS `0x800B9644` each frame until
the s16 `0x80084344` is not 0. These states are `0x8001B9A0` (DM),
`0x8001BA70` and `0x8001BB54` (story), `0x8001BC48` (VM) and
`0x8001BD38` (CM). Each then calls `0x800139F8`.

## Mode 2: the DM table

State word `0x8008A950`. Table `gDmModeFuncs`, 14 entries:

| State | Function | What it is |
|---|---|---|
| 0 | `0x80014FE8` (exe) | Load `DM.X` |
| 1 | DM `0x8009DD84` (`Title_Load`) | The first call after power-on sets state 13. A later call loads the pictures and the music. Then it sets state 7 when `0x8009385C` is not 0, else state 2 |
| 2 | DM `0x800A718C` (`Prologue_Run`) | The prologue: a CD audio track, and four pictures with text that scrolls. Its end sets state 6 |
| 3 | DM `0x8009DF50` (`Demo_SetupBattle`) | Sets up the demo battle (below), then state 4 |
| 4 | `0x8001B948` (exe) | Load `VS.X` |
| 5 | `0x8001B9A0` (exe) | Run the battle. Then state 0 (reload DM) and `0x80093858 = 1` |
| 6 | DM `0x8009E3A4` (`Title_Run`) | The title screen. Start (`0x800`) runs a test of the memory cards, then state 7. After 900 frames with no press it sets state 2 or 3, in turn |
| 7 | DM `0x8009E908` | The title menu (below) |
| 8 | DM `0x800A1624` | Load a game ([`game-start.md`](game-start.md)) |
| 9 | DM `0x800A0F84` | Memory-card check before a new game |
| 10 | DM `0x8009F658` (`Title_Options`) | Three rows. Rows 0 and 1 open the exe option menu (`OptMenu_Run` `0x8001BF7C`) on option set 0 or 1. Row 2 and the cancel button go back |
| 11 | DM `0x8009FE88` (`Debug_ViewModels`) | A model viewer. "Debug" is **inferred**: no US menu item reaches it (below) |
| 12 | DM `0x800A06CC` (`Debug_ViewDragons`) | A viewer for dragons and gear. It uses the gear and ranked-opponent name tables. "Debug" is **inferred**, as for state 11 |
| 13 | DM `0x800A6DF0` (`Movie_PlayLogo`) | Plays a movie until it ends or a button in `0x840` is pressed. Then mode 2, state 0 |

States 2 to 5 are a loop with a battle in it. `0x8001B878` sets
`0x80093858 = 1` when a button in mask `0x840` is pressed in states 2 to
5 (US; JP tests `0x800` only). When that word is 1 and the state is 2,
it sets state 6. **inferred**: states 2 to 5 are an attract demo with a
demo battle, and a button press goes to the title.

`Demo_SetupBattle` (`0x8009DF50`) sets up the demo battle (read in the
matched C, 2026-12-21). It picks two different entries from a list of 12
dragons and gives them random stats. It picks one of three stage values,
and writes 3 to the battle mode `0x80084342`.

Odd, a probable error in the original code: `Demo_SetupBattle` looks up the
gear values of the second dragon with the gear numbers of the first dragon.
So the second dragon can fight with values that are not from its own gear.

The title menu `0x8009E908` (matched) stores the chosen item in
`gTitleItem[0]` (`gTitleItem` is `0x80092138`) and acts on it:

| Item | Action |
|---|---|
| 0 | DM state 8 (load a game) |
| 1 | DM state 9 (new game, after the card check) |
| 2 | mode 4 (VM). Copies `gOptionSets[1]` (`gOptionSets` is `0x80086490`) to `gOptions` (`0x80088690`) |
| 3 | mode 5 (CM). Copies `gOptionSets[1]` to `gOptions` |
| 4 | mode 6 (TM) |
| 5 | DM state 10 |
| 6 | DM state 13 |
| 7 | DM state 11 |
| 8 | DM state 12 |
| 100 (the cancel button) | DM state 6 (the title screen). US only. On JP, each other value sets state 12 |

Item 5 is the options. The items come from the grid `gTitleItemGrid`
(`0x800AFE08`). Items 6, 7 and 8 are in rows 4 to 6, and the US cursor stops
at row 3. So no US menu item reaches states 11 and 12, and state 13 runs
only at the first start (read in `0x8009E908`, 2026-12-21).

## Mode 3: the story table

State word `0x8008A960`. Table `gStoryModeFuncs`, 11 entries:

| State | Function | What it is |
|---|---|---|
| 0 | DM `0x800A713C` | Sets state `gStoryStartWords[gTitleItem & 1]`: 6 when the title item was 0 (load), 1 when it was 1 (new game) |
| 1 | DM `0x800A35B4` | The first scenes of a new game ([`game-start.md`](game-start.md)). Ends with state 2 |
| 2 | `0x8001BA18` (exe) | Load `VS.X` |
| 3 | `0x8001BA70` (exe) | Run the battle, then state 4 |
| 4 | `0x80014E6C` (exe) | Load `O1.X` |
| 5 | O1 `0x8009D748` | One story scene. Ends with state 6 |
| 6 | `0x8001BAD0` (exe) | `0x8008A998[0] = 0x10001` (SM scene 1, the town map), then state 7 |
| 7 | `0x800150E8` (exe) | Load `SM.X` |
| 8 | SM `0x8009FDD4` | The town. SM sets state 9 to start a battle |
| 9 | `0x8001BAFC` (exe) | Load `VS.X` |
| 10 | `0x8001BB54` (exe) | Run the battle, then state 7 (reload SM) |

So a new game goes: DM scenes, a first battle, the `O1` scene, the town.
A loaded game goes to the town map at once.

## Modes 4, 5 and 6: the two-player tables

| Mode | State word | Table | States |
|---|---|---|---|
| 4 | `0x8008A988` | `gVmModeFuncs` | 0 `0x8001BBC0` (`0x8008A998[0] = 0x10001`), 1 load `VM.X`, 2 VM `0x800A8698`, 3 load `VS.X`, 4 run the battle, then 1 |
| 5 | `0x8008A94C` | `gCmModeFuncs` | 0 `0x8001BCBC` (`0x8008A998[0] = 0x10001`), 1 load `CM.X`, 2 CM `0x800A1A94`, 3 load `VS.X`, 4 run the battle, then 1 |
| 6 | `0x8008A970` | `gTmModeFuncs` | 0 load `TM.X`, 1 TM `0x800A61B0` |

After each battle the exe loads the overlay again. The overlay's step 0
then copies the step from `0x8008A998[0]`, so the overlay goes on where
it stopped. [`two-player.md`](two-player.md) has the steps.

To go back to the title, an overlay writes mode 2 and DM state 0
(`0x10002` and `0`). DM `0x8009F658`, `0x8009FE88`, `0x800A06CC`,
`0x800A6DF0`, CM `0x8009D950`, `0x800A0D18`, TM `0x8009DB38`,
`0x800A2F60` and VM `0x8009DB30`, `0x800A595C` do this.

## The four exe functions

### 0x80015388: the pad update

`Pad_Update`, proposed. A leaf, 102 instructions. The main loop calls it
each frame with the two receive buffers `gPadBuffers` (port 1) and
`gPadBuffers + 0x22` (port 2). DM `0x800A6DF0` also calls it.

For each port, when byte 0 of the buffer (the status) is 0, the held
word is the inverted bytes 2 and 3 (`~(b2 << 8 | b3) & 0xFFFF`). When the
status is not 0, the held word is 0.

| Address | Proposed name | Holds |
|---|---|---|
| `0x8008A89C` | `gPadHeld` | Port 1 held in bits 0-15, port 2 held in bits 16-31 |
| `0x8008A8A0` | `gPad2Held` | Port 2 held |
| `0x8008A938` | `gPadPressed` | New presses of the combined word: `(held ^ oldHeld) & held` |
| `0x8008A93C` | `gPad2Pressed` | New presses of port 2 |
| `0x8008A940` | `gPadRepeat` | Port 1 repeat in bits 0-15, port 2 repeat in bits 16-31 |
| `0x8008A944` | `gPad2Repeat` | Port 2 repeat |
| `0x8008AA08`, `0x8008AA0C` | `gPadRepeatTimer`, `gPad2RepeatTimer` | One countdown for each port |

Repeat rule: a new press fires the repeat word at once and sets the
timer to 20. While a button of that port is held, the timer counts down.
At 0, the repeat word is the whole held word, and the timer is set to 4.
So a held button repeats after 20 frames, then every 4 frames.

Bits after the inversion: `0x1000` up, `0x2000` right, `0x4000` down,
`0x8000` left, `0x800` Start, `0x100` Select. **inferred**: the low byte
is L2, R2, L1, R1, triangle, circle, cross, square, from `0x01` to `0x80`.
This is the standard PS1 order. It fits `0x40` as the US confirm button.

Odd: in the port-1 error path, the old held word is loaded before the
store of 0. So that path still makes edges against the old value.

### 0x80013B54: the controller-disconnect pause (US only)

`Pad_DisconnectPause`, matched (`src/main/80012F08.c`). 783 instructions. The US main loop
stores its return value in `0x8005ACA8`. The JP main loop does not call
it, and JP has no twin. When the value is 1, the frame counter
`0x8008A774` does not advance, and many timers in DM, CM, TM and VM
stop. So `0x8005ACA8` is the US pause flag (proposed `gPadPaused`).

Gate: it returns 0 when `0x8008A948 == 0` or when the byte `0x800884C0`
is not 0. `0x8008A948` is written by the loaders (table above), by DM
`0x8009E908` (5 on menu setup, and 0, 1, 2, 3, 4 or 6 for each item) and
by DM `0x8009F658` (6 and 7). `0x800884C0` is set to 1 when a mode change
starts. It is `gNowLoading`: while it is 1, `Load_DrawNowLoading`
(`0x80014A8C`) shows the loading sign. `Fade_Update` (`0x80014790`) sets it
to 0 when a fade-in runs.

Which ports it checks: port 1 only when `0x8008A948` is 1, 5 or 6. Both
ports when it is 2, 3, 4 or 7. So VM, CM and TM need two controllers.

A port is "bad" when its type is not 2, 4, 5 or 7. The type is the high
nibble of byte 1 of the receive buffer (`0x8005AC50`, written by the main
loop). **guess**: these are the standard PS1 pad IDs, with 4 the digital
pad and 7 the analog pad.

State word `0x8008A738`, the first word of `{state, cursor,
confirmCursor, padIndex}`, the struct of matched `0x80014E48`. Logic jump
table `0x80010068` (8 entries). Draw jump table `0x80010088` (6 entries,
index `state - 2`).

| State | What it does | Next |
|---|---|---|
| 0 | Cursor 0, confirm cursor 1 | falls into 1 |
| 1 | Idle. Returns 0 | 2 when a port is bad |
| 2, 3 | Returns 1 and draws one panel for each bad port | 4 when no port is bad |
| 4 | Cursor 0, confirm cursor 1 | falls into 5 |
| 5 | Returns 1. Up or down toggles the cursor. Start or cross (`0x840`) confirms | 2 when a port is bad. On confirm: 100 for item 0, 6 for item 1 |
| 6 | Cursor 0, confirm cursor 1 | falls into 7 |
| 7 | Returns 1. Left or right toggles the confirm cursor. Cross only (`0x40`) confirms | 2 when a port is bad. On confirm: item 0 sets `0x8008648C = 1` (soft reset) and `0x8005AC48 = 0`, then 100. Item 1 goes to 4 |
| 100 | Clears all pressed and repeat words. Returns 0 | 0 |

When it returns 1, it also clears all held, pressed and repeat words
(`0x80013F44`). So the game gets no input while it pauses.

Rules for a player (measured):

- When a needed controller is pulled out, the game stops and shows a
  panel for each missing port.
- When it is back, a menu has two items: go on, or quit. Quit asks again.
  Its default is "no". "Yes" resets to the title.
- Only the pad that came back last works the menu (`padIndex`, set from
  the last-frame flags `0x80084338`).
- The menu has no cancel button.

VS `0x800BE954` opens this menu directly for pad 1 (`0x80014E48(0)`)
when `0x80084342 == 0`. That value is the first battle of a new game: DM
`0x800A35B4` writes it in its state 40.

### 0x80017104: pose and draw one model

`Model_PoseAndDraw`, proposed. 838 instructions. Arguments: `(anim,
frame, model, unused, slot)`. The fourth argument is not read. Callers:
exe `0x80019E44` and VS `0x800BFFF4`.

- It reads the root bone index R from the model. The root takes its
  rotation and translation from a per-anim table of 12-byte entries.
- Parts R+1 to R+N+1 take a rotation only. Their matrices go to
  `0x8008C8B0` (an array of 0x20-byte matrices, by bone).
- A list of joint records (6 u16 each) does the forward kinematics. The word
  at `0x8008D690` is the number of records, and `0x8008D6E8` holds the pointer
  to them (the matched C, `src/main/80017104.c`, round 14). The list does the
  forward kinematics with `RotMatrixZYX`, `TransMatrix` and `RotTrans`
  ([`sdk.md`](sdk.md)). Joint positions go to `0x8008D030`, `0x8008D210` and
  `0x8008D3F0` (x, y, z, `s32[2][60]`).
- It sorts objects 0 to R of `0x8008BB58[slot]` (0x640 bytes for each
  slot, set up by `0x80019B74`) into the ordering table.
- Object R is placed on the ground at (x, 0, z), and its X and Z are
  scaled by the height of the root. **guess**: a ground shadow.
- Special case: `anim == 8` with a VS state (`0x800EE5B8[slot]`) takes 4
  joint positions from a fixed table in the model. This exe code reads a
  VS address.

### 0x8001A1E4: the choice box

`Menu_DrawChoiceBox`, proposed. 272 instructions. Arguments: `(cursor,
labelRow, count)`. It draws a box of 1 or 2 rows at the right of the
screen, with a frame sprite, a label sprite (u and v from `0x8005228C`)
and a filled box for each row.

State word `0x80092148`, the first word of `{state, timer, result}`.
State 0 clears the timer. State 1 opens the box in 9 steps of vertical
scale (table `0x800522AC`). The timer does not advance while
`0x8005ACA8` is not 0. Any other state is "open": the row at `cursor`
gets a red half-transparent box, and other rows a black one. It returns 1
when the box is open, and also stores the result in `0x80092150`.
`0x8001ACAC` (matched) resets the box.

Callers: DM `0x800A35B4` (at `0x800A5190`) and 15 places in SM.

## Not done

- JP: the mode table and the loaders are not compared. JP loaders do not
  write `0x8008A948`, and JP has no `0x80013B54`.
- The images of the disconnect panels.

## For a matching try

Round 14 matched `0x80015388`, `0x80017104` and `0x8001A1E4` on both
discs, and the pilot of 2026-12-21 matched `0x80013B54`. The scores in
this table are from before those matches. In `0x8001A1E4`, the sprite
block and the box block are both inlined helpers
(`drafts/notes/r14-x7.md`).

| Function | Instr. | Frame | Saved | Jump tables | Start from |
|---|---|---|---|---|---|
| `0x80015388` | 102 | none (leaf) | none | none | Best scores 20 and 23 differences ([`matching.md`](matching.md)). JP twin `0x80014140` |
| `0x80013B54` | 783 | `0x68` | `ra`, `fp`, `s7`-`s0` | `0x80010068` (8), `0x80010088` (6), both in `asm/us/data/main/80010000.rodata.s` | `src/main/80012F08.c`. No JP twin |
| `0x80017104` | 838 | `0x100` | `ra`, `fp`, `s7`-`s0` | none | `src/main/80017104.c`. Last score 367. JP twin `0x80016004` |
| `0x8001A1E4` | 272 | `0x58` | `ra`, `fp`, `s7`-`s0` | none | `src/main/80017F34.c`. JP twin `0x80019D24` (paired by callees, not in the JP map) |

`0x80013B54`:

- Callees: `0x80014C84` (sets `gSprite` `0x8008A800`) 13 times, and
  `GsSortSprite` (`0x80035610`) 13 times.
- Stack locals: `bad[2]` at `sp+0x30`, which the draw loop indexes, and
  the return value at `sp+0x38`.
- Each state is a case that sets fields and falls into the next case.
- It is in one file with `0x80014BAC` ([`exe-files.md`](exe-files.md)).

`0x80017104`:

- s16 loop counters.
- Matrix copies as structs by value (8 `lw`/`sw` pairs).
- Many intermediate pointers are stored to globals (`0x8008BAB0`-`BABC`,
  `0x8008C7D8`, `0x8008D608`, `0x8008D6C0`, `0x8008D6C4`, `0x8008BAD8`,
  `0x8008D698`, `0x8008D710`). Keep them as global writes.
- The 5th argument is at `sp+0x110`.

`0x8001A1E4`:

- a1 and a2 are spilled to their home slots.
- The sprite is reached through two bases (`0x80092170 + 0xB4` and
  `0x80092170`).
- The box first gets x `-0xA0` and y `-0x78`, and then the real values.
  **inferred**: an inlined box-init helper.
- The JP twin has no `0x8005ACA8` test.

Odd, for [`exe-files.md`](exe-files.md): in JP, the twin of `0x80017E1C`
(JP `0x80015EE8`) comes before the twin of `0x80017104` (JP
`0x80016004`). In US the order is the other way round. The two are one source
file, and `-O3` moves the small function (2026-12-26).

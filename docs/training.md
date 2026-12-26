# Training: the Training Center and its three programs

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`JOB/SM.X` (`asm/us/job/sm/`, splat output of the retail file) and the
matched C of the callees. The text lines were identified with the decoder
of `tools/glyphtext.py`, at the addresses that the code loads. The
virtual-battle counts are from the matched C of `JOB/VS.X`. Lines marked
**inferred** or **guess** are not measured. All addresses are US. Names
are in [`names.md`](names.md).

| Scene | Function | US address | Size | JP address |
|---|---|---|---|---|
| 15 | `Training_Run` | `0x800B8EF0` | `0x2E78` | `0x800B6C74` |
| 16 | `MuscleTraining_Run` | `0x800D71EC` | `0x15E4` | `0x800D448C` |
| 17 | `SpecialTraining_Run` | `0x800DB6F4` | `0x141C` | `0x800D876C` |

The JP addresses are from the JP scene table (`names.md`). The JP code is
not read.

## The answer in short

- The Training Center has three programs: muscle training, special-attack
  training and a virtual battle.
- The two minigames add their score to the whole part of MUSCLE or
  SPECIAL. The growth rate does not change this score.
- Only the virtual battle gives gains to `Dragon_ApplyGrowth`. The battle
  overlay `JOB/VS.X` counts them during the battle. The growth rates
  change these gains.
- Each visit costs one 3-hour step, also a visit with no training.

## Data that all three functions use

The active dragon is slot 0 of the records in the save block, at
`0x80084350 + 0x320 = 0x80084670`. Offsets below marked "record" are from
that address. Offsets marked "save" are from `0x80084350`.

| Data | Address | Use here |
|---|---|---|
| Scene state | `gSceneState` (`0x8010D1F8`), 8 words | `[0]` the map cursor, `[1]` the step (`D_8010D1FC`), `[2]` the sub-step (`D_8010D200`), `[3]` the program, 0 to 2 (`D_8010D204`). `Home_Run` and `ForestFarewell_Run` (matched) use `[0]` to `[2]` the same way |
| Work record | `D_8010D230`, words | `+0x04` line or cursor (`D_8010D234`), `+0x08` host mouth frame (`Dlg_AnimateFace` (`0x800BFC08`)), `+0x0C` frame count of an opening animation (`D_8010D23C`), `+0x10` a flag or a scale (`D_8010D240`), `+0x14` the yes/no cursor (`D_8010D244`), `+0x28`, `+0x2C`, `+0x30` the three numbers of the result screen |
| Money | save `+0x224` | The fee is subtracted here |
| Visit flag | save `+0xC50`, bit 0 | Set at each visit. Clear means the first visit |
| Return link | `gBattleCtx`, words | `[0]` the scene and `[1]` the step that `Town_Load` starts. `[2]` to `[12]` are battle parameters and results (see "The virtual battle") |
| Battle setup | `gBattleSetup`, halfwords | `[0]` a start flag, `[1]` the battle mode, `[2]` (`D_80084344`) the done flag |
| Game mode | `gStoryState` | `0x10009` starts the battle (see "The virtual battle") |

A dialogue line is drawn with `Dlg_DrawText(text, 8, 0xB0, a, b)`. The
text is a block of rows of 19 glyph codes (`0x26` bytes). The two last
arguments are the halfword offsets of a name in the block, or -1. Each
caller then waits for `gDlgTextDone` (the line is complete) and a button.

## Training_Run

`Training_Run` runs each frame. Its step is `gSceneState[1]`, and a jump
table at `0x8009DF70` has 32 cases. A step of 32 or more, in practice
100, leaves: the function sets the map cursor to 6 (the Training Center)
and the scene to `0x10001` (the town map).

When the scene starts (`D_8008A77A` not 0), the function loads
`DT\S106.DAT`, sets up the screen sprites and clears 15 words at
`D_8010D230`.

| Step | Address | What it does | Next |
|---|---|---|---|
| 0 | `0x800B91D0` | Starts a fade-in and loads `DT\AK.DAT`. Puts one picture of it in VRAM | 1 |
| 1 | `0x800B9270` | Waits for the fade (`D_8008A756` = 0) | 2 |
| 2 | `0x800B929C` | Selects the first line (see "The greeting"). Sets the visit flag and clears bit 4 of record `0x5E` | 3 |
| 3 | `0x800B9418` | The greeting. Sub-steps (table `0x8009DFF0`, 8 cases) show the welcome block `0x800F37BC` on the first visit, then the line of step 2 | 4, or leave |
| 4 | `0x800B9740` | Sets up the menu sprites | 5 |
| 5 | `0x800B981C` | Asks what to do (`0x800F4C88`) and opens the three menu items. It waits 10 frames of `D_8010D230 + 0x0C` | 6 |
| 6 | `0x800B99A0` | Cursor = 0 | 7 |
| 7 | `0x800B99E0` | The main menu. Up and down move the cursor over 3 items, with wrap. Confirm: item 0 goes to 12, item 1 to 8, item 2 to 10. Cancel goes to 8 | 8, 10 or 12 |
| 8, 9 | `0x800B9C84` | The goodbye line (`0x800F4D20`), a fade-out, then `Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0)` | leave |
| 10, 11 | `0x800B9DB8` | The explanation of the Center (`0x800F4DB8`) | 4 |
| 12 | `0x800B9E44` | Reads the fee (see "The fee"). Selects the fee line, or the line for too little money | 13 |
| 13 | `0x800B9EC0` | The fee question with a yes/no choice. Yes subtracts the fee and fades out. No, cancel, or too little money goes back to the menu | 14, or 4 |
| 14 | `0x800BA118` | Sets up the program screen | 15 |
| 15 | `0x800BA1F8` | Sub-steps (table `0x8009E010`, 6 cases): a fade-in, and the three program items open | 16 |
| 16 | `0x800BA4C8` | Cursor = the last program (`D_8010D204`) | 17 |
| 17 | `0x800BA514` | The program menu. Up and down move the cursor. The host explains the program under the cursor (table `0x800F55B8`). Confirm sets `D_8010D204` and loads the pictures of the program (4 for program 0, 4 for program 1, none for program 2). This step has no cancel | 18 |
| 18 | `0x800BA96C` | Sets up the program panel | 19 |
| 19 | `0x800BAA48` | The start line of the program (`0x800F6644[program]`). The panel grows by `0x40` each frame to `0x400` | 20 |
| 20 | `0x800BAC9C` | Cursor = 0 | 21 |
| 21 | `0x800BACDC` | A menu of 3 items. Item 0 starts (26), item 1 explains the rules (24), item 2 and cancel ask to quit (22) | 22, 24 or 26 |
| 22, 23 | `0x800BAFC4` | The quit line (`0x800F6644[program + 3]`). The panel closes | 14 |
| 24, 25 | `0x800BB148` | The rules (`0x800F6644[program + 6]`) | 18 |
| 26, 27 | `0x800BB220` | A fade-out. For program 2 it also calls `Snd_FadeBgm(1, 0, 0x10E, 0x1E)` | 28 |
| 28 | `0x800BB304` | | 29 |
| 29 | `0x800BB31C` | Program 0: scene `0x10010` (16). Program 1: scene `0x10011` (17). Program 2: sets up the battle (see "The virtual battle") | another scene, or the battle |
| 30 | `0x800BB674` | Back from the battle. Applies the gains (see "The virtual battle") and sets up the result screen | 31 |
| 31 | `0x800BB7D4` | The result screen. Sub-steps (table `0x8009E028`, 10 cases): a fade-in, a waiting line (`0x800F6668`), the three numbers, a random comment, a fade-out | leave |

So a player who pays the fee must train. Step 17 has no cancel, and the
quit choice of step 21 goes back to step 14.

### The greeting

Step 2 reads the slot 0 record in this order. "Line" is the index in the
table of 16 line blocks at `0x800F4C28`. The bytes at `0x800F4C68`, two for
each line, are the name offsets of each line.

| Test | Line | After the line |
|---|---|---|
| Record `0x00` is 0: no dragon | 1 | The player leaves |
| Record `0x03` is 0: a stage step is waiting | 2 | The player leaves |
| Record `0x6F` is 100 or more, or record `0x75` is 78 or more | 0 | The player leaves |
| The visit flag is clear | 3 | The menu |
| Record `0x2B` is 0, and bit 4 of record `0x5E` is set | 12 + record `0x2A` | The menu |
| All other cases | 4 + `Rng_Range(8)` | The menu |

Line 0 says that the dragon has no gear. Line 2 asks if the dragon is in a
cocoon. Lines 12 to 15 congratulate the player. Lines 4 to 11 are small
talk. When the visit flag is set, the welcome block is not shown.

**inferred**: record `0x6F` is the weapon and `0x75` is the reflector, and
the values 100 and 78 mean "none". The evidence: the line for "no gear"
comes from this test, the weapon list of `WeaponStorage_Run` has 100
entries and the reflector list has 78, and step 29 prints the class of
`0x6F` with the debug format `W:%d` and the class of `0x75` with `R:%d`
(`0x8009DE64`, `0x8009DE6C`).

**inferred**: record `0x2A` is the best division and `0x2B` the best rank
in it. `Tournament_Run` writes both at `0x800B0188` when a result is
better, and sets bits `0x70` of record `0x5E` at `0x800B0288` when the rank
is 0. `Nursery_MakeDragon` writes 3 and 5 as their first values. So the
host congratulates the player one time after a division win, with one line
for each division.

A "leave" from step 3 calls `Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0)` at
`0x800B972C`, as step 9 does.

### The fee

The fee is a word in `gTrainingFees`, with the stage (record `0x28`) as the
index. The table has 6 words: 10, 10, 50, 100, 100 and 100. The fee lines
at `0x800F5194` say the same amounts. When the money is less than the fee,
step 12 selects line 6, and the only choice is to go back.

The fee is paid before the player selects a program. It is the same for
the three programs.

### The menus

The sprite `gSprites[2]` (`gSprites` is `0x80092170`) draws a menu item and
`gSprites[3]` its frame. The frame of the item under the cursor uses the
palette row `0x1E7`, and the others use `0x1E6`. The u and v of each item
are two bytes of a 4-byte row: `0x800F6D64` for the main menu, `0x800F6D70`
for the programs, and `0x800F6D7C` for the program panel. Each item opens 8
frames after the one before it: `Menu_OpenScale(count, i)` gives `(count -
i) * 0x200`, `0x1000` at most, and the step writes it to the y scale.

## The virtual battle

Program 2. The host's rules line says that the dragon fights an image of
itself.

### Before the battle (step 29)

The code is at `0x800BB374`-`0x800BB670`.

1. It writes derived values to the slot 0 record. With `a` = record `0x6F`
   and `T1` = the 12-byte rows at `0x800DEC90`:
   - record `0x7C` (halfword) = the species (record `0x01`).
   - record `0x7E` (halfword) = the byte of `0x800E4694` at row = path
     (record `0x29`) and column = stage (record `0x28`). The table has 12
     rows of 6 bytes and 11 different values. **inferred**: it is the form
     number, like the form table of `JOB/VM.X` (`breeding.md`).
   - record `0x70`, `0x72`, `0x74` = `T1[a]` bytes 2, 4 and 10.
   - record `0x73` = the weapon class: 0 when `a` is below 26, 1 below 52,
     and 2 from 52 (the thresholds at `0x800E4F20`).
2. The same for the reflector, with `b` = record `0x75` and `T2` = the
   12-byte rows at `0x800DF14C`: record `0x76`, `0x78`, `0x7A` = `T2[b]`
   bytes 2, 4 and 10, and record `0x79` = the class: 0 below 16, 1 below
   36, and 2 from 36 (`0x800E4F38`).
3. It copies the whole slot 0 record, `0x82` bytes, to slot 0 of save
   block 1 (`0x80085670`). **inferred**: this copy is the opponent.
4. It writes the battle setup: `gBattleSetup` `[0]` = 1, `[1]` = 1, `[2]` =
   0, `[4]` = 0, `[5]` = 0, and byte 6 = 3. `gNowLoading` (`0x800884C0`) = 1.
5. It writes `gBattleCtx`: `[0]` = `0x1000F` (scene 15), `[1]` = 30 (the
   step after the battle), `[2]` = 4, `[3]` = 3, `[4]` = the halfword at
   `0x800F0C26`, and `[5]` to `[12]` = 0.
6. It sets the game mode `gStoryState` to `0x10009`.

**inferred**: the exe moves the game mode on. `StoryMode_LoadBattle`
(`0x8001BAFC`, matched) waits for a load and then sets mode 10.
`StoryMode_RunBattle` (`0x8001BB54`, matched) runs `Battle_RunFrame`
(`0x800B9644`) of `JOB/VS.X` each frame until `D_80084344` is not 0, then
sets mode 7. That these two are the handlers of modes 9 and 10 is inferred
from the values that they set; the mode table is not read. `Town_Load` then
starts `gBattleCtx[0]` at step `gBattleCtx[1]`: the Training Center at step
30.

In `JOB/VS.X`, `Battle_RunFrame` reads `gBattleSetup[1]`, and `Battle_Init`
(`0x800BEA9C`) tests `gBattleCtx[2] == 4` and `[3] == 3`. **inferred**: mode
1 and division 4, rank 3 mark the virtual battle. A normal tournament uses
divisions 0 to 3.

### The three gains

`Battle_EndOnePlayer` (`0x800BD314`) of `JOB/VS.X` (matched) writes them
when the battle ends:

| Word | Source in VS | Goes to `Dragon_ApplyGrowth` as | Value |
|---|---|---|---|
| `gBattleCtx[10]` (`+0x28`) | `gFighterStatus[6]` (`gFighterStatus` is `0x800EEDF8`): fighter 0, offset `0x18` | `arg4`, SPEED | **inferred**: the count of attacks that the dragon evaded. `Battle_EvadeCircle` (`0x800BCDE0`) and `Battle_CmdAttack` (`0x800BB920`) add 1 to this field of the fighter that evades |
| `gBattleCtx[11]` (`+0x2C`) | `gFighterStatus[3]`: fighter 0, offset `0x0C` | `arg5`, MUSCLE | **inferred**: the count of normal attacks that the dragon made. `Battle_CmdAttack` adds 1 for each attack, and `Battle_EvadeCircle` subtracts 1 when the other side evades it |
| `gBattleCtx[12]` (`+0x30`) | `gFighterStatus[4]`: fighter 0, offset `0x10` | `arg6`, SPECIAL | **inferred**: the count of special attacks that the dragon made, with the same subtraction. `Battle_CmdSpecial` (`0x800BBC78`) adds 1 |

The fighter records of VS have a stride of `0x24` bytes, so word 9 is
fighter 1. **inferred**: fighter 0 is the player's dragon. The VS code that
loads the fighters is not traced.

### After the battle (step 30)

At `0x800BB674`:

1. When record `0x00` is 1 and the class from `0x800E46DC` (row `path % 3`,
   column stage) is not 6, it prints `UP` and calls
   `Dragon_ApplyGrowth(1, 0, 0, 1, [10], [11], [12])`.
2. If not, it prints `EV`, writes 0 to the three words, and calls
   `Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0)`.

With mode 1, `Dragon_ApplyGrowth` adds to SPEED, MUSCLE and SPECIAL of
slot 0 (`breeding.md`, "Growth"):

- SPEED: `rate * n * 15 / 10` hundredths, with `n` = word `[10]`.
- MUSCLE: `rate * n` hundredths, with `n` = word `[11]`.
- SPECIAL: `rate * n` hundredths, with `n` = word `[12]`.

So with a rate of 1.00 (100), each count adds 1.00 to MUSCLE or SPECIAL
and 1.50 to SPEED. The step is one 3-hour step. In mode 1, slot 0 gets no
weight or HP growth for that step (`src/job/sm/800BE048.c`, the tests of
`arg0`).

### The result screen (step 31)

Sub-step 4 at `0x800BB89C` computes the three numbers:

| Word | Formula | It is |
|---|---|---|
| `D_8010D230 + 0x28` | MUSCLE rate (record `0x56`, `0x58`) × `[11]` / 100 | The MUSCLE gain, whole part |
| `D_8010D230 + 0x2C` | SPECIAL rate (record `0x5A`, `0x5C`) × `[12]` / 100 | The SPECIAL gain, whole part |
| `D_8010D230 + 0x30` | SPEED rate (record `0x52`, `0x54`) × `[10]` × 15 / 10 / 100 | The SPEED gain, whole part |

These are the same formulas as in `Dragon_ApplyGrowth`, so the numbers
show the real gains, less the fraction.

Sub-step 5 copies the template at `0x800F66DC` (4 rows of 19 codes) to the
stack. It writes two digits (`Num_SplitDigits` (`0x8001B324`)) at codes 9
and 10 of rows 0, 1 and 2. The tens digit is a space when it is 0. So a
number of 100 or more shows only its last two digits.

The template rows are labeled Muscle, Special and Speed, in that order. The
code writes word `+0x28` to row 0, word `+0x2C` to row 1 and word `+0x30`
to row 2. So each row shows the gain of its label. **read**: the matched C
of `Training_Run` (`src/job/sm/800B8EF0.c`, US, round 12) has this order.
The trace of 2026-12-20 had the words `+0x2C` and `+0x30` in the other
order, and it reported a bug in the game. That was an error of the trace.

Sub-step 6 selects a comment with `Rng_Range(8)` from the 8 blocks at
`0x800F6D44`. The comment does not depend on the result. Block 7 has the
dragon name at offset `0x26`.

## MuscleTraining_Run (scene 16)

The work record is `gMiniGame` (type `UnkAE40` in `sm.h`). The state word
is `gMuscleGameState`, with a jump table at `0x8009FC98` (11 cases).

| Field | Use |
|---|---|
| `+0x00` | The round, 0 to 2 |
| `+0x02` | The slash time, whole units (see below) |
| `+0x04` | The points of this round |
| `+0x08` | A frame count, for the host animation |
| `+0x0C` | The slash time, tenths |
| `+0x0E` | The time setting, 5 to 9. `MuscleGame_Reset` sets 5 |
| `+0x10` | The frame count of the run |
| `+0x12` | The frame count at the slash |
| `+0x14` (`D_8010AE54`) | The total points |
| `+0x16` | The host position |
| `+0x1C`, `+0x20` | Frame counts of a state |

| State | Address | What it does | Next |
|---|---|---|---|
| 0 | `0x800D72EC` | The instructions (`0x8010AE68`) and the time setting. Up adds 1 and down subtracts 1, with wrap from 9 to 5. Confirm goes on. Another button shows the next help page | 3 |
| 3 | `0x800D7784` | A line before the start (`0x8010AFE4`). One button goes back to state 0, another goes on | 0 or 4 |
| 4 | `0x800D7884` | The start line (`0x8010C0C8`). Pad mask `0x20` starts the run | 1 |
| 1 | `0x800D7A64` | The run. `+0x10` goes up by 1 each frame. Pad mask `0x20` is the slash: it keeps the count in `+0x12`. At 297 with no slash, the run stops. Both call `MuscleGame_InitResult` (`0x800D9EA4`) | 2 |
| 2 | `0x800D7B0C` | Scores the slash (see below) | 5, 6, 7 or 8 |
| 5 to 8 | `0x800D7F70`, `0x800D8020`, `0x800D80FC`, `0x800D81D8` | Show the result of the round for 30 frames. Then a button adds `+0x04` to `+0x14` and calls `MuscleGame_ResetRound`. After round 0 or 1 the round goes up and the state is 0. After round 2 the state is 9 | 0 or 9 |
| 9 | `0x800D82CC` | The total. Shows the line for `+0x14` (table `0x8009FCF8`, 31 cases), or the line "maximum" (`0x8010CB0C`) when the class is 6, record `0x00` is 2, or MUSCLE is 999. A button fades out | 10 |
| 10 | `0x800D8638` | Adds the points (see below) and leaves | town map |

### The score of a round

At the slash, `t` = `+0x12`. The code takes `s = t / 30` and
`f = (t % 30) / 3`. So `s.f` is a time with one decimal, and 30 counts
are one unit. **guess**: the unit is one second at 30 frames for each
second.

With the setting `e` (5 to 9), the points are:

| Time | Points | State |
|---|---|---|
| `e - 0.3` | 3 | 6 |
| `e - 0.2` or `e - 0.1` | 5 | 7 |
| `e` exactly | 10 | 8 |
| `e + 0.1` or `e + 0.2` | 5 | 7 |
| `e + 0.3` | 3 | 6 |
| Any other time, or no slash | 0 | 5 |

The result shows the cut of one candle for 3 points, two for 5 and three
for 10 (`MuscleGame_CutOneCandle` `0x800DD8E4`, `MuscleGame_CutTwoCandles`
`0x800DD6A4`, `MuscleGame_CutThreeCandles` `0x800DD790`, called in states 6,
7 and 8).

The five cases of the table `0x8009FCE0` give the same windows for each
setting. So the setting changes the target time only, not the points.

There are 3 rounds, so the total is from 0 to 30. The totals that three
rounds can give are 0, 3, 5, 6, 8, 9, 10, 11, 13, 15, 16, 18, 20, 23, 25
and 30. These are exactly the cases of `0x8009FCF8` that show a line. The
other cases show no line.

### The gain

At `0x800D864C`, when the class is not 6 and record `0x00` is not 2:

1. MUSCLE (record `0x42`, the whole part) += the total, 999 at most.
2. `Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0)`: one 3-hour step, no gains.
3. The scene becomes `0x10001`: the town map, not the Training Center.

The fraction of MUSCLE does not change, and the growth rate is not used.
So the minigame gives the same points to each dragon.

## SpecialTraining_Run (scene 17)

The work record is `gMiniGame` again. The state word is `gSpecialGameState`,
with a jump table at `0x8009FD7C` (10 cases). The tiles are in
`gTileCells`, 8 halfwords:

| Index | Address | Use |
|---|---|---|
| 0, 1, 2 | `gTileCells` | The cell of tile 0, 1 and 2 |
| 3 | `D_8010D0B6` | The tile that the host asks for |
| 4 | `D_8010D0B8` | The cursor cell, 0 to 11 |
| 5 | `D_8010D0BA` | The comment after a hit |
| 6, 7 | `D_8010D0BC`, `D_8010D0BE` | Counters of the result and reveal steps |

The 12 cells have their screen positions in `gTileCellPos`, two halfwords
each. The prompts ask for the red, the blue and the yellow tile, in the
order of index 3 = 0, 1, 2. Tile 0 is red, 1 is blue and 2 is yellow
(**measured** 2026-12-21, US: the mean colour of the tile picture with the
three palettes that `SpecialGame_Init` `0x800DAE4C` sets).

| State | Address | What it does | Next |
|---|---|---|---|
| 0 | `0x800DB7E8` | The start line (`0x8010C1D4`). Pad mask `0x40` goes on | 1 |
| 1 | `0x800DB940` | The shuffle (see below). Then `Rng_Range(3)` selects the tile to ask for, and `SpecialGame_FixTiles` makes the cells different | 2 |
| 2 | `0x800DBAE4` | The prompt for the tile. The four directions move the cursor (table `0x8009FDA4`, 12 cases). Pad mask `0x40` confirms | 3 |
| 3 | `0x800DC018` | Shows an effect at the cursor, with a sound from the type of the dragon (record `0x02`: sound `0x44 + type`) | 4 |
| 4 | `0x800DC148` | A fade-out | 5 |
| 5 | `0x800DC214` | `Rng_Range(3)` selects the comment. A hit when the cursor is the cell of the asked tile: `+0x04` of `gMiniGame` goes up by 1 | 6 or 7 |
| 6 | `0x800DC32C` | The hit comment, one of three lines | 0 or 8 |
| 7 | `0x800DC51C` | The miss comment | 0 or 8 |
| 8 | `0x800DC70C` | The total line | 9 |
| 9 | `0x800DC9A8` | Adds the points and leaves | town map |

After each comment, a button starts the next round. After the third
round it goes to state 8.

The type of the dragon changes the attack effect, not the tiles (read
2026-12-21). `SpecialGame_LoadEffect` (`0x800DB65C`) unpacks one of three
entries of `DT\T.A` by the type. Each entry starts with the word `0x41`,
the mark of a TMD model. State 3 gives the entry to exe `Shot_Start`
(`0x800514A4`). The tile picture is the same for all types.

### The shuffle

`SpecialGame_ShuffleTiles` (matched) moves the tiles. It takes three numbers
`Rng_Range(11)`, from 0 to 10. When two are the same, it puts one of them
in cell 11. So each move puts the tiles in random cells, not next to
where they were.

The move rate grows. With `c` = the frame count of state 1:

| `c` | A move each |
|---|---|
| 0 to 30 | 30 frames |
| 31 to 60 | 15 frames |
| 61 to 120 | 8 frames |
| 121 to 150 | 4 frames |
| 151 to 180 | 2 frames |
| 181 to 210 | 1 frame |

At 211 the shuffle stops. Only the last cells count. A move happens when
the frame count `+0x08` is a multiple of the period, so the first moves
depend on that count.

### The gain

| Hits | Points |
|---|---|
| 0 | 0 |
| 1 | 5 |
| 2 | 10 |
| 3 | 20 |

At `0x800DC9BC`, with the same tests as the muscle game, SPECIAL (record
`0x46`, the whole part) += the points, 999 at most. Then
`Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0)` and the town map. The "maximum"
line shows when SPECIAL is 999.

## What this means for a player

- Each visit costs one 3-hour step: a visit with no training, each
  minigame, and the virtual battle. A training step gives slot 0 no weight
  or HP growth.
- The fee is 10, 10, 50, 100, 100 or 100 for stages 0 to 5. It is paid
  before the program is selected, and the player cannot then leave
  without training.
- Muscle training: 3 rounds. Slash at the time that you set. Exactly on
  time gives 10, 0.1 or 0.2 early or late gives 5, and 0.3 gives 3. The
  maximum is 30 MUSCLE. The time setting does not change the points.
- Special-attack training: the tiles jump to random cells faster and
  faster. Remember where the asked tile stops. 3 rounds give 0, 5, 10 or
  20 SPECIAL.
- The minigames ignore the growth rates. The virtual battle uses them.
- The virtual battle gives MUSCLE and SPECIAL for each attack that hits,
  and SPEED for each attack that the dragon evades (**inferred**). SPEED
  gets 1.5 times the count.
- The result screen of the virtual battle shows each gain in the row of
  its label (**read** from the matched C of `Training_Run`, US).
- The host's comment after a battle is random.
- After a division win, the host congratulates you one time.

## For a matching try

### Training_Run (`0x800B8EF0`)

- 2974 instructions. Frame `0x110`. Saves `$ra` at `0x10C`, `$s4` to
  `$s0` at `0x108` to `0xF8`.
- Jump tables: `0x8009DF70` (32, the step), `0x8009DFF0` (8, step 3),
  `0x8009E010` (6, step 15), `0x8009E028` (10, step 31).
- Stack: `sp+0x10` to `0x30` are the 9 stack arguments of `Sprite_Set`
  (`0x8001AE4C`). `sp+0x38` is a buffer of 4 × 19 `u16`. `sp+0xD0` is `s32
  digits[8]` for `Num_SplitDigits`. `sp+0xF0` is one `s32` that is the loop
  counter of all loops and also the value that is given by address to
  `Num_SplitDigits`. That address use keeps the counter in memory. Declare
  one local, use it for the loops, and pass `&it`.
- Callees: `Dlg_DrawText` (20), `Snd_PlaySe` (19), `Sprite_Set` (18),
  `GsSortSprite` (`0x80035610`, 17), `Dlg_ResetText` (`0x800BF980`, 16),
  `Dlg_DrawPageIconIfMore` (`0x800BFAE4`) (13), `Fade_Start` (8),
  `Dlg_DrawPageIcon` (`0x800BFB7C`, 5), `Training_DrawProgramPicture`
  (`0x800BBD68`, 5), `printf` (`0x8004A140`, 4, debug print), `Snd_FadeBgm`
  (`0x8001A840`, 4), `Dragon_ApplyGrowth` (3), `Menu_OpenScale`
  (`0x800BFCCC`, 3), `DrawSync` (`0x80046C6C`, 3), `Num_SplitDigits` (3),
  `Tim_LoadBackground` (`0x8001ACC4`, 3), `Tim_LoadAt` (`0x8001AC08`, 3),
  `Lzss_Decode` (`0x80016AE0`, 3), `rsin` (`0x800340D0`, 2),
  `Menu_DrawChoiceBox` (2), `File_Load` (`0x800168F4`, 2), `Rng_Range` (2),
  and one each of `Dlg_AnimateFace`, `GsSortPoly` (`0x80035440`),
  `Menu_ResetChoiceBox`, `Snd_PlayBgm` (`0x8001A7B8`), `Dlg_InitWindow`
  (`0x800197AC`), `Portrait_Draw` (`0x800193DC`), `Portrait_Load`
  (`0x80019130`), `Snd_LoadBgm` (`0x800187F4`).
- Globals and proposed types: `s32 gSceneState[8]` (the matched C of
  `Home_Run` uses this form and a separate `D_8010D1FC`); the work record
  at `D_8010D230` as `s32[13]`, with `D_8010D234` to `D_8010D244` as
  separate symbols today; the save block as `u8 gSave[]` with the
  record at `+0x320`; `s32 gBattleCtx[13]`; `s16 gBattleSetup[6]`;
  `GsSPRITE gSprites[]` (fields `x`, `y`, `u`, `v`, `cy`, `mx`, `my`,
  `scaley` of elements 2 and 3); `u8 gTrainingMapPos[16][2]`; `u16 *gTrainingGreetTexts[16]`
  and the other line tables as pointer arrays; `s32 gTrainingFees[6]`;
  `u8 gTrainingMenuUv[3][4]`.
- Start from: `Home_Run` (`0x800A2C80`) and `ForestFarewell_Run`
  (`0x800B88F8`) for the step and sub-step `switch` and the fade calls;
  `WeaponShop_Greet` and the other matched `_Run` steps for the
  `Dlg_DrawText` and `Dlg_DrawPageIconIfMore` pattern.
- Odd: three US-only tests of `gPadPaused` (`0x800B9954`, `0x800BA424`,
  `0x800BAB9C`). JP does not test it (`discs.md`). The `0x8009DF70` table
  has a default that jumps past the switch at `0x800BBCAC`. Many cases end
  with a jump into the middle of another case (targets `0x800B94D8`,
  `0x800B949C`, `0x800B9E28`, `0x800BA078`, `0x800BA088`). **inferred**:
  GCC made these from shared tails. Write each case in full first, and use
  `goto` only if that does not match.

### MuscleTraining_Run (`0x800D71EC`)

- Matched in round 10: `src/job/sm/800D71EC.c`.
- 1401 instructions. Frame `0x38`. Saves `$ra` at `0x34`, `$s4` to `$s0`
  at `0x30` to `0x20`.
- Jump tables: `0x8009FC98` (11, the state), `0x8009FCC8` (5, the setting
  in state 0), `0x8009FCE0` (5, the setting in state 2), `0x8009FCF8` (31,
  the total in state 9).
- Callees: `Snd_PlaySe` (13), `Dlg_ResetText` (9), `MuscleGame_DrawTarget`
  (`0x800D8FC0`, 5), `MuscleGame_SetDigits` (`0x800DA930`, 4),
  `MuscleGame_ResetRound` (4), `Dlg_DrawPageIcon` (4), `Dlg_DrawText` (4),
  `MuscleGame_StepFlames` (`0x800D8C38`, 3), `Portrait_Draw` (3),
  `MuscleGame_InitResult` (2), `MuscleGame_DrawCover` (`0x800D9064`, 2),
  `MuscleGame_DrawBackground` (`0x800D8F40`, 2), `MuscleGame_DrawCandles`
  (`0x800D87D0`, 2), `Snd_StopSe` (`0x8001A760`, 2), `Fade_Start` (2), and
  one each of `MuscleGame_CutOneCandle`, `MuscleGame_CutThreeCandles`,
  `MuscleGame_CutTwoCandles`, `MuscleGame_SetTimeDigits` (`0x800DAC10`),
  `MuscleGame_Init`, `MuscleGame_ClearRound` (`0x800D95F4`),
  `MuscleGame_Reset`, `MuscleGame_DrawSlashIcon` (`0x800D9168`),
  `MuscleGame_DrawConfirmIcon` (`0x800D90E4`), `MuscleGame_DrawResult`
  (`0x800D8924`), `Sprite_Init` (`0x800D6FCC`), `GsSortSprite`,
  `Snd_FadeBgm`, `Dragon_ApplyGrowth`.
- Globals: `UnkAE40 gMiniGame` (`sm.h`), but the code also uses the fields
  as the separate symbols `D_8010AE44`, `D_8010AE4E`, `D_8010AE54`,
  `D_8010AE58`, `D_8010AE60`. `s32 gMuscleGameState`. `u8 gMuscleTextPage` (help
  page). `u16 gMiniGameQuietFaces[]`, `gMiniGameTalkFaces[]` (host frames). The class table
  `u8 gTrainingClassTable[3][6]` (`gTrainingClassTable` is `0x8010D098`) has
  the same bytes as `0x800E46DC`.
- Odd: the host frame index is `count % 30` in one place and `count % 60`
  in another (`0x800D7688`, `0x800D76C4`).

### SpecialTraining_Run (`0x800DB6F4`)

- Matched in round 10: `src/job/sm/800DB6F4.c`.
- 1287 instructions. Frame `0x30`. Saves `$ra` at `0x2C`, `$s2` to `$s0`
  at `0x28` to `0x20`.
- Jump tables: `0x8009FD7C` (10, the state), `0x8009FDA4` (12, the cursor
  cell).
- Callees: `Snd_PlaySe` (16), `SpecialGame_DrawRound` (`0x800DCE64`, 6),
  `Dlg_ResetText` (6), `Dlg_DrawText` (6), `Portrait_Draw` (5),
  `SpecialGame_DrawTiles` (`0x800DCB10`, 4), `Fade_Start` (4),
  `SpecialGame_DrawCursor` (`0x800DCC68`, 2), `Rng_Range` (2), and one each
  of `SpecialGame_DrawStartIcon` (`0x800DD65C`), `SpecialGame_DrawPickIcon`
  (`0x800DD614`), `SpecialGame_DrawBackground` (`0x800DD594`),
  `SpecialGame_DrawTextBox` (`0x800DD54C`), `SpecialGame_FixTiles`,
  `SpecialGame_ShuffleTiles`, `SpecialGame_DrawHitTile` (`0x800DD1B8`),
  `SpecialGame_DrawTotal` (`0x800DCF14`), `SpecialGame_DrawBoard`
  (`0x800DCD7C`), `SpecialGame_LoadEffect`, `SpecialGame_ClearRound`
  (`0x800DB624`), `SpecialGame_Init`, `SpecialGame_Reset`,
  `Dlg_DrawPageIconIfMore`, `Shot_Update` (`0x80051548`), `Shot_Start`,
  `File_Load`, `Snd_FadeBgm`, `Snd_StopSe`, `Dragon_ApplyGrowth`.
- Globals: `s32 gSpecialGameState`; `s16 gTileCells[8]` (the matched C of
  `SpecialGame_Reset` and `SpecialGame_ShuffleTiles` already uses this form); the work
  record as for the muscle game, with `D_8010AE56` and `D_8010AE5C` as
  field symbols; `GsSPRITE D_8010DBC0[]` (the tiles); `u8 D_80084672` (the
  type, record `0x02`).
- Start from the matched helpers `SpecialGame_ShuffleTiles`, `SpecialGame_FixTiles` and
  `SpecialGame_DrawHitTile`, which use the same tile array.

### The four sprite set-up functions

All four write the fields of `GsSPRITE` records (`Unk24` in `sm.h` has the
PsyQ `GsSPRITE` layout: attribute, x, y, w, h, tpage, u, v, cx, cy, r, g,
b, mx, my, scalex, scaley, rotate). They have no loops of game logic.

| Function | Instructions | Frame and saves | Called from | What it sets up |
|---|---|---|---|---|
| `MuscleGame_ResetRound` | 172 | `0x20`, `$s0`-`$s6`, leaf | The muscle game, after each round (`0x800D8004`, `0x800D80DC`, `0x800D81B8`, `0x800D8294`) | Puts the sprites of the round back: positions, `0x1000` scale, u, v, w and h from the 8-byte rows of `gCandleRects` (`0x8010CD90`). Clears `+0x18` and `+0x1C` of `gMiniGame` |
| `MuscleGame_Init` | 521 | `0x28`, `$ra`, `$s0`-`$s3` | The muscle game, at the start (`0x800D7238`) | A shaded background polygon (`gMiniGameTextBox` (`0x8010DEF0`), three library calls `SetPolyG4` `0x80049A40`, `SetSemiTrans` `0x800499C0` and `SetShadeTex` `0x800499F0`), the two background sprites `gMiniGameBackSprites[0..1]` (`gMiniGameBackSprites` is `0x8010DF60`) (`x = i * 256 - 160`, tpage `2 * i + 7`), and the other sprites of the scene |
| `MuscleGame_InitResult` | 675 | `0x28`, `$s0`-`$s7`, `$fp`, leaf | The muscle game, at the slash or the time-out (`0x800D7AA8`, `0x800D7ADC`) | The sprites of the slash and the result |
| `SpecialGame_Init` | 502 | `0x28`, `$ra`, `$s0`-`$s4` | The special game, at the start (`0x800DB738`) | The background polygon and `gMiniGameBackSprites[0..1]`, as `MuscleGame_Init`, then the tile sprites |

`MuscleGame_ResetRound` is matched since round 14. Its problem was the form
of an OR (two statements), not only the store order
(`drafts/notes/r14-s7.md`). The loop over `gMiniGameBackSprites[0..1]` is in
`MuscleGame_Init` and `SpecialGame_Init` only. `MuscleGame_DrawBackground`
and `SpecialGame_DrawBackground` (matched) draw the same two sprites each
frame.

No other unmatched function is in `0x800D71EC`-`0x800DC800`. All other
callees of the two minigames in that range are matched.

## Not done

- The JP code of the three scenes is not read.
- The VS code that loads the two fighters is not traced, so "fighter 0 is
  the player" is inferred. The meaning of the VS branches that add to the
  three counts is inferred from the matched C, not from play.
- The label swap on the result screen is not checked in an emulator.
- The frame rate is not measured, so the unit of the muscle game is a
  guess.
- Record `0x00` = 2, which stops both minigames, is not identified.
- The weapon and reflector tables (`0x800DEC90`, `0x800DF14C`): the bytes
  2, 4 and 10 that step 29 copies are not identified.
- `gBattleCtx[4]` (from `0x800F0C26`) and byte 6 of `gBattleSetup` are not
  identified.
- `Dlg_DrawText` (the dialogue box) is matched since round 14
  (`src/job/sm/800BC434.c`). This trace did not read it.
- The pad masks are given as numbers. The buttons that they are on the
  controller are not measured.

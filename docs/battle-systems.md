# The 3D battle: phases, camera, commands and the screen

Status: **measured** 2026-12-20 on the US disc, from the splat disassembly
of `JOB/VS.X` (`asm/us/job/vs/`), the matched C in `src/job/vs/` and
`src/main/`, and the `.data`/`.rodata` symbols, read with a scratch script.
Lines marked **inferred** follow from the measured facts that they name.
Lines marked **guess** are not checked. All addresses are US. A VS address
is valid in `JOB/VS.X` only (all overlays load at `0x8009D718`).

The main loop, the fighter structure and the damage rules are in
`battle.md` (another lane). This file covers the second half of VS:
`0x800B7264` to `0x800C46F4`.

## Summary

- The battle is a state machine of 9 phases. The phase number is
  `gBattlePhase`. Bit 31 is set when a phase starts, and the phase clears it
  after its setup (the same rule as the SM scenes in `names.md`).
- The battle is turn based. In each turn each player enters two commands.
  The game then plays the two "rounds" of the turn.
- A CPU player picks its commands from weighted random tables. In some
  states it picks them after it reads the commands of the other player.
- The camera is a `GsRVIEW2` in the exe (`gCamView`). One function sets
  it each frame from a camera mode (24 modes).
- The record fields `0x7C` and `0x7E` select the dragon model file: 20
  species values and 11 forms.

## The phase table

`Battle_RunFrame` (matched) runs once each frame. It calls
`gBattlePhaseFuncs[gBattlePhase]`, then the draw functions when bit `0x10000` of
`gBattleFlags` is set (`src/job/vs/800B9644.c`).

`gBattlePhaseFuncs` (`.data`, 9 function addresses):

| Phase | Function | Matched | What it does |
|---|---|---|---|
| 0 | `Battle_Load` | yes | Loads the files of the battle (see "Phase 0") |
| 1 | `Battle_Init` (`0x800BEA9C`) | yes | Sets up the battle: music, the two fighters from the save records, flags, the clock |
| 2 | `Battle_Intro` | yes | The intro camera and the start banner (see "Phase 2") |
| 3 | `Battle_EnterCommands` | yes | Command entry for both players, and the CPU (see "Phase 3") |
| 4 | `Battle_ResolveRound` (`0x800BB5A0`) | yes | Starts the two commands of the round through `gCommandFuncs` (`0x800C8D28`) |
| 5 | `Battle_PlayRound` | yes | Plays the round: hits, HP, KO and time out (see "Phase 5") |
| 6 | `Battle_End` (`0x800BD118`) | yes | The end of the battle. Runs sub-steps from `gBattleEndFuncs[gBattleState[21]]` (`gBattleEndFuncs` is `0x800C8E4C`) |
| 7 | `Battle_PauseMenu` | yes | The pause menu. It opens the exe menu `0x8001BF7C` |
| 8 | `Battle_PadPause` | yes | Calls `Pad_SetVibration` (`0x80015810`) four times, to stop both motors of both pads. `Battle_RunFrame` sets this phase while `gPadPaused` is not 0, so it is the phase of the controller-disconnect pause ([`battle.md`](battle.md), [`modes.md`](modes.md)) |

Measured transitions: 0 to 1 (`0x800B9F5C`), 1 to 2 (`800BEA9C.c`), 2 to
3 (`0x800BA298`), 3 to 4 (`0x800BADC4`), 3 to 7 when START is pressed
(`0x800BA930`), 5 to 3 or 4 (`0x800BC9D0`, `0x800BCA00`), 5 to 6
(`0x800BC6CC`, `0x800BC71C`, `0x800BCA1C`), 7 to 3, 6 or 8 (`800BE954.c`).

`gBattleFlags` is a word of flags. The bits that this pass read:

| Bit | Meaning | Evidence |
|---|---|---|
| `0x1`, `0x2` | Animation of fighter 0, 1 runs | `Fighter_StepAnims` steps the frame of fighter `i` when `gAnimRunBits[i]` is set |
| `0x8`, `0x10`, `0x2000` | HUD detail levels | `Battle_Init` sets them from option byte `gOptions[2]`. `Hud_Draw` tests `0x8` |
| `0x20`, `0x40` | Player 1, player 2 uses the pad | `Battle_Init` sets them from bits 0 and 4 of `gOptions[0]`. `Battle_EnterCommands` reads the pad only with the bit, and runs the CPU only without it |
| `0x80` | HUD on | Set at the end of the intro (`0x800BA29C`). `Hud_Draw` draws nothing without it |
| `0x200`, `0x400` | Fighter 0, 1 evades | `gEvadeBits` (`0x800C7968`). Set by the attack handlers `Battle_CmdAttack` (`0x800BB920`) and `Battle_CmdSpecial` (`0x800BBC78`), cleared in `Battle_EvadeRealign` (`0x800BCB40`, read 2026-12-21) |
| `0x4000` | Player 1 wins | Set when player 2 has no HP (`0x800BC744`), or when player 1 has more HP at time out (`0x800BCA54`) |
| `0x8000` | Draw | Set when both have no HP (`0x800BC738`) or the same HP at time out (`0x800BCA48`) |
| `0x10000` | Draw the battle | Cleared in phase 0 (`0x800B9F60`), set in phase 2 (`0x800B9FBC`) |
| `0x20000` | Help panel off | Set after two turns (`0x800BADE8`) |
| `0x2000000` | Draw the arena | Cleared when the screen is dark (`Fx_UpdateScreenFlash` mode 0). `Battle_RunFrame` calls `Battle_DrawArena` only with it |

## Phase 0: loading

`Battle_Load` runs one time. Its steps, in order (all read):

1. `Fade_Start(0x10001, 0x7F, 0x60000000, 0)`: a fast fade to black.
   `Fade_Start` writes the fade block `gFade` (`0x8008A750`) that
   `Fade_Update` (`0x80014790`) steps (matched C, "step the screen fade"). A
   low half of 1 fades to black, 0 fades in. Bit 16 starts it.
2. Stops sound channels 1 to 3 (`Snd_Unload(7)`). Loads sound bank 2
   into channel 1. Loads one bank for each fighter into channels 2 and 3:
   `gFighterSoundBanks[species * 11 + form]`, with species less 10 when it is 10
   or more.
3. `CD\EC.DAT` and `CD\EF\EF.DAT`: each file is a count, then offsets. Each
   entry is LZSS data (`Lzss_Decode` (`0x80016AE0`)) to `0x80160000`, then a
   TIM that `Tex_Load` (`0x8001A098`) puts in VRAM.
4. The arena: `gArenaFiles[byte 0x80084346]` names one of `CD\BG\BG1.DAT`
   to `BG4.DAT`. The arena number is also kept in `gArenaId` (`0x800FB9E0`).
5. The dragon of each player: `gBattleDragonFiles[species * 11 + form]`. Entry 1
   goes to `0x80110000` (player 1) or `0x80158DA0` (player 2). Entry 2
   goes to `gFighterMotionData[p]` (`0x8011EFA0`, `0x80167D40`): the model and
   motion block that `Fighter_SetAnim` reads. Entry 3 is the effects block. It
   goes to `0x801A2000`, for player 1 only ([`battle-files.md`](battle-files.md)). The other entries are TIMs, in VRAM
   page `p`.
6. `CD\WP.DAT`, entry `record[0x6F] / 2`: two blocks to `gWeaponModelData`.
7. `CD\RF.DAT`, entry `record[0x75] / 2`: one block to `gReflectorModelData[p]`,
   then TIMs.
8. `CD\EF\EFFE.TMD` to `0x801B0000`.
9. Phase 1 starts.

The record is `0x80084350 + p * 0x1000 + 0x320 + slot * 0x82`. The slot
of player `p` is the halfword `0x80084348 + 2 * p`. So player 2 uses the
second save block.

### The model file table

`gBattleDragonFiles` has 20 rows of 11 file names. Row `s` uses folder `DA` to
`DJ` for `s % 10`. The 11 columns are the forms. The first two columns
name the same file (`JA`). Then come `JB`, `FA`, `FB`, `PA1`, `PA2`,
`PB1`, `PB2`, `M` and `S`. Rows 10 to 19 have other files from form 3:
`MFA` in place of `FA`, and so on. The discs have no folder `DE` or `DH`, so
the rows 4, 7, 14 and 17 name files that do not exist (listed on both discs,
2026-12-25).

**inferred**: record `0x7C` is a species value from 0 to 19, and record
`0x7E` is the form number of the form tree in `breeding.md` (0 to 10).
`Battle_Init` copies them to `gFighterStats[p].unk38` (less 10 when 10 or
more) and `.unk3C`. The file names follow the tree: one file for stage 0
and the `a = 0` form of stage 1, then two of stage 2 (`F`), four of stage
3 (`P`, from `a` and `b`), and forms 9 (`M`) and 10 (`S`).

**inferred**: `0x6F` is the weapon and `0x75` is the reflector. The
files are `WP.DAT` and `RF.DAT`, and the SM storage scenes list 100
weapons and 78 reflectors (`names.md`). This agrees with the guess in
`breeding.md` ("Growth rates", the two tables of 12-byte rows).

## Phase 1 and the fighter values

`Battle_Init` (matched) copies these record fields into
`gFighterStats[p]` (64 bytes for each player). Names in the right column
are from `breeding.md`.

| `gFighterStats` (`0x800EE5B8`) field | Record | Meaning |
|---|---|---|
| `unk0` | `0x02` | Type: 0 Fire, 1 Aqua, 2 Storm |
| `unk4` | `0x60` | ATTACKS. Phase 3 and `Fx_SeqSpecial` subtract 1 for each special attack |
| `unk8` | `0x46 / 7` | From SPECIAL |
| `unkC` | `0x3A` | Max HP |
| `unk1C` | `0x62 / 5` | From the derived value `0x62` |
| `unk24` | `0x64` | The derived value `0x64` |
| `unk28` | `0x72` | not known |
| `unk2C` | `0x78` | **inferred**: reflector charges (see "Command 4") |
| `unk30` | `100 - 0x76` | not known |
| `unk38` | `0x7C` | Species, 0 to 9 |
| `unk3C` | `0x7E` | Form, 0 to 10 |

`gFighterStatus[p]` (36 bytes) holds the values that change: `unk0` is the
HP (starts at max HP), `unk8` starts at `unk2C`, and `unk20` keeps the HP
at the start of a round (`0x800BC30C`).

`Fx_BuildPrims(0x801A2000)` (called through `Fx_Init` (`0x800B9308`) and
`Fighter_InitModels` (`0x800BF9E8`)) sets up the effects. It sorts each form
into a group (`gFxSizeClass[p]` (`gFxSizeClass` is `0x800ECF30`)): forms 0
to 2 are 0, 3 and 4 are 1, 5 to 8 are 2, form 10 is 3, form 9 is 4
(`0x800B8310`-`0x800B83C8`). It keeps the type in `gFxType[p]` (`gFxType` is
`0x800EC0F8`). Then it gives out primitive memory from `0x800CB870` upward
(pointer `gFxPrimAlloc` (`0x800C9334`)) to the effect set-up functions
`0x800AC03C`-`0x800B05DC`. **inferred**: each set-up function builds the
primitives of one effect.

## Phase 2: the intro

`Battle_Intro`. Read in full.

On entry it starts a fade-in (`Fade_Start(0x10000, 0x20, ...)`), sets
bit `0x10000` (draw the battle), and puts the camera above the arena. A
switch on the sub-step `gBattleState[21]` (5 cases,
`jtbl_8009E310`) then runs. `gBattleState[20]` counts the frames of a step.

| Sub-step | Frames | What it does |
|---|---|---|
| 0 | 64 | The camera comes down. View and reference height move by a speed (`[23]`) in 1/64 units (`[24]`). Camera mode 11 |
| 1 | 64 | The camera moves along x and z each frame, then stops at a fixed place looking at the middle height of the two fighters |
| 2 | 60 | Camera mode 0. Draws a banner sprite from texture 3. Frames 0 to 29 use rectangle row 0 of `gIntroPanels`, frames 30 to 59 use row 1. Then phase 3 starts and the HUD comes on (`0x80`) |
| 3 | 46 | Only when the mode `gBattleSetup.unk2` is 2: the camera looks at fighter 1 |
| 4 | 16 | Then at fighter 2, then sub-step 1 |

`gFighterAnim[p]` (20 bytes) is the animation of fighter `p`: `unk0` the
animation, `unk4` the frame, `unk8` the length, `unk10` a height that
`Fighter_SetAnim` reads from the model block. The intro uses `unk10` as the
height of each fighter.

**guess**: the two banner pictures are a "ready" and a "fight" sign.
Check: look at texture 3 in VRAM in an emulator.

## Phase 3: command entry

`Battle_EnterCommands`. Read in full.

`gCommandInput[p]` (`gCommandInput` is `0x800EDB90`) holds two command slots
for each player. A slot is -1 when it is empty. On entry the function
empties all four slots, sets a CPU delay of 30 frames (`gBattleState[26]`),
and sets the turn time (`gBattleState[1]`) to `gBattleTimeLimits[D_800EE0F0] * 30`
frames. The four entries of `gBattleTimeLimits` are 10, 20, 30 and -1 (no limit).
**inferred**: the HUD divides this time by 30 to show seconds
(`0x800C19EC`), so the game counts 30 frames each second here.

A human player:

1. The pad word `gPadPressed` has player 1 in bits 0-15 and player 2 in
   bits 16-31 (`0x800BA62C`).
2. The button layout is a row of 8 words in `gCommandButtons`. The row is the
   option byte `0x80088694 + p`. Words 0 to 6 are the 7 command buttons.
   Word 7 is the cancel button.
3. A command button puts `gButtonCommands[i]` in the first empty slot and
   plays sound 1. Cancel empties the last slot and plays sound 4. These
   are the confirm and cancel sounds of the SM menus (`names.md`,
   `Snd_PlaySe`).
4. The 7 buttons give the commands 1, 2, 3, 4, 5, 6 and 6.

START on either pad (`gBattlePadPressed & 0x08000800` (`gBattlePadPressed`
is `0x800F0570`)) starts phase 7, the pause menu. `gBattleState[19]` is 3 for
player 1, 4 for player 2.

When the turn time reaches 0, each empty slot gets command 6
(`0x800BA98C`).

When both players have two commands, the function copies them to
`gCommands[p][0..1]` (`gCommands` is `0x800EDB68`), adds 1 to the turn count
`gBattleTurn` (`0x800EEDF0`), and starts phase 4. In mode 1 it also writes a
row of 12 bytes to a ring of 100 rows at `gRoundLog` (index `gRoundLogIndex`):
the clock, both HP values, the two commands of player 1, the range and the
ATTACKS of both players. **guess**: a log for a debug or replay feature. No
reader was found in this pass.

In mode 0, for the first two turns, the function draws a help panel with
an animated cursor (`gHelpPanelTexIds`, `gHelpPanelSprites`). **inferred**: it shows
the buttons. Check: play the first battle of a new game.

### The commands

From this pass only (the damage rules are in `battle.md`):

| Command | Evidence | Meaning |
|---|---|---|
| 1 | `Battle_CmdAdvance` (`0x800BB788`): subtracts 1 from the range `gBattleState[2]`, or becomes 6 at range 0 | Move forward |
| 2 | `Battle_CmdRetreat` (`0x800BB850`): adds 1 to the range, or becomes 6 at range 2 | Move back |
| 3 | starts sequence 0 (`Fx_SeqAttack` (`0x800C32E8`)) at frame 19 of the round | **inferred**: weapon attack. The sound depends on `record[0x6F] / 2` (below 13, below 26, other) |
| 4 | starts sequence 1 (`Fx_SeqSpecial`) at frame 1 | Special attack (see "Command 4") |
| 5 | changes command 4 of the other player | **inferred**: reflect |
| 6 | used for "no command" | Wait |

The range `gBattleState[2]` is 0, 1 or 2. Phase 1 sets it to 1.

### The CPU

The CPU runs for each player without the pad flag, after the 30-frame
delay. The loop starts with player 2 when player 1 has less HP (raw HP,
`0x800BA750`).

1. It computes the HP percentage of the player: `HP * 100 / max HP`.
2. It sets a mood `gAiMood[p]` (`gAiMood` is `0x800EEE48`) of 0, 1 or 2 from
   both HP percentages and the thresholds `gAiBehindGaps`, `gAiLowHpLimits`,
   `gAiAheadGaps`. The threshold row is `gAiSettings[0]`, from the opponent
   table `gOpponentAiLevels` (`Battle_Init`). In mode 0 the rule is different: when
   the HP percentage is below 80 or the clock is below 1800, the mood of
   player 1 becomes 0 and the mood of player 2 becomes 1 (`0x800BA7E8`).
3. It calls `Ai_PickCommands(p, slot, mood)`.

`Ai_PickCommands` picks commands (read in full):

1. When the other player has no second command yet, it waits, except in
   1 frame of 32 (`rand() & 0x1F`).
2. It takes `r = rand() & 0x3FF` and walks a row of 6 weights until the
   sum is more than `r`. The row is in `gAiCommandWeights`: by a personality
   (`gAiSettings[p + 1]`, a random 0 to 4 from phase 1), by who has
   ATTACKS left (4 cases), and by the range that it expects (0 to 2).
   The weights are 16-bit, and the command is `gButtonCommands[i]`.
3. A forward command lowers the expected range by 1 and a back command
   raises it by 1 (`gBattleState[15]`, one halfword for each player).
4. It removes some pairs: forward then back, back then forward, back then
   command 3, and command 3 then forward. The second slot is emptied, so
   it is picked again.
5. Against a human, in mood 0, when the HP percentage of the other
   player is above the threshold `gAiCounterHpLimits[gAiSettings[0]]`, and
   `rand() & 0xFF` is below `gAiCounterChances`, the mood becomes 1. The code
   does not compare the HP of the two players (the matched C,
   `src/job/vs/800BAF20.c`, round 14).
6. In mood 1, 2 or 3, after the other player has entered both commands,
   it picks both slots again from `gAiCounterWeights`. That table has one row
   of 6 weights for each mood, ATTACKS case, expected range and **command
   of the other player in the same slot**. In mode 0 the mood is 3 when
   the clock is below 900.

So the CPU reads the commands of the other player before it picks, in
moods 1 to 3. In mood 0 it does not.

### The moods in practice

Read 2026-12-29 in the matched C (`src/job/vs/800BA3B4.c`, `800BAF20.c`,
`800BB920.c`, `800BBC78.c`, `800BEA9C.c`), and measured in the tables of the
retail `JOB/VS.X` of the two discs with a scratch script. All the AI tables
are the same on US and JP. Nothing here is checked in an emulator.

| Mood | Name on the wiki | When (mode 1 to 3) | Evasion |
|---|---|---|---|
| 0 | Normal | No other case | The usual test |
| 1 | Trying hard | Behind by `gAiBehindGaps`, or HP below `gAiLowHpLimits`, or the random change of step 5, or three turns of mood 2 in a row (`gFighterStatus[p].unk1C`) | The other fighter cannot evade. Its own chance is about double |
| 2 | Easing off | Ahead by `gAiAheadGaps`, and no case of mood 1 | It cannot evade. The chance of the other fighter is about double |
| 3 | (first battle only) | Mode 0, clock below 900 | That of mood 1. `gAiMood` stays 1, and 3 is only the row of `gAiCounterWeights` |

- **inferred**: mood 1 is a harder fight and mood 2 an easier one. The
  evidence is the evasion rule and the answers. When both have ATTACKS, the
  CPU reflects a special at middle and far range in 44% and 54% of the
  picks in mood 1, and in 10% in mood 2.
- The random change of step 5 is tested each time that `Ai_PickCommands`
  runs in mood 0 with both commands of the player entered. That is one time
  when the CPU has picked both commands already, and two or more times when
  it has not.
- The clock is `gBattleState[0]`. It starts at 3600, and only
  `Battle_PlayRound` counts it down, by 1 each frame. The screen shows it
  divided by 30, as minutes and seconds (`800C1594.c`): 3600 is 2:00.
- Outside mode 0, no choice of the CPU reads the clock.

### The levels

`gAiSettings[0]` = `gOpponentAiLevels[gBattleCtx[2]][gBattleCtx[3]]`:

| Battle | Level |
|---|---|
| Baby (division 3), ranks E to A | 3, 3, 4, 4, 4 |
| Junior (2), ranks E to A | 3, 4, 4, 5, 5 |
| Fighter (1), ranks E to A | 4, 5, 5, 5, 5 |
| WDC (0), ranks E to A | 5, 5, 5, 6, 7 |
| Wager opponents 0, 1, 2 (row 4) | 3, 4, 5 |
| Virtual battle (row 4, column 3) | 5 |
| First battle, demo, two players (row 4, column 4) | 5 |

No battle uses levels 0 to 2. The names of the divisions and ranks are
those of [`tournament.md`](tournament.md). The limits, in points of HP
percent (the chance is out of 256):

| Level | Behind by | HP below | Ahead by | Chance of mood 1 | When the HP of the player is above |
|---|---|---|---|---|---|
| 3 | 30 | none | 10 | 0 | - |
| 4 | 25 | none | 15 | 0 | - |
| 5 | 25 | 5 | 20 | 8 | 30 |
| 6 | 20 | 5 | 25 | 8 | 20 |
| 7 | 20 | 10 | 35 | 16 | 20 |

The level does not change the weights of the commands.

### The weights of mood 0

The last command with a weight in a row takes all that is left of 1024. The
average of the five personalities, in percent:

| Range | ATTACKS left | Forward | Back | Attack | Special | Reflect | Wait |
|---|---|---|---|---|---|---|---|
| Near | Both | 3 | 35 | 43 | 12 | 6 | 0 |
| Near | Not the CPU | 6 | 28 | 56 | 0 | 10 | 0 |
| Middle | Both | 19 | 10 | 15 | 28 | 27 | 2 |
| Middle | Not the CPU | 34 | 5 | 27 | 0 | 30 | 4 |
| Far | Both | 24 | 0 | 0 | 28 | 36 | 12 |
| Far | Not the CPU | 39 | 8 | 0 | 0 | 39 | 13 |

- `gAiCommandWeights` has six personalities. `Battle_Init` picks 0 to 4, so
  the sixth is not used.
- **The stats of a dragon do not change its choices.** `Ai_PickCommands`
  reads the HP and the ATTACKS left, and no power, evasion, reflector or
  type.

## Phase 5: the round

`Battle_PlayRound`. Read in part.

- On entry it sets bits `0x1` and `0x2`, selects the camera with
  `Cam_SelectMode(0)`, and keeps each HP in `gFighterStatus[p].unk20`. It
  also sets `gBattleState[20]` to the lower of `gCommandAnimFrames[command]` for the
  two commands of the round.
- In mode 0 it draws the two commands of the round as icons.
- At the frame `gCommandDamageFrames[command of the other player]` of the round,
  a pending damage `gPendingDamage[p]` is subtracted from the HP of `p`.
- When the HP of player 1 is 0 or less: the HP becomes 0, phase 6 starts,
  and the exe byte `gBattleCtx[8]` is set to 1. For player 2 the byte is
  `gBattleCtx[9]`. Then bit `0x4000` or `0x8000` is set (see the flag
  table).
- At the frame `gCommandFxFrames[command]` it starts the sequence of the
  command (`gCommandFxSeqs`, see "Sequences").
- When the clock `gBattleState[0]` is 0 or less at the end of a round,
  phase 6 starts. The player with the more HP wins. The clock starts at
  3600 (`Battle_Init`). `Battle_PlayRound` takes 1 from it at the end of
  each frame, and stops at 0. No other phase takes from it, so the clock
  runs only while a round plays (read 2026-12-21).
- After the first round, phase 4 runs the second round. After the second
  round, phase 3 starts again.

## Sequences and command 4

`Fx_RunSequences` (matched) runs a sequence for each player each frame.
`gFxSeq[p]` is the sequence number. Bit 15 is set when it starts, and -1
means none. `gFxFrame[p]` (`gFxFrame` is `0x800EC0FC`) counts its frames.
`gFxSeqFighter` (`0x800EDBFC`) is the player, and the sequence functions
read it as a global.

`gFxSeqFuncs`: 0 `Fx_SeqAttack` (command 3), 1 `Fx_SeqSpecial` (command 4),
2 `Fx_SeqDefeat` (`0x800C3D28`), 3 `Fx_SeqWait` (`0x800C3DC0`). All four are
matched (`Fx_SeqSpecial` since round 14).

- Sequence 2 (`Fx_SeqDefeat`) is the fall of a defeated fighter.
  `Battle_End` starts it at a fixed frame of animation 8.
- Sequence 3 (`Fx_SeqWait`) goes with animation 6, the wait command
  (`Battle_PlayRound`). The win functions `0x800BD9CC` and `0x800BE254` also
  start it, with animation 9.

`gFxAction` (`0x800EC0C8`) is 6 rows of 2 halfwords. A row is an effect that
is active for player `p`. Rows 0 to 2 are the three types. Row 3 is the
effect of sequence 0, rows 4 and 5 are those of sequences 2 and 3. Sequence
0 writes 1 to row 3 at distance 0, 2 out of range and 3 on a critical hit
(`Fx_SeqAttack`).

`Fx_SeqSpecial`, the special attack. Read in full. `t` is the type of
player `p`. `o` is the other player.

| Frame | What happens |
|---|---|
| 0 | Effect row `t` gets value 1. When `o` uses command 5: value 2 when `o` has charges (`unk2C > 0`), else 4. When `p` has no ATTACKS left: value 3. Sound `gShotSounds[p]` |
| 13 | Screen flash mode 0, step 16 |
| 17 | Camera select 1 |
| 35 | When ATTACKS > 0, subtracts 1 and plays sound `gShotSounds[(p + 1) * 3 + t]`. Flash mode 3. Camera select 5 |
| 47 | When `o` did not evade: flash mode 3, camera select 3, 4 and 2. When `o` uses command 5: `gVibration[o] = 2` (`gVibration` is `0x800EDBA8`), one charge of `o` less (and flag `0x40000`), sound `gShotSounds[15 + p]`. Else sound `gShotSounds[(p + 3) * 3 + t]` |
| 57 | When `o` does not use command 5: flash mode 1, step 24, from level 255 |
| 63 | Camera select 5. When flag `0x40000` is set: clears it, sound `gShotSounds[(p + 1) * 3 + t]` |
| 73 | When `o` uses command 5 and `p` uses command 4: flash mode 3 and a sound |
| 81 | When `o` uses command 5: flash mode 1 |
| end | When effect row `t` is 0 again: camera select 5, sequence -1, and a flash mode 1 when needed |

**inferred**: with value 2 the attack comes back from a reflector, and
frames 63 to 81 play the return. Value 3 is an attack with no ATTACKS
left. Check: use a special attack against a reflect in an emulator.

## Sound requests

`gSeRequest[p]` is one sound for each player and frame. `Battle_RunFrame`
sets both to -1 at the start of each frame. `Battle_PlaySeRequests` (matched)
plays each one that is not -1 with `Snd_PlaySe`. When the two players
request the same sound pair of a fixed offset (`a - 0x1C == b - 0x30`),
it plays only the first. This happens below `0x2D`, or when both dragons
are the same species and sound class (`gFormSoundClasses[form]`).

## The camera

`gCamView` (exe) is a `GsRVIEW2` (matched exe C, `80012F08.c`):
`vpx, vpy, vpz` at 0-8, `vrx, vry, vrz` at `0xC`-`0x14`. The y axis points
down, so a height is a negative y.

`gModelCoords` (`0x80091DF8`) is an array of `GsCOORDINATE2` (0x50 bytes).
Entry 2 is the arena, entries 0 and 1 are the fighters (children of 2), and
entries 4 and 5 are children of 0 and 1 (`Model_InitCoords` (`0x80019F28`),
exe). The fighters stand on the z axis. The middle between them is `((z0 +
z4) + (z1 - z5)) / 2`.

`Cam_Update` sets the camera each frame. Read in full.

1. For each fighter whose animation is 1, 2, 7, 8 or 10, the z of its
   child coordinate (4 or 5) is the drop of the root height in the
   current animation frame: `-(rest height - frame height)`, from the
   model block (`+0x90` animation offsets, 12-byte frames, height at
   `+0xA`). For animations 7 and 10 a rise is not used.
2. A switch on the low half of the camera mode `gCamMode` (24 cases,
   `jtbl_8009E468`). Bit 31 of the mode means "already set up".

| Mode | View |
|---|---|
| 0 | Both fighters. Reference at the middle, at the middle height less `0x104`. The orbit distance grows with the gap between them |
| 1 to 4 | Fighter `!(mode & 1)`. Pitch, yaw and height from `gCamShotPitches`, `gCamShotYaws`, `gCamShotHeights`. Distance 3500 |
| 5, 6, and 24 or more | Keeps the angle when the arena turns: the yaw (`gBattleState[5]`) follows `gModelRots[2].vy` (`gModelRots` is `0x80092028`) |
| 7, 17 | As mode 0, with a fixed height (`-0x2B2`, `-0x104`) |
| 8, 9 | One time: fighter `mode & 1`, at the height of `gModelHitPos[f]` (`gModelHitPos` is `0x8008C8A0`). Distance 3500 |
| 10 | Turns around the arena: the view is at the center, 2000 high. The reference goes around a circle of radius 3000, 8 units each frame |
| 11 | No change. Another function sets the view (the intro uses this) |
| 12 | No change |
| 13, 14 | One time: a view from the child coordinate `mode - 9`, toward the coordinate in `gCamEvadeTargets` |
| 15, 16 | Distance 3500, then the orbit |
| 18, 19 | Fighter `mode & 1`. The height follows the animation (`+0x80` table of the model block) |
| 20, 21 | Fighter `mode & 1` |
| 22, 23 | As 20, 21. The camera goes down while the animation frame is 35 to 60 |

The orbit (`Cam_ApplyOrbit`, matched): `gCamOrbit` (`0x800EDBE0`) holds a
rotation and an offset. The view is the reference plus the offset turned by
the rotation. `Cam_StoreView` (`0x800C4580`, matched) stores the yaw of the
view in `gBattleState[5]` and copies the view to `gCamLine` (`0x800FBA10`).

`Cam_SelectMode(n)` (matched) selects the mode from the two commands of
the round. For example, `n = 0` gives mode 1 or 2 when both players use
command 4, and `n = 5` gives mode 0.

## Screen flash and dim

`Fx_UpdateScreenFlash` (matched) draws a full-screen box with the level
`gFlashLevel` (`0x800EDB5C`) each frame (`Box_Set` (`0x8001AF50`)).
`gFlashMode` (`0x800EDB1C`) is the mode and `gFlashStep` (`0x800EDB18`) the
step.

| Mode | Blend | What it does |
|---|---|---|
| 0 | Subtract | The screen goes dark. At full dark it clears `0x2000000`, so the arena is not drawn |
| 1 | Subtract | The screen comes back. It sets `0x2000000` |
| 2, 3 | Add | A white flash: up to 255, then down to 0 |

The blend is from the attribute word: `0x60000000` and `0x50000000` set
the semi-transparency bit and rate 2 or rate 1. Rate 2 is "subtract" and
rate 1 is "add" in the PsyQ libgs attribute (**inferred** from the SDK
layout).

## The arena

`Battle_DrawArena` draws the arena when bit `0x2000000` is set. Read in
part.

1. A floor of quads. It projects a grid of 22 by 22 points with GTE code in
   the function itself, and keeps the screen position and the depth-cue
   value of each point. It drops a quad when all four corners are off one
   side of the screen or above the horizon line `gBattleState[7]`.
   `Battle_ClipFloorToHorizon` (`0x800C0264`) (matched) computes that line
   from the camera. Then `DpqColor` (`0x80034744`) gives each corner its
   colour: it mixes the base colour with the far colour by the depth-cue
   value. `Battle_InitLights` (`0x800BF1F4`) sets the far colour for the
   arena with `SetFarColor`.

   This was read on 2026-12-22 in `src/job/vs/800C276C.c` and in the asm of
   `DpqColor`. The library names are from [`sdk.md`](sdk.md).
2. Strips of a panorama (`Battle_DrawArenaStrip` (`0x800C4318`), matched): 4
   quads of 256 pixels for each strip, with an x offset that follows the
   camera. The arena number `gArenaId` selects extra strips for some arenas.
3. Two more quads with heights from `gArenaTopStripUs`.

**inferred**: the strips are the far background (sky and hills).

## The HUD

`Hud_Draw` draws the HUD when bit `0x80` is set. Read in part. It
uses texture slots 0 to 6 and draws numbers with `Hud_DrawNumber`
(matched: one sprite for each digit, font rows `gHudDigitSprites`).

- In phases 3 and 7 it draws the four command slots. An empty slot is
  dimmer.
- The turn time, in seconds. When fewer than 16 seconds are left, it
  blinks, faster as the time goes down: every 10 frames, every 5, then
  every 2 or every frame.
- The damage values `gPendingDamage` (`0x800EDB38`) and `D_800EDB3C` when
  bits `0x800` and `0x1000` are set (`gDamageShownBits`).
- More with the detail bits `0x8` and `0x10`.

## Effect 27

`Fx_DrawCriticalArcs(p)` is called from `Fx_DrawFighterEffects`
(`0x8009FCE0`) when the halfword `gFxOn[27][p]` (`gFxOn` is `0x800ED6A0`) is
not 0 (`0x800ABE0C`). Read in part.

It is the effect of a critical hit. `Fx_StartEffects` (`0x8009E698`) sets
the halfword of the target at frame 10 of a weapon attack, when the attack
is critical (row 3 is 3) and the target did not evade (read 2026-12-21).

- When the value is more than 0, it resets the frame `gCriticalArcsFrame[p]` and
  sets the value to -1. So a positive value starts the effect.
- It puts the coordinate of `gFighterModels[p]` (320-byte rows) at the
  point `gModelHitPos[p]` of the fighter, and gets the screen matrix.
- It builds rings of 4 points with `rsin`/`rcos`, projects them with the
  GTE (`RTPT` and an average Z), and sorts quads.

`Fx_DrawAuraMotes` (`0x800B6B44`, matched) is the effect beside it. It runs
when `gFxAuraType[p]` (`gFxAuraType` is `0x800C474C`) is not 0.
`Fighter_DrawBoth` (`0x800BFFF4`) sets that to type + 1 for a fighter of
form 10 in an idle animation. **inferred**: an aura of the type around a
form-10 dragon.

## How the result goes back

Read from the matched C of the phase 6 sub-steps (`800BD314.c`,
`800BD9CC.c`, `800BDCD0.c`, `800BE254.c`) and from `Battle_PlayRound`.

| Exe address | Written | Value |
|---|---|---|
| `0x8008A9B8`, `0x8008A9BC` | phase 5 | 1 when player 1, player 2 has no HP |
| `0x8008A998 + 0x18`, `+0x1C` | phase 6 | The result of player 1 and player 2: 0 not beaten, 1 lost, 2 a draw (two players only). `0x800BD314` writes 1 to `+0x18` for a loss or a draw, and 1 to `+0x1C` when the opponent has no HP |
| `0x8008A998 + 0x28`, `+0x2C`, `+0x30` | phase 6, `0x800BD314` | Three counters of player 1: words 6, 3 and 4 of `gFighterStatus` (`0x800EEDF8`) |
| `0x8008A998 + 0x34`, `+0x38` | phase 6, `0x800BDCD0` | The HP of both players |
| `0x80084344` | phase 6 | -1: the battle is over |
| `0x8008A9B0` (the same word as `+0x18`) | `0x800BD9CC` | 0: player 1 won |

`breeding.md` says that `Training_Run` (SM) gives the words at
`0x8008A998 + 0x28`-`0x30` to `Dragon_ApplyGrowth` as the gains of SPEED,
MUSCLE and SPECIAL. **inferred**: these gains come from counters of a VS
battle. The counters (read 2026-12-21, [`battle.md`](battle.md)):

- Word 6 (SPEED): the attacks that the fighter avoided, out of range or
  evaded.
- Word 3 (MUSCLE): the physical attacks that it made, less the evaded ones.
- Word 4 (SPECIAL): the specials that it made, less the evaded ones.

## The battle mode

The halfword `0x80084342` (word 1 of `gBattleSetup`) is the battle mode. It
has no applied name. The writers are read in the matched C (2026-12-21):

| Value | Battle | Writer |
|---|---|---|
| 0 | The first battle of a new game | DM `0x800A35B4`, state 40 |
| 1 | A battle from the town | SM `0x800AAFC0`, `0x800ADF18`, `0x800B8EF0` |
| 2 | Two players | CM `0x8009F830`, VM `0x800A0D88` |
| 3 | The demo battle of the title. No pad input | DM `0x8009DF50` |

## Names

All VS names are valid in `JOB/VS.X` only. The evidence is in
[`names.md`](names.md).

| Address | Name |
|---|---|
| `0x800C793C` | `gBattlePhaseFuncs` |
| `0x800F0518` | `gBattlePhase` |
| `0x800EDC00` | `gBattleFlags` |
| `0x800B9644` | `Battle_RunFrame` |
| `0x800B98B4` | `Battle_Load` |
| `0x800B9F70` | `Battle_Intro` |
| `0x800BA3B4` | `Battle_EnterCommands` |
| `0x800BC248` | `Battle_PlayRound` |
| `0x800BE954` | `Battle_PauseMenu` |
| `0x800BAF20` | `Ai_PickCommands` |
| `0x800C0508` | `Cam_Update` |
| `0x800C0D84` | `Cam_ApplyOrbit` |
| `0x800C1184` | `Cam_SelectMode` |
| `0x800EF0E8` | `gCamMode` |
| `0x800C4680` | `Fighter_SetAnim` |
| `0x800C1464` | `Fighter_StepAnims` |
| `0x800BFDC8` | `Battle_PlaySeRequests` |
| `0x800EF890` | `gSeRequest` |
| `0x800C3E58` | `Fx_UpdateScreenFlash` |
| `0x800C3218` | `Fx_RunSequences` |
| `0x800C91A0` | `gFxSeqFuncs` |
| `0x800EDB7C` | `gFxSeq` |
| `0x800C3608` | `Fx_SeqSpecial` |
| `0x800C1594` | `Hud_Draw` |
| `0x800C250C` | `Hud_DrawNumber` |
| `0x800C276C` | `Battle_DrawArena` |
| `0x8008A790` (exe) | `gCamView` |
| `0x80014A68` (exe) | `Fade_Start` |

## Not done

- `Battle_PlayRound`: the damage scale (`0x800BC62C`-`0x800BC6A0`) and the
  icons of mode 0 are not read in detail.
- `Hud_Draw`: the gauges at the top (`0x800C164C`-`0x800C18B8`) and
  the parts under bits `0x8`, `0x10` are not read.
- `Battle_DrawArena`: which arenas get the extra strips.
- `Fx_BuildPrims` (`0x800B82C0`): the set-up for each type was not read
  (code after `0x800B83E4`).
- The JP disc was not read.

## For a matching try

All are US. Counts are from the splat function size divided by 4.

### `Battle_Intro` (phase 2)

Matched in round 14 (`src/job/vs/800B9F70.c`). Case 1 writes the camera
fields in field order.

- 273 instructions. Frame `0x20`. Saves `ra`, `s0`-`s2`.
- The load of `gBattlePhase` and the sign test come before `addiu sp`:
  the compiler moved them up. Write `if (gBattlePhase < 0)` first.
- `switch` on `D_8008D664` read as `lhu`: declare it as its own
  `extern u16 D_8008D664`, as `800BCDE0.c` does. 5 cases,
  `jtbl_8009E310` (`.rodata`, `0x8009E310`), default goes to the end.
- Callees: `Fade_Start`, `Tex_SetSprite(3, &gSprites[0], 0, 0)` (`gSprites`
  is `0x80092170`), `GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2)`
  (`gOt0` is `0x8005AC58`) (`0x80035E30`).
- Globals: `s32 gBattleState[]` (indexes 20, 21, 23, 24), `GsRVIEW2
  gCamView`, `Struct_800EDBB8 gFighterAnim[2]` (20 bytes, `.unk10` used),
  `D_800EDBC8`/`D_800EDBDC` are the two `.unk10` read as their own
  symbols, `s32 gCamMode`, `s16 D_80084342`, a 12-byte row type for
  `gIntroPanels` (`s16 x, y, w, h; u8 u, pad, v, pad`).
- The banner code is the same shape as the mode-0 icons of
  `Battle_EnterCommands` and the result sprite in `800BDCD0.c` (`u += row.u`).
- Look-alikes: `Battle_EvadeRealign`, `Battle_EvadeCircle` (`0x800BCDE0`),
  `Battle_End`.

### `Fx_SeqSpecial` (sequence 1)

- 456 instructions. Frame `0x20`. Saves `ra`, `s0`, `s1`.
- No jump table. Ten `if (gFxFrame[gFxSeqFighter] == N)` blocks, in frame
  order 13, 17, 35, 47, 57, 63, 73, 81, then the end test.
- Callee: `Cam_SelectMode` (7 calls).
- Globals: `s16 gFxSeq[2]`, `s16 gFxFrame[2]`, `s32 gFxSeqFighter`, `s16
  gFxAction[6][2]`, `s16 D_800EB870[2]`, `s32 gCommands[2][2]`, `s32
  gBattleRound` (`gBattleRound` is `0x800EDB78`), `Struct_800EE5B8
  gFighterStats[2]` (64 bytes: `unk0`, `unk4`, `unk2C`), `s32 gSeRequest[2]`,
  `s32 gShotSounds[][3]` (round 14: the second dimension is necessary for the
  match), `s32 gFlashMode`, `gFlashStep`, `gFlashLevel`, `gBattleFlags`,
  `s32 gEvadeBits[2]`, `Pair gVibration[2]`.
- The code reloads `gFxSeqFighter` for each block. Index the globals with
  `gFxSeqFighter` each time, as `800C32E8.c` does. Do not keep it in a
  local.
- Look-alike: `Fx_SeqAttack` (same table, same entry test). Start from
  its C.

### `Battle_Load` (phase 0)

Matched in round 14 (`src/job/vs/800B98B4.c`). Two corrections from the
match: the header words at `0x801B1000` are not symbols, because the C
reads them through a pointer. `gFighterSoundBanks` and `gBattleDragonFiles` are tables
with rows of 11 entries. Each file loop is
`while (n > 0) { p++; ...; n--; }`.

- 431 instructions. Frame `0x38`. Saves `ra`, `s0`-`s7`.
- No jump table. Five loops of the same shape: load a file to
  `0x801B1000`, read the count word, LZSS each entry, upload a TIM. Some
  loops count down with `bgtz`, two test `count < 4` or `< 2` at the
  bottom. Write a `do { } while` or a `for` per loop to match.
- Callees: `Fade_Start`, `Snd_Unload` (`0x80018BBC`), `Snd_LoadSeBank`
  (`0x800189FC`, 3), `File_Load` (`0x800168F4`, 8), `Lzss_Decode` (14),
  `Tex_Load` (6).
- Globals: `gBattleSetup` as `s16[]` (indexes 1, 3, 4, 5), the record base
  `gSave` (offsets `0x39C`, `0x39E`, `0x38F`, `0x395` and `+0x1000`
  for player 2), `s32 *gFighterSoundBanks[]`, `char *gBattleDragonFiles[]`, `char
  *gArenaFiles[]`, `s32 gWeaponModelData[4]`, `s32 gReflectorModelData[2]`, `s32
  gArenaId`, and `D_801B1000`, `D_801B1004`, `D_801B1008` (the file
  header words, used as symbols).
- The record offsets are written as a multiply by `0x82` (`(i << 6) + i`,
  then `<< 1`): use `slot * 0x82`.
- Look-alike: `Town_Load` (`src/job/sm/8009FEB8.c`), which loads a file
  and its pictures the same way.

### `Cam_Update` (camera)

Matched in round 14 (`src/job/vs/800C0508.c`). Two corrections from the
match: the switch does not need a `u16` view, because
`gCamMode & 0xFFFF` gives the `lhu`. The split field symbols of
`gCamView` and `D_80091F38` are not necessary: a struct and an array give
the same code.

- 543 instructions. Frame `0x78`. Saves `ra`, `s0`-`s7`. Two `MATRIX`
  locals at `sp+0x10` and `sp+0x30`.
- `jtbl_8009E468` (`.rodata`, `0x8009E468`), 24 entries. The switch reads
  `gCamMode` with `lhu`: declare a `u16` view of it. Entries 5, 6 and
  the default share one body. 12 is an empty case.
- The first loop walks `gFighterAnim` (`0x800EDBB8`) with a pointer and
  stops at `gFighterAnim + 0x28`. It steps `gFighterMotionData`
  (`0x800C7960`) with a second pointer.
- Callees: `rsin` (`0x800340D0`), `rcos` (`0x800341A0`), `GsGetLw`
  (`0x800385E0`, 4), `Cam_ApplyOrbit` (4), `Cam_StoreView`.
- Globals: `GsRVIEW2 gCamView` and the field symbols `D_8008A79C`,
  `D_8008A7A0`, `D_8008A7A4` (splat split them: use the struct where the
  asm uses `%lo(gCamView)` and the field symbol where it does not),
  `GsCOORDINATE2 gModelCoords[]` and `D_80091F38` (entry 4), `s16
  D_8009203A`, `Struct_800EDBE0 gCamOrbit` and `D_800EDBEC`, `s32
  D_800EDB88`, `s32 gCamLastArenaYaw`, `SVECTOR gModelHitPos[]`, and four `s32`
  tables `gCamShotPitches`, `gCamShotYaws`, `gCamShotHeights`, `gCamEvadeTargets`,
  `gCamEvadeOffsets`.
- Look-alikes: `Cam_ApplyOrbit`, `Cam_SelectMode`, `Battle_ClipFloorToHorizon`.

### `Battle_EnterCommands` (phase 3)

- Matched in round 10: `src/job/vs/800BA3B4.c`.
- 731 instructions. Frame `0x40`. Saves `ra`, `fp`, `s0`-`s7`. Two
  locals at `sp+0x10` and `sp+0x14`: the next slot of each player.
- No jump table. Callees: `Tex_SetSprite` (`0x8001E1E8`, 4),
  `GsSortFastSprite` (6), `Ai_PickCommands`.
- The CPU loop starts with `s0 = HP0 < HP1` and ends with `s0 ^= 1`.
- Globals: `Pair gCommandInput[2]`, `gFighterStatus` (36-byte rows),
  `gFighterStats` (64-byte rows), `s16 gAiMood[2]`, `s16 gAiSettings[3]`, `u8
  gAiBehindGaps[]`, `gAiLowHpLimits[]`, `gAiAheadGaps[]`, `s32 gCommandButtons[][8]`, `s32
  gButtonCommands[7]`, `s32 gPadControlBits[2]`, the option bytes `gOptions`
  (`0x80088690`), `D_80088694`, `D_80088695`, and a 12-byte log row at
  `gRoundLog`.
- Look-alike: `Battle_ResolveRound` for the phase entry.

### `Ai_PickCommands` (CPU)

- 416 instructions. Frame `0x38`. Saves `ra`, `fp`, `s0`-`s7`. Three
  arguments: player, slot, mood.
- The expected range is a `u16` read from `gBattleState[15] >> (p * 16)` and
  clamped to 0..2 as `s16`.
- Tables: `u16 gAiCommandWeights[6][4][3][6]`, `u16 gAiCounterWeights[3][4][3][6][6]`,
  `s32 gAiRangeSteps[7]`, `u8 gAiCounterChances[]`, `u8 gAiCounterHpLimits[]`.

### `Battle_PlayRound` (phase 5)

- Matched in round 14: `src/job/vs/800BC248.c`.
- 574 instructions. Frame `0x38`. Saves `ra`, `fp`, `s0`-`s7`.
- Callees: `Tex_SetSprite`, `GsSortFastSprite`, `rand` (`0x80049D70`, 2),
  `Cam_SelectMode`, `Battle_UpdateEvade` (`0x800C4508`), `Fighter_SetAnim` (2).
- Tables by command: `s32 gCommandAnimFrames[]`, `gCommandDamageFrames[]`, `gCommandVibrations[]`,
  `gCommandFxFrames[]`, `s16 gCommandFxSeqs[]`, and `gHitAnims`, `gStrikeAnims`,
  `gWaitSounds` by player.

### `Hud_Draw` (HUD)

- Matched in round 14: `src/job/vs/800C1594.c`. The two callees of the bar blocks take three arguments. The load of `u` before the last draw of each HP bar comes from `u += 0`, not from a fourth argument.
- 990 instructions. Frame `0x40`. Saves `ra`, `s0`-`s7`. `sw s6,
  0x10(sp)` is the fifth argument of `Hud_DrawNumber`.
- Callees: `Tex_SetSprite` (13), `GsSortFastSprite` (19), `GsSortSprite`
  (`0x80035610`, 2), `rsin` (8), `rcos` (2), `Hud_DrawNumber` (11).
- The divides by 30 and by 10 are by constant (`0x88888889`,
  `0x66666667`): plain `/ 30` and `% 10`.

### `Battle_DrawArena` (arena)

- Matched in round 10: `src/job/vs/800C276C.c`.
- 683 instructions. Frame `0x110`. Saves `ra`, `fp`, `s0`-`s7`.
- It copies 4 bytes of `.rodata` `D_8009E670` to `sp+0x60` with
  `lwl`/`lwr`: a local array or struct with an initializer.
- Callees: `Coord_SetRotation` (`0x8001B25C`), `GsGetLws` (`0x80038B70`),
  `GsSetLsMatrix` (`0x8003682C`), `DpqColor` (4), `GsSortPoly`
  (`0x80035440`, 2), `Battle_DrawArenaStrip` (3), `GsInitCoordinate2`
  (`0x80036790`), `GsGetLs` (`0x800388A0`), `rsin`, `rcos`.

### `Fx_DrawCriticalArcs` (effect 27)

- 550 instructions. Frame `0x120`. Saves `ra`, `fp`, `s0`-`s7`. The
  argument is kept at `sp+0x120` (its home slot) and reloaded often.
- Inline GTE: `lwc2`/`swc2` and `RTPT`. Use the `gte.h` macros.
- Callees: `GsGetLw`, `GsGetLs`, `GsSetLsMatrix`, `rsin` (4), `rcos` (4),
  `GsSortPoly`.
- Look-alike: `Fx_DrawAuraMotes`.

### `Fx_BuildPrims` (effect set-up)

- Matched in round 11: `src/job/vs/800B82C0.c`.
- 1042 instructions. Frame `0x38`. Saves `ra`, `fp`, `s0`-`s7`.
- Calls 30 matched set-up functions once or twice each, in address
  order. The pointer `gFxPrimAlloc` goes up after each one.
- Its loop counters are `s16` (`sll 16`, `sra 16` on each use).

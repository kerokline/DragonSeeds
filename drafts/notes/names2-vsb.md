# Evidence: vsb (JOB/VS.X, 0x800B9518 to 0x800C46F4)

All addresses are US. I read the matched C of all 53 functions. For the
function tables I read only the pointers and small frame numbers of the
built US `VS.X`. No name is checked in the game.

## Functions

| Name | US address | Evidence |
|---|---|---|
| `Fx_MakeRing` | `0x800B9518` | read: makes `n` point pairs around the z axis with sine and cosine: radius 1 at depth `z`, radius 2 at depth 0. Seven `Fx_Init...` functions call it. It is the pair of `Fx_MakeRingLevel` |
| `Battle_Run` | `0x800B9644` | read: the frame function. Calls `gBattlePhaseFuncs[gBattlePhase]`, then the HUD, animation, arena, camera, fighters and sounds. The exe calls it from five mode handlers |
| `Battle_Load` | `0x800B98B4` | read: phase 0. Loads sound banks, effects, arena, the two dragon files, weapon and reflector, then starts phase 1 |
| `Battle_Intro` | `0x800B9F70` | read: phase 2. Moves the camera through sub-steps, draws a banner for 60 frames, then starts phase 3 and turns the HUD on |
| `Battle_EnterCommands` | `0x800BA3B4` | read: phase 3. Fills two command slots for each player from the pad or from `Ai_PickCommands`. Runs the turn timer. START opens phase 7 |
| `Ai_PickCommands` | `0x800BAF20` | read: picks a command from weighted random tables. With mood 1 to 3 it picks again after the other player has entered both commands |
| `Battle_ResolveRound` | `0x800BB5A0` | read: phase 4. Runs the handler of the lower command number first, then the other. Limits the bonus to -50 to 50. Starts phase 5 |
| `Battle_CmdAdvance` | `0x800BB788` | read: commands 0 and 1. Lowers the distance by 1, or becomes command 6 at distance 0 |
| `Battle_CmdRetreat` | `0x800BB850` | read: command 2. Raises the distance by 1, or becomes command 6 at distance 2 |
| `Battle_CmdAttack` | `0x800BB920` | read: command 3. Works at distance 0 only. Evasion test, critical test, damage from record `0x64` |
| `Battle_CmdSpecial` | `0x800BBC78` | read: command 4. Needs ATTACKS above 0. Damage from SPECIAL, with the type rule |
| `Battle_CmdReflect` | `0x800BC098` | read: command 5. Cancels the damage of a special. Gives a part of it to the attacker when charges are left |
| `Battle_CmdWait` | `0x800BC1CC` | read: command 6. Adds 10 to the bonus when the fighter takes no damage or evades |
| `Battle_PlayRound` | `0x800BC248` | read: phase 5. Starts animations and effect sequences at fixed frames, subtracts the damage from the HP, tests for no HP and time out, and counts the clock down |
| `Battle_EvadeRealign` | `0x800BCB40` | read: entries 0 and 4 of `gEvadeFuncs`. Waits until both sequences end, moves the arena center to the middle of the fighters, then turns the fighters back to face each other |
| `Battle_EvadeCircle` | `0x800BCDE0` | read: entries 1 and 2. For 21 frames it turns the arena around the attacker, so the other fighter goes about 60 degrees around it. It cancels the damage, adds 1 to the evade count and takes 1 from the attack count |
| `Battle_EvadeBoth` | `0x800C4478` | read: entry 3, used when both evade bits are set. Adds 5 to both bonuses (see Notes) and clears the evade state |
| `Battle_UpdateEvade` | `0x800C4508` | read: selects the entry from the two evade bits and calls it. `Battle_PlayRound` calls it while `gEvadeState` is not 0 |
| `Battle_End` | `0x800BD118` | read: phase 6. Selects one of four end functions from the mode and the draw bit. Starts sequence 2 at a fixed frame of the fall |
| `Battle_EndOnePlayer` | `0x800BD314` | read: entry 1, the start for all modes other than 2. Plays the fall, writes the loss word and three counters to `gBattleCtx`. A win goes on to entry 0. A loss or a draw shows a banner and ends |
| `Battle_EndOnePlayerWin` | `0x800BD9CC` | read: entry 0. Only `Battle_EndOnePlayer` starts it, when the player 1 win bit is set. Animation 9, a banner, music, fade out |
| `Battle_EndTwoPlayerDraw` | `0x800BDCD0` | read: entry 2, mode 2 with the draw bit. Writes result 2 for both players, shows both falls when both have no HP, then a banner |
| `Battle_EndTwoPlayerWin` | `0x800BE254` | read: entry 3, mode 2 without the draw bit. The fall of the loser, then animation 9 of the winner with a banner. Writes 1 for the loser and 0 for the winner |
| `Battle_PauseMenu` | `0x800BE954` | read: phase 7. Opens the exe menu `0x8001BF7C`. The menu result goes back to phase 3, or ends the battle. In a two-player battle, pad 1 gives a loss and pad 2 a win for player 1 |
| `Battle_PadPause` | `0x800C46F4` | read: phase 8. Sets both motors of both pads to 0 and does nothing else. `Battle_Run` holds this phase while `gPadPaused` is not 0 |
| `Battle_Init` | `0x800BEA9C` | read: phase 1. Music, fighter values from the two save records, options, flags, the clock (3600 frames) |
| `Battle_InitLights` | `0x800BF1F4` | read: sets three lights, then ambient, light mode, fog and a colour from the arena number. The SDK names are inferred from the arguments |
| `Battle_InitArenaPolys` | `0x800BF2E0` | read: sets the texture page and clut of the floor quads and of the background strips for the arena |
| `Battle_InitCoords` | `0x800BF71C` | read: links the coordinates of arena, fighters and model parts, and clears their rotations |
| `Fighter_InitModels` | `0x800BF9E8` | read: links the model objects of both dragons, their two weapon parts and reflector, starts `Fx_Init`, and links the shared effect models |
| `Fighter_DrawBoth` | `0x800BFFF4` | read: poses and draws both dragons, then starts and draws their effects. Some camera modes hide a fighter |
| `Fighter_StepAnims` | `0x800C1464` | read: steps the frame of both animations. At the end it goes back to animation 0, but animation 8 (the fall) stays at its last frame |
| `Fighter_SetAnim` | `0x800C4680` | read: sets the animation, frame 0, and the length from the motion data |
| `Battle_PlaySeRequests` | `0x800BFDC8` | read: calls `Snd_PlaySe` for each of the two requests, and drops the second when it is the same sound |
| `Battle_UpdateDemo` | `0x800BFEB8` | read: runs only in mode 3. Draws one sprite and ends the battle on a button or after 1800 frames. DM sets mode 3 with random dragons, so "demo" follows from that code |
| `Battle_ClipFloorToHorizon` | `0x800C0264` | read: projects a far floor point to get the horizon line, then puts a draw area below that line in the ordering table and restores the full area |
| `Battle_DrawArena` | `0x800C276C` | read: projects a grid of 22 by 22 floor points, draws the visible quads, then the background strips |
| `Battle_DrawArenaStrip` | `0x800C4318` | read: draws one strip of 4 quads, 256 pixels wide each, cut at the screen edges |
| `Battle_UpdateVibration` | `0x800C409C` | read: runs one of four motor patterns for each pad through exe `0x80015810`. Needs the option bit `0x800000`. Player 2 has it only in mode 2 |
| `Cam_Init` | `0x800C4610` | read: sets the projection distance to 500 and the first view |
| `Cam_Update` | `0x800C0508` | read: a switch on `gCamMode` (24 cases) that writes `gCamView` |
| `Cam_ApplyOrbit` | `0x800C0D84` | read: view = reference + offset turned by the angles of `gCamOrbit` |
| `Cam_StepOrbit` | `0x800C0EF4` | read: changes the angles of `gCamOrbit` each frame: a slow swing (1) or a constant turn around one fighter (4 to 6) |
| `Cam_SelectMode` | `0x800C1184` | read: sets `gCamMode` from the two commands and the distance. The argument is the moment of the round |
| `Cam_StoreView` | `0x800C4580` | read: stores the yaw of the view and a copy of view and reference for the arena code |
| `Hud_Draw` | `0x800C1594` | read: draws the distance marker, command slots, clock, HP, damage, ATTACKS and reflector charges |
| `Hud_DrawNumber` | `0x800C250C` | read: draws a number, one sprite for each digit, with three alignments |
| `Fx_RunSequences` | `0x800C3218` | read: for each fighter with a sequence, adds 1 to its frame and calls `gFxSeqFuncs[n]` |
| `Fx_SeqAttack` | `0x800C32E8` | read: sequence 0, which `Battle_PlayRound` starts for command 3. Starts the strike effect, sounds by weapon group, and a flash at frame 10 of a hit |
| `Fx_SeqSpecial` | `0x800C3608` | read: sequence 1, for command 4. Sound, dim, flash and camera changes at fixed frames. Subtracts one ATTACKS and one reflector charge |
| `Fx_SeqDefeat` | `0x800C3D28` | read: sequence 2. `Battle_End` starts it at a fixed frame of animation 8. It starts action row 4 |
| `Fx_SeqWait` | `0x800C3DC0` | read: sequence 3. `Battle_PlayRound` starts it with animation 6 (command 6). It starts action row 5. The two win functions start it too |
| `Fx_UpdateScreenFlash` | `0x800C3E58` | read: draws a full-screen box: dim (0), back from dim (1), white flash (2, 3) |

## Globals (JOB/VS.X)

| Name | US address | Evidence |
|---|---|---|
| `gBattlePhase`, `gBattlePhaseFuncs` | `0x800F0518`, `0x800C793C` | read: the phase (bit 31 = start) and the table of 9 functions |
| `gBattlePausedPhase` | `0x800FBA08` | read: the phase to go back to after phase 8, -1 for none |
| `gBattleFlags` | `0x800EDC00` | read: the flag word (table in `battle-systems.md`) |
| `gBattlePadPressed` | `0x800F0570` | read: `gPadPressed` with a mask from the mode. US only |
| `gBattleEndFuncs` | `0x800C8E4C` | read: the four end functions of phase 6 |
| `gBattleTurn`, `gBattleRound` | `0x800EEDF0`, `0x800EDB78` | read: the turn count, and 0 or 1 for the round of the turn |
| `gCommandInput`, `gCommands` | `0x800EDB90`, `0x800EDB68` | read: the slots that phase 3 fills, and their copy that the rounds use |
| `gCommandFuncs` | `0x800C8D28` | read: the handler of each command number |
| `gCommandUser`, `gCommandTarget` | `0x800EE5B0`, `0x800EF888` | read: the fighter whose handler runs, and the other fighter |
| `gPendingDamage` | `0x800EDB38` | read: damage to each fighter, -1 for none. After the hit it is the width of the red part of the HP bar |
| `gEvadeState`, `gEvadeFuncs` | `0x800EDB58`, `0x800C8E28` | read: the evade sequence word, and its functions (5 entries) |
| `gFighterStats` | `0x800EE5B8` | read: `0x40` bytes each, copied from the dragon record |
| `gFighterStatus` | `0x800EEDF8` | read: `0x24` bytes each, HP, bonus and counters |
| `gFighterAnim` | `0x800EDBB8` | read: `0x14` bytes each: animation, frame, length |
| `gFighterMotionData` | `0x800C7960` | read: the address of the motion block of each fighter |
| `gAiMood` | `0x800EEE48` | read: phase 3 writes it for a CPU fighter only. The evasion test reads it |
| `gCamMode`, `gCamOrbit`, `gCamOrbitMotion` | `0x800EF0E8`, `0x800EDBE0`, `0x800EDB40` | read: the switch values of `Cam_Update` and `Cam_StepOrbit`, and the angles and offset |
| `gFxSeq`, `gFxSeqFuncs`, `gFxSeqFighter` | `0x800EDB7C`, `0x800C91A0`, `0x800EDBFC` | read: the sequence of each fighter, the table of four, and the loop index that the four functions read |
| `gFlashMode`, `gFlashStep`, `gFlashLevel` | `0x800EDB1C`, `0x800EDB18`, `0x800EDB5C` | read: the three values of `Fx_UpdateScreenFlash` |
| `gSeRequest` | `0x800EF890` | read: one sound for each fighter and frame, -1 for none |
| `gVibration` | `0x800EDBA8` | read: pattern and counter for each pad |
| `gArenaId` | `0x800FB9E0` | read: a copy of byte 6 of `gBattleSetup`. Selects the arena file and strips |

Exe, seen from this lane: `Pad_SetMotor` (`0x80015810`), read: takes
`(pad, motor, value)`, asks an SDK call about the pad, and writes byte 1 or
2 of the send block of that pad. The two arguments and the option bit agree
with the two motors of the pad. "Motor" is inferred.

## Unclear

No function is without a name. These points can make a name better.

1. **Evade.** `0x800BCDE0`, `0x800BCB40`, `0x800C4478`. The view goes to
   the attacker's side, the arena turns for 21 frames, and the other
   fighter goes about 60 degrees around it (21 steps of 32 / 4096).
   QUESTION: When a dragon dodges, does it slip to the side of the attacker?
   Do the two then turn to face each other?
2. **The battle banners.** `0x800B9F70` draws two pictures, 30 frames each,
   before the first turn. The end functions draw one or two pictures.
   QUESTION: Which words are on the screen at the start, on a win, on a
   loss, on a draw, and on time out?
3. **The turning marker at the top.** `0x800C1594`. Two small sprites go
   around an oval at the top center. The oval size follows the distance. At
   the near step, a second sprite blinks behind them. QUESTION: Is this the
   distance display, and what does the manual call its three steps?
4. **The wait command and the win pose.** `0x800C3DC0`. The same effect
   starts for command 6 and for the winner. QUESTION: What does the dragon
   do when you wait, and does the same light show on its win pose?
5. **Display options.** `0x800BEA9C`. One option has values 0 to 3. In a
   two-player battle, 1 adds the HP of both, 2 adds ATTACKS, 3 adds
   reflector charges. Against the CPU, your own side always shows.
   QUESTION: What does the options menu call this setting?
6. **CPU mood.** `0x800BA3B4`, `0x800BAF20`. A CPU that is behind reads your
   commands before it picks. A CPU far ahead takes another table and is
   easier to hit. QUESTION: Does an opponent seem to play better when it is
   losing, and worse when it is far ahead?
7. **The two wave strips of arenas 1 and 2.** `0x800C276C`. Arena 1 has a
   near strip. Arena 2 has a strip that moves without the camera, and a
   mirrored pair of quads. QUESTION: Which arena has something that moves
   in the background (sea, clouds), and what are the four arenas?

## Notes

- **Phases 7 and 8 are settled.** `func_800C46F4` is phase 8. It only stops
  the four pad motors. `Battle_Run` enters it when `gPadPaused` is set and
  leaves it when it is clear. So phase 8 is the hold of the
  controller-disconnect pause, and phase 7 is the START pause menu. Both
  docs are correct. HANDOFF can drop the item.
- One link between the two: in mode 0, START runs phase 7, which opens the
  menu of `Pad_DisconnectPause` (`0x80014E48`) and starts phase 8 at once.
  So the first battle has no normal pause menu.
- **The mode word `0x80084342` can be named.** 0 is the scripted first
  battle (DM `0x800A35B4`, state 40). 1 is a battle from SM. 2 is two
  players (CM, VM). 3 is the demo (DM `0x8009DF50`). `battle-systems.md`
  and `modes.md` say that mode 0 or the modes are not known: stale.
- `battle-systems.md` calls bits `0x200` and `0x400` "knock-back". They are
  the **evade** bits. The hit reaction is animation 7 or 10.
- `battle-systems.md` says the clock countdown is not read. It is at the end
  of `Battle_PlayRound`, one for each frame of phase 5 only.
- `battle.md` says no VS code calls `Battle_Run`, and infers the exe does.
  This is now read: `0x8001B9A0`, `0x8001BA70`, `0x8001BB54`, `0x8001BC48`,
  `0x8001BD38`.
- `battle-systems.md` says `gBattleCtx` `+0x18` and `+0x1C` hold 1 or 2. The
  C gives: 0 not beaten, 1 lost, 2 draw in a two-player battle. A one-player
  draw writes 1 for player 1, so it counts as a loss.
- `Battle_EvadeBoth` tests the command of fighter 0 two times. The second
  test probably had to use fighter 1. **guess**: an error in the original.
- The proposed `Vs...` names of `battle-systems.md` agree with the C. I used
  the lane prefixes in their place.
- The exe keeps its own `func_800B9644` and `D_800EE5B8` (in
  `Model_PoseAndDraw`). `tools/rename.py` does not change them for a `vs`
  line. Check the exe link after the rename.
- Some C files read parts of the renamed objects through split symbols
  (`D_800EF894`, `D_800EEE1C`, `D_800EE5E4`, `D_800EDBC0`). These keep their
  `D_` names.
- `D_8008D610` (exe) is a work block of 28 words that phases reuse for
  different values. I give it no name.

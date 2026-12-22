# Evidence for the names of JOB/SM.X (US)

Status: read 2026-12-21 from the matched C, US disc. No name is checked in the running game.
Where a row speaks of a picture, I unpacked the picture file of the US disc in the scratch folder, placed it at the VRAM address that the code uses, and looked at the rectangle that the code draws.

## Functions

| Name | US address | Evidence |
|---|---|---|
| `Sm_Main` | `0x8009FDD4` | read: resets the scene words when `D_8008A962` is set, picks scene 18 when `D_8009386C` is set, and calls `gSmSceneFuncs[scene]` each frame |
| `Dragon_DrawSummary` | `0x800A18AC` | read: for one record slot it draws the name, species, stage name, age, weight, HP and the money in a box 320 pixels wide |
| `Dragon_DrawStatusPanel` | `0x800A1E58` | read: draws four counts (record `0x2E` to `0x34`), the type, SPECIAL, the count at record `0x60`, MUSCLE, SPEED and WISDOM of one slot. `town.md` calls it the status panel |
| `Dragon_DrawGearPanel` | `0x800A24F4` | read: draws the equipped weapon and reflector of one slot with their stats, then damage and evasion |
| `Save_DrawFileInfo` | `0x800AACB0` | read: draws the date and the name of the save under the list cursor. `Save_Run` is the only caller |
| `Training_DrawProgramPicture` | `0x800BBD68` | read: argument 0 selects one of two sprite sets, muscle (three candles with flames) or special (the tile board with three tiles). `Training_Run` slides it in with x. The pictures were seen in `DT/AK.DAT` |
| `Menu_DrawList` | `0x800BCA04` | read: draws `count` menu buttons in a column from a table of texture places, with an opening scale and another palette for the selected row. Wager and forest menus use it |
| `Menu_DrawYesNo` | `0x800BCB48` | read: draws two buttons and fills the box of the selected one. Their texture places hold the words yes and no in `DT/G0.DAT`. No C function calls it |
| `NameEntry_Reset` | `0x800BCD6C` | read: sets up three sprites, clears the four state words and the name codes. `Breed_NameDragon` calls it before each entry |
| `Dragon_CalcDamageEvasion` | `0x800BF310` | read: for one save and slot it computes record `0x64` (damage) and `0x62` (evasion) from MUSCLE, SPEED, weight and gear, plus 10% for a weapon of the same type |
| `Text_DrawNumber` | `0x800BF5CC` | read: splits a value into digits and draws the last `digits` of them at x, y, without leading zeros |
| `Dlg_ResetText` | `0x800BF980` | read: clears eight words of `gDlgTextState`, so `Dlg_DrawText` starts at the first page |
| `Text_DrawLines` | `0x800BF9AC` | read: draws a code string. A code with high nibble 2 to 6 starts a new line, and 1 or 7 ends the text |
| `Dlg_DrawPageIconIfMore` | `0x800BFAE4` | read: draws the same blinking arrow as `Dlg_DrawPageIcon`, only when the text has another page (`gDlgTextState[7]`) |
| `Dlg_DrawPageIcon` | `0x800BFB7C` | read: draws one of two arrow pictures at the bottom centre. The frame counter selects the picture |
| `Host_StepFace` | `0x800BFC08` | read: while text is typed it steps a mouth frame 0 to 2 each 4 frames. When not, it sets the blink bit with a chance of 1 in 20. `func_800193DC` draws the result |
| `Menu_OpenScale` | `0x800BFCCC` | read: returns `(count - row) * 0x200`, from 0 to `0x1000`. Callers store it as the vertical sprite scale of a menu row that opens |
| `WeaponShop_RunStep` | `0x800BFF48` | read: draws the dialogue line, the host, the money and the background, and calls `gWeaponShopSteps[gWeaponShopStep]` |
| `Shop_DrawHost` | `0x800C3C00` | read: draws the host sprite, its eyes and mouth, and the shaded box behind the dialogue. Both shops call it |
| `Shop_DrawBackground` | `0x800C3DDC` | read: draws two sprites, 256 and 64 pixels wide, that fill the screen. Both shops call it last |
| `Shop_DrawNumber` | `0x800C3EE0` | read: draws a number from right to left with a brightness argument. It draws one 0 for zero |
| `Shop_DrawMoney` | `0x800C4070` | read: draws save `+0x224`, 999999 at most, with the money unit and a frame at the top right |
| `Shop_DrawGearStats` | `0x800C490C` | read: draws the stats of one weapon or reflector, and the plus or minus difference from the equipped one. The Buy steps of both shops call it |
| `Ending_ScrollText` | `0x800C5A7C` | read: moves a list of 24-pixel text strips up, fades each strip in and out, and returns 1 when the last one is gone |
| `Ending_DrawPoster` | `0x800C5CC8` | read: draws one picture that shrinks to its place, then types the dragon name, four counts and the player name on it. The picture is a champion poster (entry 5 of `DT/END.DAT`) |
| `Ending_DrawNumber` | `0x800C6134` | read: draws a number, 999 at most, with 16 by 24 pixel digits. Only `Ending_DrawPoster` calls it |
| `Ending_ResetScroll` | `0x800C6288` | read: sets the start height and brightness of 12 text strips and clears the scroll count |
| `JunkShop_RunStep` | `0x800C6390` | read: the same frame as `WeaponShop_RunStep` for `gJunkShopSteps` |
| `JunkShop_DrawGearOffer` | `0x800CA994` | read: slides in two boxes: the picture of one gear item, and its name and price |
| `Lab_RunRoom` | `0x800CB2AC` | read: draws the dialogue, the host and the background, and calls `gLabRoomFuncs[gLabRoom]`. `Lab_Run` calls it each frame |
| `Shop_DrawMenu` | `0x800D360C` | read: draws `count` menu buttons that open one after the other, and returns 1 when the last one is open. The menus of both shops and of the Clone Lab use it |
| `Breed_DrawTanks` | `0x800D49EC` | read: draws four tanks with a creature and rising bubbles in each. The row moves left, the wanted species gets tank 3, and with mode 1 it flashes three times and starts step 5. The pictures were seen in `DT/S107.DAT` |
| `Breed_DrawSpecies` | `0x800D5E0C` | read: draws the name picture of `gBreedSpecies`, and in the species step a box that pulses over it |
| `Biobank_DrawRemake` | `0x800D6158` | read: draws four strands of 24 balls that turn at two edges, like a helix, and lines of random glyphs that grow. `Biobank_Cells` calls it only in the remake phases |
| `Host_DrawFace` | `0x800D6870` | read: draws an eyes sprite at random for 7 frames (inferred: a blink), and one of three mouth pictures while text is typed. The two shops and the Clone Lab use it |
| `Breed_DrawNumber` | `0x800D6BA4` | read: draws a number from right to left with a brightness. Only the breeding stat panel uses it |
| `Nursery_TakeDragon` | `0x800D6D34` | read: copies record slot 17 to slot 0, sets the gear of both to none and clears slot 17 |
| `Breed_DrawSpecialCount` | `0x800D6EE4` | read: draws column 6 of the phrase row and a slash, next to SPECIAL. `breeding.md` has column 6 as the count of special attacks |
| `Shop_SlidePos` | `0x800D701C` | read: returns plus or minus the square of a step that goes to 0 or 16, plus an offset. Callers store it as an x position |
| `Shop_SlideDistance` | `0x800D7080` | read: returns the square of the same step. Callers store it as the x of the host sprites |
| `Shop_DrawButtonHelp` | `0x800D70C4` | read: draws the first `rows` rows of a picture with the pad buttons and what they do (select, decide, return) |
| `MuscleGame_DrawCandles` | `0x800D87D0` | read: draws the shaded text box, the candle stand, three candles and three flames. The pictures were seen in `DT/AK.DAT` |
| `MuscleGame_DrawResult` | `0x800D8924` | read: draws the result panel, the stand, the three cut candles with their tops, the time and the points |
| `MuscleGame_StepFlames` | `0x800D8C38` | read: sets the picture of the six flame sprites from the frame count modulo 24 |
| `MuscleGame_DrawBackground` | `0x800D8F40` | read: draws the two sprites that fill the screen |
| `MuscleGame_DrawTarget` | `0x800D8FC0` | read: draws the round label, the target time and its unit |
| `MuscleGame_DrawCover` | `0x800D9064` | read: draws two sprites 320 by 144 that rise before the run. In the run the candles are not drawn. See question 1 |
| `MuscleGame_DrawConfirmIcon` | `0x800D90E4` | read: draws the picture of the confirm button in the instruction text. US has cross and JP has circle |
| `MuscleGame_DrawSlashIcon` | `0x800D9168` | read: draws the picture of the circle button in the start line. Circle is the slash |
| `MuscleGame_ClearRound` | `0x800D95F4` | read: clears the run count, the time and the points, and makes the candle tops and flames full bright again |
| `MuscleGame_InitResult` | `0x800D9EA4` | read: sets up all sprites that `MuscleGame_DrawResult` draws. It runs at the slash and at the time-out |
| `MuscleGame_SetDigits` | `0x800DA930` | read: sets the digit pictures of the round, points, target time and slash time |
| `MuscleGame_SetTimeDigits` | `0x800DAC10` | read: the same as `MuscleGame_SetDigits` without the points. Only the 10-point state uses it, because it has two digits |
| `SpecialGame_ClearRound` | `0x800DB624` | read: clears the tile cells, the counters and a frame count when a round starts |
| `SpecialGame_LoadEffect` | `0x800DB65C` | read: unpacks one of three data blocks, by the dragon type, to `0x80120000`. State 3 gives that address to the effect start `func_800514A4` |
| `SpecialGame_DrawTiles` | `0x800DCB10` | read: draws the board and the three tiles |
| `SpecialGame_DrawCursor` | `0x800DCC68` | read: draws the board and the cursor, not the tiles |
| `SpecialGame_DrawBoard` | `0x800DCD7C` | read: draws the board and its frame only |
| `SpecialGame_DrawRound` | `0x800DCE64` | read: draws the text box and the round label |
| `SpecialGame_DrawTotal` | `0x800DCF14` | read: draws the text box, the last round label and the total points (0, 5, 10 or 20) |
| `SpecialGame_DrawHitTile` | `0x800DD1B8` | read: draws the board and only the tile that the host asked for. The hit state uses it |
| `SpecialGame_DrawTextBox` | `0x800DD54C` | read: draws the shaded box behind the text |
| `SpecialGame_DrawBackground` | `0x800DD594` | read: draws the two sprites that fill the screen |
| `SpecialGame_DrawPickIcon` | `0x800DD614` | read: draws the picture of the button that picks a cell. US has cross and JP has triangle |
| `SpecialGame_DrawStartIcon` | `0x800DD65C` | read: draws the picture of the start button in the instruction text. US has cross and JP has circle |
| `MuscleGame_CutTwoCandles` | `0x800DD6A4` | read: moves the tops and flames of two candles to the right and darkens them. The 5-point state uses it |
| `MuscleGame_CutThreeCandles` | `0x800DD790` | read: the same for three candles. The 10-point state uses it |
| `MuscleGame_CutOneCandle` | `0x800DD8E4` | read: the same for one candle. The 3-point state uses it |

## Objects

| Name | US address | Evidence |
|---|---|---|
| `gDlgTextHasMore` | `0x8010D144` | read: it is `gDlgTextState[7]`. `Dlg_DrawText` sets it to 1 when a page is full and another page follows |
| `gDlgEmptyLine` | `0x8009FAB8` | read: a line of zero codes. Steps set `gDlgText` to it to show no text |
| `gSceneState` | `0x8010D1F8` | read: the scenes with no step table keep their state words here. Word 0 is the map cursor |
| `gSceneStep` | `0x8010D1FC` | read: word 1 of `gSceneState`. `Town_Load` sets it from `gBattleCtx[1]`, and most of these scenes switch on it |
| `gNameEntryState` | `0x8010D160` | read: four words of `NameEntry_Update`: column, row, name length and character page |
| `gSaveListCursor` | `0x8010D278` | read: the cursor row and the top row of the save list. The code adds them to get the entry |
| `gDragonClassTable` | `0x800E46DC` | read: 3 rows of 6 bytes, by `path % 3` and stage. Class 5 and 6 select the other two species names |
| `gTrainingClassTable` | `0x8010D098` | read: an equal copy of `gDragonClassTable` (compared) that the two minigames use |
| `gStageNameIndex` | `0x800E46F0` | read: 3 rows of 6 bytes, by `path % 3` and stage. It gives the row of `gStageNames` |
| `gStageNames` | `0x800E45D0` | read: the third text of `Dragon_DrawSummary`, after the name and the species |
| `gSpeciesNames` | `0x800DFA00` | read: 3 names for each species. Five drawing functions use it |
| `gTypeNames` | `0x800DDBA8` | read: drawn for record `0x02` and for the weapon attribute |
| `gMonthNames` | `0x800E4CD8` | read: four functions draw row `month - 1` |
| `gDigitRects` | `0x800E4B44` | read: the texture place of the digits 0 to 9. `Text_DrawNumber` uses bytes 0 and 2 |
| `gShopSlideStep` | `0x80100BD0` | read: 0 to 16, the step argument of `Shop_SlideDistance` for the host |
| `gShopMenuOpen` | `0x80100BD1` | read: the result of `Shop_DrawMenu`. The steps test it before they read a button |
| `gShopMenuCursor` | `0x80100BD2` | read: the selected row that goes to `Shop_DrawMenu` |
| `gShopMenuFrames` | `0x8010DAF4` | read: the opening count that goes to `Shop_DrawMenu` |
| `gChoiceCursor` | `0x80100BD8` | read: the selected row that goes to `Menu_DrawChoices` |
| `gChoiceFrames` | `0x80100BD4` | read: the opening count that `Menu_DrawChoices` reads |
| `gShopFrameCount` | `0x8010DB44` | read: `WeaponShop_Run`, `JunkShop_Run` and `Lab_Run` add 1 each frame when the game is not paused |
| `gShopGearKind` | `0x800F874D` | read: bit 0 is 0 for weapons and 1 for reflectors in both shops |
| `gShopWeaponNames` | `0x800F6E2C` | read: equal copy of `gWeaponNames` (compared) |
| `gShopReflectorNames` | `0x800F778C` | read: equal copy of `gReflectorNames` (compared) |
| `gShopWeaponStats` | `0x800F7EDC` | read: equal copy of `gWeaponStats` (compared) |
| `gShopReflectorStats` | `0x800F8398` | read: equal copy of `gReflectorStats` (compared) |
| `gJunkWeaponNames` | `0x800FB584` | read: equal copy of `gWeaponNames` (compared), for the junk shop |
| `gJunkReflectorNames` | `0x800FBEE4` | read: equal copy of `gReflectorNames` (compared) |
| `gJunkWeaponStats` | `0x800FC634` | read: equal copy of `gWeaponStats` (compared) |
| `gJunkReflectorStats` | `0x800FCAF0` | read: equal copy of `gReflectorStats` (compared) |
| `gEndingStep` | `0x800F8926` | read: the state of `Ending_Run`. `Ending_Load` clears it |
| `gEndingScroll` | `0x8010D318` | read: `Ending_ScrollText` adds 6 each frame and uses it, divided by 16, as the height |
| `gEndingPosterZoom` | `0x8010D320` | read: goes from `0x100` to 0. It makes the poster larger while it is not 0 |
| `gBiobankCursor` | `0x8010D3D4` | read: the selected cell, 0 to 15 |
| `gBiobankAction` | `0x8010D3D5` | read: the action, 0 to 4 (`biobank.md`) |
| `gRemakePhase` | `0x8010D3D6` | read: the phase of the remake of a lost dragon |
| `gRemakeFrames` | `0x8010D3D7` | read: the frame count of phase 1. Phase 1 ends at 65 |
| `gRemakeResult` | `0x8010D3D8` | read: `Rng_Range(2)`. 0 makes the dragon again |
| `gMiniGameRects` | `0x8010CC18` | read: texture rectangles of the digits, labels and candle parts, 8 bytes each |
| `gCandleRects` | `0x8010CD90` | read: texture rectangles of the flames, whole candles and the stand, 8 bytes each |
| `gTileGameRects` | `0x8010D00C` | read: texture rectangles of the board, the tiles and the cursor, 8 bytes each |
| `gMiniGameTextBox` | `0x8010DEF0` | read: the shaded polygon behind the text in both minigames |
| `gMiniGameBackSprites` | `0x8010DF60` | read: the two background sprites of both minigames |
| `gMiniGameRoundSprite` | `0x8010DDC8` | read: the sprite of the round label (1st to 3rd) in both minigames |

## Unclear

Each `func_` of the assignment has a name. These groups have a name for what they draw or do, but their role in the game is not certain, or they are objects or arguments without a name.

1. **The cover of the muscle game.** `0x800D9064`, sprites `D_8010DB78[0..1]`, used in states 4 and 1 of `MuscleTraining_Run`. Two green half-transparent sprites, 320 by 144 together, rise from the bottom of the screen before the run. The code does not draw the candles during the run.
   QUESTION: In muscle training, what comes up over the candles just before you must slash? Is it a blindfold, a screen or a computer display? What do you see while you count the time?
2. **The remake effect of the Biobank.** `0x800D6158`, objects `D_8010D978`, `D_8010DA78`, `D_8010DA8C`. Four strands of balls turn like a helix, and random glyphs appear in 6 rows. It runs 65 frames, then a random number selects good or bad.
   QUESTION: When you make a lost dragon again in the Biobank, do you see a DNA helix with text beside it? What does the game call this action?
3. **The tanks of the breeding room.** `0x800D49EC`, objects `D_8010D417`, `D_8010AE30` to `D_8010AE32`, `D_8010D418`, `D_8010D588`, `D_8010D870`. A row of tanks moves left. Tank 3 always holds the species that the player selected. When it is at the centre it flashes three times.
   QUESTION: During cloning, do tanks with creatures move past and stop at one tank? Does the creature change into something at the flashes, or does only the light flash?
4. **A yes/no box that nothing calls.** `0x800BCB48`. No C function calls it, and I found no other use in `src/`. The live choices go through `Menu_DrawChoices` and the exe choice box.
   QUESTION: Is there a yes/no question in the town that looks different from the others, with the selected button filled in red?
5. **The work words of the scenes.** `D_8010D230` (15 words) and `D_8010D228`. Each scene uses the words for its own purpose, so I propose no name. Word 2 of `D_8010D230` is the host face. Word 3 is the menu opening count in the wager, tournament, forest and training scenes. In the forest, `D_8010D228` is known: bit 0 is set when there is no dragon or it is a cocoon, and bit 1 is set when the player cannot meet a wild dragon. It selects one of four menus.
   QUESTION: In the forest, what must be true before you can catch a wild dragon? The code wants a free Biobank cell and a dragon of stage 3, or a flag from before, and the value 1 in `D_8010D258`, which is word 10 of `D_8010D230`: the result of the card check `func_80017F34(1)`. Is that all that a player needs?
6. **The panel of the tournament.** `Tournament_DrawPanel` `0x800B4E2C` has its name, but the meaning of arguments 1, 2, 3 and 5 to 8 is not known. I did not read its six call sites in this pass.
   QUESTION: On the tournament entry screen, which rows does the panel show, and which row has a number of four digits?

## Notes

- `training.md` says that `func_800DB65C` loads a picture set, and infers that the tiles look different for each dragon type. The matched C does not agree. It unpacks from `DT\T.A` to `0x80120000`, and state 3 gives that address to the effect start `func_800514A4`. So the attack effect changes with the type. The tiles come from `DT\AK.DAT` and are the same for all types.
- `training.md` infers that tile 0 is red, 1 is blue and 2 is yellow. The pictures confirm this.
- The points of the muscle game are the number of candles that the slash cuts: 3 points for one, 5 for two and 10 for three.
- `panels.md` says that the rows of `0x800F7EDC` and `0x800F8398` have 20 bytes. They have 12 bytes. The names and stats of the gear are in the file three times, and the copies are equal (compared).
- `panels.md` says that `gDlgTextState[7]` is set in step 2. The matched C agrees. `D_8010D144` is that word, and `gDlgTextDone` is word 6.
- `breeding.md` and `tournament.md` infer the counts at record `0x2E` to `0x34`. The poster of the ending has a label for each: `0x2E` win, `0x30` loss, `0x32` kill, `0x34` tie. `Ending_DrawPoster` puts each value beside its label (read from the positions).
- `Ending_ScrollText` scrolls story text, not a staff list. This is from the parts of the pictures that I looked at.
- `Dlg_DrawPageIcon` and the existing `Dlg_DrawNextIcon` (`0x800D6E60`) do the same job. The first is for the scenes with `gSceneState`, the second for the shops and the lab.
- The prefix `Shop_` is new: helpers that both shops share, and some that the Clone Lab uses too. The prefix `Host_` is new: the face of the person who speaks.
- `D_800846DF`, `D_800846E5` and `D_80084670` are fields of `gSave`, slot 0. Do not name them as objects.

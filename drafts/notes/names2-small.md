# Evidence, lane small (CM, TM, VM, O1)

All addresses are US. An overlay address is valid in its own overlay only.
"Compared" means that I compared the bytes of the two tables in the built US overlays.

## JOB/CM.X (team battle)

| Name | US address | Evidence |
|---|---|---|
| `Team_Run` | `0x800A1A94` | read: Runs `gTeamSteps[step]` each frame. It sets step 0 when the mode starts. It is the same code as `Trade_Run` and `Duel_Run`. |
| `Team_Load` | `0x8009D7D0` | read: Step 0. Reads the picture archive of the mode, unpacks it to VRAM, then takes the next step from `gBattleCtx`. `Town_Load` in SM has the same shape. |
| `Team_Setup` | `0x8009D950` | read: Step 1. Polls both cards and runs one setup panel for each player. When both are ready, it copies three dragon ids for each player to `gTeam` and sets step 2. A cancel goes to the title. |
| `Team_Round` | `0x8009F830` | read: Step 2. Applies the result of the last battle (loss counts, HP that the winner keeps), runs both prompts, writes the two fighters to the save blocks and starts the battle mode state. It also prints the round number. |
| `Team_Result` | `0x800A0D18` | read: Step 3. Draws one of three result pictures by `gTeamWinner` and a menu of 2 items: go to step 1, or go to the title. |
| `Team_RunSetupPanel` | `0x8009DF18` | read: Column of one player in step 1: waits for the card, makes the team, shows the 3 names, a 2-item menu and the stat page. Returns 1 when the player is ready. |
| `Team_RunRoundPanel` | `0x800A03D8` | read: Column of one player in step 2: draws the 3 names, a cross over each dragon that lost, and a 2-item menu. Returns 1 or 2 for the chosen item. |
| `Team_MakeFromCard` | `0x8009F43C` | read: Makes three roster ids from the digits in the file names on the card, and stores them in `gTeamIds`. A card that it cannot use gives ids 0, 1 and 2. |
| `Team_CalcStat` | `0x8009EFF0` | read: Kind 0 gives the attack power (muscle and weapon, 999 at most). Kind 1 gives speed divided by total weight, 99 at most. The caller stores them at record `0x64` and `0x62`. |
| `Card_PollBoth` | `0x8009F1DC` | read: Runs the card request for one port, stores the status and a class of 1 to 4 in `gCardPoll`, then changes to the other port. |
| `Card_ResetPoll` | `0x800A1994` | read: Clears the step and the results that `Card_PollBoth` writes. `Team_Setup` calls it at its start. |
| `Menu_DrawFrame` | `0x800A09E0` | read: Draws the top, bottom, left and right edge sprites of a button or title box. A selected box cycles its palette with `gMenuFrameTimer`. The same code is in TM and VM. |
| `Text_DrawNumber` | `0x800A15D8` | read: Splits a number into digits and draws the last N as sprites 8 pixels wide, with no leading zeros. The same code is in TM and VM. |
| `Gear_Level` | `0x800A19E0` | read: The same code as `Gear_Level` in SM: a level of 0 to 2 from a weapon or reflector row. The two limit tables hold the same data as in SM. |
| `gTeamSteps` | `0x800A82BC` | read: The table of step functions that `Team_Run` calls through. |
| `gTeamPanels` | `0x800A84A8` | read: One record for each player: state, sub-state, menu cursor, dragon cursor. Both panel functions use it. |
| `gTeamIds` | `0x800A8440` | read: Three roster ids for each player. `Team_MakeFromCard` writes them. |
| `gTeamWinner` | `0x800A8430` | read: 0 or 1 for the winner, 2 for a draw. `Team_Round` writes it and `Team_Result` selects the pictures with it. |
| `gTeamCarryHp` | `0x800A8498` | read: For each player, a flag and the HP left from the last battle. `Team_Round` uses it to set the HP of the next battle. |
| `gCardPoll` | `0x800A84E8` | read: The port that is polled now, then a done flag and 4 status words for each port. `Card_PollBoth` writes it. |
| `gCardPollStep` | `0x800A8490` | read: The state word of `Card_PollBoth`. |
| `gRosterNames` | `0x800A37A8` | read: 10 codes for each id. The panels draw a team name from it. |
| `gRosterForms` | `0x800A5BE8` | read: 6 bytes for each id: species, type, form bytes, weapon, reflector. The bytes equal `gWildDragonForms` in SM (compared). |
| `gRosterStats` | `0x800A66C8` | read: 7 halfwords for each id: weight, HP, special, attacks, muscle, speed. The bytes equal `gWildDragonStats` in SM (compared). |
| `gRosterProductIds` | `0x800A3728` | read: 32 numbers that `Team_MakeFromCard` compares with each file number. A match gives roster id `0x1B0 + k`. The bytes equal `gForestProductIds` in SM (compared). |
| `gMenuFrameTimer` | `0x800A8458` | read: Counts 0 to 13 each frame when the game is not paused. `Menu_DrawFrame` uses it. |
| `gMenuFramePalettes` | `0x800A83E0` | read: The palette row for each value of `gMenuFrameTimer`. |
| `gDigitUv` | `0x800A83F0` | read: The texture position of each digit sprite of `Text_DrawNumber`. |
| `gMenuButtons` | `0x800A815C` | read: Position, size and texture position of each button and result picture. The menus index it. |
| `gModelForms` | `0x800A81FC` | read: The model form from record `0x29` (row) and `0x28` (column). The battle setup stores it at record `0x7E`, and TM loads the model with it. The three copies hold the same bytes (compared). |
| `gPictureRects` | `0x800A82CC` | read: The VRAM place of each picture that step 0 loads. |
| `gPanelQuitFlags` | `0x800A8438` | read: One word for each player. It tells the step when a cancel can go back to the title. |
| `gWeaponStats` | `0x800A2BE8` | read: 12-byte rows, indexed with the weapon number. The bytes equal `gWeaponStats` in SM (compared). |
| `gReflectorStats` | `0x800A30A4` | read: 12-byte rows, indexed with the reflector number. The bytes equal `gReflectorStats` in SM (compared). |
| `gSpeciesNames` | `0x800A3458` | read: The stat page indexes it with species * 3. |
| `gTypeNames` | `0x800A1B00` | read: The stat page indexes it with the type byte. |

## JOB/TM.X (trade)

| Name | US address | Evidence |
|---|---|---|
| `Trade_Run` | `0x800A61B0` | read: Runs `gTradeSteps[step]` each frame. It is the same code as `Team_Run` and `Duel_Run`. |
| `Trade_Load` | `0x8009D9AC` | read: Step 0. Reads and unpacks the picture archive, then always sets step 1. |
| `Trade_Offer` | `0x800A09C8` | read: Step 2. Runs one offer panel for each player and sets step 3 when both are done. |
| `Trade_Exchange` | `0x800A20F8` | read: Step 3. Shows the two dragon models in turn, swaps the two records, moves the two amounts of money, then shows a menu: trade again or save. |
| `Trade_RunOfferPanel` | `0x800A0E18` | read: Column of one player in step 2: a list of 17 dragons, the stats, an amount of 3 digits and yes or no. Returns 1 when done. |
| `Trade_ResetOffer` | `0x800A6154` | read: Clears the state word of one offer panel. `Trade_Offer` calls it for both players. |
| `Dragon_DrawStats` | `0x800A5B94` | read: Draws the name, species, type, HP, MUSCLE, SPECIAL with the attack count, SPEED, weapon and reflector of one saved dragon. |
| `gTradeSteps` | `0x800A82BC` | read: The table of step functions that `Trade_Run` calls through. |
| `gTradeOffers` | `0x800A8B50` | read: One record for each player: state, cursors, amount digits, chosen slot (`+0x1C`) and money (`+0x20`). `Trade_Exchange` reads the last two. |
| `Card_LoadBoth` | `0x8009DB38` | read: Step 1. Runs one load panel for each player, and sets step 2 when both saves are loaded. A cancel goes to the title. |
| `Card_SaveBoth` | `0x800A2F60` | read: Step 4. Runs one save panel for each player. When both are done, a button goes to the title. |
| `Card_RunLoadPanel` | `0x8009E1E8` | read: Column of one player in step 1: checks the card, lists the saves of the game, loads one with its checksum, and tests that it has a dragon. The VM copy also tests that the dragon can fight and that the player can bet. |
| `Card_RunSavePanel` | `0x800A35E8` | read: Column of one player in step 4: checks that the card holds the loaded file, makes the header, icon and checksum, and writes the two copies of the save. |
| `Card_ResetLoadPanel` | `0x800A6118` | read: Clears the panel record of one player. Only step 1 calls it. |
| `Card_ResetSavePanel` | `0x800A6174` | read: The same body as `Card_ResetLoadPanel`. Only step 4 calls it. |
| `Card_DrawSaveInfo` | `0x800A55A0` | read: Draws the player name and the date (month, day, year) of the selected save. |
| `Dragon_DrawName` | `0x800A58EC` | read: Draws the name of one saved dragon, and its species and type on the next line. |
| `Menu_DrawFrame` | `0x800A4B60` | read: The same code as in CM: the four edges of a button or title box, with a palette cycle when it is selected. |
| `Text_DrawNumber` | `0x800A4E98` | read: The same code as in CM: a number as sprites 8 pixels wide. |
| `Text_DrawNumberWide` | `0x800A524C` | read: The same digit logic, drawn with `Text_DrawGlyph` at 16 pixels for each digit. The panels draw money with it. |
| `gCardPanels` | `0x800A8B98` | read: One record for each player: card busy flag, poll flag, state (`+8`) and card status. The load and save panels use it. |
| `gCardPanelFlags` | `0x800A8B30` | read: US only. The draw flags of the last frame, used while the pause menu is open. |
| `gCardBothReady` | `0x800A8AE0` | read: Set to 1 when both cards pass the first check. It then changes the message at the top. |
| `gCardListCursors` | `0x800A8AF0` | read: For each player: cursor, scroll, and the count of saves on the card. |
| `gSpeciesNames` | `0x800A7B6C` | read: `Dragon_DrawName` indexes it with species * 3. |
| `gTypeNames` | `0x800A6214` | read: `Dragon_DrawName` indexes it with the type byte (record `0x02`). |
| `gMonthNames` | `0x800A807C` | read: US: 9 codes for each month, indexed with month - 1. The JP twin holds only the date marks. |
| `gWeaponNames` | `0x800A624C` | read: Indexed with record `0x6F` or a weapon number. The bytes equal `gWeaponNames` in SM (compared). |
| `gReflectorNames` | `0x800A6BAC` | read: Indexed with record `0x75` or a reflector number. The bytes equal `gReflectorNames` in SM (compared). |
| `gMenuFrameTimer` | `0x800A8B38` | read: Counts 0 to 13 each frame when the game is not paused. `Menu_DrawFrame` uses it. |
| `gMenuFramePalettes` | `0x800A8A74` | read: The palette row for each value of `gMenuFrameTimer`. |
| `gDigitUv` | `0x800A8154` | read: The texture position of each digit sprite of `Text_DrawNumber`. |
| `gMenuButtons` | `0x800A824C` | read: Position, size and texture position of each button and result picture. The menus index it. |
| `gModelForms` | `0x800A817C` | read: The model form from record `0x29` (row) and `0x28` (column). The battle setup stores it at record `0x7E`, and TM loads the model with it. The three copies hold the same bytes (compared). |
| `gPictureRects` | `0x800A82D0` | read: The VRAM place of each picture that step 0 loads. |
| `gPanelQuitFlags` | `0x800A8B40` | read: One word for each player. It tells the step when a cancel can go back to the title. |

## JOB/VM.X (wager battle)

| Name | US address | Evidence |
|---|---|---|
| `Duel_Run` | `0x800A8698` | read: Runs `gDuelSteps[step]` each frame. It is the same code as `Team_Run` and `Trade_Run`. |
| `Duel_Load` | `0x8009D9A4` | read: Step 0. Reads and unpacks the picture archive, then takes the next step from `gBattleCtx`. |
| `Duel_PlaceWagers` | `0x800A0D88` | read: Step 2. Runs one wager panel for each player. When both are done, it prepares both dragons, copies the wagers to `gVmWager` and starts the battle. |
| `Duel_Result` | `0x800A45D0` | read: Step 3. Counts wins, losses, KO wins and draws, moves the wager of the loser to the winner, shows it, then shows a menu: fight again or save. |
| `Duel_RunWagerPanel` | `0x800A195C` | read: Column of one player in step 2: a list of 17 dragons, a menu of weapon, reflector or money, the pick or amount, and yes or no. Returns 1 when done. |
| `Duel_ResetWager` | `0x800A8634` | read: Clears the state word of one wager panel. `Duel_PlaceWagers` calls it for both players. |
| `Duel_DrawPrize` | `0x800A577C` | read: Draws the wager that moves: a weapon name, a reflector name or an amount of money, at a given x. Only `Duel_Result` calls it. |
| `Dragon_CalcBattleStats` | `0x800A16EC` | read: Writes record `0x64` (attack power, 10% more when the weapon type is the dragon type) and `0x62` (speed divided by total weight). The rule is the one in `breeding.md`. |
| `gDuelSteps` | `0x800AA724` | read: The table of step functions that `Duel_Run` calls through. |
| `gDuelWagers` | `0x800AB238` | read: One record for each player: state, dragon slot (`+0x18`), wager kind (`+0x20`) and value (`+0x24`). `Duel_PlaceWagers` copies the last three to `gVmWager`. |
| `gDuelCursors` | `0x800AB1B0` | read: 16 words for each player: the list cursors, tabs and amount digits of `Duel_RunWagerPanel`. |
| `gDuelWinner` | `0x800AB230` | read: 0 or 1 for the winner, 2 for a draw. It selects the result pictures. |
| `gDuelLoserBroke` | `0x800AB288` | read: 1 when the loser has less than 100 money and no weapon and no reflector. The menu then has only the end item. |
| `Card_LoadBoth` | `0x8009DB30` | read: Step 1. Runs one load panel for each player, and sets step 2 when both saves are loaded. A cancel goes to the title. |
| `Card_SaveBoth` | `0x800A595C` | read: Step 4. Runs one save panel for each player. When both are done, a button goes to the title. |
| `Card_RunLoadPanel` | `0x8009E290` | read: Column of one player in step 1: checks the card, lists the saves of the game, loads one with its checksum, and tests that it has a dragon. The VM copy also tests that the dragon can fight and that the player can bet. |
| `Card_RunSavePanel` | `0x800A5FB4` | read: Column of one player in step 4: checks that the card holds the loaded file, makes the header, icon and checksum, and writes the two copies of the save. |
| `Card_ResetLoadPanel` | `0x800A85F4` | read: Clears the panel record of one player. Only step 1 calls it. |
| `Card_ResetSavePanel` | `0x800A8658` | read: The same body as `Card_ResetLoadPanel`. Only step 4 calls it. |
| `Card_DrawSaveInfo` | `0x800A7CC8` | read: Draws the player name and the date (month, day, year) of the selected save. |
| `Dragon_DrawName` | `0x800A8014` | read: Draws the name of one saved dragon, and its species and type on the next line. |
| `Menu_DrawFrame` | `0x800A82BC` | read: The same code as in CM: the four edges of a button or title box, with a palette cycle when it is selected. |
| `Text_DrawNumber` | `0x800A75C0` | read: The same code as in CM: a number as sprites 8 pixels wide. |
| `Text_DrawNumberWide` | `0x800A7974` | read: The same digit logic, drawn with `Text_DrawGlyph` at 16 pixels for each digit. The panels draw money with it. |
| `gCardPanels` | `0x800AB290` | read: One record for each player: card busy flag, poll flag, state (`+8`) and card status. The load and save panels use it. |
| `gCardPanelFlags` | `0x800AB160` | read: US only. The draw flags of the last frame, used while the pause menu is open. |
| `gCardBothReady` | `0x800AB168` | read: Set to 1 when both cards pass the first check. It then changes the message at the top. |
| `gCardListCursors` | `0x800AB170` | read: For each player: cursor, scroll, and the count of saves on the card. |
| `gSpeciesNames` | `0x800AA054` | read: `Dragon_DrawName` indexes it with species * 3. |
| `gTypeNames` | `0x800A86FC` | read: `Dragon_DrawName` indexes it with the type byte (record `0x02`). |
| `gMonthNames` | `0x800AA58C` | read: US: 9 codes for each month, indexed with month - 1. The JP twin holds only the date marks. |
| `gWeaponNames` | `0x800A8734` | read: Indexed with record `0x6F` or a weapon number. The bytes equal `gWeaponNames` in SM (compared). |
| `gReflectorNames` | `0x800A9094` | read: Indexed with record `0x75` or a reflector number. The bytes equal `gReflectorNames` in SM (compared). |
| `gMenuFrameTimer` | `0x800AB198` | read: Counts 0 to 13 each frame when the game is not paused. `Menu_DrawFrame` uses it. |
| `gMenuFramePalettes` | `0x800AB12C` | read: The palette row for each value of `gMenuFrameTimer`. |
| `gDigitUv` | `0x800AA564` | read: The texture position of each digit sprite of `Text_DrawNumber`. |
| `gMenuButtons` | `0x800AA748` | read: Position, size and texture position of each button and result picture. The menus index it. |
| `gModelForms` | `0x800AA664` | read: The model form from record `0x29` (row) and `0x28` (column). The battle setup stores it at record `0x7E`, and TM loads the model with it. The three copies hold the same bytes (compared). |
| `gPictureRects` | `0x800AA7E8` | read: The VRAM place of each picture that step 0 loads. |
| `gPanelQuitFlags` | `0x800AB1A0` | read: One word for each player. It tells the step when a cancel can go back to the title. |
| `gWeaponStats` | `0x800A97E4` | read: As in CM. The bytes equal the SM table (compared). |
| `gReflectorStats` | `0x800A9CA0` | read: As in CM. The bytes equal the SM table (compared). |

## JOB/O1.X (story scene)

| Name | US address | Evidence |
|---|---|---|
| `Story_RunAfterBattle` | `0x8009D748` | read: The only state function of O1. Story state 5 calls it after the first battle of a new game. It sets the start date and money, shows one dialogue with a character picture, then sets story state 6. The table and the loader are in `modes.md`. |
| `Dlg_DrawPages` | `0x8009DF04` | read: Shows the text one code at a time, waits for a button at a page end and draws the lines. The top 4 bits of a code are a control number. DM `0x800A574C` is the same code with another draw order. |
| `Dlg_Reset` | `0x8009E2D4` | read: Clears the state that `Dlg_DrawPages` uses. DM `0x800A6FA8` does the same. |
| `Dlg_DrawPageIcon` | `0x8009E304` | read: Draws a small sprite that moves with the frame counter, only when a page waits for a button. DM `0x800A6FD8` is the same. |
| `Dlg_AnimateFace` | `0x8009E39C` | read: While text appears, it steps a frame number 0 to 2. Else it sets bit 4 at random for a short time. Exe `0x800193DC` draws one part of the character for each. Mouth and blink are inferred. DM `0x800A7070` is the same code. |
| `gDlgWork` | `0x8009E708` | read: State, start, shown and end index, delay and flags of `Dlg_DrawPages`. The DM lane uses the same name for the same record in DM. |
| `gDlgTextDone` | `0x8009E720` | read: Word `+0x18` of the record above. `Dlg_DrawPages` sets it to -1 at the end of the text, and the scene waits for that. |
| `gDlgPageWait` | `0x8009E724` | read: Word `+0x1C` of the record above. It is 1 when a page waits for a button. |
| `gStorySceneStep` | `0x8009E730` | read: The state word of the `switch` in `Story_RunAfterBattle`. |
| `gStoryText` | `0x8009E460` | read: The dialogue codes that `Story_RunAfterBattle` gives to `Dlg_DrawPages`. |

## Exe names seen from small

The exe lane owns these.

| Name | US address | Evidence |
|---|---|---|
| `gCmStep` | `0x8008A76C` | read: The step word of CM (s16 step, s16 start flag). Only CM uses it. |
| `gTmStep` | `0x8008A77C` | read: The step word of TM. |
| `gVmStep` | `0x8008A784` | read: The step word of VM. |
| `gFrameCount` | `0x8008A774` | read: The main loop adds 1 each frame when the game is not paused. The blink effects and the random numbers read it. |
| `gFadeActive` | `0x8008A756` | read: Halfword `+6` of the block that `Fade_Start` writes. `Fade_Start` sets it to 1, and each step waits until it is 0. |
| `Sprite_Init` | `0x8001AE4C` | read: Sets all fields of `gSprites[i]`: page, place, size, texture place, palette. |
| `gSprites` | `0x80092170` | read: The sprite array that `Sprite_Init` fills. |
| `Box_Init` | `0x8001AF50` | read: Sets attribute, place, size and colour of `gBoxes[i]`. |
| `gBoxes` | `0x800931F8` | read: The filled-box array that `Box_Init` fills. |
| `Text_SplitDigits` | `0x8001B324` | read: Splits a number into 8 decimal digits, 99,999,999 at most. |
| `Menu_MoveListCursor` | `0x80019540` | read: Moves a cursor and a scroll value in a list with a window of N rows, and plays the cursor sound. |
| `Card_Update` | `0x80018218` | read: Runs one step of the card request for one port. All card panels call it each frame. |
| `Load_Unpack` | `0x80016AE0` | read: Unpacks one LZSS block. The ring starts at `0xFEE`. |
| `Load_TimToVram` | `0x8001AC08` | read: Reads a TIM header and loads the picture and its palette to VRAM. |
| `Dlg_DrawCharacter` | `0x800193DC` | read: Draws the talking character: a body, and small parts selected by the value of `Dlg_AnimateFace`. |
| `Model_LoadDragon` | `0x8001B06C` | read: Reads the model file for (species, form) into a slot. `Trade_Exchange` calls it. |
| `Model_LoadGear` | `0x800199AC` | read: Unpacks the weapon and reflector models of a slot. The index is the gear number divided by 2. |
| `Model_SetAnim` | `0x8001AFEC` | read: Sets the animation number of a slot, frame 0 and the frame count. |
| `Model_DrawSlot` | `0x80019E44` | read: Sets the coordinates of a slot, calls `Model_PoseAndDraw` and steps the frame. |

Seen, no line in the list: `0x80045EB0`, `0x80045F50` and `0x80045E70` look like the SDK debug-font calls (load, open, select). This is a guess from the arguments in step 0 of CM, TM and VM.

## Unclear

### Functions with no name (2)

1. **CM `0x800A198C` and CM `0x800A1AF8`.** Both functions are empty, and
   no C file in `src/job/cm/` calls them. There is nothing to name.
   Question: none about the game. Is a name such as `Scene_Unused` (SM)
   wanted for an empty function that nothing calls?

### Named functions with an open question about the game

2. **O1 `0x8009D748`: who speaks after the first battle?** The code shows
   one character with a moving face and one dialogue. It then sets the
   start date and money, and the town map follows. The name says only when
   the scene runs. Question: after the first battle of a new game, who
   talks to the player, and in which place? A name for the scene or the
   person is better than `Story_RunAfterBattle`.
3. **CM `0x8009F43C`, `0x800A3728`: a team from the memory card.** The code
   reads the digits in the name of each file on the card. It makes three
   dragons from them. 32 file numbers each give one special dragon as the
   third dragon. Question: in the team battle, do you get other dragons
   when the card has saves of other games? What does the game or the manual
   call this team?
4. **VM steps 2 and 3: the name of the mode.** I use `Duel_` for VM,
   because `Wager_` is the wager place of the town in SM. Question: what
   does the title menu call the mode where two players bet a weapon, a
   reflector or money on one battle? And what does it call the team battle?
5. **VM `0x800A195C`: three tabs in the item lists.** Left and right change
   among three ranges of item numbers, and a letter or mark shows the tab.
   Odd item numbers are green. Question: when you pick a weapon to bet,
   what are the three groups? What is different about a green item?
6. **TM and VM `0x800A8B40` / `0x800AB1A0`, CM `0x800A8438`: when can you
   quit?** The words hold 0, 2, 4, 6 or 7 for each player. Bit 0 lets that
   player go to the title. Bit 1 lets them do it only when the other player
   has bit 2. I named the words, but not the bits. Question: when one
   player has loaded a save and the other has no card in, can either player
   press cancel to go back to the title?
7. **TM `0x800A20F8`, states 0 to 11: the trade scene.** The code shows
   dragon 1, moves it from one side to the other, fades, then does the same
   with dragon 2. The swap of the records comes after both. Question: in a
   trade, do you see each dragon walk or fly across the screen, or turn?

### Globals with no name

- CM `0x800A8480`, TM `0x800A8B10`, VM `0x800AB140`: the state word of the
  running step. CM step 1 and all of TM and VM use the word at `+4`, but
  CM steps 2 and 3 use the word at `+0`. The C also has the second word as
  a symbol of its own (CM `0x800A8484`, TM `0x800A8B14`).
- CM `0x800A8518`, TM `0x800A8AC0` and `0x800A8BD8`, VM `0x800AB2E0`, O1
  `0x8009E738`: work words. Their meaning changes for each step.
- The message rows of the panels. Each is drawn by one or two functions.

## Notes

- **`tools/rename.py` needs one list for each overlay here.** It stops when
  a new name is in one list two times. The shared names (`Menu_DrawFrame`,
  `Card_RunLoadPanel` and others) are in two or three overlays.
- Names that are also in the SM symbol file: `Gear_Level`, `gWeaponStats`,
  `gReflectorStats`, `gWeaponNames`, `gReflectorNames` and `gDlgTextDone`.
  This is on purpose, for the same code or data. The last one has the same
  role only: SM ends with 1 and O1 ends with -1.
- The dispatchers and step 0 of CM, TM and VM have almost the same code. I
  gave each its overlay name (`Team_Run`, `Trade_Run`, `Duel_Run`), because
  each is the entry of its own mode.
- **Shared with DM:** DM `0x800A574C`, `0x800A6FA8`, `0x800A6FD8` and
  `0x800A7070` are the O1 functions `Dlg_DrawPages`, `Dlg_Reset`,
  `Dlg_DrawPageIcon` and `Dlg_AnimateFace`. I read both copies, and I
  use the names from `names-dm.txt`.
- **For the SM lane:** the bytes of `gModelForms` are also in SM at
  `0x800E4694` (72 bytes compared).
- `docs/two-player.md`, "Shared shape", says that step 0 copies the step
  from `0x8008A998[0]`. This is true for CM and VM. TM step 0 always sets
  step 1 (`src/job/tm/8009D9AC.c`).
- `docs/two-player.md`, "The exchange", says that the meaning of record
  `0x2A`, `0x2B` and `0x5E` is not known. `docs/breeding.md` and
  `docs/tournament.md` give it: division (0 is WDC), best rank and event
  bits. So a traded WDC dragon goes to division 1 with best rank 0, and it
  loses its event bits.
- `docs/two-player.md` says that TM and VM steps 1 and 4 are not described.
  They are readable now. Load panel: 33 states and a default. It reads
  the copy at `0x1000` first, then the copy at 0. Save panel: it
  writes the copy at 0, then the copy at `0x1000`.
- VM `Card_RunLoadPanel` refuses a save with no dragon that can fight, and
  a save with less than 100 money and no weapon and no reflector.
- CM `Team_CalcStat` does not add the 10% for a weapon of the same type.
  VM `Dragon_CalcBattleStats` does. So the two modes use different attack
  rules for the same dragon and weapon.
- `docs/two-player.md` proposes no function names for these overlays. It
  proposes field names (battles, wins, losses, KO wins, draws). The matched
  VM `0x800A45D0` agrees with them.

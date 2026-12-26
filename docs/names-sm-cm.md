# Names of the CM and SM pass

These are the tables of the pass of 2026-12-26 in [`names.md`](names.md), "Names of the CM and SM
pass". That page has the rules for a name and the list of the objects that keep the splat name.

Status: **read** from the matched C, which is one source for the two discs, so a name has the same
role on both. "and text" means that the text of the two discs was decoded too, and "measured" means
that the bytes were compared. The rows give the subject of a text in our words. No name was checked
in the running game. "none" in a disc column means that the object is not on that disc.

## JOB/CM.X

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| CM | `gTeamPicturesFile` | `0x8009D718` | `0x8009BB38` | read: `Team_Load` gives this path to `File_Load` |
| CM | `gGearWeaponLevelFormat` | `0x8009D7C0` | `0x8009BBE8` | read: `Gear_Level` prints the level of a weapon with it |
| CM | `gGearReflectorLevelFormat` | `0x8009D7C8` | `0x8009BBF0` | read: the same, for a reflector |
| CM | `gWeaponNames` | `0x800A1B38` | `0x8009FE28` | measured: the bytes are those of `gWeaponNames` of `JOB/VM.X`. No C of CM reads it |
| CM | `gReflectorNames` | `0x800A2498` | `0x800A0468` | measured: the bytes are those of `gReflectorNames` of `JOB/VM.X`. No C of CM reads it |
| CM | `gTeamWaitPictures` | `0x800A8028` | `0x800A4E18` | read: the place and the texture place of the picture of each player while the panel waits for a card |
| CM | `gTeamStatLabels` | `0x800A8038` | `0x800A4E28` | read: the labels of the page with the values of a dragon |
| CM | `gTeamStatUnits` | `0x800A80A8` | `0x800A4E60` | read: the units of that page |
| CM | `gTeamHeadText` | `0x800A80B0` | `0x800A4E68` | read: drawn after the number of the player, in the setup panel, the round panel and the result |
| CM | `gTeamRoundText` | `0x800A80D0` | `0x800A4E78` | read: `Team_Round` draws it after the round number |
| CM | `gTeamPickText` | `0x800A80FC` | `0x800A4E88` | read: three rows while the player selects the dragon to look at |
| CM | `gTeamCardText` | `0x800A8304` | `0x800A4FE8` | read: three rows at the top of `Team_Setup`. The text is about the memory cards |
| CM | `gTeamSlotLabel` | `0x800A8394` | `0x800A5048` | read: drawn before the slot number while the panel waits for a card |
| CM | `gTeamReadyText` | `0x800A839C` | `0x800A5050` | read: the setup panel of a player who is ready |
| CM | `gTeamRoundWaitText` | `0x800A83BC` | `0x800A505C` | read: the round panel of a player who confirmed and waits |
| CM | `gTeamArenas` | `0x800A83DC` | `0x800A5068` | read: `Team_Round` takes entry `Rng_Range(2)` for the arena in `gBattleSetup` |
| CM | `gTeamLostLines` | `0x800A8460` | `0x800A50F0` | read: the two lines that cross out a dragon that lost |
| CM | `gTeamSubStep` | `0x800A8480` | `0x800A5110` | read: the step inside a step of `gCmStep` |
| CM | `gTeamResultCursor` | `0x800A8518` | `0x800A51A8` | read: entry 0 is the cursor of the menu of `Team_Result`. `Team_Setup` clears all 10 entries |
| CM | `gTeamStepFunc` | `0x800A8540` | `0x800A51D0` | read: the function from `gTeamSteps` that `Team_Run` calls |
| CM | `gTeamSlotFormat` | none | `0x8009BB6C` | read: `Team_RunSetupPanel` prints the number of the player with it |

## JOB/SM.X

### Files

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gTownPicturesFile` | `0x8009D898` | `0x8009BF38` | read: `Town_Load` loads it, and puts its pictures at `gTownPictureRects` |
| SM | `gTownMapPicturesFile` | `0x8009D8A4` | `0x8009BF44` | read: `TownMap_Run` loads it |
| SM | `gWeaponShopPicturesFile` | `0x8009D8D4` | `0x8009BF74` | read: loaded for scene 9, the weapon shop |
| SM | `gJunkShopPicturesFile` | `0x8009D8E0` | `0x8009BF80` | read: loaded for scene 10, the junk shop |
| SM | `gHomePicturesFile` | `0x8009D8EC` | `0x8009BF8C` | read: loaded for scene 2, the home |
| SM | `gLabPicturesFile` | `0x8009D8F8` | `0x8009BF98` | read: loaded for scene 11, the Clone Lab |
| SM | `gWeaponStoragePicturesFile` | `0x8009D928` | `0x8009BFC8` | read: `WeaponStorage_Run` loads it |
| SM | `gReflectorStoragePicturesFile` | `0x8009D950` | `0x8009BFD8` | read: `ReflectorStorage_Run` loads it |
| SM | `gRecordsPicturesFile` | `0x8009D978` | `0x8009BFE8` | read: `Records_Run` loads it |
| SM | `gWagerPicturesFile` | `0x8009DBEC` | `0x8009C264` | read: `Wager_Run` loads it |
| SM | `gTournamentPicturesFile` | `0x8009DCB8` | `0x8009C330` | read: `Tournament_Run` loads it |
| SM | `gForestPicturesFile` | `0x8009DE74` | `0x8009C4EC` | read: `Forest_Run` and `ForestFarewell_Run` load it |
| SM | `gTrainingPicturesFile` | `0x8009DF50` | `0x8009C5C8` | read: `Training_Run` loads it |
| SM | `gTrainingProgramPicturesFile` | `0x8009DF5C` | `0x8009C5D4` | read: step 0 of `Training_Run` loads it. It holds the pictures of the programs ([`training.md`](training.md)) |
| SM | `gEndingPicturesFile` | `0x8009E0E4` | `0x8009C75C` | read: `Ending_Load` loads it |
| SM | `gNurseryLabPicturesFile` | `0x8009FB9C` | `0x8009E998` | read: `Nursery_ShowDragon` loads it before it goes back to the reception. Measured: the same path as `gLabPicturesFile` |
| SM | `gSpecialTrainingEffectsFile` | `0x8009FD74` | `0x8009EB60` | read: `SpecialTraining_Run` loads it |

### Town, status and storage

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gTownPictureRects` | `0x800E4A8C` | `0x800E05E0` | read: the places in VRAM of the pictures that `Town_Load` loads |
| SM | `gHomePictureRects` | `0x800E4DB0` | none | read: the same, for three pictures of the home |
| SM | `gTownLightColors` | `0x800E4AE4` | `0x800E0638` | read: the attribute and the color of the boxes over the picture. The row is a part of the day |
| SM | `gTownLoadDebugText` | `0x8009D894` | `0x8009BF34` | read: `Town_Load` prints it |
| SM | `gTownMapGearDebugFormat` | `0x8009D8B0` | `0x8009BF50` | read: `TownMap_Run` prints the weapon and the reflector before it loads their models |
| SM | `gDateUnits` | none | `0x800E0318` | read: one glyph for each unit of the date. JP only |
| SM | `gStatusLabels` | `0x800E472C` | `0x800E0320` | read: the labels of the status panel. The first one is also the attack label in the weapon storage |
| SM | `gStatusUnits` | none | `0x800E0350` | read: the units of these labels. JP reads it and `gStatusUnitsRest` as one table ([`DIVERGENCE.md`](DIVERGENCE.md)) |
| SM | `gStatusUnitsRest` | none | `0x800E0354` | read: the other units of that table. `ReflectorStorage_Run` reads the first one too |
| SM | `gStatusHeadLabels` | `0x800E4780` | `0x800E035C` | read and text: four labels, for the name, the age, the weight and the HP, in the status of a wild dragon and in `Records_Run` |
| SM | `gStatusHeadUnits` | `0x800E47B0` | `0x800E036C` | read: the units of these rows |
| SM | `gGearLabels` | `0x800E47B8` | `0x800E0374` | read: the labels of the gear panel. The storage scenes use some of them |
| SM | `gGearUnits` | `0x800E4848` | `0x800E03C4` | read: the units of the gear panel |
| SM | `gGearNoneText` | `0x800E4E78` | `0x800E0898` | read: drawn in place of a gear name when the dragon has none |
| SM | `gRankTitles` | `0x800E4DC8` | `0x800E082C` | read: the title of the dragon in the panel, by its division. The last rows are for special cases |
| SM | `gRecordLabels` | `0x800E4E58` | none | read and text: the labels of the fight record: wins, losses, kills and ties. US only |
| SM | `gStorageSellText` | `0x800E4EA4` | `0x800E08BC` | read and text: the question before a sale, in the two storage scenes |
| SM | `gStorageGroupUv` | `0x800E4F00` | `0x800E08F8` | read: the texture place of the mark of the group that the player looks at |
| SM | `gStorageGlyphs` | `0x800E4F08` | `0x800E0900` | read: single glyphs that the two storage scenes draw: the marks around a difference, and two labels |

### Name entry and save

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gNameChars` | `0x8009D718` | `0x8009BB38` | measured: the strings of the letters. The bytes are those of `gNameChars` of `JOB/DM.X`. `gNameCellChars` points into it |
| SM | `gNameCharsBlank` | `0x8009D7E8` | `0x8009BE58` | read: `NameEntry_Update` copies its first string when it deletes a letter |
| SM | `gNameCellChars` | `0x800DF5C0` | `0x800DC17C` | read: `NameEntry_Update` copies the string of the selected cell to `gNameEntryString` |
| SM | `gNameGrids` | `0x800DF500` | `0x800DBF54` | read: the glyphs of the grid of each page. The same table is `gNameGrids` in `JOB/DM.X` |
| SM | `gNamePageLabels` | `0x800DF9F8` | `0x800DC5B4` | read: the rows below the grid |
| SM | `gBlankNameString` | `0x8009E050` | `0x8009C6C8` | read: `NameEntry_Reset` copies it to `gNameEntryString` |
| SM | `gNameEntryString` | `0x8010D1A0` | `0x800FC3F8` | read: the name in bytes, two for each letter, in `NameEntry_Update` |
| SM | `gSaveIcons` | `0x800DD968` | `0x800DA974` | read: `Save_Run` copies the palette and the three frames of the icon to the header of the save file |
| SM | `gSaveFilePrefix` | `0x8009D9E8` | `0x8009C058` | read: the start of the name of a new save file |
| SM | `gSaveTitleStart` | `0x8009D9F8` | `0x8009C068` | read: `Save_Run` copies it to the title in the save file |
| SM | `gSaveTitleEnd` | none | `0x8009C07C` | read: JP adds it after `gSaveTitleStart` |
| SM | `gSaveNameDigits` | `0x800E4884` | `0x800E0400` | read: 16 strings of one character. Four of them from the session numbers, and one from a count, end the name of a new save file |
| SM | `gSaveNeedsName` | `0x8010D1F0` | `0x800FC470` | read: a copy of `gSession[0].unk40`. When it is not 0, `Save_Run` makes a new file name |
| SM | `gSaveContinueDebugText` | `0x8009DA14` | `0x8009C090` | read: printed when the save writes to the file of the session |
| SM | `gSaveNewContinueDebugText` | `0x8009DA1C` | `0x8009C098` | read: printed when the save makes the file of the session again |
| SM | `gSaveNewNewDebugText` | `0x8009DA30` | `0x8009C0AC` | read: printed when the save makes a file with a new name |
| SM | `gSaveFileNameFormat` | `0x8009DA28` | `0x8009C0A4` | read: prints each file name that is tried |
| SM | `gSaveNameCountFormat` | `0x8009DA2C` | `0x8009C0A8` | read: prints the count of the files on the card with that name |
| SM | `gSaveSumFormat` | `0x8009DA3C` | `0x8009C0B8` | read: prints the sum two times |
| SM | `gSaveDeleteFailedDebugText` | `0x8009DA48` | `0x8009C0C4` | read: printed when the card cannot delete a file |
| SM | `gSaveNoSpaceText` | `0x800E5964` | `0x800E108C` | read and text: three rows, for a card with no free space |
| SM | `gSavePickFileText` | `0x800E59E8` | `0x800E10E8` | read and text: two rows below it: select a file to write over |
| SM | `gSaveOverwriteText` | `0x800E5A40` | `0x800E1124` | read and text: three rows, the question before a file is written over |
| SM | `gSaveOverwriteKeepCardText` | `0x800E5AC4` | `0x800E1180` | read and text: two rows below that question: do not remove the card |
| SM | `gSaveKeepCardText` | `0x800E5B64` | `0x800E1204` | read and text: the same warning, below the message when `gSaveMessages[1]` is 0 |
| SM | `gSaveSlotLabel` | `0x800E5BBC` | `0x800E1240` | read: four glyphs before the slot number in the list of files |

### Wager

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gWagerGreetTexts` | `0x800E6B90` | `0x800E1FC4` | read: the greetings of the host |
| SM | `gWagerPickText` | `0x800E6BCC` | `0x800E2000` | read: steps 12 and 13: the player selects an opponent |
| SM | `gWagerTauntTexts` | `0x800E7844` | `0x800E2888` | read: step 17: the line of an opponent, two for each opponent |
| SM | `gWagerChallengeTexts` | `0x800E84E8` | `0x800E30F8` | read: step 21: the line of the opponent before the battle |
| SM | `gWagerWinTexts` | `0x800E918C` | `0x800E3968` | read: step 23, after a win of the player |
| SM | `gWagerLossTexts` | `0x800E9DE4` | `0x800E41D8` | read: step 23, after no win |
| SM | `gWagerAfterTexts` | `0x800EA2D0` | `0x800E4550` | read: step 27: the line of the host. Lines 0 to 4 are for a win, 5 for a loss and 6 for a dead dragon |
| SM | `gWagerLeaveText` | `0x800EA2EC` | `0x800E456C` | read: step 9 |
| SM | `gWagerRulesText` | `0x800EA384` | `0x800E45D4` | read: step 11 |
| SM | `gWagerMenuUv` | `0x800EA890` | `0x800E4998` | read: the texture place of each menu item, for `Menu_DrawList` |
| SM | `gWagerLabels` | `0x800EA8C0` | `0x800E49C8` | read: three labels in the panel of the wager |
| SM | `gWagerPickedDebugText` | `0x8009DCB0` | `0x8009C328` | read: `Wager_PickOpponents` prints it at its end |

### Tournament

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gTournamentFirstText` | `0x800EA8F4` | `0x800E49E8` | read: the greeting on the first visit |
| SM | `gTournamentIntroText` | `0x800EAAE4` | `0x800E4B88` | read: step 3, the explanation on the first visit |
| SM | `gTournamentGreetTexts` | `0x800EB3F8` | `0x800E50D0` | read: step 5, three greetings |
| SM | `gTournamentChampionTexts` | `0x800EC404` | `0x800E5A84` | read: step 5, for a champion of the WDC |
| SM | `gTournamentMenuText` | `0x800EB404` | `0x800E50DC` | read: the line above the menu, steps 7, 9 and 25 |
| SM | `gTournamentLeaveText` | `0x800EB49C` | `0x800E5144` | read: step 11 |
| SM | `gTournamentRulesText` | `0x800EB534` | `0x800E51AC` | read: step 13 |
| SM | `gTournamentRefusedTexts` | `0x800EC084` | `0x800E5900` | read: step 15, one line for each entry check ([`tournament.md`](tournament.md)) |
| SM | `gTournamentRankPickText` | `0x800EC414` | `0x800E5A94` | read: the line while the player selects a rank |
| SM | `gTournamentRankTexts` | `0x800ECB60` | `0x800E5EAC` | read: the line that asks to confirm the entry |
| SM | `gTournamentCommentTexts` | `0x800EEF60` | `0x800E7DE0` | read: the comment lines at the map. `gTournamentMapPos` has a place for each |
| SM | `gTournamentGoodLuckText` | `0x800EF0B0` | `0x800E7F30` | read and text: step 21, before the battle |
| SM | `gWdcFirstEventTexts` | `0x800F0008` | `0x800E8EE8` | read: steps 27 and 29, the first event of the WDC |
| SM | `gWdcSecondEventTexts` | `0x800F0AFC` | `0x800E9C9C` | read: steps 33 and 35, the second event of the WDC |
| SM | `gWdcSecondEventMarks` | none | `0x800E9CD8` | read: the marks of the first four lines of `gWdcSecondEventTexts`. JP only |
| SM | `gWdcFirstEventWinText` | `0x800EFC78` | `0x800E8A4C` | read: step 29, after a win |
| SM | `gWdcFirstEventLossText` | `0x800EFF70` | `0x800E8E30` | read: step 29, after a loss |
| SM | `gTournamentMenuUv` | `0x800F0B38` | `0x800E9DB0` | read: the texture place of each menu item |
| SM | `gTournamentPanelSprites` | `0x800F0B44` | `0x800E9DBC` | read: the place and the size of the two parts of the sliding panel |
| SM | `gTournamentPanelRects` | `0x800F0B54` | `0x800E9DCC` | read: the texture places of the class, the rank, the digits and the parts of `Tournament_DrawPanel` |
| SM | `gTournamentArenas` | `0x800F1334` | `0x800EA5A8` | read: its first bytes are the arena in `gBattleSetup`, by the division in `gBattleCtx[2]`. The use of the other bytes of the 44 is not known. `WDC_WEIGHT_SPREAD` also reads it past the end of `gTournamentStatSpread` ([`DIVERGENCE.md`](DIVERGENCE.md)) |
| SM | `gTournamentChampionDebugFormat` | `0x8009DCC4` | `0x8009C33C` | read: prints the line that step 5 selects for a champion |
| SM | `gTournamentModelDebugFormat` | `0x8009DCCC` | `0x8009C344` | read: prints an opponent that has the model of the player's dragon |

### Forest

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gForestGreetTexts` | `0x800F1938` | `0x800EAAD0` | read: step 3 |
| SM | `gForestLeaveText` | `0x800F1CDC` | `0x800EACB8` | read: step 9 |
| SM | `gForestTopicText` | `0x800F1D74` | `0x800EAD20` | read: steps 11 and 13, the line above the menu of topics |
| SM | `gForestTopicTexts` | `0x800F321C` | `0x800EBA20` | read: step 15, one text for each topic |
| SM | `gForestTopicMenuUv` | `0x800F3590` | `0x800EBCFC` | read: the texture place of each topic |
| SM | `gForestMenuUv0` | `0x800F3500` | `0x800EBC6C` | read: entry 0 of `gForestMenuLists`: the texture places of the items of the menu with the kind bits 0 |
| SM | `gForestMenuUv1` | `0x800F3510` | `0x800EBC7C` | read: entry 1 of the same table |
| SM | `gForestMenuUv2` | `0x800F351C` | `0x800EBC88` | read: entry 2 of the same table |
| SM | `gForestMenuUv3` | `0x800F3528` | `0x800EBC94` | read: entry 3 of the same table |
| SM | `gForestReleaseText` | `0x800F194C` | `0x800EAAE4` | read and text: step 17, the question before a release |
| SM | `gForestReleasedText` | `0x800F1BAC` | `0x800EABE8` | read: step 19, after the player says yes |
| SM | `gForestReleaseCancelText` | `0x800F1C44` | `0x800EAC50` | read: step 21, after the player says no |
| SM | `gForestWildIntroText` | `0x800F322C` | `0x800EBA30` | read and text: step 23, before the wild dragons come |
| SM | `gForestWildPickText` | `0x800F32C4` | `0x800EBA98` | read and text: the player selects one of three dragons |
| SM | `gForestWildConfirmText` | `0x800F335C` | `0x800EBB00` | read and text: the question for the selected dragon |
| SM | `gForestWildCaughtText` | `0x800F33F4` | `0x800EBB68` | read and text: the dragon goes to the Biobank |
| SM | `gForestDepartedTexts` | `0x800F37B4` | `0x800EC0EC` | read: the two texts of `ForestFarewell_Run` |

### Training Center

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gTrainingFirstText` | `0x800F37BC` | `0x800EC0F4` | read: the welcome on the first visit |
| SM | `gTrainingGreetTexts` | `0x800F4C28` | `0x800ECD18` | read: the 16 lines of "The greeting" in [`training.md`](training.md) |
| SM | `gTrainingMenuText` | `0x800F4C88` | `0x800ECD78` | read: the line above the main menu |
| SM | `gTrainingLeaveText` | `0x800F4D20` | `0x800ECDE0` | read: step 9 |
| SM | `gTrainingRulesText` | `0x800F4DB8` | `0x800ECE48` | read: step 11 |
| SM | `gTrainingFeeTexts` | `0x800F5194` | `0x800ED188` | read: step 13. One line for each stage, and the last one for a player with too little money |
| SM | `gTrainingProgramRulesTexts` | `0x800F55B8` | `0x800ED2DC` | read and text: what each of the three programs does |
| SM | `gTrainingProgramTexts` | `0x800F6644` | `0x800EDCF8` | read: three lines for each of three moments: steps 23 and 25 |
| SM | `gTrainingResultWaitText` | `0x800F6668` | `0x800EDD1C` | read and text: step 31, before the numbers |
| SM | `gTrainingResultText` | `0x800F66DC` | `0x800EDD6C` | read: step 31 copies it and writes the three gains into it |
| SM | `gTrainingCommentTexts` | `0x800F6D44` | `0x800EE0FC` | read: step 31 shows one of 8 at random |
| SM | `gTrainingMenuUv` | `0x800F6D64` | `0x800EE11C` | read: the texture place of each item of the main menu |
| SM | `gTrainingProgramMenuUv` | `0x800F6D70` | `0x800EE128` | read: the same, for the programs |
| SM | `gTrainingStartMenuUv` | `0x800F6D7C` | `0x800EE134` | read: the same, for the panel of one program |
| SM | `gGearWeaponLevelFormat` | `0x8009DE64` | `0x8009C4DC` | read: `Gear_Level` and step 29 of `Training_Run` print the level of a weapon with it |
| SM | `gGearReflectorLevelFormat` | `0x8009DE6C` | `0x8009C4E4` | read: the same, for a reflector |
| SM | `gTrainingGrowDebugText` | `0x8009DF68` | `0x8009C5E0` | read: step 30 prints it before it adds the gains of the battle |
| SM | `gTrainingNoGrowDebugText` | `0x8009DF6C` | `0x8009C5E4` | read: step 30 prints it before it sets the gains to 0 |

### Growth

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gGrowthAgeDebugFormat` | `0x8009E070` | `0x8009C6DC` | read: `Dragon_ApplyGrowth` prints the count of fights and the age |
| SM | `gGrowthPath0DebugText` | `0x8009E078` | `0x8009C6E4` | read: printed when the path number stays the same |
| SM | `gGrowthPath3DebugText` | `0x8009E080` | `0x8009C6EC` | read: printed when the path number gets 3 more |
| SM | `gGrowthOddsDebugFormat` | `0x8009E088` | `0x8009C6F4` | read: prints the three odds and the result of the random step |
| SM | `gGrowthDepartEndDebugText` | `0x8009E09C` | `0x8009C708` | read: printed when the dragon is gone after its last stage |
| SM | `gGrowthDepartStageDebugText` | `0x8009E0B0` | `0x8009C71C` | read: printed when the dragon is gone because its next stage is the last one |
| SM | `gGrowthAttackUpDebugText` | `0x8009E0BC` | `0x8009C728` | read: printed when a weapon of the dragon's type adds a tenth to the attack |

### Shops

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gShopTypeNames` | `0x800F6DF4` | `0x800EE1AC` | read: the names of the four types, in `Shop_DrawGearStats` |
| SM | `gShopWeaponLabels` | `0x800F8780` | `0x800EF580` | read: the three rows of a weapon, in the same function |
| SM | `gShopReflectorLabels` | `0x800F884C` | `0x800EF64C` | read: the three rows of a reflector |
| SM | `gWeaponGreetBrowseText` | `0x800F8E4C` | `0x800EFA90` | read: entry 0 of `gWeaponGreetTexts`. `WeaponShop_RunStep` compares `gDlgText` with it, to put the player's name in it |
| SM | `gWeaponGreetFinestText` | `0x800F92C4` | `0x800EFD00` | read: entry 6 of the same table, for the same reason |
| SM | `gWeaponGreetOftenText` | `0x800F95C0` | `0x800EFE70` | read: entry 8 of the same table, for the same reason |
| SM | `gWeaponTitleAutographText` | `0x800F9A84` | `0x800F0088` | read: entry 1 of `gWeaponTitleTexts`, for the name of the dragon |
| SM | `gWeaponLeaveCareText` | `0x800FB108` | `0x800F0CA0` | read: entry 2 of `gWeaponLeaveTexts`. Only the JP code compares with it |
| SM | `gWeaponLeavePairText` | `0x800FB214` | `0x800F0D08` | read: entry 3 of `gWeaponLeaveTexts`, for the names of the player and the dragon |
| SM | `gJunkClosedNameText` | `0x800FD628` | `0x800F2714` | read: entry 1 of `gJunkClosedTexts`. `JunkShop_RunStep` compares `gDlgText` with it, to put the player's name in it |
| SM | `gJunkGreetTimingText` | `0x800FD8E8` | `0x800F28AC` | read: entry 0 of `gJunkGreetTexts`, for the same reason |
| SM | `gJunkGreetCashText` | `0x800FDBBC` | `0x800F2A4C` | read: entry 4 of the same table, for the same reason |
| SM | `gJunkGreetBrowseText` | `0x800FDC54` | `0x800F2AB4` | read: entry 5 of the same table, for the same reason |
| SM | `gJunkTitleSmallText` | `0x800FDEE0` | `0x800F2CD0` | read: entry 2 of `gJunkTitleTexts`. `JunkShop_Greet` shows it after a gift too |
| SM | `gJunkWeaponEffectText` | `0x8010082C` | `0x800F4810` | read: entry 8 of `gJunkEffectTexts`. `JunkShop_UseItem` writes the gain into it |
| SM | `gJunkReflectorEffectText` | `0x801008C4` | `0x800F4878` | read: entry 9 of the same table. `JunkShop_UseItem` writes the gain into it |
| SM | `gJunkNoGearText` | `0x80100984` | `0x800F4908` | read: `JunkShop_UseItem` shows it when the dragon has no gear for the item |
| SM | `gJunkUnitTail` | none | `0x8009C784` | read: five glyphs that JP writes after the gain of an item, in `JunkShop_UseItem` and `Item_RaiseStat` |
| SM | `gWeaponSlideNeeded` | `0x8010D294` | `0x800FB90C` | read: `WeaponShop_Browse` sets it to 1 when the host is not at its place, so the slide comes first |
| SM | `gWeaponBuyRate` | `0x8010D2B0` | `0x800FB928` | read: the factor of the price in `WeaponShop_Buy`: 0.8 in a sale, 1.0 at other times |
| SM | `gWeaponEquipRate` | `0x8010D2B8` | `0x800FB930` | read: the same in `WeaponShop_AskEquip` |
| SM | `gWeaponOldPriceRest` | `0x8010D2C0` | `0x800FB938` | read: the part of `gWeaponOldPrice` that still has no digit in the text |
| SM | `gJunkOldPriceRest` | `0x8010D368` | `0x800FB9B6` | read: the same for `gJunkOldPrice` |
| SM | `gJunkSecondText` | `0x8010D353` | `0x800FB9A1` | read: the entry of `gJunkSecondTexts` that comes after the greeting, plus 1. 0 is no second text |
| SM | `gJunkTitlePictureShown` | `0x8010D355` | `0x800FB9A3` | read: `JunkShop_Greet` draws a picture while it is not 0. The title of division 2 sets it |
| SM | `gJunkLeavePhase` | `0x8010D35C` | `0x800FB9AA` | read: the phase of `JunkShop_Leave` |

### Clone Lab

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gLabExplainSteps` | `0x8009FC80` | `0x8009EA6C` | read: `Lab_Explain` copies it. It is the next step for each room |
| SM | `gReceptionGreetNameText` | `0x80101450` | `0x800F4EA0` | read: entry 1 of `gReceptionGreetTexts`. `Lab_RunRoom` compares `gDlgText` with it, to put the player's name in it |
| SM | `gBreedPhraseCellText` | `0x80103698` | `0x800F60FC` | read: the first line of `Breed_PhraseConfirm` |
| SM | `gBreedPhraseAcceptText` | none | `0x800F6094` | read and text: asks to accept the phrase. JP only |
| SM | `gBreedPhraseHelpText` | none | `0x800F9EE0` | read: two rows of help in `Breed_PhraseSelect`. JP only |
| SM | `gBreedPhraseAccepted` | none | `0x800F9F62` | read: 0 when the phrase is in `gBreedRefusedPhrases`, 1 when it is not. JP only |
| SM | `gBreedNameEvolutionText` | `0x801045D4` | `0x800F672C` | read: entry 0 of `gBreedNameComments8`. `Lab_RunRoom` compares `gDlgText` with it, to put the new name in it |
| SM | `gBreedNameAbilityText` | `0x801048A8` | `0x800F68CC` | read: entry 4 of `gBreedNameComments8`, for the same reason |
| SM | `gBreedNameFortuneText` | `0x801051E8` | `0x800F6D44` | read: entry 4 of `gBreedNameComments5`, for the same reason |
| SM | `gBreedNameGoodText` | `0x801052F4` | `0x800F6DAC` | read: entry 0 of `gBreedNameComments2`, for the same reason |
| SM | `gBreedNameTasteText` | `0x8010538C` | `0x800F6E14` | read: entry 1 of `gBreedNameComments2`, for the same reason |
| SM | `gBreedNameHopeText` | `0x80105B94` | `0x800F72F4` | read: entry 3 of `gBreedNameComments3`, for the same reason |
| SM | `gBreedNamePowerfulText` | `0x801061D4` | `0x800F769C` | read: entry 0 of `gBreedNameOtherComments`, for the same reason |
| SM | `gBreedNameChampionText` | `0x801064A8` | `0x800F783C` | read: entry 4 of `gBreedNameOtherComments`. Only the JP code compares with it |
| SM | `gNurseryTypeNames` | `0x8009FBA8` | `0x8009E9A4` | read: the names of three types |
| SM | `gLabPausedStep` | `0x8010D388` | none | read: `Lab_RunRoom` keeps `gShopSlideStep` in it during a pause |
| SM | `gLabPausedFrame` | `0x8010D389` | none | read: the same for `gLabSlideFrame` |
| SM | `gBiobankCellsReady` | `0x8010D3D9` | `0x800FBA19` | read: `Biobank_Cells` sets it after its first frame |

### Muscle training

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gMuscleIntroText` | `0x8010AE68` | `0x800F9FD8` | read and text: how to set the time |
| SM | `gMuscleReadyText` | `0x8010AFE4` | `0x800FA040` | read: state 3, before the candles are covered |
| SM | `gMuscleStartText` | `0x8010C0C8` | `0x800FABD8` | read and text: state 4, the buttons that start and stop the time |
| SM | `gMuscleGain0Text` | `0x8010B07C` | `0x800FA0A8` | read and text: the result for a gain of 0 |
| SM | `gMuscleGain3Text` | `0x8010B114` | `0x800FA110` | read: the same, for a gain of 3 |
| SM | `gMuscleGain5Text` | `0x8010B220` | `0x800FA1C8` | read: the same, for a gain of 5 |
| SM | `gMuscleGain6Text` | `0x8010B32C` | `0x800FA280` | read: the same, for a gain of 6 |
| SM | `gMuscleGain8Text` | `0x8010B438` | `0x800FA338` | read: the same, for a gain of 8 |
| SM | `gMuscleGain9Text` | `0x8010B544` | `0x800FA3F0` | read: the same, for a gain of 9 |
| SM | `gMuscleGain10Text` | `0x8010B650` | `0x800FA4A8` | read: the same, for a gain of 10 |
| SM | `gMuscleGain11Text` | `0x8010B75C` | `0x800FA560` | read: the same, for a gain of 11 |
| SM | `gMuscleGain13Text` | `0x8010B868` | `0x800FA618` | read: the same, for a gain of 13 |
| SM | `gMuscleGain15Text` | `0x8010B974` | `0x800FA6D0` | read: the same, for a gain of 15 |
| SM | `gMuscleGain16Text` | `0x8010BA80` | `0x800FA788` | read: the same, for a gain of 16 |
| SM | `gMuscleGain18Text` | `0x8010BB8C` | `0x800FA840` | read: the same, for a gain of 18 |
| SM | `gMuscleGain20Text` | `0x8010BC98` | `0x800FA8F8` | read: the same, for a gain of 20 |
| SM | `gMuscleGain23Text` | `0x8010BDA4` | `0x800FA9B0` | read: the same, for a gain of 23 |
| SM | `gMuscleGain25Text` | `0x8010BEB0` | `0x800FAA68` | read: the same, for a gain of 25 |
| SM | `gMuscleGain30Text` | `0x8010BFBC` | `0x800FAB20` | read: the same, for a gain of 30 |
| SM | `gMuscleTextPage` | `0x8010DB70` | none | read: the page of the text. It selects when a button picture is drawn. US only |
| SM | `gMuscleTimeSecondDigits` | `0x8010CE24` | `0x800FB60C` | read: the picture of the digit of the seconds (`gMiniGame.unk2`) |
| SM | `gMuscleTimeTenthDigits` | `0x8010CE10` | `0x800FB5F8` | read: the picture of the digit of the tenths (`gMiniGame.unkC`) |
| SM | `gCandleFlameFrames0` | `0x8010CF28` | `0x800FB710` | read: 24 frames of the flame of the first candle, as entries of `gCandleRects` |
| SM | `gCandleFlameFrames1` | `0x8010CEF8` | `0x800FB6E0` | read: the same for the second candle |
| SM | `gCandleFlameFrames2` | `0x8010CEC8` | `0x800FB6B0` | read: the same for the third candle |
| SM | `gMiniGameTalkFaces` | `0x8010CF58` | `0x800FB740` | read: 60 frames of the host's face while the text comes, for the two games |
| SM | `gMiniGameQuietFaces` | `0x8010CFD0` | `0x800FB7B8` | read: 30 frames of the face when the text waits or ended |
| SM | `gMiniGameMaxedText` | `0x8010CB0C` | `0x800FB398` | read and text: the two games show it when the value cannot go up |

### Special training

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| SM | `gSpecialStartText` | `0x8010C1D4` | `0x800FAC5C` | read: the first line, which tells the start button |
| SM | `gSpecialPickRedText` | `0x8010C944` | `0x800FB260` | read and text: the color to find, when `gTileCells[3]` is 0 |
| SM | `gSpecialPickBlueText` | `0x8010C9DC` | `0x800FB2C8` | read and text: the same, for 1 |
| SM | `gSpecialPickYellowText` | `0x8010CA74` | `0x800FB330` | read and text: the same, for 2 |
| SM | `gSpecialRight0Text` | `0x8010C26C` | `0x800FACC4` | read and text: a correct tile. `gTileCells[5]` is 0 |
| SM | `gSpecialRight1Text` | `0x8010C304` | `0x800FAD2C` | read and text: the same, for 1 |
| SM | `gSpecialRight2Text` | `0x8010C39C` | `0x800FAD94` | read and text: the same, for 2 |
| SM | `gSpecialWrong0Text` | `0x8010C434` | `0x800FADFC` | read and text: a wrong tile. `gTileCells[5]` is 0 |
| SM | `gSpecialWrong1Text` | `0x8010C4CC` | `0x800FAE64` | read and text: the same, for 1 |
| SM | `gSpecialWrong2Text` | `0x8010C564` | `0x800FAECC` | read and text: the same, for 2 |
| SM | `gSpecialGain0Text` | `0x8010C5FC` | `0x800FAF34` | read: the result for no correct tile |
| SM | `gSpecialGain5Text` | `0x8010C708` | `0x800FAFEC` | read: one correct tile, a gain of 5 |
| SM | `gSpecialGain10Text` | `0x8010C7A0` | `0x800FB0A4` | read: two correct tiles, a gain of 10 |
| SM | `gSpecialGain20Text` | `0x8010C838` | `0x800FB15C` | read: three correct tiles, a gain of 20 |

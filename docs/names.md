# Names

Status: **measured** 2026-12-20 where a row says "read", and **inferred**
where it says so. A section with its own status line uses that line.
Addresses are US. After the renames, `make` and
`make VERSION=jp` rebuild all 16 images to their retail SHA-1.

## How to name

- A function is `Module_VerbNoun` (`Text_DrawGlyph`). A global object is
  `g` and a name (`gRngSeed`).
- A name needs evidence: the code that was read, a text table that the
  function uses ([`text.md`](text.md)), or an SDK call. Put the evidence
  in the table below. A name without evidence stays `func_` or `D_`.
- A name says what the code does. It is not the game's own text.
- `tools/rename.py LIST` applies a list of names to the US symbol file,
  the JP region map and the C. Then run `make` for both discs.
- The C file of a function keeps its address as its file name.
- An overlay name is valid in its own overlay only, because all overlays
  load at one address. If exe code uses the name, the exe C declares it
  with `IN_IMAGE(<overlay>)`, and the name is also in
  `config/overlay_funcs.symbol_addrs.<version>.txt`. `tools/rename.py`
  writes both.
- A function that no code can reach is `Unused_` and its US address, or
  `Unused_` and what it does. An object of this kind is `gUnused_`.

## Exe

| Name | US address | Evidence |
|---|---|---|
| `Text_DrawGlyph` | `0x8001B490` | read: makes the sprite of one glyph code and sorts it into one of four ordering tables |
| `Text_DrawGlyphOt2` | `0x8001B7A4` | read: the same with a second sprite, always into the table at `0x8008A7B0` |
| `Text_SetGlyphSprite` | `0x8001B5A4` | read: sets position, texture page and size from a glyph code |
| `Text_SetGlyphStyle` | `0x8001B834` | read: stores colour, scale and rotation in `gTextSprite` |
| `gTextSprite`, `gTextSpriteOt2` | `0x800937F8`, `0x800937C8` | read: the sprites of the two draw functions |
| `Snd_PlaySe` | `0x8001A6DC` | read: takes an index into a table of pairs and calls `SsVoKeyOff`, then `SsVoKeyOn` with a volume (`0x80025360`, `0x800253A0`, [`sdk.md`](sdk.md)). Menus call it with 0 on a move, 1 on confirm and 4 on cancel. The volume is byte 2 of `gSoundOptions` (`0x8008A71A`), which is the sound volume of `OptMenu_SoundConfig` (`0x8001D990`). So it is a sound effect |
| `Rng_Range` | `0x800149F4` | read: returns the seed modulo the argument, then changes the seed |
| `Rng_Step` | `0x80014B58` | read: changes the seed only |
| `gRngSeed` | `0x8008A74C` | read: the two functions above |
| `gPadPressed` | `0x8008A938` | read: `Pad_Update` fills it from the receive buffer of port 1. The menus test it with the confirm and cancel masks. `JOB/VS.X` reads bits 16-31 as the second pad |
| `gPadRepeat` | `0x8008A940` | inferred: the menus test it with the four direction bits (`0x1000`, `0x2000`, `0x4000`, `0x8000`) to move a cursor |

## JOB/SM.X

| Name | US address | Evidence |
|---|---|---|
| `Breed_PhraseSelect` | `0x800CD6C4` | read: draws one word from each of two tables with a link word between, and the pad changes the two word indexes |
| `gBreedWordsFirst`, `gBreedWordLink`, `gBreedWordsSecond` | `0x8009E13C`, `0x8009E2BC`, `0x8009E2C0` | read: the tables that `Breed_PhraseSelect` draws. Records are 12 and 10 codes wide |
| `gBreedPhrase` | `0x80100BE6` | read: the first word index is in bits 8-11 and the second in bits 0-3 |
| `gBreedPhraseCursor` | `0x80100BD9` | read: 0 or 2, the word that the pad changes |
| `Breed_PhraseConfirm` | `0x800CE514` | read: shows a random line of the phrase table `0x80103484`, then a choice that keeps the phrase or clears `gBreedPhrase` |
| `Breed_NameDragon` | `0x800CE924` | read: runs the name entry, compares the name with eight word lists, picks a line of the table `0x80104050`, and copies the name to the save record |
| `NameEntry_Update` | `0x800BCF50` | read at its caller: returns non-zero when the name is complete. It uses the name-entry grid `0x800DF500` |
| `gNameEntryText` | `0x8010D1C0` | read: the codes of the name that `Breed_NameDragon` compares and copies |
| `Menu_DrawChoices` | `0x800D39C8` | read: draws `count` choice buttons with an opening animation |
| `Dlg_DrawNextIcon` | `0x800D6E60` | read: draws one small sprite that changes with the frame counter. Callers draw it when a dialogue line is complete, so "next icon" is inferred |
| `gDlgText` | `0x8010DAF0` | read: 42 functions store the address of a dialogue line in it |
| `Save_Run` | `0x800A82FC` | inferred: the only function that uses the save message tables |
| `Wager_Run` | `0x800AAFC0` | inferred: uses all dialogue tables of the wager-battle place |
| `Tournament_Run` | `0x800ADF18` | inferred: uses all dialogue tables of the tournament |
| `Forest_Run` | `0x800B5EDC` | inferred: uses the dialogue tables of the forest |
| `Training_Run` | `0x800B8EF0` | inferred: uses all dialogue tables of the Training Center |

All five `_Run` functions are matched on US (rounds 12 and 14). Four have
a JP twin in the JP region map: `Tournament_Run` JP `0x800AC284`,
`Forest_Run` JP `0x800B3EAC`, `Training_Run` JP `0x800B6C74` and
`Wager_Run` JP `0x800A945C`. Round 15 ported `Save_Run`
(JP `0x800A68EC`).

## JOB/SM.X: scenes and steps

Status: **measured** for the tables and the state words, **inferred**
for what each step does.

SM runs one scene function each frame from `gSmSceneFuncs` (`0x800E4A14`,
20 entries). Three scenes have a table of step functions and a state
word that is the index of the step. Bit 31 of a state word is set when a
step starts, and the step clears it after its setup. The tables were
found as runs of function addresses in `.data`. The matched C of the
scene functions calls through them.

A step name is from the first dialogue line that the step shows
([`text.md`](text.md)) and from the states that it sets.

| Scene | Scene function | Step table | State word |
|---|---|---|---|
| Weapon shop | `WeaponShop_Run` `0x800C62E8` | `gWeaponShopSteps` `0x800F898C` (10) | `gWeaponShopStep` `0x8010D31C` |
| Junk shop | `JunkShop_Run` `0x800CB25C` | `gJunkShopSteps` `0x800FCF84` (12) | `gJunkShopStep` `0x8010D384` |
| Clone Lab | `Lab_Run` `0x800D7184` | `gLabRoomFuncs` `0x80100C74` (5) | `gLabRoom` `0x8010DAA4` |

Weapon shop steps, in table order: `WeaponShop_Init` `0x800C010C`,
`_Greet` `0x800C0E80`, `_Menu` `0x800C1160`, `_Browse` `0x800C1448`,
`_Leave` `0x800C1744`, `_Explain` `0x800C19D4`, `_Buy` `0x800C1D68`,
`_AskEquip` `0x800C2A50`, `_OldGear` `0x800C3144`, `_SendHome`
`0x800C37BC`.

Junk shop steps, in table order: `JunkShop_Init` `0x800C6540`, `_Greet`
`0x800C6A84`, `_Menu` `0x800C70E0`, `_BuyItem` `0x800C73E8`, `_Leave`
`0x800C78C8`, `_Intro` `0x800C7AFC`, `_UseItem` `0x800C7BFC`, `_BuyGear`
`0x800C8E8C`, `_AskEquip` `0x800C9444`, `_OldGear` `0x800C9A44`,
`_SendHome` `0x800CA080`, `_SellTrophy` `0x800CA510`.

The Clone Lab has rooms, and each room has its own step table and state
word. `gLabRoomFuncs` holds `Lab_Init` `0x800CB8CC` and the four room
functions.

| Room | Room function | Step table | State word | Steps, in table order |
|---|---|---|---|---|
| Reception | `Lab_Reception` `0x800CBCDC` | `gReceptionSteps` `0x80100C88` (4) | `gReceptionStep` `0x8010DAA8` | `Reception_Greet` `0x800CBDB8`, `_Talk` `0x800CC11C`, `_Menu` `0x800CC338`, `_Leave` `0x800CC870` |
| Breeding | `Lab_BreedRoom` `0x800CC99C` | `gBreedSteps` `0x80100C98` (8) | `gBreedStep` `0x8010DAAC` | `Breed_Intro` `0x800CCA68`, `Breed_Menu` `0x800CCD78` (JP `0x800CA590`), `Breed_PickSpecies` `0x800CD150`, `Breed_PhraseSelect`, `Breed_Combine` `0x800CE22C`, `Breed_PhraseConfirm`, `Breed_NameDragon`, `Breed_Explain` `0x800D6CEC` |
| Biobank | `Lab_Biobank` `0x800CF554` | `gBiobankSteps` `0x80100CB8` (4) | `gBiobankStep` `0x8010DAB0` | `Biobank_Greet` `0x800CF620`, `_Menu` `0x800CF904`, `Biobank_Cells` `0x800CFCA4` (JP `0x800CD62C`), `Biobank_Explain` `0x800D6D10` |
| Nursery | `Lab_Nursery` `0x800D116C` | `gNurserySteps` `0x80100CC8` (5) | `gNurseryStep` `0x8010DAB4` | `Nursery_Greet` `0x800D1228`, `_Menu` `0x800D1584`, `_Explain` `0x800D6E3C`, `_ShowDragon` `0x800D189C`, `Nursery_MakeDragon` `0x800D1F18` |

Other names of this pass:

| Name | US address | Evidence |
|---|---|---|
| `Lab_Explain` | `0x800D6690` | read: the three `_Explain` steps call it with the address of their state word. It shows the pages of the table `0x8010AE34` |
| `gDlgLineDone` | `0x80100CDD` | inferred: each store to `gDlgText` clears it, and a step waits until it is not zero before it shows a choice |
| `Breed_Combine` | `0x800CE22C` | read: packs `gBreedPhrase` into one byte (first word in bits 4-7), and three times of four adds a random number from -2 to 2 to it. Then it runs a timed sequence of effects and sounds |

`Breed_Combine` shows that the phrase a player picks is not always the
phrase that makes the dragon.

## JOB/SM.X: the scene table

Status: **measured** 2026-12-20 on the US disc where a row says "read",
from the matched C and the disassembly. No name is checked in the game.

The scene number is the 16-bit value at `0x8008A778` (exe). The 16-bit
value at `0x8008A77A` is 1 when a scene starts, and the scene clears it
after its setup. The code stores both at one time, as `0x10000 + scene`.
`Sm_Main` (matched) calls `gSmSceneFuncs[scene]` each frame.

| Index | Name | US address | Evidence |
|---|---|---|---|
| 0 | `Town_Load` | `0x8009FEB8` | read (matched C): loads `DT\G0.DAT` and the town pictures, then starts the scene in `gBattleCtx` |
| 1 | `TownMap_Run` | `0x800A0040` | read: a cursor on 8 places. `TownMap_Enter` (`0x800A15A4`) starts the scene of the place. "Map" is inferred |
| 2 | `Home_Run` | `0x800A2C80` | read (matched C): a menu of 7 pictures. Items 0 to 5 start scenes 3 to 8, and item 6 goes back to the map. "Home" is the owner's account, not measured |
| 3 | `WeaponStorage_Run` | `0x800A32D4` | read: lists the weapons that have a count above 0 in the save block (`+0x239`, 100 bytes). The player can equip one or sell one. It takes no random number. "Weapon" is inferred from the first name of its name table |
| 4 | `ReflectorStorage_Run` | `0x800A4D80` | read: the same code as scene 3 for the second gear list (`+0x29D`, 78 bytes) |
| 5 | `Records_Run` | `0x800A6804` | read: draws 15 trophy flags (`+0xFD4`) and a list of 16 champions (`+0xC54`). `Tournament_Run` writes both. The name is inferred |
| 6 | `Rest_Run` | `0x800A7800` | read (matched C): shows the date and three choices. Each choice calls `Dragon_ApplyGrowth` with a count of 3-hour steps: 1, 2, or the steps to 06:00 of the next day. "Rest" is inferred |
| 7 | `Options_Run` | `0x800A8198` | inferred (matched C): opens the menu of the exe (`0x8001BF7C`) that DM and VS open too. Its items are not read |
| 8 to 15 | | | `Save_Run`, `WeaponShop_Run`, `JunkShop_Run`, `Lab_Run`, `Wager_Run`, `Tournament_Run`, `Forest_Run`, `Training_Run` (above) |
| 16 | `MuscleTraining_Run` | `0x800D71EC` | inferred: `Training_Run` starts it for program 0, and it uses the result lines of the muscle game only |
| 17 | `SpecialTraining_Run` | `0x800DB6F4` | inferred: `Training_Run` starts it for program 1, and it uses the result lines of the special-attack game only |
| 18 | `ForestFarewell_Run` | `0x800B88F8` | read (matched C): `Sm_Main` starts it from scene 1 when `D_8009386C` is not 0. `Dragon_ApplyGrowth` sets that byte when it clears a dragon record. The scene loads the file of the forest and shows one of two lines of the forest keeper. The name is inferred, and it agrees with the owner's account |
| 19 | `Scene_Unused` | `0x800BFD34` | read (matched C): the function is empty. No store of 19 to the scene number was found in the exe, CM, DM, SM, VM or VS |

The places of the map, in cursor order: 0 home, 1 weapon shop, 2 wager,
3 junk shop, 4 forest, 5 tournament, 6 Training Center, 7 Clone Lab.
`TownMap_Enter` has a jump table in this order, and each place puts its
own number back in the cursor (`gSceneState[0]`) when it goes back to the
map.

Scenes 3, 4, 5, 16 and 17 have no table of step functions. Each has a
`switch` on a state word.

The JP scene table (`0x800E0568`) has these addresses at the same
indexes: 1 `0x8009EE30`, 3 `0x800A1CC8`, 4 `0x800A34F0`, 5 `0x800A4CF4`,
8 `0x800A68EC`, 12 `0x800A945C`, 13 `0x800AC284`, 14 `0x800B3EAC`,
15 `0x800B6C74`, 16 `0x800D448C`, 17 `0x800D876C`. After round 15, all
eleven have their name in the JP region map
(`config/job/sm.symbol_addrs.jp.txt`).

`Wager_Run` stores `0x1000C` to `gBattleCtx` at `0x800AD164`: scene 12
with the start flag, the scene to go back to ([`wager.md`](wager.md)).

The exe menu of scene 7 has four items: keys, battle, sound and exit
(`OptMenu_Main` `0x8001C25C`, read 2026-12-21).

Not done: the two other places where `Dragon_ApplyGrowth` sets
`D_8009386C` (`0x800BE8F8`, `0x800BE9C4`).

## JOB/SM.X: breeding data

The evidence for these names is in [`breeding.md`](breeding.md).

| Name | US address |
|---|---|
| `gBreedPhraseStats` | `0x8009E400` |
| `gBreedSpeciesStats` | `0x8009ED00` |
| `gBreedSpecies` | `0x80100BE0` |
| `gBreedNameSum` | `0x80100BE4` |
| `gBreedNameCategory` | `0x80100CDC` |
| `gNurseryBoosts` | `0x8010DAA2` |
| `Breed_DrawStats` | `0x800D3F18` |
| `Nursery_MakeDragon` | `0x800D1F18` |
| `Item_RaiseStat` | `0x800C8AEC` |
| `Dragon_ApplyGrowth` | `0x800BE048` |
| `gJunkItemPrices` | `0x800FCF70` |

## Names of the trace pass

Status: **measured** 2026-12-20 on the US disc where a row says "read",
from the disassembly. The doc in the last column has the evidence. No
name is checked in the game. Most of these functions were not matched
then. Since round 14, each one is matched on US. After the renames, `make` and `make VERSION=jp` print `OK`.

Exe:

| Name | US address | Evidence | Doc |
|---|---|---|---|
| `gMode` | `0x8008A780` | read: the main loop calls the table `0x8005186C` with it | [`modes.md`](modes.md) |
| `gDmModeState`, `gStoryState`, `gVmModeState`, `gCmModeState`, `gTmModeState` | `0x8008A950`, `0x8008A960`, `0x8008A988`, `0x8008A94C`, `0x8008A970` | read: the state word of each mode. `gStoryState` 9 loads `JOB/VS.X` | [`modes.md`](modes.md) |
| `Load_Dm`, `Load_O1`, `Load_Sm`, `Load_Vm`, `Load_Cm`, `Load_Tm`, `Load_Vs` | `0x80014FE8`, `0x80014E6C`, `0x800150E8`, `0x80015188`, `0x8001520C`, `0x80015290`, `0x80015314` | read: each gives the name of its `JOB` file to the read call `0x800168F4` | [`modes.md`](modes.md) |
| `Pad_Update` | `0x80015388` | read: fills the pressed, repeat and held words of both pads | [`modes.md`](modes.md) |
| `gPad2Pressed`, `gPad2Repeat`, `gPadHeld`, `gPad2Held` | `0x8008A93C`, `0x8008A944`, `0x8008A89C`, `0x8008A8A0` | read: `Pad_Update` writes them | [`modes.md`](modes.md) |
| `Pad_DisconnectPause` | `0x80013B54` | read: US only. Tests the pad types and stops the game with a menu | [`modes.md`](modes.md) |
| `gPadPaused`, `gSoftReset`, `gPadCheckMode` | `0x8005ACA8`, `0x8008648C`, `0x8008A948` | read: the result, the reset request and the input of `Pad_DisconnectPause`. This answers HANDOFF item 8 for `gPadPaused` | [`modes.md`](modes.md) |
| `Menu_DrawChoiceBox`, `Menu_ResetChoiceBox` | `0x8001A1E4`, `0x8001ACAC` | read: the choice box of one or two rows | [`modes.md`](modes.md) |
| `Model_PoseAndDraw` | `0x80017104` | read: sets the pose of one model and sorts its objects | [`modes.md`](modes.md) |
| `Fade_Start` | `0x80014A68` | read: writes the block that the screen fade reads | [`battle-systems.md`](battle-systems.md) |
| `gCamView` | `0x8008A790` | read: the matched C has it as `GsRVIEW2` | [`battle-systems.md`](battle-systems.md) |
| `Mem_Clear` | `0x8001AF98` | read (matched C): clears `size` bytes | [`forest.md`](forest.md) |
| `gSave` | `0x80084350` | read: the save block of `0x1000` bytes. `Save_Run` writes it as the card file | [`save.md`](save.md) |
| `gCardDir`, `gCardRequest`, `gCardPort` | `0x80093250`, `0x8008D800`, `0x8008D770` | read: the card directory, the request and the port status | [`save.md`](save.md) |
| `gBattleSetup` | `0x80084340` | read: the caller of a battle fills it, and `JOB/VS.X` reads it | [`training.md`](training.md) |
| `gBattleCtx` | `0x8008A998` | read: the scene and step to go back to, the battle parameters and the result words | [`tournament.md`](tournament.md) |
| `gWagerOpponents` | `0x80093860` | read: `Wager_PickOpponents` writes three opponents | [`wager.md`](wager.md) |
| `gBiobankLastCell` | `0x8005188C` | read: the cell of the last dragon that was taken out, plus 1 | [`biobank.md`](biobank.md) |
| `gTeam` | `0x80091DB8` | read: `JOB/CM.X` writes three ids and a loss count for each player | [`two-player.md`](two-player.md) |
| `gVmWager` | `0x80093820` | read: `JOB/VM.X` writes the kind, value and slot of each wager | [`two-player.md`](two-player.md) |

`JOB/SM.X`:

| Name | US address | Evidence | Doc |
|---|---|---|---|
| `Dlg_DrawText`, `gDlgTextState`, `gDlgTextDone` | `0x800BC434`, `0x8010D128`, `0x8010D140` | read: draws text in pages of 3 lines and puts the player name and a dragon name in it | [`panels.md`](panels.md) |
| `gTownMapStep` | `0x8010D158` | read: the state word of `TownMap_Run` | [`town.md`](town.md) |
| `gWeaponStats`, `gReflectorStats`, `gWeaponNames`, `gReflectorNames` | `0x800DEC90`, `0x800DF14C`, `0x800DDBE0`, `0x800DE540` | read: the storage scenes and the rank panel index them with record `0x6F` and `0x75` | [`town.md`](town.md) |
| `WeaponShop_DrawStock`, `gWeaponShopSale` | `0x800C4228`, `0x800F874C` | read: draws the names and prices. The price factor is 0.8 when the flag is set | [`panels.md`](panels.md) |
| `JunkShop_DrawItems`, `gJunkDayItems` | `0x800CAC94`, `0x8010D378` | read: draws the two items that `JunkShop_Init` selects | [`panels.md`](panels.md) |
| `Tournament_DrawPanel` | `0x800B4E2C` | inferred: only `Tournament_Run` calls it. It draws a panel and one number | [`tournament.md`](tournament.md) |
| `Tournament_PickGear`, `Wager_PickGear`, `Gear_Level` | `0x800BFD3C`, `0x800BFDD4`, `0x800BFE94` | read: the gear of an opponent, and a level of 0 to 2 from a gear row | [`tournament.md`](tournament.md), [`wager.md`](wager.md) |
| `gTournamentPrizes`, `gTournamentOpponents`, `gTournamentOpponentStats`, `gTournamentStatSpread`, `gWdcOpponents`, `gWdcOpponentStats`, `gTournamentLossDivisors` | `0x800F0C24`, `0x800F0C94`, `0x800F0FC4`, `0x800F12F4`, `0x800F0F64`, `0x800F1294`, `0x800F0C90` | read: the tables of `Tournament_Run` | [`tournament.md`](tournament.md) |
| `Ending_Load`, `Ending_Run` | `0x800C6350`, `0x800C566C` | read: `Tournament_Run` calls them after a title in the top division | [`tournament.md`](tournament.md) |
| `Wager_PickOpponents` | `0x800ADDCC` | read (matched C): fills `gWagerOpponents` | [`wager.md`](wager.md) |
| `Forest_PickWildDragons`, `Forest_DrawWildStatus`, `gForestWildIds` | `0x800B8558`, `0x800B816C`, `0x8010D110` | read (matched C): three indexes from the file names on the card, and their panel | [`forest.md`](forest.md) |
| `gWildDragonForms`, `gWildDragonStats`, `gForestProductIds` | `0x800E2190`, `0x800E2C70`, `0x800DFCD0` | read: `Forest_Run` copies the first two to the record. The third holds 32 numbers of other products | [`forest.md`](forest.md) |
| `Dragon_ClearRecord` | `0x800BFCF8` | read (matched C): clears the record of one slot | [`forest.md`](forest.md) |
| `Breed_Menu` | `0x800CCD78` | read: the menu of the breeding room, with three choices. It is step 1 of `gBreedSteps` | [`breeding.md`](breeding.md) |
| `Biobank_Cells` | `0x800CFCA4` | read: the grid of 16 cells. It is step 2 of `gBiobankSteps` | [`biobank.md`](biobank.md) |
| `MuscleGame_Init`, `MuscleGame_Reset`, `MuscleGame_ResetRound`, `gMuscleGameState` | `0x800D9680`, `0x800D91B0`, `0x800D9344`, `0x8010AE64` | read: the setup and the state word of scene 16 | [`training.md`](training.md) |
| `SpecialGame_Init`, `SpecialGame_Reset`, `SpecialGame_ShuffleTiles`, `SpecialGame_FixTiles`, `gSpecialGameState`, `gTileCells`, `gTileCellPos` | `0x800DAE4C`, `0x800D9268`, `0x800DD324`, `0x800DD450`, `0x8010D0AC`, `0x8010D0B0`, `0x8010D05C` | read: the setup, the tiles and the state word of scene 17 | [`training.md`](training.md) |
| `gMiniGame` | `0x8010AE40` | read: the work record of both minigames | [`training.md`](training.md) |
| `gTrainingFees` | `0x800F6D88` | read: the fee for each stage | [`training.md`](training.md) |

`D_8010D228` and `D_8010D230` (`JOB/SM.X`) stay without a name. The town
map, the forest and the tournament each use them for their own purpose.

## Names of the second pass

Status: **measured** 2026-12-21 on the US disc where a row says "read",
from the matched C. A row that says "inferred" gives its reason. No name
is checked in the game. After the renames, `make` and `make VERSION=jp`
rebuild all 16 images to their retail SHA-1.

This pass gave a name to each function that was C and had none, except
the ones in "Not named" below. `JOB/CM.X`, `JOB/DM.X`, `JOB/O1.X`,
`JOB/TM.X`, `JOB/VM.X` and `JOB/VS.X` now have a US symbol file
(`config/job/<name>.symbol_addrs.us.txt`).

Rules that this pass added:

- Two overlays can use one name for the same code (`Text_DrawNumber`,
  `Menu_DrawFrame`, `Card_RunLoadPanel`, `Dlg_AnimateFace`).
- The module of each overlay: `Title_`, `NewGame_`, `LoadGame_`,
  `Prologue_` and `Movie_` in DM, `Team_` in CM, `Trade_` in TM, `Duel_`
  in VM, `Story_` in O1. In VS: `Battle_` for the flow and the rules,
  `Fx_` for effects, `Hud_` for the 2D panels, `Cam_` for the camera,
  `Fighter_` for the record and the motion of one dragon, `Ai_` for the
  decisions of the computer player.
- `Host_` in the exe is the development host (the `sim:` device), not a
  person. The speaker of a dialogue is `Portrait_` in the exe.
- `Mdec_` in DM is PsyQ library code, LIBPRESS (measured 2026-12-22 from
  object signatures, [`sdk.md`](sdk.md)). The C functions match the object
  `LIBPRESS`. The two hand-written functions, `0x800A91AC` and `0x800A91DC`
  (JP `0x800A730C` and `0x800A733C`), match the PsyQ 4.2 object `VLC` on both
  discs. The `Mdec_` names say what the code does. They are not the library
  names, and `sdk.md` has the PsyQ name of each public function.

Not named:

- The static functions of the PsyQ library ([`sdk.md`](sdk.md), "What has
  no name"). They are the only functions with a splat name now.

Exe:

| Name | US address | Evidence |
|---|---|---|
| `Game_Main` | `0x80012F08` | read: the first game function. It sets up the hardware, then runs the frame loop: pads, mode table (`gMode`), fade, vertical sync, swap of buffers. |
| `Gfx_InitDisplay` | `0x8001365C` | read: sets the draw and display offsets of the two buffers and the screen size from entry 1 of the size table `0x80051910`. The main function calls it one time. |
| `Gfx_SetScreenMode` | `0x80015520` | read: takes an index below 10 into the same size table and sets the screen size again. The frame loop calls it, and it returns at once when nothing changed. |
| `Gfx_InitOts` | `0x80013844` | read: sets the length and memory of the four ordering tables for both buffers, then clears them. |
| `Gfx_InitView` | `0x800139F8` | read: sets the projection distance, `gCamView`, three lights, the ambient colour and the fog. Each battle state of the exe calls it after the battle. |
| `Gfx_SetClipAreas` | `0x8001AA94` | read: fills two 12-byte draw-area packets, one for each screen buffer, from a rectangle (x0, y0, x1, y1). `TownMap_Run` uses it to clip the 3D dragon to a window. The library call is `SetDrawArea` (`0x80047A30`, [`sdk.md`](sdk.md)). |
| `Fade_Update` | `0x80014790` | read: steps the block that `Fade_Start` writes, and draws a full-screen box with the new level. |
| `Load_DrawNowLoading` | `0x80014A8C` | read: draws one 128 by 16 sprite while `0x800884C0` is not 0. The picture is entry 0 of `DT\L0.DAT`, which the main function loads. I decoded it: it is the loading sign. |
| `Debug_SaveScreenshot` | `0x80019890` | read: copies the shown buffer from VRAM and writes it as a TIM file with a counter in the name, through the `sim:` file device. No caller was found. |
| `Pad_SetupVibration` | `0x80015758` | read: for one port, tests the pad state and, when the pad is stable, gives the library the two motor bytes. The calls are `PadGetState`, `PadSetAct` and `PadSetActAlign` ([`sdk.md`](sdk.md)). |
| `Pad_SetVibration` | `0x80015810` | read: `(port, motor, value)`. Stores one of the two motor bytes that `0x80015758` gave to the library. VS uses it for timed patterns, and only when the vibration option is on. |
| `Pad_OpenPauseMenu` | `0x80014E48` | read: puts the state of `Pad_DisconnectPause` at 4, the menu with "go on" and "quit", for one pad. VS calls it on START in battle mode 0. |
| `Pad_SetPauseSprite` | `0x80014C84` | read: fills the sprite `0x8008A800`. Only `Pad_DisconnectPause` calls it. |
| `Cd_Init` | `0x80014BAC` | read: sets up the CD, tests for the `sim:` device, loads `DRATOC.TBL`, and reads the disc's table of contents. |
| `Cd_FindTocEntry` | `0x800158AC` | read: walks the records of the file table (level, position, size, name) and returns the entry with a given name and level. |
| `Cd_FindFile` | `0x80015A44` | read: splits a path at each backslash and finds each part in the file table with `0x800158AC`. It gives the position and size of the file. |
| `Cd_StartReadFile` | `0x80015BD8` | read: finds a file, seeks, and starts the read of all its sectors. It sets `gCdReadPending` and does not wait. |
| `Cd_StartReadSectors` | `0x800160B8` | read: the same for a count of sectors from a sector offset in the file. |
| `Cd_ReadFileNoToc` | `0x800165FC` | read: finds a file with the library search (`CdSearchFile`), not with the file table, reads it and waits. `Cd_Init` uses it to load the file table. |
| `Host_IsPresent` | `0x800165A0` | read: tries one time to open a file on the `sim:` device and keeps the answer. The retail disc then uses the CD path. |
| `Host_ReadFile` | `0x800166D0` | read: reads a whole file through the file functions and a buffer at `0x80700000`. That address is outside the 2 MB of a retail console, so this is a development path (inferred). |
| `Host_ReadSectors` | `0x80016780` | read: the same for a count of sectors from a sector offset. |
| `File_StartLoad` | `0x80015DB8` | read: selects the CD or the host device for a file name, makes the full path, and calls the read of that device. |
| `File_StartLoadSectors` | `0x80016234` | read: the same selection for a sector range. It tries again until the read does not fail. |
| `File_Load` | `0x800168F4` | read: loads a file to an address. It waits for the end of the read and tries again after an error. The overlays and all `Load_` functions use it. |
| `File_LoadSectors` | `0x80016998` | read: the same for a sector range. No caller was found. |
| `File_ReadSync` | `0x80016A98` | read: returns the state of the read, and clears `gCdReadPending` when it is 0. The `Load_` functions wait for 0. |
| `Str_Find` | `0x80016874` | read: returns the position of one string in another, counted from 1, or 0. |
| `Mem_Move` | `0x80016A44` | read: copies bytes forward or backward, by the order of the two addresses. No caller was found. |
| `Lzss_Decode` | `0x80016AE0` | read: starts a decode of packed data. With no stop flag it decodes all of it now. All callers do that. |
| `Lzss_DecodeChunk` | `0x80016B78` | read: continues the decode, and stops after a chunk when the stop flag is set. No caller was found. |
| `Lzss_DecodeAll` | `0x80016E48` | read: decodes the rest of the stream with no stop. |
| `Lzss_IsActive` | `0x80017054` | read: returns the flag that is 1 from the start to the end of a decode. |
| `Lzss_GetRemaining` | `0x80017064` | read: returns the count of packed bytes that are left, or 0 when no decode is active. |
| `Lzss_SetCallback` | `0x80017088` | read: sets the function that `Lzss_DecodeChunk` calls at the end, and returns the old one. |
| `Lzss_GetChunkSize` | `0x8001709C` | read: returns the chunk size byte. |
| `Lzss_SetChunkSize` | `0x800170AC` | read: sets the chunk size byte. |
| `Lzss_Init` | `0x800170BC` | read: sets the start values of the decoder. The main function calls it one time. |
| `Lzss_GetDest` | `0x800170F4` | read: returns the output pointer. |
| `Card_Init` | `0x80018170` | read: sets the start values of `gCardPort` and `gCardRequest`. |
| `Card_Update` | `0x80018218` | read: takes a request by value and runs one step of the card state machine: file commands, results, and the read of the directory. |
| `Card_Sync` | `0x8001A624` | read: returns the result of the library's card sync call, `MemCardSync`. Callers wait for -1, "no command runs", before they start. |
| `Card_Probe` | `0x80017F34` | read: a sequence of three steps for one port. It returns 0 while it works, then 1 to 4 for the card state. The title and the forest use it. |
| `Card_ResetProbe` | `0x8001A6A8` | read: clears the step word of `Card_Probe`. Both callers call it directly before the probe. |
| `Card_CountBlocks` | `0x8001A654` | read: adds the size of each directory entry in blocks of `0x2000` bytes, rounded up. The save code uses it to find free space. |
| `Snd_Init` | `0x8001872C` | read: starts the sound library, sets the default sound options and marks all four sound banks as empty. |
| `Snd_Shutdown` | `0x8001A6B4` | read: calls `SsEnd`, which removes the timer of the sound library, then `SsQuit`, which calls `SpuQuit` to close the sound chip ([`sdk.md`](sdk.md)). No caller was found. |
| `Snd_LoadBgm` | `0x800187F4` | read: loads one `SND\BGM` file: bank head, bank body and sequence. Then it opens the sequence. It does nothing when that music is loaded already. |
| `Snd_LoadSeBank` | `0x800189FC` | read: `(bank, channel)`. Loads the two files of one `SND\SE` bank into a channel. |
| `Snd_Unload` | `0x80018BBC` | read: takes a mask of channels 1 to 3. It closes the sequence and the bank of each one. Channel 3 is the music. |
| `Snd_StopSe` | `0x8001A760` | read: makes the key-off call that `Snd_PlaySe` makes first, with no key-on. Callers use it to end a sound. |
| `Snd_StopAllVoices` | `0x8001A798` | read: one library call, `SsUtAllKeyOff`, that writes a key-off to all 24 voices (seen in its loop). The pause and the reset use it. |
| `Snd_PlayBgm` | `0x8001A7B8` | read: starts the loaded sequence with endless repeat, and sets bit 1 of `gSndActive`. |
| `Snd_PauseBgm` | `0x8001A7F0` | read: sets the volume of the sequence to 0 (US), pauses it with `SsSeqPause`, and clears bit 1. `Snd_ResumeBgm` can continue it (`SsSeqReplay`). Used for the pause and also at the end of a scene. |
| `Snd_ResumeBgm` | `0x8001A8E4` | read: sets the volume back and continues the sequence. The end of the pause and the title use it. |
| `Snd_FadeBgm` | `0x8001A840` | read: mode 1 fades the music out and mode 0 fades it in, over a time. The calls are `SsSeqSetDecrescendo` for mode 1 and `SsSeqSetCrescendo` for mode 0. The library adds the volume with a minus sign for mode 1. |
| `Snd_PlayXa` | `0x80018CC4` | read: bits 0-15 select one of the four `\XA\ALL` files, bits 16-19 the channel, bit 20 repeat. It starts the stream from the CD. |
| `Snd_UpdateXa` | `0x80018E8C` | read: each 32 frames, tests the CD position against the end. It starts the stream again or stops it and sets `gXaDone`. |
| `Snd_StopXa` | `0x8001A938` | read: sets the CD volume to 0 and gives the CD the pause command. |
| `Snd_ResumeXa` | `0x80019060` | read: sets the CD volume and gives the CD the read command again, from the place where it stopped. |
| `Snd_XaPositionCallback` | `0x8001B2E8` | read: `Snd_UpdateXa` gives it to the CD call. It stores the position in the track word that the end test reads. |
| `Snd_UpdatePause` | `0x80014D7C` | measured (PCSX-Redux, 2026-12-25): when `gPadPaused` changes, stops all sound, or starts the parts that played before. `0x8005AC48` keeps the bits of `gSndActive` in the pause. |
| `Snd_ApplyBgmVolume` | `0x8001A9A0` | read: sets the sequence volume and the CD volume from the music volume option. |
| `Snd_ApplyOutputMode` | `0x8001AA58` | read: sets stereo (0) or mono (1) from the sound option. The options menu draws the word for each value. |
| `Model_LoadDragon` | `0x8001B06C` | read: `(slot, species, form)`. Loads the file of a dragon and unpacks its model, its animations and its textures. |
| `Model_LoadGearFiles` | `0x8001B034` | read: loads `CD\WP.DAT` and `CD\RF.DAT`, the weapon and reflector files. |
| `Model_UnpackGear` | `0x800199AC` | read: `(slot, weapon, reflector)`. Unpacks one weapon and one reflector from the two loaded files, and their textures. |
| `Model_LinkObjects` | `0x80019B74` | read: `(slot, hideWeapon, hideReflector)`. Connects the model parts to the draw objects. Objects 0 and 1 are the weapon and object 2 is the reflector. |
| `Model_InitCoords` | `0x80019F28` | read: sets up the tree of coordinates for two dragons, and clears the rotations. |
| `Model_SetAnim` | `0x8001AFEC` | read: stores the animation number, frame 0 and the length for one slot. |
| `Model_Draw` | `0x80019E44` | read: applies the rotation of a slot, calls `Model_PoseAndDraw`, and steps the animation frame unless the hold argument is set. |
| `Model_SetObjPos` | `0x80017E1C` | read: gives one draw object no rotation and a position, then sets its light and screen matrices. VS effects use it. |
| `Model_MoveTexRows` | `0x8001B1A4` | read: changes each textured polygon of a TMD so that its texture and palette are 256 rows lower in VRAM. The second fighter uses it. It agrees with the `+0x100` of `Tex_Load`. |
| `Coord_SetRotation` | `0x8001B25C` | read: puts a rotation in a coordinate and keeps its position. The dragons and the arena use it. |
| `Tex_Load` | `0x8001A098` | read: sends a TIM to VRAM and stores its place in row `idx` of `gTextures`. Page 1 adds 256 rows. |
| `Tex_SetSprite` | `0x8001E1E8` | read: fills a sprite with the full texture of one row of `gTextures`. |
| `Tim_Load` | `0x8001AB78` | read: sends a TIM to VRAM at its own position. No caller was found. |
| `Tim_LoadAt` | `0x8001AC08` | read: sends a TIM to VRAM at the given picture and palette positions. |
| `Tim_LoadEntryAt` | `0x8001AD7C` | read: unpacks entry `i` of the archive at `0x80160000`, then does the same as `Tim_LoadAt`. |
| `Tim_LoadBackground` | `0x8001ACC4` | read: the same with one fixed place, `(0x1C0, 0)`. The scenes draw that place as a full-screen picture behind all others. |
| `Sprite_Set` | `0x8001AE4C` | read: fills entry `i` of `gSprites` from 12 values. x and y are screen positions from the top left corner. |
| `Box_Set` | `0x8001AF50` | read: fills entry `i` of `gBoxes`: attribute, rectangle and colour. |
| `Portrait_Load` | `0x80019130` | read: loads four pictures of a character: the body and three rows of small face parts. All dialogue scenes call it with a character offset. |
| `Portrait_Draw` | `0x800193DC` | read: draws the body, one of two mouth pictures (flags 1 and 2) and an upper-face picture (flag 16). SM `0x800BFC08` moves the mouth while text appears and sets flag 16 at random when it does not. So flag 16 is a blink (inferred). |
| `Dlg_InitWindow` | `0x800197AC` | read: sets up the four-corner coloured box `0x80092078`. All dialogue scenes make it at the bottom of the screen and draw it behind the text. |
| `Menu_MoveListCursor` | `0x80019540` | read: moves a cursor and a scroll position in a list with up and down, with the cursor sound. `win` is the count of visible rows. |
| `Num_SplitDigits` | `0x8001B324` | read: splits a number into eight decimal digits, with a limit of 99,999,999. |
| `Text_Init` | `0x8001B3FC` | read: sets the start values of `gTextSprite` and `gTextSpriteOt2`. |
| `Text_LoadFontPage` | `0x8001B6AC` | read: sends one unpacked font picture to VRAM. |
| `Text_LoadFont` | `0x8001B710` | read: calls it for three pages and loads the font palettes. The places agree with the pages in `Text_SetGlyphSprite`. |
| `Mode_Start` | `0x8001BDA4` | read: mode 0. Clears two words and sets mode 1. |
| `Mode_InitSound` | `0x80015068` | read: mode 1. Sets reverb and volumes, loads the system sound bank, then sets mode 2. |
| `DmMode_Run` | `0x8001B878` | read: mode 2. Calls the function of `gDmModeState`. A button in states 2 to 5 ends the demo loop. |
| `StoryMode_Run` | `0x8001BDC8` | read: mode 3. Calls the function of `gStoryState`. |
| `VmMode_Run` | `0x8001BE2C` | read: mode 4. Calls the function of `gVmModeState`. |
| `CmMode_Run` | `0x8001BE90` | read: mode 5. Calls the function of `gCmModeState`. |
| `TmMode_Run` | `0x8001BEF4` | read: mode 6. Calls the function of `gTmModeState`. |
| `Mode_Unused` | `0x8001BF58` | read: mode 7. Clears its start flag only. No store of 7 was found (`modes.md`). |
| `DmMode_LoadBattle` | `0x8001B948` | read: state 4: loads `VS.X`, then state 5. |
| `DmMode_RunBattle` | `0x8001B9A0` | read: state 5: runs the battle each frame until its end word is set, then loads DM again. |
| `StoryMode_LoadFirstBattle` | `0x8001BA18` | read: state 2: loads `VS.X` for the battle of a new game, then state 3. |
| `StoryMode_RunFirstBattle` | `0x8001BA70` | read: state 3: runs that battle, then state 4 (load `O1.X`). |
| `StoryMode_EnterTown` | `0x8001BAD0` | read: state 6: sets SM scene 1 and state 7 (load `SM.X`). |
| `StoryMode_LoadBattle` | `0x8001BAFC` | read: state 9: loads `VS.X` for a battle from the town, then state 10. |
| `StoryMode_RunBattle` | `0x8001BB54` | read: state 10: runs that battle, then loads SM again. |
| `VmMode_Start` | `0x8001BBC0` | read: state 0: sets step 1 in `gBattleCtx`, then state 1. |
| `VmMode_LoadBattle` | `0x8001BBF0` | read: state 3: loads `VS.X`, then state 4. |
| `VmMode_RunBattle` | `0x8001BC48` | read: state 4: runs the battle, then loads VM again. |
| `CmMode_Start` | `0x8001BCBC` | read: state 0: sets step 1 in `gBattleCtx`, then state 1. |
| `CmMode_LoadBattle` | `0x8001BCE0` | read: state 3: loads `VS.X`, then state 4. |
| `CmMode_RunBattle` | `0x8001BD38` | read: state 4: runs the battle, then loads CM again. |
| `OptMenu_Run` | `0x8001BF7C` | read: opens or runs the menu that `Options_Run`, DM and the VS pause share. It draws the frame and calls one of six pages (`0x80052388`). |
| `OptMenu_Main` | `0x8001C25C` | read: page 0. Four items: keys, battle, sound, exit. The labels were read from the decoded picture (`DT\D0.DAT`, entry 20). |
| `OptMenu_Surrender` | `0x8001C654` | read: page 1. The VS pause opens it. It asks one player to give up, and the cursor starts on "no". "Yes" gives result 2 or 3, and VS then ends the battle. |
| `OptMenu_BattleConfig` | `0x8001C954` | read: page 2. Changes bytes 0 to 3 of `gOptions`: pad or automatic for each player, input time limit, how much data the screen shows, vibration. |
| `OptMenu_KeyPickPlayer` | `0x8001D180` | read: page 3. Selects player 1 or 2, then opens page 4. Used for two players only. |
| `OptMenu_KeyConfig` | `0x8001D454` | read: page 4. Selects one of four button layouts for one player (`gOptions[4 + player]`) and draws a picture of it. |
| `OptMenu_SoundConfig` | `0x8001D990` | read: page 5. Changes stereo or mono, music volume and sound volume, and plays the music as a test. |
| `Shot_Start` | `0x800514A4` | read: starts an object that flies from one point to another in N frames: path, model and camera. `SpecialTraining_Run` calls it at the chosen tile, with a model for the type of the dragon. |
| `Shot_SetPath` | `0x80051090` | read: stores both points and computes the step of each axis. |
| `Shot_Step` | `0x800512F0` | read: moves the object one step to its target and turns it. |
| `Shot_Update` | `0x80051548` | read: steps the object and draws all its parts. It returns 0 when the flight is over. |
| `Shot_InitView` | `0x80051688` | read: sets the camera of the flight. |
| `Shot_SetRotation` | `0x80051714` | read: puts a rotation in the coordinate of the object. Only `Shot_Step` calls it. |
| `Shot_LinkModel` | `0x800517A0` | read: connects the parts of a TMD to the draw objects of the flight. |
| `gNowLoading` | `0x800884C0` | read: `Load_DrawNowLoading` draws its sign while it is not 0. Each change of mode or scene sets it, and a fade-in clears it. |
| `gFrameCount` | `0x8008A774` | read: the frame loop adds 1 each frame, but not while `gPadPaused` is set (US). |
| `gOt0` | `0x8005AC58` | read: ordering table 0, the front one. `Text_DrawGlyph` and `Fade_Update` use the numbers 0 to 3 for the four tables. |
| `gOt1` | `0x8005AC80` | read: ordering table 1, the long one for the 3D models. |
| `gOt2` | `0x8008A7B0` | read: ordering table 2. `Text_DrawGlyphOt2` uses it. |
| `gOt3` | `0x8008A7D8` | read: ordering table 3, the back one. The backgrounds go here. |
| `gSprites` | `0x80092170` | read: the sprites that `Sprite_Set` fills. |
| `gBoxes` | `0x800931F8` | read: the filled boxes that `Box_Set` fills. |
| `gTextures` | `0x8008D830` | read: the table that `Tex_Load` writes and `Tex_SetSprite` reads: mode, place and palette place. |
| `gFade` | `0x8008A750` | read: the block of `Fade_Start` and `Fade_Update`. |
| `gOptions` | `0x80088690` | read: the 8 option bytes in use. Bytes 0-3 are the battle page, 4 and 5 the button layouts. The save keeps them at `+0xFE7`. |
| `gOptionSets` | `0x80086490` | read: two sets of 8 option bytes. DM copies set 0 or 1 to `gOptions` for one or two players. |
| `gSoundOptions` | `0x8008A718` | read: byte 1 music volume, 2 sound volume, 3 mono. Byte 0 has no known use. The save keeps them at `+0xFE3`. |
| `gOptMenuResult` | `0x80093874` | read: 0 while the options menu is open, 1 closed, 2 or 3 when player 1 or 2 gave up. |
| `gOptMenuKind` | `0x80093878` | read: second argument of `OptMenu_Run`: 0 to 2 options, 3 and 4 the pause of player 1 and 2, 5 other. |
| `gOptMenu` | `0x80093880` | read: the state of the options menu: page, cursors and values. |
| `gModelCoords` | `0x80091DF8` | read: the coordinates: 0 and 1 the two dragons, 2 the parent of both. |
| `gModelRots` | `0x80092028` | read: the rotation of each slot that `Model_Draw` applies. |
| `gModelAnims` | `0x80093238` | read: animation, frame and length for each slot. |
| `gCdReadPending` | `0x80051944` | read: set when a CD read starts, cleared when it is complete. |
| `gSndActive` | `0x800884DC` | measured (PCSX-Redux, 2026-12-25): bit 0: the game started a CD stream. Bit 1: the game started the music sequence. It holds the last order of the game and not the state of the sound. The two can differ ([`regions.md`](regions.md), "What `gSndActive` records"). US only. |
| `gXaDone` | `0x800937C0` | read: 1 when the CD stream reached its end. The breeding effect and the first demo scene wait for it. |
| `gCmStep` | `0x8008A76C` | read: The step word of CM (s16 step, s16 start flag). Only CM uses it. |
| `gTmStep` | `0x8008A77C` | read: The step word of TM. |
| `gVmStep` | `0x8008A784` | read: The step word of VM. |
| `gModelShotPos` | `0x8008BB00` | read: `Model_PoseAndDraw` reads one point for each fighter and frame from the model file. All charges and shots start there |
| `gModelHitPos` | `0x8008C8A0` | read: a second point of the same kind. Shots, weapon attacks and hit bursts end there |
| `gModelGroundPos` | `0x8008D6A0` | read: x and z from the model file, with y always 0. Effects at the feet use it |
| `gModelWeaponPos` | `0x8008D6B0` | read: the position of model part 0. `Fighter_InitModels` puts the weapon model there, and the strike trail starts there |
| `gModelReflectorPos` | `0x8008BAC8` | read: the position of model part 2 (x negated). `Fighter_InitModels` puts the reflector model there, and a reflected shot turns there |

`JOB/SM.X`:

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
| `Dlg_AnimateFace` | `0x800BFC08` | read: while text is typed it steps a mouth frame 0 to 2 each 4 frames. When not, it sets the blink bit with a chance of 1 in 20. `Portrait_Draw` draws the result |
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
| `Shop_DrawFace` | `0x800D6870` | read: draws an eyes sprite at random for 7 frames (inferred: a blink), and one of three mouth pictures while text is typed. The two shops and the Clone Lab use it |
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
| `SpecialGame_LoadEffect` | `0x800DB65C` | read: unpacks one of three data blocks, by the dragon type, to `0x80120000`. State 3 gives that address to the effect start `Shot_Start` |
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

`JOB/DM.X`:

| Name | US address | Evidence |
|---|---|---|
| `Title_Load` | `0x8009DD84` | read: loads `DT\D0.DAT`, sends the font and the title pictures to VRAM, then sets state 7 or 2. On its first call it sets state 13 (the logo movie) and does nothing else |
| `Demo_SetupBattle` | `0x8009DF50` | read: picks two different entries of a table of 12, writes two dragon records with random stats, fills `gBattleSetup` and sets state 4, which loads `VS.X` |
| `Title_Run` | `0x8009E3A4` | read: draws a pulsing sprite and waits for Start (`0x800`). Start runs a card check and goes to the menu. After 900 frames it goes to state 2 or 3, in turn |
| `Title_Menu` | `0x8009E908` | read: moves a cursor on a grid of items. Each item sets a mode or a DM state |
| `Title_DrawItemFrame` | `0x8009F30C` | read: draws the edges of one menu item. The palette row changes with a counter of 14 frames when the item is selected. The load and card-check screens call it for their heading |
| `Title_Options` | `0x8009F658` | read: a list of three rows. Two rows open the exe menu `0x8001BF7C` on option set 0 or 1. The third row goes back to the title |
| `Debug_ViewModels` | `0x8009FE88` | read: pad 1 selects one of 8 kinds, 20 forms and 12 animations. Pad 2 moves and turns the model. Pad 1 also plays 45 XA tracks. "Debug" is inferred: the US menu grid has no reachable cell for it |
| `Debug_ViewDragons` | `0x800A06CC` | read: steps through 464 records. For each one it loads the model and gear and draws the name and stats. Pad 2 moves the model. "Debug" is inferred, as above |
| `NewGame_CheckCard` | `0x800A0F84` | read: checks card slot 1. With 15 blocks in use or no usable card it shows a warning. Confirm starts mode 3, and cancel goes back to the menu |
| `LoadGame_Run` | `0x800A1624` | read: lists the saves on card 1, reads the selected one, tests the checksum, copies the options and starts mode 3 |
| `Text_DrawNumber` | `0x800A2EF0` | read: splits a number into digits and draws the last N digits without leading zeros |
| `LoadGame_DrawSaveInfo` | `0x800A32A4` | read: draws the month name, two numbers (day and year, inferred from the save layout) and the 10-code name of the selected save |
| `NewGame_RunScenes` | `0x800A35B4` | read: 41 steps: dialogue, the name entry, the first dragon, the question, and the setup of the first battle |
| `NewGame_LoadPictures` | `0x800A55F8` | read: loads `DT\G0.DAT`, sends the font and seven pictures to VRAM, then loads `DT\S0.DAT` for the scenes |
| `Story_SelectStart` | `0x800A713C` | read: story state 0. It sets the next story state from bit 0 of the title item: the town for a load, the first scenes for a new game |
| `Dlg_DrawPages` | `0x800A574C` | read: types a text code by code, waits for a button at the end of each page, and draws the page. `JOB/O1.X` `0x8009DF04` is the same code |
| `Dlg_Reset` | `0x800A6FA8` | read: clears the work record of `Dlg_DrawPages`. Callers use it before each new text |
| `Dlg_DrawPageIcon` | `0x800A6FD8` | read: draws a sprite with two frames when a page is complete and more text follows |
| `Dlg_AnimateFace` | `0x800A7070` | read: while text types, it cycles a frame from 0 to 2. When text stops, it sets bit 4 at random, 1 time in 20. The exe draws small parts over a picture from this value. Mouth and eyes are inferred |
| `NameEntry_Reset` | `0x800A5B1C` | read: sets up the sprites of the name entry and clears its cursor, codes and string |
| `NameEntry_Run` | `0x800A5D00` | read: moves a cursor on a grid of 10 columns and 9 rows, adds or removes codes (10 at most), draws all, and returns 1 at the end |
| `Prologue_Run` | `0x800A718C` | read: starts XA track 1 and runs four pictures with scrolling text, then sets state 6. I read parts of the text pictures: they tell the history of the world and of the cloning, so "prologue" is inferred from them |
| `Prologue_LoadText` | `0x800A7564` | read: sends four text pictures to VRAM, and resets the row positions, row brightness and scroll |
| `Prologue_ScrollText` | `0x800A7648` | read: draws the text rows of a list, moves them up and fades them. With `arg1` set it stops at row 3, holds, and returns 1 |
| `Prologue_DrawPicture1` | `0x800A78F8` | read: draws the first scene: a picture that grows to full scale, and two sprites, one of which moves up |
| `Prologue_DrawPicture2` | `0x800A7C4C` | read: draws the second scene. With `arg0` set, the first picture moves up and out until 16 lines are left, and the other follows it from below to 240 lines |
| `Prologue_DrawPicture3` | `0x800A7E44` | read: draws the third scene, one still full-screen picture |
| `Prologue_DrawPicture4` | `0x800A7F48` | read: draws the fourth scene. It has the same movement as the second |
| `Prologue_LoadPicture1` to `4` | `0x800A8154`, `0x800A81D4`, `0x800A8240`, `0x800A8274` | read: `Prologue_Run` calls each before the draw function with the same number. Each sends one to three pictures to VRAM and sets the start values |
| `Prologue_InitSprite` | `0x800A82E0` | read: sets all fields of a sprite. Only the prologue draw functions call it |
| `Movie_PlayLogo` | `0x800A6DF0` | read: state 13. Plays one movie to its end or to a press of `0x840`, clears the screen and goes back to state 0. "Logo" is inferred from the file name in its argument |
| `Movie_Start` | `0x800A8330` | read: finds the movie file, sets the buffers, the stream and the last frame number, and unpacks the first frame |
| `Movie_OnSliceDone` | `0x800A8468` | read: the callback of the MDEC output. Sends one strip of 24 to VRAM, and asks for the next strip or marks the frame complete |
| `Movie_NextFrame` | `0x800A8594` | read: waits for the next frame of the stream, tests the last frame number, and clears the screen when the size changes |
| `Movie_DecodeFrame` | `0x800A86B8` | read: starts the decode of the unpacked frame, unpacks the next one, and waits for the end of the decode |
| `Movie_Stop` | `0x800A8744` | read: clears the "playing" flag and the callback, and stops the stream and the CD |
| `Movie_InitBuffers` | `0x800A87AC` | read: writes the addresses of the two code buffers and two picture buffers, and the two screen positions |
| `Movie_InitStream` | `0x800A8814` | read: resets the MDEC, sets the callback, sets the ring buffer of the stream, and starts the read |
| `Movie_UnpackFrame` | `0x800A8880` | read: gets a frame, changes to the other code buffer, unpacks the frame into it, and frees the frame |
| `Movie_WaitFrame` | `0x800A8904` | read: waits for the "frame complete" flag, prints a timeout message if it does not come, and clears the flag |
| `Movie_StartRead` | `0x800A89C4` | read: seeks to the file, sets the CD speed and starts the stream read. It tries again until this works |
| `Movie_ShowFrame` | `0x800A8A84` | read: sets the display to the complete half of the buffer in 24-bit colour, turns the display on and waits for the GPU. `Movie_Start` has an inline copy |
| `Mdec_Init` | `0x800A8B1C` | read: calls `ResetCallback` (`0x8002BF60`) for mode 0, then `Mdec_Reset` |
| `Mdec_GetTables`, `Mdec_SetTables` | `0x800A8B50`, `0x800A8BDC` | read: copy the two quantization tables and the scale table out, or copy the two quantization tables in and send the tables to the MDEC |
| `Mdec_GetCodeSize` | `0x800A8C74` | read: returns the first halfword of a code buffer. `Mdec_StartDecode` uses it as the length |
| `Mdec_StartDecode` | `0x800A8C80` | read: sets two mode bits in the command word and starts the input DMA |
| `Mdec_ReceiveImage` | `0x800A8CFC` | read: starts the output DMA |
| `Mdec_SyncIn`, `Mdec_SyncOut` | `0x800A8D1C`, `0x800A8D58` | read: wait for the input or output when the argument is 0. If not, return one status bit |
| `Mdec_SetInCallback`, `Mdec_SetOutCallback` | `0x800A8D94`, `0x800A8DB8` | read: call `DMACallback` (`0x8002BFC0`) with DMA channel 0 (input) or 1 (output) and the callback |
| `Mdec_Reset` | `0x800A8DDC` | read: writes the reset bit, stops both DMA channels, and for mode 0 sends the tables. Its error string has the name of a reset function |
| `Mdec_StartDmaIn`, `Mdec_StartDmaOut` | `0x800A8ECC`, `0x800A8F5C` | read: wait for the last transfer, then write the address, count and control registers of DMA channel 0 or 1 |
| `Mdec_WaitIn`, `Mdec_WaitOut` | `0x800A8FE8`, `0x800A907C` | read: wait on a busy bit with a limit. The strings that they pass on a timeout name the input sync and the output sync |
| `Mdec_GetStatus` | `0x800A9110` | read: returns the MDEC status register |
| `Mdec_HandleTimeout` | `0x800A9128` | read: prints a timeout message and resets the MDEC and both DMA channels |
| `Mdec_SetVlcSize` | `0x800A91AC` | read (assembly): stores two times its argument as the output limit of `Mdec_DecodeVlc`, or a very large limit for an argument of 1 or less. Returns the old value. Nothing calls it |
| `Mdec_DecodeVlc` | `0x800A91DC` | read (assembly, first half, and its caller): expands the variable-length codes of a frame into MDEC codes. With source 0 it goes on from its saved state |
| `gDmSteps` | `0x800C25A0` | read: one array. The names `gDmStep` and `gDmSubStep` are gone since the data move (2026-12-22): they are `gDmSteps[1]` and `gDmSteps[2]`. `LoadGame_Run` and `NewGame_RunScenes` use word 0 as the step. The title functions and `NewGame_CheckCard` use word 1, and word 2 is an inner step or a cursor |
| `gDmVars` | `0x800C2708` | read: 15 work words. Each function gives them its own meaning. The name is from `game-start.md` |
| `gTitleGlowFrame`, `gTitleCancelled` | `0x800C2548`, `0x800C2650` | read: the 14-frame counter of `Title_DrawItemFrame`, and the flag that cancel sets in `Title_Menu` |
| `gTitleItemRects`, `gTitleItemGrid` | `0x800AFDD0`, `0x800AFE08` | read: 8 bytes for each item (place, size, picture place, tall flag), and the item number of each grid cell, 3 for each row |
| `gDemoDragons`, `gDemoStats`, `gDemoStages` | `0x800AFD90`, `0x800AFDC0`, `0x800AFD8C` | read: `Demo_SetupBattle` picks from 12 dragons, takes base stats by a level, and picks 1 of 3 values for `gBattleSetup+6`. "Stage" is inferred |
| `gLoadGameMessage` | `0x800C2558` | read: word 0 selects the message text. The other words select the panels |
| `gDlgWork` | `0x800C2658` | read: the work record of `Dlg_DrawPages`. Its member `unk18` is the current code (-1 at the end), and `unk1C` is the page flag. The names `gDlgCurCode` and `gDlgPageDone` are gone since the data move (2026-12-22) |
| `gNameEntryCursor`, `gPlayerNameCodes`, `gPlayerNameString`, `gPlayerNameSums` | `0x800C2680`, `0x800C26B8`, `0x800C2698`, `0x800C2690` | read: column, row, length and page. Then the glyph codes, the same name as two-byte characters, and two sums of the codes |
| `gPrologueStep`, `gPrologueTimer`, `gPrologueScroll`, `gPrologueRowY`, `gPrologueRowLight`, `gPrologueSprites` | `0x800C2748`, `0x800C286C`, `0x800C2874`, `0x800C2818`, `0x800C2848`, `0x800C2758` | read: the state of `Prologue_Run` and of its text |
| `gMovie`, `gMovieLastFrame`, `gMovieDone`, `gMovieWidth`, `gMovieHeight`, `gMovieDispEnv` | `0x800C2880`, `0x800C2878`, `0x800C28B8`, `0x800B13B8`, `0x800B13BC`, `0x800C2920` | read: the decode record, the frame that ends the movie, the end flag, the frame size, and the display record |
| `gMdecInAddrReg`, `gMdecInCountReg`, `gMdecInCtrlReg`, `gMdecOutAddrReg`, `gMdecOutCountReg`, `gMdecOutCtrlReg`, `gMdecCommandReg`, `gMdecStatusReg`, `gDmaEnableReg` | `0x800B14D8`, `0x800B14DC`, `0x800B14E0`, `0x800B14E4`, `0x800B14E8`, `0x800B14EC`, `0x800B1508`, `0x800B150C`, `0x800B1510` | read: pointers. Their values are `0x1F801080`-`0x1F801088`, `0x1F801090`-`0x1F801098`, `0x1F801820`, `0x1F801824` and `0x1F8010F0` |

`JOB/CM.X`:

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

`JOB/TM.X`:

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

`JOB/VM.X`:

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

`JOB/O1.X`:

| Name | US address | Evidence |
|---|---|---|
| `Story_RunAfterBattle` | `0x8009D748` | read: The only state function of O1. Story state 5 calls it after the first battle of a new game. It sets the start date and money, shows one dialogue with a character picture, then sets story state 6. The table and the loader are in `modes.md`. |
| `Dlg_DrawPages` | `0x8009DF04` | read: Shows the text one code at a time, waits for a button at a page end and draws the lines. The top 4 bits of a code are a control number. DM `0x800A574C` is the same code with another draw order. |
| `Dlg_Reset` | `0x8009E2D4` | read: Clears the state that `Dlg_DrawPages` uses. DM `0x800A6FA8` does the same. |
| `Dlg_DrawPageIcon` | `0x8009E304` | read: Draws a small sprite that moves with the frame counter, only when a page waits for a button. DM `0x800A6FD8` is the same. |
| `Dlg_AnimateFace` | `0x8009E39C` | read: While text appears, it steps a frame number 0 to 2. Else it sets bit 4 at random for a short time. Exe `0x800193DC` draws one part of the character for each. Mouth and blink are inferred. DM `0x800A7070` is the same code. |
| `gDlgWork` | `0x8009E708` | read: State, start, shown and end index, delay and flags of `Dlg_DrawPages`. The DM lane uses the same name for the same record in DM. |
| `gDlgWork.unk18` (was `gDlgTextDone`) | `0x8009E720` | read: Word `+0x18` of the record above. It is a member now, with no name of its own in the map (`src/job/o1/o1.h`). `Dlg_DrawPages` sets it to -1 at the end of the text, and the scene waits for that. |
| `gDlgWork.unk1C` (was `gDlgPageWait`) | `0x8009E724` | read: Word `+0x1C` of the record above. It is a member now, as the row above. It is 1 when a page waits for a button. |
| `gStorySceneStep` | `0x8009E730` | read: The state word of the `switch` in `Story_RunAfterBattle`. |
| `gStoryText` | `0x8009E460` | read: The dialogue codes that `Story_RunAfterBattle` gives to `Dlg_DrawPages`. |

`JOB/VS.X`, effects:

| Name | US address | Evidence |
|---|---|---|
| `Fx_StartEffects` | `0x8009E698` | read: reads one action value for each fighter from 6 rows (rows 0-2: special of each type, 3: weapon attack, 4: defeat, 5: wait) and the frame count of the action. At fixed frames (0, 10, 37, 47, 50, 74) it sets the 'on' flag of the drawing effects. It clears them when an action stops early. It draws nothing |
| `Fx_ResetState` | `0x8009FAC0` | read: sets the start phases of the particle arrays (`j`, `j * 128`, `j * 1024`) and clears the timers of the effects for both fighters |
| `Fx_DrawFighterEffects` | `0x8009FCE0` | read (structure and most blocks): a chain of 27 `if` blocks. Block `k` draws effect `k` of fighter `i` while its flag is on. `Fighter_DrawBoth` calls it once for each fighter |
| `Fx_ReadUvSingle` | `0x800ABE68` | read: skips one halfword, then copies one texture record (page, clut, four u/v pairs) from the read pointer to one global record. It does not move the pointer past the record |
| `Fx_ReadUvFace` | `0x800ABEF4` | read: copies the texture part of one mesh face (halfwords 4-13 of 26) to entry `n` of the texture record array, and moves the read pointer to the next face |
| `Fx_ReadUv` | `0x800ABF98` | read: copies one texture record of 10 halfwords to entry `n` of the array and moves the read pointer by 10 |
| `Fx_InitReflectBurst` | `0x800AC03C` | read: loads a small mesh and its quads. Only effect 7 draws them. `Fx_StartEffects` starts effect 7 at frame 47 of a Fire or Aqua special against a reflect. Effect 7 grows the mesh at the reflector of the target |
| `Fx_InitReflectBurstStorm` | `0x800AC2C0` | read: the same for the mesh of effect 8, which starts at frame 47 of a Storm special against a reflect |
| `Fx_InitShotPartsMedium` | `0x800AC548` | read: fills 20 quads. Effects 1, 4 and 5 (the shot of each type) draw them only for size class 1 (forms 3 and 4) |
| `Fx_InitWaitParts` | `0x800AC724` | read: fills 50 quads. Only effect 3 draws them. Sequence 3 starts effect 3, and `Battle_PlayRound` starts that sequence with animation 6, which is command 6 (wait) |
| `Fx_InitStrikeSparks` | `0x800AC8FC` | read: fills 4 groups of 16 quads. Only effect 10 (the weapon attack) draws them, from a table of positions for each frame. 'Sparks' is inferred |
| `Fx_InitChargeMeshMedium` | `0x800ACB0C` | read: loads a mesh with shaded quads. Effect 2 (the charge of a special) shrinks it to the origin of the shot for size class 1 |
| `Fx_InitChargeMeshLarge` | `0x800ACD94` | read: the same for size classes 2 and 4 (forms 5 to 9) |
| `Fx_InitChargeRings` | `0x800AD01C` | read: fills 16 quads. Effect 2 draws them as short pieces of a circle that move in to the center |
| `Fx_InitChargeRays` | `0x800AD190` | read: fills 16 quads. Effect 2 draws each one as a thin wedge that starts at the center and turns |
| `Fx_InitFireShotCore` | `0x800AD2E8` | read: fills 8 shaded quads. Only effect 1 (the Fire shot of size classes 0 and 1) draws them, one each frame, as an 8-step picture |
| `Fx_InitStormShotArcs` | `0x800AD4AC` | read: fills 5 pictures of 15 quads and their start angles. Only effect 5 (the Storm shot) draws them, with a different picture each frame. 'Arcs' is inferred |
| `Fx_InitChargeGlow` | `0x800AD738` | read: fills one quad. Effect 2 draws it for a Fire charge. It grows and gets brighter for 37 frames. Aqua and Storm use a quad of their shot parts |
| `Fx_InitFireShotParts` | `0x800AD874` | read: fills 2 pictures of 50 quads. The Fire shot (effect 1) draws them for size class 0. The impact of a weapon attack (effect 9) uses them too |
| `Fx_InitAquaShotParts` | `0x800ADA1C` | read: fills 2 pictures of 50 quads, only for a dragon of type Aqua. Effect 4 (the Aqua shot) and the charge draw them |
| `Fx_InitStormShotParts` | `0x800ADBC4` | read: fills 2 pictures of `n` quads, only for a dragon of type Storm. Effect 5 (the Storm shot) and the charge draw them |
| `Fx_InitStrikeTrailSmall` | `0x800ADD90` | read: fills 5 quads. Effect 10 (the weapon attack) draws them for size class 0, from the weapon of the attacker toward the target |
| `Fx_InitStrikeTrailLarge` | `0x800ADED4` | read: the same 5 quads for all other size classes |
| `Fx_InitHitBurst` | `0x800AE018` | read: fills 8 pictures of 6 quads. Only effect 6 draws them. It starts at frame 50 of a special that is not evaded, or at frame 74 when the special comes back from a reflect |
| `Fx_InitChargeFire10` | `0x800AE240` | read: gives memory to the 40 and 30 quads that `Fx_DrawChargeFire10` draws. `Fx_BuildPrims` calls it only for form 10 and type Fire |
| `Fx_InitChargeAqua10` | `0x800AE380` | read: makes the two rings and the quads that `Fx_DrawChargeAqua10` draws. Only for form 10 and type Aqua |
| `Fx_InitChargeStorm10` | `0x800AE5E4` | read: makes the spiral strip, the ring and the quads that `Fx_DrawChargeStorm10` draws. Only for form 10 and type Storm |
| `Fx_InitShotRings` | `0x800AE9E0` | read: makes a ring of 16 points and 3 sets of 16 quads. `Fx_DrawShotLarge` draws them as rings that open along the path of the shot |
| `Fx_InitShotFireLarge` | `0x800AEB04` | read: loads the mesh, rings and quads of effect 21. Only for size class 2 (forms 5 to 8) and type Fire |
| `Fx_InitShotAquaLarge` | `0x800AEE30` | read: the same for effect 22, type Aqua |
| `Fx_InitShotStormLarge` | `0x800AF0EC` | read: the same for effect 23, type Storm. It also makes a round mesh of 65 points in code |
| `Fx_InitShotFire10` | `0x800AF640` | read: loads the head mesh and the beam mesh of effect 18. Only for form 10 and type Fire |
| `Fx_InitShotAqua10` | `0x800AF8DC` | read: the same for effect 19, type Aqua |
| `Fx_InitShotStorm10` | `0x800AFB78` | read: the same for effect 20, type Storm, with 27 more quads |
| `Fx_InitDefeatDome` | `0x800AFE8C` | read: makes a half sphere of 33 points with radius 3000, and a ring. Only effect 14 draws them. Effect 14 runs when the fall animation (8) of a fighter reaches the frame of its form |
| `Fx_InitShotStorm9` | `0x800B05DC` | read: fills the 32 and 4 quads of effect 26. Only for form 9 and type Storm |
| `Fx_DrawRing8` | `0x800B06F4` | read: projects 16 points and draws a closed strip of 8 quads in one colour |
| `Fx_DrawRing16` | `0x800B0918` | read: the same with 32 points and 16 quads |
| `Fx_LoadMeshShaded` | `0x800B0B68` | read: reads points, triangles and quads from file data and makes `POLY_GT3` and `POLY_GT4` (a colour for each corner) |
| `Fx_LoadMeshFlat` | `0x800B0E98` | read: the same with `POLY_FT3` and `POLY_FT4` (one colour) |
| `Fx_DrawMeshFlat` | `0x800B1114` | read: projects the points and draws the triangles and quads of `Fx_LoadMeshFlat` in one colour |
| `Fx_DrawBeamMesh` | `0x800B15B4` | read: draws a shaded mesh. It moves 5 of each 6 points back by a length, so the mesh becomes as long as the shot. The last quad of each 5 fades to black |
| `Fx_DrawChargeFire10` | `0x800B1B58` | read: effect 11. Effect 2 (the charge) hands over to it for form 10 and type Fire. For 37 frames, at the ground point of the fighter: up to 5 rings that open, and 30 thin quads that go up |
| `Fx_DrawChargeAqua10` | `0x800B278C` | read: effect 12, the same for type Aqua: one ring that turns, two rings that open, and 10 upright quads that turn around the fighter |
| `Fx_DrawChargeStorm10` | `0x800B31A0` | read: effect 13, the same for type Storm: spiral strips, upright quads with a 5-step picture, and two rings |
| `Fx_DrawShotLarge` | `0x800B4364` | read: effects 18 to 26, the shot of a special for forms 5 to 10. `n` is a row of type: 0-2 form 10, 3-5 forms 5 to 8, 6-8 form 9. It turns the shot to the target, and value 2 sends it back to the attacker |
| `Fx_DrawAuraMotes` | `0x800B6B44` | read: effect of a form 10 dragon in a calm animation. 16 small squares start at a random place near the fighter and rise, with 4 fading copies each. The texture is from the type |
| `Fx_DrawCriticalArcs` | `0x800B7264` | read: effect 27, two arcs of almost half a circle (one upright, one level) that open for 25 frames at the hit point. `Fx_StartEffects` starts it at frame 10 of a weapon attack, on the target, only when the hit is critical |
| `Fx_CycleColor` | `0x800B7AFC` | read: makes a colour from an angle. The colour goes around three basic colours, each between 40 and about 82 |
| `Fx_DrawVirtualRing` | `0x800B7C54` | read: draws a wall of 8 quads in changing colours and a disc of 15 triangles around the feet of fighter 1. It runs only when `gVirtualBattle` is set |
| `Fx_BuildPrims` | `0x800B82C0` | read: sorts the form of each dragon into a size class, keeps its type, and calls the `Fx_Init...` functions that the class and the type need. Each one takes memory from `gFxPrimAlloc` |
| `Fx_Init` | `0x800B9308` | read: clears the 30 'on' flags and sets the 30 'done' flags of both fighters, clears five of the six action rows, then calls `Fx_BuildPrims`. The battle setup calls it |
| `Fx_MakeRingLevel` | `0x800B93EC` | read: makes the points of a closed strip around the y axis: radius 1 at height `y`, radius 2 at height 0, `n` steps |
| `gFxOn` | `0x800ED6A0` | read: `s16 [30][2]`, by effect and fighter. A drawing block runs while its value is not 0. The value also gives a kind that depends on the effect (for a shot: 1 normal, 2 comes back from a reflect, 4 stops at the reflector) |
| `gFxDone` | `0x800EB878` | read: `s16 [30][2]`. Each effect writes 1 at its end, and `Fx_StartEffects` waits for it |
| `gFxAction` | `0x800EC0C8` | read: `s16 [6][2]`. The sequence functions (`Fx_SeqAttack` and the next three) write the action, and `Fx_StartEffects` clears it when the effects are done |
| `gFxActionPrev` | `0x800EC100` | read: the copy that `Fx_StartEffects` keeps, to see that an action was stopped |
| `gFxFrame` | `0x800EC0FC` | read: `Fx_RunSequences` adds 1 each frame for each fighter with a sequence, and a sequence sets it to 0 at its start |
| `gFxSizeClass` | `0x800ECF30` | read: 0 forms 0-2, 1 forms 3-4, 2 forms 5-8, 3 form 10, 4 form 9 |
| `gFxType` | `0x800EC0F8` | read: copy of the dragon type (0 Fire, 1 Aqua, 2 Storm) |
| `gFxHitScale` | `0x800EC888` | read: 0, `0x100` or `0x200` from the size class. `Fx_StartEffects` adds it to the value of the hit burst, and the burst uses it as a size |
| `gFxPaused` | `0x800EDAD0` | read: bit 20 of the battle flags. No effect timer moves while it is not 0 (US only) |
| `gFxPrimAlloc` | `0x800C9334` | read: the next free byte of the primitive memory. It starts at `0x800CB870` |
| `gFxReadPtr` | `0x800EB8F4` | read: the read pointer into the effect file for the `Fx_Init...` functions and the mesh effects |
| `gFxCritical` | `0x800ED3B0` | read: 1 while the action is a critical weapon attack (action value 3) |
| `gFxChargeTimer` | `0x800ECF78` | read: the frame count of the charge, effects 2, 11, 12 and 13 |
| `gFxAuraType` | `0x800C474C` | read: 0 for no aura, else type + 1. `Fighter_DrawBoth` sets it |
| `gVirtualBattle` | `0x800EC05E` | inferred: 1 when `gBattleCtx[2]` is 4 and `[3]` is 3. `Training_Run` stores these two values, and `docs/training.md` infers that they mark the virtual battle. The code hides one model part of fighter 1 and draws a ring |

`JOB/VS.X`, battle:

| Name | US address | Evidence |
|---|---|---|
| `Fx_MakeRingUpright` | `0x800B9518` | read: makes `n` point pairs around the z axis with sine and cosine: radius 1 at depth `z`, radius 2 at depth 0. Seven `Fx_Init...` functions call it. It is the pair of `Fx_MakeRingLevel` |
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
| `Battle_PadPause` | `0x800C46F4` | read: phase 8. Sets both motors of both pads to 0 and does nothing else. `Battle_RunFrame` (`0x800B9644`) holds this phase while `gPadPaused` is not 0 |
| `Battle_Init` | `0x800BEA9C` | read: phase 1. Music, fighter values from the two save records, options, flags, the clock (3600 frames) |
| `Battle_InitLights` | `0x800BF1F4` | read: sets three lights, then ambient, light mode, fog and the far colour from the arena number. The calls are `GsSetFlatLight`, `GsSetAmbient`, `GsSetLightMode`, `SetFogNearFar` and `SetFarColor` ([`sdk.md`](sdk.md)) |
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

## The last game functions

Status: **measured** 2026-12-23 from the matched C and the linked images
of both discs. No name is checked in the game. Each game function has a
name now, on both discs.

| Image | Name | US address | JP address | Evidence |
|---|---|---|---|---|
| VS | `Battle_RunFrame` | `0x800B9644` | `0x800B7810` | read: does one frame of a battle. It sets the phase from the pads and the pause, calls `gBattlePhaseFuncs[gBattlePhase]`, then the draw functions. The five battle states of the exe call it, and no VS code does |
| SM | `Sprite_Init` | `0x800D6FCC` | `0x800D3F34` | read: fills one `GsSPRITE` with the attribute, texture page, `u`, `v` and CLUT position of its arguments. It sets the colour to `0x80`, the scale to 1 and the rotation to 0. `Sprite_Set` (exe) fills an entry of `gSprites` |
| DM | `Unused_CallStub` | `0x800A8A34` | `0x800A6468` | read: calls `gUnused_StubFuncs[gUnused_StubIndex]`. The two entries of the table are empty functions. No caller was found |
| DM | `Unused_800A717C`, `Unused_800A7184` | `0x800A717C`, `0x800A7184` | `0x800A64A8`, `0x800A64B0` | read: empty. The table `gUnused_StubFuncs` of one disc has two of the four empty functions of this row and the next one |
| DM | `Unused_800A8A74`, `Unused_800A8A7C` | `0x800A8A74`, `0x800A8A7C` | `0x8009C5B4`, `0x800A37A8` | read: empty, as the row above |
| DM | `Unused_800A7134` | `0x800A7134` | `0x800A5180` | read: empty, with no caller |
| CM | `Unused_800A198C`, `Unused_800A1AF8` | `0x800A198C`, `0x800A1AF8` | `0x8009F9AC`, `0x8009F9B4` | read: empty, with no caller |
| DM | `Mdec_SetVlcSize` | `0x800A91AC` | `0x800A730C` | The US function had this name. The JP twin has the same opcodes (`config/pairs.txt`) |

### The audit of the names

The audit of 2026-12-23 compared each name with the symbol files, the docs
and the C. For each game function it compared the name with the functions
that it calls and the objects that it writes. It then read the functions
that did not clearly agree. It did not read each function again.

- `Snd_StopBgm` is `Snd_PauseBgm` now (exe `0x8001A7F0`, JP `0x80017784`).
  It calls `SsSeqPause`, and `Snd_ResumeBgm` continues the sequence.
- `Snd_StopXa` keeps its name, but the evidence is mixed. It gives the CD
  the pause command (9) and `Snd_ResumeXa` reads again from there. But it
  also clears the command queue, and callers use it to end a stream before
  `Snd_PlayXa`.
- The docs used 853 splat names for functions and objects that have a name.
  They use the names now.

## The most-used objects

Status: **measured** 2026-12-24 on the US disc where a row says "read",
from the matched C. A row that says "inferred" gives its reason. No name
is checked in the game. After the renames, `make` and `make VERSION=jp`
rebuild all 16 images to their retail SHA-1.

This pass looked at each object with a splat name that five or more C
files use. The files that define the objects count too, and headers do
not. There are 103: 88 have a name now, and 15 are in the table after
this one.

| Image | Name | US address | JP address | Evidence |
|---|---|---|---|---|
| exe | `gActiveBuffer` | `0x800972FC` | `0x8009B958` | read: `GsSwapDispBuff` changes it between 0 and 1, and the native `GsGetActiveBuff` returns it. The game uses it as the index of each ordering table. It is an object of LIBGS, so this is our name for what it does. The PsyQ name is not confirmed |
| exe | `gBattleState` | `0x8008D610` | `0x80098D70` | read: 30 words of the battle, which the battle functions of VS use. [`battle-systems.md`](battle-systems.md) has the words with a known meaning |
| exe | `gSmScene` | `0x8008A778` | `0x8009903C` | read: `Sm_Main` calls `gSmSceneFuncs` with it. The upper half is the flag of a new scene ([`town.md`](town.md)) |
| exe | `gDlgWindow` | `0x80092078` | `0x80091158` | read: `Dlg_InitWindow` sets its corners and colors, and the scenes draw it behind the text |
| exe | `gCardFileInfo` | `0x800922F0` | `0x80097E68` | read: one record for each save file of each card: the name that the lists show, and the values of the save panel |
| exe | `gCardFileDirIndex` | `0x800920A0` | `0x80091950` | read: the loads fill it with the `gCardDir` index of each save file, and use it to get the file name |
| exe | `gOptMenuPad` | `0x800938A8` | `0x80097E14` | read: `OptMenu_Run` copies `gPadPressed` to it, and clears it or removes START. All pages of the option menu test it |
| exe | `gOptMenuTex` | `0x800938B0` | `0x80099590` | read: `OptMenu_Run` stores its texture argument in it, and each page gives it to `Tex_SetSprite` |
| exe | `gModelScale` | `0x8008C880` | `0x8008F560` | read: each user writes the three scales and gives it to `ScaleMatrix` |
| exe | `gXaVolume` | `0x800937C4` | `0x8009B984` | read: the `CdlATV` that the `Snd_` functions fill from the music volume, or with 0 |
| exe | `gSession` | `0x80086360` | `0x80091FE0` | read: the record type is `SessionRec`. It has the file name of the loaded save for each player, and a flag that a new game sets to 1 |
| exe | `gLzssWork` | `0x8008AA98` | `0x80092160` | read: the ring, the position and the active flag of the LZSS decoder |
| exe | `gLzssDest` | `0x8008AA8C` | `0x80092154` | read: `Lzss_GetDest` returns it, and the decoder writes there |
| exe | `gLzssRemaining` | `0x8008AA80` | `0x80092148` | read: `Lzss_GetRemaining` returns it while the decoder is active |
| exe | `gSaveTitleName` | `0x8008A858` | `0x8009AEC8` | read: `Save_Run` and `Card_RunSavePanel` add it to the end of the title of a save file ([`save.md`](save.md)) |
| exe | `gScreenCenterX` | `0x80086438` | `0x800920B0` | read: half of the screen width, the first argument of `GsSetOrign` |
| exe | `gScreenCenterY` | `0x8008643C` | `0x800920B4` | read: half of the screen height, the second argument of `GsSetOrign` |
| exe | `gVsLoadPending` | `0x8008A748` | `0x80098D68` | read: the functions that start a battle set it to 1. `Load_Vs` then loads `JOB/VS.X` and sets it to 0 |
| exe | `gNormalSpeed` | `0x800884A4` | `0x8009594C` | read: if it is 0, the main loop waits 3 vblanks, not 2, and does not clear the picture. Only an evade sets it to 0 ([`frame-rate.md`](frame-rate.md)) |
| exe | `gOverlayBase` | `0x80010140` | `0x800100D8` | read: the address that each `Load_` function gives to `File_Load` |
| exe | `gSeqIds` | `0x800922E8` | `0x80097DE0` | read: the result of `SsSeqOpen` for each sound slot |
| exe | `gSndLoaded` | `0x80092118` | `0x800919C8` | read: the kind (0 a sound bank, 1 music) and the number of the data in each sound slot, or -1. The load functions return at once if it agrees |
| exe | `gVabOpen` | `0x80092168` | `0x800959B8` | read: 1 when a slot has an open VAB. `Snd_Unload` tests it before `SsVabClose` |
| exe | `gSeqOpen` | `0x8009216C` | `0x800959EC` | read: 1 when a slot has an open sequence. `Snd_Unload` tests it before `SsSeqClose` |
| exe | `gXaPosition` | `0x80092060` | `0x8008E808` | read: `Snd_XaPositionCallback` stores the position of the disc in it, and `Snd_UpdateXa` compares it with the ends of the stream |
| exe | `gModelPartCoords` | `0x8008D8F8` | `0x80060968` | read: 100 coordinate systems for each model. Their parent is `gModelCoords`, and the parts of the models point to them |
| exe | `gHostPresent` | `0x8005193C` | `0x8004FDE0` | read: `Host_IsPresent` stores its result in it. -1 is "not tested" |
| exe | `gOt2Point` | `0x8008A848` | `0x8009ADDC` | read: `Gfx_InitOts` and `Game_Main` give it to `GsClearOt` as the point of `gOt2`. Two functions of VS also use it to select a place in `gOt0` |
| exe | `gDeviceSeparator` | `0x80010124` | `0x800100BC` | read: the character between the device and the path of a file name. `find` looks for it |
| exe | `gCdVersionSuffix` | `0x8001012C` | `0x800100C4` | read: the version that ISO 9660 has at the end of a file name. The `Cd_` functions add it |
| SM | `gPanelBox` | `0x8010DAE0` | `0x800FC448` | read: the box behind the panels of the two shops and the Clone Lab. Each user sets its place, size and color |
| SM | `gShopStockList` | `0x8010D34C` | `0x800FC3E8` | read: which of the three lists of the weapon shop is shown ([`panels.md`](panels.md)). The junk shop sets it to 2 |
| SM | `gShopGearIndex` | `0x8010D323` | `0x800FC228` | read: the selected gear: a row of the list in the weapon shop, and the number of the gear in the junk shop |
| SM | `gShopSlideFrame` | `0x8010D322` | `0x800FC148` | read: the frame count that the shops give to `Shop_SlidePos` |
| SM | `gJunkItemCursor` | `0x8010D380` | `0x800FB9D0` | read: the index into `gJunkDayItems`, 0 or 1 |
| SM | `gShopDlgWindow` | `0x8010DAB8` | `0x800FC230` | read: `Shop_DrawHost` and `Lab_RunRoom` set it to the dialogue window. `Biobank_Cells` uses the same object for the cell frames |
| SM | `gDlgNextIconSprite` | `0x8010DB20` | `0x800FC4A0` | read: the sprite of `Dlg_DrawNextIcon`. Some menus use it for a small arrow |
| SM | `gShopPictureSprite` | `0x8010D328` | `0x800FC2C8` | inferred: a sprite of 104 by 104, which moves with the panel of a gear or an item |
| SM | `gShopWeaponStock` | `0x800F8750` | `0x800EF550` | read: the weapons of each of the three lists ([`panels.md`](panels.md)) |
| SM | `gShopReflectorStock` | `0x800F8768` | `0x800EF568` | read: the same for the reflectors |
| SM | `gJunkItemsLeft` | `0x800FCEA4` | `0x800F2244` | read: 3 when the two items of the day are there, 1 or 2 when one is left, and 0 when both are sold |
| SM | `gNameEntryX` | `0x80100BDC` | `0x800F4A5C` | read: `Breed_NameDragon` moves it from `0x240` to `0x140`, and gives it to `NameEntry_Update` as the x position |
| SM | `gLabSlideFrame` | `0x8010DAA0` | `0x800FC0E0` | read: the frame count that the Clone Lab gives to `Shop_SlidePos` |
| SM | `gShopWeaponPicBase` | `0x8009E0DC` | `0x8009C74C` | read: the first picture of each kind of weapon. The sum with `gShopWeaponStock` is the entry for `Tim_LoadEntryAt` |
| SM | `gShopReflectorPicBase` | `0x8009E0E0` | `0x8009C750` | read: the same for the reflectors |
| SM | `gPanelGlyphs` | `0x800E4680` | `0x800E026C` | read: single glyphs that the panels draw |
| SM | `gModelForms` | `0x800E4694` | `0x800E0280` | read: the model of each kind and stage. The bytes are those of `gModelForms` of `JOB/VM.X` |
| SM | `gTownPortraits` | `0x800E48E4` | `0x800E0460` | read: the argument of `Portrait_Load` for each place of the town |
| SM | `gTownBackgrounds` | `0x800E48C4` | `0x800E0440` | read: the argument of `Tim_LoadBackground` for each place of the town |
| SM | `gMuscleFlameSprites` | `0x8010DCC0` | `0x800FC2F0` | inferred: `MuscleGame_StepFlames` gives them a new picture each frame. The result of the muscle game draws them, and a cut candle moves its own one |
| SM | `gMuscleTargetSprites` | `0x8010DFA8` | `0x800FC760` | read: `MuscleGame_DrawTarget` draws them. The first one has the digit of the target time |
| SM | `gMuscleCoverSprites` | `0x8010DB78` | `0x800FC0F8` | read: `MuscleGame_DrawCover` draws them |
| SM | `gMiniGameButtonIcons` | `0x8010DE18` | `0x800FC548` | read: the sprites of `MuscleGame_DrawSlashIcon`, `MuscleGame_DrawConfirmIcon`, `SpecialGame_DrawPickIcon` and `SpecialGame_DrawStartIcon` |
| SM | `gMiniGameScoreSprites` | `0x8010DD30` | `0x800FC368` | inferred: the digit of a score and the sign after it, at the same place in the two games. Entry 2 is the first digit of a score of 10 |
| SM | `gMiniGameScoreDigits` | `0x8010CDF0` | `0x800FB5D8` | inferred: the picture of each digit in `gMiniGameScoreSprites` |
| SM | `gMuscleTargetDigits` | `0x8010CDFC` | `0x800FB5E4` | read: the picture of each digit in `gMuscleTargetSprites` |
| VS | `gFighterStats` | `0x800EE5B8` | `0x800EC130` | read: the fixed values of the two fighters ([`battle.md`](battle.md)). The C of the exe uses it too |
| VS | `gFxUvList` | `0x800EBEB0` | `0x800E9F80` | read: `Fx_ReadUv` and `Fx_ReadUvFace` fill it with texture places, and the `Fx_Init` functions copy them to the polygons |
| VS | `gFxUvSingle` | `0x800EC040` | `0x800EA110` | read: the same for `Fx_ReadUvSingle`, with one place |
| VS | `gFxRot` | `0x800ED028` | `0x800EB6C8` | read: each user writes three angles and gives it to `RotMatrixZYX` or `RotMatrixYXZ` |
| VS | `gFxCurPrim` | `0x800EC6F0` | `0x800EA7EC` | read: the address of the polygon that an effect function fills |
| VS | `gFighterModels` | `0x800EEE50` | `0x800ECB20` | read: `Fighter_InitModels` links the parts of the model of each fighter to it |
| VS | `gShotRingPrims` | `0x800C9900` | `0x800C79B8` | read: the 48 polygons of three rings, for `Fx_DrawRing16` |
| VS | `gShotRingVerts` | `0x800C9800` | `0x800C78B8` | read: `Fx_MakeRingUpright` makes the points of the ring here, and `Fx_DrawRing16` draws them |
| VS | `gShotSmallRingVerts` | `0x800CA690` | `0x800C8748` | read: the same for the ring of 8 points and `Fx_DrawRing8` |
| VS | `gShotSmallRingPrims` | `0x800CA380` | `0x800C8438` | read: the 8 polygons of that ring |
| VS | `gShotRingUv` | `0x800C4A18` | `0x800C2B40` | read: the texture place of the polygons of the rings |
| VS | `gCamSwing` | `0x800EDB80` | `0x800EAAC0` | read: the angle, height and distance of the slow camera movement. `Cam_StepOrbit` changes it |
| VS | `gEvadeBits` | `0x800C7968` | `0x800C5A7C` | read: the bit of `gBattleFlags` that says that a fighter evades ([`battle.md`](battle.md)) |
| VS | `gIdentityMatrix` | `0x800C4770` | `0x800C2898` | read: the diagonal is 1.0 (`0x1000`), and all else is 0. The effects copy it before they set a matrix |
| VS | `gShotFrame` | `0x800ED67C` | `0x800ECA70` | read: the frame count of the shot of each fighter. 0 starts the shot |
| VS | `gEndSprites` | `0x8009E404` | `0x8009C824` | read: the place, the size and the texture offset of each sprite of the four functions that end a battle |
| VS | `gCamLine` | `0x800FBA10` | `0x800F9AC0` | read: the view point and the reference point of the camera, which `Cam_StoreView` copies from `gCamView` |
| VS | `gShotStormPrims` | `0x800CB800` | `0x800C98B8` | read: the polygons that only the storm shots make |
| VS | `gFighterPushSlots` | `0x800C8D44` | `0x800C6DF8` | read: the index in `gBattleState` of the distance that a fighter moves in the next frame |
| VS | `gShotBeamVertCount` | `0x800C9D20` | `0x800C7DD8` | read: the argument of `Fx_DrawBeamMesh`: the count of the points |
| VS | `gShotBeamVerts` | `0x800C9D30` | `0x800C7DE8` | read: the same: the points |
| VS | `gShotBeamTriCount` | `0x800CA038` | `0x800C80F0` | read: the same: the count of the faces of 3 points |
| VS | `gShotBeamTris` | `0x800CA040` | `0x800C80F8` | read: the same: the faces of 3 points |
| VS | `gShotBeamTriPrims` | `0x800CA0A0` | `0x800C8158` | read: the same: the polygons of these faces |
| VS | `gShotBeamQuadCount` | `0x800CA0B0` | `0x800C8168` | read: the same: the count of the faces of 4 points |
| VS | `gShotBeamQuads` | `0x800CA0C0` | `0x800C8178` | read: the same: the faces of 4 points |
| VS | `gShotBeamQuadPrims` | `0x800CA340` | `0x800C83F8` | read: the same: the polygons of these faces |
| VS | `gShotGlowPrims` | `0x800C9910` | `0x800C79C8` | inferred: one flat polygon with its center on a point of the shot. "Glow" is a guess from its shape |
| VS | `gShotGlowUvs` | `0x800C49C4` | `0x800C2AEC` | inferred: the texture place of that polygon for each of the three elements |
| VS | `gFxReflectFrame` | `0x800EBEA8` | `0x800E9F68` | read: the frame count of effect 8, the burst of a reflector, from 0 to 23 |
| TM | `gTmSubStep` | `0x800A8B10` | `0x800A60E8` | read: the step inside a step of `gTmStep`. Each step function starts it at 0 |
| VM | `gVmSubStep` | `0x800AB140` | `0x800A89F0` | read: the same for `gVmStep` |

These 14 objects keep the splat name:

| Image | Object | Why |
|---|---|---|
| exe | `D_80092150`, `D_800863AC` | Each is a second name for a member of a struct ([`refactor-targets.md`](refactor-targets.md)). Remove it. Do not give it a name. The exe pass removed `D_80092150`, and the VM, TM and O1 pass removed `D_800863AC` |
| TM, VM | `D_8009D718` | It is the first address of each overlay, so each one has another object there |
| SM | `D_8010D230` | Each scene uses these words for its own purpose |
| SM | `D_8010DBC0`, `D_8010DC50`, `D_8010DDA0`, `D_8010DDF0`, `D_8010DE60`, `D_8010DEA8`, `D_8010DF18` | The two training games use these sprites for different pictures |
| SM | `D_8010DB48`, `D_8010DAF8` | The shops, the Clone Lab and, for the first one, the ending use these sprites for different pictures |
| VS | `D_800EB870` | Five functions write it. No C reads it |

## The owner's account

Status: **not measured**. The owner gave this account on 2026-12-21 from
memory of play, as answers to the questions in the `names2-` notes
(`drafts/notes/`). Use it to select what to check in an emulator. It is
not evidence for a name. The rows marked "frame" are from one frame of a
play video of the JP disc that the owner supplied.

Battle (`JOB/VS.X`):

| Subject | Names | The owner's account |
|---|---|---|
| Evade | `Battle_EvadeCircle`, `Battle_EvadeRealign` | A dragon that evades moves to the side in slow motion. This agrees with the code. |
| Distance marker | `Hud_Draw` | The marker at the top center is an overview of the field with three rings. A move command takes a dragon one ring in or out. When both dragons are in the center ring, a weapon attack can hit. In the two outer rings it misses. The owner does not know how the field finds its center, or which step is too far. Frame: a green oval with three rings is at the top center. |
| Panels | `Hud_Draw` | The player is always on the left. The left side shows the HP number, a bar that is green in proportion to the HP, an icon and a count for the special attacks, and an icon and a count for the reflector. The right side shows the HP number and the bar only. A number appears on a hit, with the damage. Frame: the left side has both counts and the right side has none, each side has a command label below its bar, and the clock is at the bottom right. |
| Command 6 | `Battle_CmdWait`, `Fx_SeqWait` | There is a taunt command, and its picture is different for each dragon type. The owner thinks that it does not change a stat. A wait command can be there too. The code adds 10 to a bonus for command 6, so check in the game which command this is. |
| Defeat | `Fx_InitDefeatDome`, `Fx_SeqDefeat` | A dragon that loses falls down. An effect when it hits the ground is possible. |
| Weapon attack | `Fx_InitStrikeSparks`, `Fx_InitStrikeTrailSmall`, `Fx_InitStrikeTrailLarge` | A weapon attack is a slash, and then a shock wave goes out from it. |
| Special attack | the `Fx_InitShot...` and `Fx_InitCharge...` functions | A special attack is a ball of fire. The owner thinks that the type changes its colour only, and that the form does not change it. The code has other functions for forms 9 and 10, so check this in the game. |
| Virtual battle | `gVirtualBattle`, `Fx_DrawVirtualRing` | The Training Center has a virtual battle. This agrees with the name. |
| Computer player | `gAiMood`, `Ai_PickCommands` | The owner felt that the computer player plays better at some times. The game does not say so. The player is meant to lose the first battle of a new game. That is battle mode 0. |
| Banners, arenas | `Battle_Intro`, `Battle_DrawArena` | Not remembered. They need a look in the game. |

Town (`JOB/SM.X`):

| Subject | Names | The owner's account |
|---|---|---|
| Timing game | `MuscleTraining_Run`, `MuscleGame_DrawCover` | One training game shows a candle and a timer. Then the candle is covered, and the player counts the time down and presses when it is at zero. Then the candle is shown, with how near the press was. This agrees with the cover: it hides the candle. |
| Memory game | `SpecialTraining_Run` | One training game is a game of pairs of cards. This agrees with the tiles. |
| Tanks | `Breed_DrawTanks` | After the name and the phrase, the view goes past some tanks and stops at the tank of the new dragon. The tank glows. The creature in it does not change. |
| Wild dragon | `Forest_Run` | A player needs a free cell, a memory card, and a dragon that died of old age or was released. The owner supposes that this is stage 3. |
| Voice | `Breed_Combine`, `Snd_PlayXa` | After the player selects the words, a synthesized voice plays while the view goes to the tanks. The owner took it for a sound effect. It can be the two words of the phrase: the code plays two CD streams there, one after the other, and selects each channel from one word. Check in the game that the sound changes with the phrase. |
| Speakers | `Portrait_Load` | The Clone Lab has four people: one at the entrance, one for cloning, one for the Biobank and one for the nursery. This agrees with the four character offsets. |

Not answered yet: the Biobank remake effect, the forest line for an empty
card slot 2 and the tournament panel. The owner does not remember the
title screen well and did not play the two-player modes, so all questions
on the title, the new game and the two-player modes need a test in the
game.

## Names of the data pass

Status: **measured** 2026-12-25 where a row says "read" (the matched C). Addresses are US. The pass gave
a name to each object with the tag `STATS`, and to most objects with the tag `LAYOUT`, that had none
and that has evidence. The data files take their names from the C, so the names are also in
`stats.json` and `layout.json` ([`native-data.md`](native-data.md)).

| Name | Image | US address | Evidence |
|---|---|---|---|
| `gWeaponGroupStarts` | `JOB/CM.X` | `0x800A8418` | read: the first weapon of each level. `Gear_Level` or the gear list compares with it |
| `gReflectorGroupStarts` | `JOB/CM.X` | `0x800A8424` | read: the same for the reflectors |
| `gSpeciesNamePlaces` | `JOB/CM.X` | `0x800A8244` | read: US only. The x offset and the glyph count of each species name |
| `gWeaponStats` | `JOB/DM.X` | `0x800AA634` | read: the bytes equal `gWeaponStats` in VM and SM |
| `gReflectorStats` | `JOB/DM.X` | `0x800AAAF0` | read: the bytes equal `gReflectorStats` in VM and SM |
| `gRosterProductIds` | `JOB/DM.X` | `0x800AB3A4` | read: the bytes equal `gRosterProductIds` in CM |
| `gRosterForms` | `JOB/DM.X` | `0x800AD864` | read: the bytes equal `gRosterForms` in CM, and the team pages of DM load the model with it |
| `gRosterStats` | `JOB/DM.X` | `0x800AE344` | read: the bytes equal `gRosterStats` in CM, and the team pages of DM draw it |
| `gModelForms` | `JOB/DM.X` | `0x800B008C` | read: the bytes equal `gModelForms` in VM |
| `gNameGridPages` | `JOB/DM.X` | `0x800AAF58` | read: the three character pages of the name entry |
| `gDmChoiceLabelRows` | `JOB/DM.X` | `0x800B1308` | read: the text row that goes to `Menu_DrawChoiceBox`, by step |
| `gWeaponStats` | `JOB/TM.X` | `0x800A72FC` | read: the bytes equal `gWeaponStats` in VM and SM |
| `gReflectorStats` | `JOB/TM.X` | `0x800A77B8` | read: the bytes equal `gReflectorStats` in VM and SM |
| `gSpeciesNamePlaces` | `JOB/TM.X` | `0x800A81C4` | read: US only. The x offset and the glyph count of each species name |
| `gTradeLabelX` | `JOB/TM.X` | `0x800A8900` | read: the x of the two labels of the trade panel |
| `gSpeciesNamePlaces` | `JOB/VM.X` | `0x800AA6AC` | read: US only. The x offset and the glyph count of each species name |
| `gDuelLabelX` | `JOB/VM.X` | `0x800AAE94` | read: the x of the labels of the duel panel |
| `gWeaponGroupSizes` | `JOB/VM.X` | `0x800AAF1C` | read: the number of weapons of each level. The gear list ends at start plus size |
| `gReflectorGroupSizes` | `JOB/VM.X` | `0x800AAF28` | read: the same for the reflectors |
| `gWeaponGroupStarts` | `JOB/VM.X` | `0x800AAF34` | read: the first weapon of each level. `Gear_Level` or the gear list compares with it |
| `gReflectorGroupStarts` | `JOB/VM.X` | `0x800AAF40` | read: the same for the reflectors |
| `gMonthDays` | `JOB/SM.X` | `0x800E486C` | read: the calendar step compares the day with the entry of the month |
| `gWagerSpeciesTypes` | `JOB/SM.X` | `0x800E4A64` | read: `800ADDCC.c` reads it by wager opponent to make the type |
| `gWeaponGroupSizes` | `JOB/SM.X` | `0x800E4EF4` | read: the number of weapons of each level. The gear list ends at start plus size |
| `gWeaponGroupStarts` | `JOB/SM.X` | `0x800E4F20` | read: the first weapon of each level. `Gear_Level` or the gear list compares with it |
| `gReflectorGroupSizes` | `JOB/SM.X` | `0x800E4F2C` | read: the same for the reflectors |
| `gReflectorGroupStarts` | `JOB/SM.X` | `0x800E4F38` | read: the same for the reflectors |
| `gBreedPhraseRates` | `JOB/SM.X` | `0x8009ED48` | read: the five growth rates of each phrase (`Nursery_MakeDragon`) |
| `gBreedSpeciesIdOffsets` | `JOB/SM.X` | `0x8009FB50` | read: what `Breed_Combine` adds to a species number, because two of the numbers are not used |
| `gBreedSpeciesRates` | `JOB/SM.X` | `0x8009FBC0` | read: the rates of a species. A value that is not zero replaces the rate of the phrase |
| `gBreedCategoryRates` | `JOB/SM.X` | `0x8009FBE8` | read: the rates of a name category. Added, or used alone |
| `gForestMenuCounts` | `JOB/SM.X` | `0x800F3540` | read: the number of rows that goes to `Menu_DrawList` |
| `gBreedModelForms` | `JOB/SM.X` | `0x80100C2C` | read: an equal use as `gModelForms`: the model form by path and stage |
| `gShopRowStarts` | `JOB/SM.X` | `0x800F8920` | read: the first item of each stock list, for weapons and for reflectors |
| `gWagerStrengths` | `JOB/SM.X` | `0x800EA8EC` | read: `800ADDCC.c` takes the percentage of an opponent from it (**inferred**: base and range) |
| `gWagerStakes` | `JOB/SM.X` | `0x800EA89C` | read: copied to the three wager words of `D_8010D230` |
| `gWagerSpecies` | `JOB/SM.X` | `0x800EA8B4` | read: goes to record `0x7C`, the species of the wager opponent |
| `gWeaponTiers` | `JOB/SM.X` | `0x800F1360` | read: `800BFD3C.c` picks a random weapon of a tier: two pairs of first and count |
| `gReflectorTiers` | `JOB/SM.X` | `0x800F1380` | read: the same for the reflectors: one pair |
| `gNameGridPages` | `JOB/SM.X` | `0x800DF5B4` | read: the three character pages of the name entry |
| `gStatusNumberPos` | `JOB/SM.X` | `0x800E4858` | read: the place of each number of the status panel |
| `gWagerNameOffsets` | `JOB/SM.X` | `0x800E49EC` | read: the x offset of each name on the wager page |
| `gTownLabelSprites` | `JOB/SM.X` | `0x800E4B6C` | read: the place and texture of the label of each town place |
| `gTownMarkPos` | `JOB/SM.X` | `0x800E4BCC` | read: the place of the mark of each town place |
| `gNurseryBoostMarkX` | `JOB/SM.X` | `0x8009E134` | read: the x of the mark of a selected nursery boost |
| `gBreedSpeciesTexts` | `JOB/SM.X` | `0x80103464` | read: the text lines of each species in the Clone Lab |
| `gOpponentNamePlaces` | `JOB/SM.X` | `0x800F0C4C` | read: the x and width of the opponent names of the tournament panel |
| `gTournamentClassPlaces` | `JOB/SM.X` | `0x800F0C88` | read: the x and width of the class label of the tournament panel |
| `gBattleTimeLimits` | `JOB/VS.X` | `0x8009E3AC` | read: the battle clock is this value times 30 |
| `gIntroPanels` | `JOB/VS.X` | `0x8009E2F4` | read: place, size and texture of the two panels of `Battle_Intro` |
| `gRangeMarkOrbits` | `JOB/VS.X` | `0x8009E4E0` | read: the two radii of the mark that turns, by distance |
| `gHudDigitPalettes` | `JOB/VS.X` | `0x8009E660` | read: added to the palette row of the battle digits |
| `gBattleDragonFiles` | `JOB/VS.X` | `0x800C7B40` | read: the file names that `Battle_Load` gives to `File_Load`, by species and form |
| `gArenaFiles` | `JOB/VS.X` | `0x800C7EB0` | read: the same for the arena, by `gArenaId` |
| `gBreedRefusedPhrases` | `JOB/SM.X` | JP `0x8009C924` | read: JP only. 365 phrase numbers. If the phrase of the player is one of them, `Breed_PhraseSelect` of JP asks again |
| `gPauseItemRects` | exe | `0x80051890` | read: place and size of the pause menu items |
| `gPauseConfirmRects` | exe | `0x800518C0` | read: place and size of the parts of the confirm question of the pause menu |
| `gScreenSizes` | exe | `0x80051910` | read: width and height of a screen mode. `Gfx_InitDisplay` uses entry 1 |
| `gDragonFiles` | exe | `0x80051F1C` | read: the file names that `Model_LoadDragon` gives to `File_Load` |
| `gNurseryBoostTexts` | `JOB/SM.X` | `0x80107134` | read: the text of the nursery boost under the cursor |

The members of the tables have names too:

| Type | Members | Evidence |
|---|---|---|
| `WeaponStats` | `price`, `power`, `luck`, `weight`, `weightFrac`, `type` | read: the panels ([`panels.md`](panels.md), "The gear stat rows"). `price` and `luck` are **inferred** |
| `ReflectorStats` | `price`, `rate`, `charges`, `weight`, `weightFrac`, `type` | read: the same. `price`, `rate` and `charges` are **inferred** |
| `RosterForm`, `WildForm` | `species`, `type`, `stage`, `path`, `weapon`, `reflector` | read: the record fields that the code fills with them |
| `RosterStats`, `WildStats` | `weight`, `weightFrac`, `hp`, `special`, `attacks`, `muscle`, `speed` | read: the same ([`forest.md`](forest.md)) |
| `OpponentStats` | `weight`, `weightFrac`, `hp`, `speed`, `muscle`, `special`, `attacks`, `gearTier` | read: `LOAD_OPPONENT` in `800ADF18.c` |
| `DemoDragon` | `species`, `form`, `type`, `statRow` | read: `Demo_SetupBattle` |
| `DemoStats` | `hp`, `special`, `attacks`, `attackPower`, `evasion`, `gearFirst`, `gearCount` | read: `Demo_SetupBattle` |

Tables that a loop reads as an array stay arrays: `gBreedPhraseRates`, `gBreedPhraseStats` and
`gTournamentStatSpread` are examples. An index loop on a struct is a different program.

## Names of the third SM pass

Status: **read** 2026-12-25 from the matched C, which is the same source for the two discs. Where a row says "and text", the text
of the two discs was decoded too. The rows give the subject of a text in our words. No name was checked in the running
game. "none" in the JP column means that the object is only in US code. An address with "exe" is in the main program.
The other addresses are in `JOB/SM.X`.

### Clone Lab: state

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gBreedPhraseFlags` | `0x80100BE8` | `0x800F4A68` | read: `Breed_PhraseSelect`. Low byte: brightness of the cursor box. Bit 8: its direction. Bit 9: the phrase waits for a confirmation. Bit 10: accepted |
| `gBreedTanksReady` | `0x80100BDA` | `0x800F4A5A` | read: `Breed_DrawTanks` sets it to 1 after the first call made the sprites |
| `gNurseryBoostCursor` | `0x80100BDE` | `0x800F4A5E` | read: `Nursery_MakeDragon`. The boost below the cursor, 1 to 6. It is the row of `gNurseryBoostTexts` |
| `gRemakeReady` | `0x80100BE5` | `0x800F4A65` | read: `Biobank_DrawRemake` sets it to 1 after the first call loaded the picture |
| `gReceptionMenuRects` | `0x80100BEC` | `0x800F4A6C` | read: the texture places that `Reception_Menu` gives to `Shop_DrawMenu` |
| `gBreedMenuRects` | `0x80100BFC` | `0x800F4A7C` | read: the same for `Breed_Menu` |
| `gBiobankMenuRects` | `0x80100C0C` | `0x800F4A8C` | read: the same for `Biobank_Menu` |
| `gNurseryMenuRects` | `0x80100C1C` | `0x800F4A9C` | read: the same for `Nursery_Menu` |
| `gChoiceRects` | `0x8010AE10` | `0x800F9F80` | read: the texture places in `Menu_DrawChoices` |
| `gBreedPhraseSteps` | `0x8010ADF4` | `0x800F9F64` | read: `Breed_PhraseSelect` adds or subtracts it to change one word of the packed phrase. One value for each word |
| `gBreedPhraseMasks` | `0x8010ADFC` | `0x800F9F6C` | read: six masks. The first three clear one word of the packed phrase, the last three are its last value |
| `gBreedPhraseLast` | `0x8010AE08` | `0x800F9F78` | read: the last index of each phrase word |
| `gBreedCombineFrames` | `0x8010D38F` | `0x800FB9DD` | read: the frame count of `Breed_Combine` |
| `gBreedChosenPhrase` | `0x8010D390` | `0x800FB9DE` | read: the phrase as the player chose it, before the random step. It selects the voice |
| `gBreedConfirmOpen` | `0x8010D394` | `0x800FB9E0` | read: `Breed_PhraseConfirm` sets it to 1 after the opinion line. Then the choice is shown |
| `gBreedNameDone` | `0x8010D398` | `0x800FB9E4` | read: the result of `NameEntry_Update` in `Breed_NameDragon` |
| `gBreedNamePanel` | `0x8010D3A8` | `0x800FB9E8` | read: the sprite of the name panel in `Breed_NameDragon` |
| `gBreedNamePhase` | `0x8010D3CC` | `0x800FBA0C` | read: `Breed_NameDragon`. 0 ask, 1 name entry, 2 comment, 3 confirm, 4 end |
| `gReceptionVisited` | `0x8010D38A` | `0x800FB9D8` | read: bit 15 of save `0xC44`. It selects the greeting of `Reception_Greet` |
| `gReceptionRoom` | `0x8010D38B` | `0x800FB9D9` | read: `Reception_Menu` writes the room to go to, 2 to 4 |
| `gBreedMenuLeaving` | `0x8010D38C` | `0x800FB9DA` | read: `Breed_Menu` sets it when the player leaves |
| `gBiobankGreetDone` | `0x8010D3D0` | `0x800FBA10` | read: `Biobank_Greet` sets it when its second line is on the screen |
| `gBiobankMenuLeaving` | `0x8010D3D2` | `0x800FBA12` | read: `Biobank_Menu` sets it when the player leaves |
| `gBiobankHelpPage` | `0x8010D3DA` | none | read: US only. The page of the help picture in `Biobank_Cells` |
| `gBiobankHelpFrames` | `0x8010D3DB` | none | read: US only. The frame count of one help page |
| `gNurseryDragonReady` | `0x8010D3DC` | `0x800FBA1A` | read: `Nursery_Greet`. 1 starts the step that shows the dragon |
| `gNurseryMenuLeaving` | `0x8010D3DE` | `0x800FBA1C` | read: `Nursery_Menu` sets it when the player leaves |
| `gNurseryShowPoly` | `0x8010D3E8` | `0x800FBA28` | read: the `POLY_FT4` of `Nursery_ShowDragon` |
| `gNurseryShowLeaving` | `0x8010D410` | `0x800FBA50` | read: `Nursery_ShowDragon` sets it when the step ends |
| `gNurseryShowDrawn` | `0x8010D411` | `0x800FBA51` | read: `Nursery_ShowDragon` sets it after the first frame |
| `gNurseryMakeTalk` | `0x8010D412` | `0x800FBA52` | read: `Nursery_MakeDragon`. 1 while a dialogue line is shown, 0 while the boost list is shown |
| `gNurseryMakePhase` | `0x8010D414` | `0x800FBA54` | read: `Nursery_MakeDragon`. 0 greeting, 1 pick the boosts, 2 confirm, 3 end |
| `gNurseryBoostPage` | `0x8010D416` | none | read: `Nursery_MakeDragon`. The page of the boost text: the row is page * 3 + line |
| `gBreedNameLists` | `0x8009FB58` | `0x8009E958` | read and measured: eight pointers, to the eight name lists below. `Breed_NameDragon` compares the new name with each list |
| `gBreedNameList1` | `0x8009F248` | `0x8009DA48` | read: entry 0 of `gBreedNameLists` |
| `gBreedNameList2` | `0x8009F324` | `0x8009DCE8` | read: entry 1 of `gBreedNameLists` |
| `gBreedNameList3` | `0x8009F400` | `0x8009E0A8` | read: entry 2 of `gBreedNameLists` |
| `gBreedNameList4` | `0x8009F4DC` | `0x8009E198` | read: entry 3 of `gBreedNameLists` |
| `gBreedNameList5` | `0x8009F680` | `0x8009E308` | read: entry 4 of `gBreedNameLists` |
| `gBreedNameList6` | `0x8009F75C` | `0x8009E4E8` | read: entry 5 of `gBreedNameLists` |
| `gBreedNameList7` | `0x8009F900` | `0x8009E6D8` | read: entry 6 of `gBreedNameLists` |
| `gBreedNameList8` | `0x8009F9DC` | `0x8009E7D8` | read: entry 7 of `gBreedNameLists` |
| `gTankScrollStep` | `0x8010D417` | `0x800FBA56` | read: `Breed_DrawTanks`. 1 moves the tanks, 0 stops them |
| `gTankBubbleX` | `0x8010D418` | `0x800FBA58` | read: x of each bubble in `Breed_DrawTanks` |
| `gTankBubbleY` | `0x8010D588` | `0x800FBBC8` | read: y of each bubble |
| `gTankBubbleSpeed` | `0x8010D6F8` | `0x800FBD38` | read: speed and size of each bubble, 1 or 2 |
| `gTankBobOffset` | `0x8010D860` | `0x800FBEA0` | read: the vertical offset of the creature in each tank |
| `gTankBobDir` | `0x8010D868` | `0x800FBEA8` | read: the direction of that offset |
| `gTankPictures` | `0x8010D870` | `0x800FBEB0` | read: a random picture number for each tank |
| `gTankSprite` | `0x8010D878` | `0x800FBEB8` | read: the sprite of the tank |
| `gTankBaseSprite` | `0x8010D8A8` | `0x800FBEE8` | read: the sprite of the tank base |
| `gTankCreatureSprites` | `0x8010D8D8` | `0x800FBF18` | read: four sprites, one for each creature |
| `gTankBubbleBox` | `0x8010D968` | `0x800FBFA8` | read: the `GsBOXF` that draws each bubble |
| `gTankFlashDir` | `0x8010AE30` | `0x800F9FA0` | read: the direction of the flash |
| `gTankFlashCount` | `0x8010AE31` | `0x800F9FA1` | read: the flashes that remain. It starts at 3 |
| `gTankPassCount` | `0x8010AE32` | `0x800F9FA2` | read: the count of tanks that moved past |
| `gRemakeGlyphs` | `0x8010D978` | `0x800FBFB8` | read: `Biobank_DrawRemake`. 120 random glyphs |
| `gRemakeGlyphCount` | `0x8010DA68` | `0x800FC0A8` | read: the count of glyphs that are shown |
| `gRemakeLineStarts` | `0x8010DA78` | `0x800FC0B8` | read: the first glyph of each line |
| `gRemakeTextFrames` | `0x8010DA8C` | `0x800FC0CC` | read: the frame count of the glyph effect |
| `gFaceFrames` | `0x8010DA90` | `0x800FC0D0` | read: the frame count of `Shop_DrawFace` |
| `gFaceBlinkFrame` | `0x8010DA94` | `0x800FC0D4` | read: the frame of the last blink |
| `gFaceMouthFrame` | `0x8010DA98` | `0x800FC0D8` | read: the frame of the last mouth change |
| `gFaceMouth` | `0x8010DA9C` | `0x800FC0DC` | read: the mouth picture, 0 to 2 |
| `gFaceSilent` | `0x8010DA9E` | `0x800FC0DE` | read: 1 keeps the mouth closed |

### Clone Lab: text

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gReceptionGreetTexts` | `0x801014E8` | `0x800F4F08` | read and text: two pointers, for the first visit and a later visit. The index is `gReceptionVisited` |
| `gReceptionFirstTalkText` | `0x80100ED0` | `0x800F4C64` | read and text: `Reception_Talk`, first visit |
| `gReceptionNoDragonText` | `0x801019B8` | `0x800F5118` | read and text: no current dragon, and no dragon in the Nursery |
| `gReceptionNoDragonWaitText` | `0x801018AC` | `0x800F50B0` | read and text: no current dragon, the Nursery dragon has age 0 |
| `gReceptionNoDragonReadyText` | `0x801017A0` | `0x800F5048` | read and text: no current dragon, the Nursery dragon is ready |
| `gReceptionDragonText` | `0x80101708` | `0x800F4FE0` | read and text: a current dragon, the Nursery is empty |
| `gReceptionCocoonText` | `0x80101B80` | `0x800F5250` | read and text: the current dragon is a cocoon |
| `gReceptionDragonWaitText` | `0x801015FC` | `0x800F4F78` | read and text: a current dragon, the Nursery dragon has age 0 |
| `gReceptionDragonReadyText` | `0x801014F0` | `0x800F4F10` | read and text: a current dragon, the Nursery dragon is ready |
| `gReceptionMenuText` | `0x80101A50` | `0x800F5180` | read and text: `Reception_Menu` asks for the room |
| `gReceptionLeaveText` | `0x80101AE8` | `0x800F51E8` | read and text: `Reception_Leave` |
| `gBreedIntroFirstText` | `0x80101C8C` | `0x800F52B8` | read and text: `Breed_Intro`, first visit |
| `gBreedIntroNoDragonText` | `0x80102494` | `0x800F579C` | read and text: no current dragon, the Nursery is empty |
| `gBreedIntroNoDragonWaitText` | `0x801023FC` | `0x800F5734` | read and text: no current dragon, the Nursery dragon has age 0 |
| `gBreedIntroNoDragonReadyText` | `0x801022F0` | `0x800F56CC` | read and text: no current dragon, the Nursery dragon is ready |
| `gBreedIntroDragonText` | `0x80102258` | `0x800F5664` | read and text: a current dragon, the Nursery is empty |
| `gBreedIntroDragonWaitText` | `0x801020DC` | `0x800F55AC` | read and text: a current dragon, the Nursery dragon has age 0 |
| `gBreedIntroDragonReadyText` | `0x80101FD0` | `0x800F5544` | read and text: a current dragon, the Nursery dragon is ready |
| `gBreedMenuText` | `0x801025A0` | `0x800F5804` | read and text: `Breed_Menu` asks for the action |
| `gBreedMenuLeaveText` | `0x80102638` | `0x800F586C` | read and text: `Breed_Menu`, the player leaves |
| `gBreedPickSpeciesText` | `0x80102B6C` | `0x800F5BFC` | read and text: `Breed_PickSpecies` asks for the species |
| `gBreedPhraseText` | `0x80103484` | `0x800F5FC4` | read and text: `Breed_PhraseSelect` asks for the phrase |
| `gBreedOpinionTexts` | `0x80104040` | `0x800F6444` | read and text: four pointers. `Breed_PhraseConfirm` takes one at random |
| `gBreedNameAskText` | `0x80104050` | `0x800F6454` | read and text: `Breed_NameDragon` asks for the name |
| `gBreedNameComments1` | `0x80106540` | `0x800F78A4` | read: the comments for a name in list 1 (`gBreedNameCategory`) |
| `gBreedNameComments2` | `0x8010655C` | `0x800F78C0` | read: the same for list 2 |
| `gBreedNameComments3` | `0x80106570` | `0x800F78D4` | read: the same for list 3 |
| `gBreedNameComments4` | `0x80106584` | `0x800F78E8` | read: the same for list 4 |
| `gBreedNameComments5` | `0x80106594` | `0x800F78F8` | read: the same for list 5 |
| `gBreedNameComments6` | `0x801065A8` | `0x800F790C` | read: the same for list 6 |
| `gBreedNameComments7` | `0x801065C4` | `0x800F7928` | read: the same for list 7 |
| `gBreedNameComments8` | `0x801065D8` | `0x800F793C` | read: the same for list 8 |
| `gBreedNameOtherComments` | `0x801065F0` | `0x800F7954` | read: the comments for a name in no list |
| `gBreedNameFirstLetterText` | `0x80106378` | `0x800F776C` | read and text: the comment on the first letter. The code writes the letter into it |
| `gBreedNameLastLetterText` | `0x80106410` | `0x800F77D4` | read and text: the comment on the last letter. The code writes the letter into it |
| `gBreedNameConfirmText` | `0x80106604` | `0x800F7968` | read and text: asks to confirm the name |
| `gBreedNameSentText` | `0x8010669C` | `0x800F79D0` | read and text: the cell goes to the Nursery |
| `gNurseryMakeFirstText` | `0x801067A8` | `0x800F7A38` | read and text: `Nursery_MakeDragon`, bit 12 of save `0xC44` is 0 |
| `gNurseryMakeText` | `0x80107DA4` | `0x800F8468` | read and text: the same, bit 12 is 1 |
| `gNurseryMakeAgainText` | `0x80107150` | `0x800F7EB4` | read and text: the player starts the choice again |
| `gNurseryMakeConfirmText` | `0x801072CC` | `0x800F7F1C` | read and text: asks to confirm the boosts |
| `gNurseryMakeFirstEndText` | `0x80107364` | `0x800F7F84` | read and text: the end line on the first visit |
| `gNurseryMakeEndText` | `0x80107EB0` | `0x800F8520` | read and text: the end line on a later visit |
| `gNurseryMenuText` | `0x80107FBC` | `0x800F8588` | read and text: `Nursery_Menu` asks for the action |
| `gNurseryLeaveText` | `0x801075C4` | `0x800F80D8` | read and text: `Nursery_Menu`, the player leaves |
| `gNurseryNoneText` | `0x801085D8` | `0x800F8830` | read and text: `Nursery_Greet`, no dragon at all |
| `gNurseryWaitText` | `0x80108540` | `0x800F87C8` | read and text: no current dragon, the Nursery dragon has age 0 |
| `gNurseryFirstPickupText` | `0x80108670` | `0x800F8898` | read and text: no current dragon, the first pick-up |
| `gNurseryPickupTexts` | `0x80108E08` | `0x800F8CE0` | read: pointers. A later pick-up takes one at random |
| `gNurseryLatePickupText` | `0x80109658` | `0x800F90C4` | read and text: the Nursery dragon has an age of 4 days or more |
| `gNurseryDragonNoneText` | `0x80108434` | `0x800F8760` | read and text: a current dragon, the Nursery is empty |
| `gNurseryDragonWaitText` | `0x80108244` | `0x800F86A8` | read and text: a current dragon, the Nursery dragon has age 0 |
| `gNurseryDragonReadyText` | `0x80108054` | `0x800F85F0` | read and text: a current dragon, the Nursery dragon is ready |
| `gNurseryShowFirstText` | `0x8010877C` | `0x800F8950` | read and text: `Nursery_ShowDragon`, the first pick-up |
| `gNurseryShowTexts` | `0x80109648` | `0x800F90B4` | read: pointers. A later pick-up takes one at random |
| `gNurseryShowLateText` | `0x80109764` | `0x800F917C` | read and text: the late pick-up |
| `gBiobankFirstText` | `0x801098E0` | `0x800F9234` | read and text: `Biobank_Greet`, first visit |
| `gBiobankText` | `0x80109B40` | `0x800F9424` | read and text: `Biobank_Greet`, a later visit |
| `gBiobankNoDragonText` | `0x8010A028` | `0x800F9734` | read and text: no current dragon, the Nursery is empty |
| `gBiobankNoDragonWaitText` | `0x80109F1C` | `0x800F967C` | read and text: no current dragon, the Nursery dragon has age 0 |
| `gBiobankNoDragonReadyText` | `0x80109DA0` | `0x800F95C4` | read and text: no current dragon, the Nursery dragon is ready |
| `gBiobankDragonText` | `0x80109D08` | `0x800F955C` | read and text: a current dragon, the Nursery is empty |
| `gBiobankDragonWaitText` | `0x80109C70` | `0x800F94F4` | read and text: a current dragon, the Nursery dragon has age 0 |
| `gBiobankDragonReadyText` | `0x80109BD8` | `0x800F948C` | read and text: a current dragon, the Nursery dragon is ready |
| `gBiobankMenuText` | `0x8010A0C0` | `0x800F979C` | read and text: `Biobank_Menu` asks for the action |
| `gBiobankLeaveText` | `0x8010A158` | `0x800F9804` | read and text: `Biobank_Menu`, the player leaves |
| `gBiobankHelpText` | `0x8010A618` | `0x800F9AF8` | read and text: the help of `Biobank_Cells` |
| `gBiobankSwapText` | `0x8010A794` | `0x800F9B60` | read and text: action 3, the cell has a dragon and there is a current dragon |
| `gBiobankStoreText` | `0x8010A8A0` | `0x800F9BC8` | read and text: action 2, the cell is empty |
| `gBiobankReviveText` | `0x8010A9AC` | `0x800F9C30` | read and text: action 1, there is no current dragon |
| `gBiobankNoMemoryText` | `0x8010AA44` | `0x800F9C98` | read and text: the cell is empty and it is not `gBiobankLastCell` |
| `gBiobankRemakeText` | `0x8010AADC` | `0x800F9CE8` | read and text: action 4, the cell is `gBiobankLastCell` |
| `gRemakeResultTexts` | `0x8010AD18` | `0x800F9E70` | read: two pointers. The index is `gRemakeResult` |
| `gBiobankCocoonText` | `0x8010AD20` | `0x800F9E78` | read and text: a cocoon cannot go into a cell |
| `gBiobankButtonLabels` | `0x8010ADB8` | `0x800F9F14` | read and text: three rows of button labels |
| `gLabExplainTexts` | `0x8010AE34` | `0x800F9FA4` | read: `Lab_Explain`, one pointer for each room |

### Weapon shop

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gWeaponMenuRects` | `0x800F89B4` | `0x800EF7AC` | read: the texture places that `WeaponShop_Menu` gives to `Shop_DrawMenu` |
| `gWeaponKindRects` | `0x800F89C4` | `0x800EF7BC` | read: the same for the choice of weapon or reflector |
| `gWeaponPausedStep` | `0x8010D290` | none | read: US only. `WeaponShop_RunStep` keeps `gShopSlideStep` here during a pause |
| `gWeaponPausedFrame` | `0x8010D291` | none | read: US only. The same for `gShopSlideFrame` |
| `gWeaponGreetCount` | `0x8010D292` | `0x800FB908` | read: the count of greeting lines that were shown |
| `gWeaponLeaveLine` | `0x8010D298` | `0x800FB910` | read: a random index into `gWeaponLeaveTexts` |
| `gWeaponExplainPicked` | `0x8010D29A` | `0x800FB912` | read: 1 after the player picked an explanation |
| `gWeaponBuyAsk` | `0x8010D29C` | `0x800FB914` | read: 1 while the shop asks to confirm the purchase |
| `gWeaponCursorBox` | `0x8010D2A0` | `0x800FB918` | read: the box of the cursor |
| `gWeaponPaid` | `0x8010D2B4` | `0x800FB92C` | read: 1 after the price was subtracted from the money |
| `gWeaponOldPrice` | `0x8010D2BC` | `0x800FB934` | read: the price that the shop pays for the old gear |
| `gWeaponOldPriceDigits` | `0x8010D2BE` | `0x800FB936` | read: the count of digits of that price |
| `gWeaponHasOld` | `0x8010D2C2` | `0x800FB93A` | read: 1 when the dragon has gear to sell |
| `gShopWeaponExtra` | `0x8010D2C8` | `0x800FB940` | read: `WeaponShop_Init`. The count of weapons in each list after the two constant ones |
| `gShopReflectorExtra` | `0x8010D2D0` | `0x800FB948` | read: the count of reflectors in each list after the constant one |
| `gWeaponFirstText` | `0x800F89D4` | `0x800EF7CC` | read and text: the first greeting |
| `gWeaponFirstNoDragonText` | `0x800F8B50` | `0x800EF884` | read and text: first visit, no current dragon |
| `gWeaponFirstDragonText` | `0x800F8D40` | `0x800EF9D8` | read and text: first visit, a current dragon |
| `gWeaponGreetTexts` | `0x800F97D4` | `0x800EFF40` | read: 10 pointers, taken at random |
| `gWeaponNoDragonText` | `0x800F97FC` | `0x800EFF68` | read and text: no current dragon |
| `gWeaponTitleTexts` | `0x800F9E60` | `0x800F01F8` | read: the greetings after a title. The index comes from the division |
| `gWeaponMenuText` | `0x800F9E6C` | `0x800F0204` | read and text: `WeaponShop_Menu` asks for the action |
| `gWeaponNoMoneyText` | `0x800F9F04` | `0x800F026C` | read and text: the money is too low |
| `gWeaponBrowseText` | `0x800F9F9C` | `0x800F02D4` | read and text: `WeaponShop_Browse` |
| `gWeaponBuyText` | `0x800FA034` | `0x800F033C` | read and text: asks to confirm the purchase |
| `gWeaponEquipText` | `0x800FA0CC` | `0x800F03A4` | read and text: asks to equip the new gear |
| `gWeaponOldGearText` | `0x800FA164` | `0x800F040C` | read and text: asks to sell the old gear. The code writes the price into it |
| `gWeaponSentHomeText` | `0x800FA2E0` | `0x800F0474` | read and text: the gear goes to the storage |
| `gWeaponStorageFullText` | `0x800FA3EC` | `0x800F04DC` | read and text: the storage has 200 of this item |
| `gWeaponCannotEquipText` | `0x800FA4F8` | `0x800F0544` | read and text: the dragon cannot use this gear |
| `gWeaponExplainText` | `0x800FA604` | `0x800F05AC` | read and text: `WeaponShop_Explain` asks for the subject |
| `gWeaponExplainTexts` | `0x800FAFD0` | `0x800F0BC8` | read: two pointers, for weapons and for reflectors |
| `gWeaponPoorLeaveText` | `0x800FB42C` | `0x800F0E28` | read and text: the player leaves with little money |
| `gWeaponLeaveTexts` | `0x800FB538` | `0x800F0E90` | read: pointers. The index is `gWeaponLeaveLine` |

### Ending

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gEndingPosterCount` | `0x8010D2C4` | `0x800FB93C` | read: `Ending_DrawPoster` shows this count of characters |
| `gEndingSkip` | `0x8010D2C5` | none | read: `Ending_Run`. 0 none, 1 restart, 2 end |
| `gEndingStripY` | `0x8010D2E0` | `0x800FB958` | read: y of each text strip |
| `gEndingStripBright` | `0x8010D300` | `0x800FB978` | read: the brightness of each text strip |
| `gEndingStrips1` | `0x800F8928` | `0x800EF720` | read: the first list of text strips for `Ending_ScrollText` |
| `gEndingStrips2` | `0x800F8958` | `0x800EF750` | read: the second list |

### Junk shop

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gJunkMenuRects` | `0x800FCFB4` | `0x800F22F0` | read: the texture places that `JunkShop_Menu` gives to `Shop_DrawMenu` |
| `gJunkItemNames` | `0x800FCEA8` | `0x800F2248` | read and text: the item names of the list |
| `gJunkPausedStep` | `0x8010D350` | none | read: US only. `JunkShop_RunStep` keeps `gShopSlideStep` here during a pause |
| `gJunkPausedFrame` | `0x8010D351` | none | read: US only. The same for `gShopSlideFrame` |
| `gJunkShopOpen` | `0x8010D352` | `0x800FB9A0` | read: a random 0 or 1. 0 is a closed shop |
| `gJunkHostReady` | `0x8010D354` | `0x800FB9A2` | read: 1 when the host is at its place |
| `gJunkGiftGiven` | `0x8010D356` | `0x800FB9A4` | read: 1 after the gift |
| `gJunkItemAsk` | `0x8010D358` | `0x800FB9A6` | read: `JunkShop_BuyItem`, 1 while the shop asks to confirm |
| `gJunkItemSlideDone` | `0x8010D35A` | `0x800FB9A8` | read: `JunkShop_BuyItem`, 1 after the slide |
| `gJunkGearPhase` | `0x8010D35E` | `0x800FB9AC` | read: `JunkShop_BuyGear`. 0 view, 1 ask, 2 refused |
| `gJunkGearSlideDone` | `0x8010D360` | `0x800FB9AE` | read: `JunkShop_BuyGear`, 1 after the slide |
| `gJunkEquipPaid` | `0x8010D362` | `0x800FB9B0` | read: `JunkShop_AskEquip`, 1 after the price was subtracted |
| `gJunkEquipPhase` | `0x8010D363` | `0x800FB9B1` | read: the phase of `JunkShop_AskEquip` |
| `gJunkOldPrice` | `0x8010D364` | `0x800FB9B2` | read: a quarter of the price of the old gear |
| `gJunkOldPriceDigits` | `0x8010D366` | `0x800FB9B4` | read: the count of digits of that price |
| `gJunkCanEquip` | `0x8010D36A` | `0x800FB9B8` | read: 0 when the stage of the dragon is not more than `gShopStockList` |
| `gJunkHasOld` | `0x8010D36C` | `0x800FB9BA` | read: 1 when the dragon has gear to sell |
| `gJunkTrophyHostReady` | `0x8010D36E` | `0x800FB9BC` | read: `JunkShop_SellTrophy`, 1 when the host is at its place |
| `gJunkTrophyAnswered` | `0x8010D370` | `0x800FB9BE` | read: 1 after the answer |
| `gJunkTrophySold` | `0x8010D372` | `0x800FB9C0` | read: 1 after the sale |
| `gJunkTrophyRefusals` | `0x8010D374` | `0x800FB9C2` | read: the count of refusals, save `0x238` >> 2. At 4 the shop offers gear |
| `gJunkFirstText` | `0x800FCFC4` | `0x800F2300` | read and text: the first greeting |
| `gJunkClosedTexts` | `0x800FD8D8` | `0x800F289C` | read: four pointers, for a closed shop |
| `gJunkGreetTexts` | `0x800FDD84` | `0x800F2B84` | read: seven pointers, for an open shop |
| `gJunkSecondTexts` | `0x800FDE38` | `0x800F2C08` | read: the second lines of the greeting |
| `gJunkGiftText` | `0x800FDE48` | `0x800F2C18` | read and text: the gift for a player with little money |
| `gJunkTitleTexts` | `0x800FE18C` | `0x800F2F10` | read: the greetings after a title |
| `gJunkTrophyFirstText` | `0x800FE198` | `0x800F2F1C` | read and text: asks for the trophy the first time |
| `gJunkTrophyAgainText` | `0x800FE314` | `0x800F3020` | read and text: asks for the trophy again |
| `gJunkTrophySoldText` | `0x800FE3AC` | `0x800F3088` | read and text: the trophy is sold |
| `gJunkMadeGearText` | `0x800FE8E0` | `0x800F337C` | read and text: the shop offers its own gear |
| `gJunkTrophyRefusedTexts` | `0x80100BC0` | `0x800F4A40` | read: pointers. The lines after a refusal |
| `gJunkMenuText` | `0x800FE978` | `0x800F33E4` | read and text: `JunkShop_Menu` asks for the action |
| `gJunkNoMoneyText` | `0x800FEA10` | `0x800F344C` | read and text: the money is too low |
| `gJunkSoldOutText` | `0x800FEAA8` | `0x800F34B4` | read and text: nothing remains to sell |
| `gJunkLeaveTexts` | `0x80100358` | `0x800F44BC` | read: pointers. The lines when the player leaves |
| `gJunkItemTexts` | `0x800FF374` | `0x800F392C` | read: pointers. One text for each item |
| `gJunkBoughtTexts` | `0x800FF5FC` | `0x800F3AF4` | read: pointers. The lines after a purchase |
| `gJunkStorageFullText` | `0x800FF60C` | `0x800F3B04` | read and text: the storage has 200 of this gear |
| `gJunkRefusedTexts` | `0x800FF978` | `0x800F3D0C` | read: pointers. The lines after the player refuses |
| `gJunkBuyText` | `0x800FF988` | `0x800F3D1C` | read and text: asks to confirm the gear |
| `gJunkWrongTypeText` | `0x80100AB4` | `0x800F49D8` | read and text: the gear has another type than the dragon. It asks to confirm |
| `gJunkEquipText` | `0x800FFA20` | `0x800F3D84` | read and text: asks to equip the new gear |
| `gJunkOldGearText` | `0x800FFAB8` | `0x800F3DEC` | read and text: asks to sell the old gear. The code writes the price into it |
| `gJunkCannotEquipText` | `0x800FFBC4` | `0x800F3E54` | read and text: `JunkShop_AskEquip`, the dragon cannot use the gear |
| `gJunkSentHomeText` | `0x800FFC5C` | `0x800F3EBC` | read and text: the gear goes to the storage |
| `gJunkCannotEquipBuyText` | `0x800FFCF4` | `0x800F3F24` | read and text: the dragon cannot use the gear. It asks to confirm the purchase |
| `gJunkIntroText` | `0x800FFD8C` | `0x800F3F8C` | read and text: `JunkShop_Intro` |
| `gJunkEffectTexts` | `0x8010095C` | `0x800F48E0` | read: pointers. The effect of each item |
| `gJunkLimitText` | `0x80100A1C` | `0x800F4970` | read and text: the item cannot raise the value more |

### Shop stock (exe)

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gWeaponShopStock` | exe `0x8008A730` | `0x80097E0C` | read: `WeaponShop_Init` keeps the six random weapons of the shop here |
| `gReflectorShopStock` | exe `0x8008A728` | `0x80097DF0` | read: the same for the seven random reflectors |
| `gShopStockAge` | exe `0x8008A766` | `0x80098FD6` | read: `WeaponShop_Init` makes a new weapon list when byte 0 is not 0, and a new reflector list when byte 1 is 2 or more. Then it sets the byte to 0 |

### Town, forest, tournament

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gDragonDeparted` | exe `0x8009386C` | `0x8009BAB0` | read: the scene of the day step sets it to 1 when it clears the record of a dragon that is not in the Nursery. `Sm_Main` then starts the farewell scene, which clears it |
| `gSmSceneFunc` | `0x8010D11C` | `0x800FC140` | read: the function of the current scene in `Sm_Main` |
| `gForestWildCursor` | `0x8010D1E0` | `0x800FC460` | read: the selected entry of `gForestWildIds`, 0 to 2 |
| `gForestMenuLists` | `0x800F3530` | `0x800EBC9C` | read: the row lists of the forest menu. The index is `D_8010D228` |
| `gForestMenuActions` | `0x800F3550` | `0x800EBCBC` | read: the next step for each row of that menu |
| `gTrainingTimRects` | `0x800F6DA4` | `0x800EE15C` | read: `Training_Run` loads each picture at this place |
| `gTrainingMapPos` | `0x800F4C68` | `0x800ECD58` | read: the map position of each training place |
| `gWagerOpponentFiles` | `0x800E4924` | `0x800E04A0` | read: `Wager_Run` loads this file entry for the opponent |
| `gWagerOpponentNames` | `0x800E494C` | `0x800E04C8` | read: the glyphs of the name of each opponent |
| `gTournamentMapPos` | `0x800EF040` | `0x800E7EC0` | read: the map position of each tournament place |
| `gTournamentEntry` | `0x8010D270` | `0x800FC748` | read: the column of `gTournamentOpponents` and `gWdcOpponents` |
| `gRosterNames` | `0x800DFD50` | `0x800DC83C` | read and measured: equal to `gRosterNames` of CM (all 9280 bytes, US) |
| `gHomeMenuRects` | `0x800E4E88` | `0x800E08A0` | read: the texture places of the Home menu |
| `gTownNextMasks` | `0x800E4BEC` | `0x800E0740` | read: the pad mask that moves to the next place, for each town place |
| `gTownPrevMasks` | `0x800E4C2C` | `0x800E0780` | read: the pad mask that moves to the previous place |
| `gTownPlacePos` | `0x800E4C6C` | `0x800E07C0` | read: the VRAM place of the picture of each town place |

### Muscle training

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gMuscleFlameFrames0` | `0x8010CE38` | `0x800FB620` | read: 24 frames for `gMuscleFlameSprites[0]` |
| `gMuscleFlameFrames1` | `0x8010CE68` | `0x800FB650` | read: 24 frames for `gMuscleFlameSprites[1]` |
| `gMuscleFlameFrames2` | `0x8010CE98` | `0x800FB680` | read: 24 frames for `gMuscleFlameSprites[2]` |

### Name entry and save

| Name | US address | JP address | Evidence |
|---|---|---|---|
| `gNameEntrySums` | `0x8010D198` | `0x800FC3F0` | read: two sums over `gNameEntryText`, for the even and the odd characters |
| `gSaveStep` | `0x8010D180` | `0x800FC3D4` | read: the step that `Save_Run` switches on |
| `gSaveCardDone` | `0x8010D184` | `0x800FC3D8` | read: `Save_Run` sets it to 1 when the card work ends, with or without an error |
| `gSavePort` | `0x8010D170` | `0x800FC2EC` | read: the selected card port, the index of `gCardPort` and `gCardDir` |
| `gSaveMessages` | `0x8010D100` | `0x800FB8E8` | read: the message numbers of the panels. -1 shows none |
| `gSaveRetried` | `0x8010D120` | `0x800FC144` | read: 1 after the first failed read. The second failure ends the step |
| `gSaveFileIndex` | `0x8010D280` | `0x800FC758` | read: the file that is read now |
| `gSaveFileCount` | `0x8010D284` | `0x800FC75C` | read: the count of the game's files on the card |
| `gSaveSum` | `0x8010D0F8` | `0x800FB8E0` | read: the sum of the save block |
| `gSaveMessageTexts` | `0x800E5B1C` | `0x800E11BC` | read: the text of each message number in `gSaveMessages` |

### Objects that keep the splat name

- `D_80103600`: on US it is the line that asks to accept the phrase. On JP the twin is the line for a refused phrase, and `gBreedPhraseAcceptText` asks to accept. One name cannot be correct on both discs.
- `D_8010D228`: `TownMap_Run` uses it for the status panel, and `Forest_Run` uses it for the kind of menu. It has two meanings.
- `D_8010D38E`: `Breed_PickSpecies` uses it as a page on US and as a frame count on JP.
- `D_8010D29E`: `JOB/SM.X` only writes 1 to it. No reader is found.
- `D_8010D174`, `D_8010D188`: `Save_Run` clears them. No other use is found in it.
- `D_8010D190`: `TownMap_Run` clears it and adds it to the place of a label, so it has no effect.
- `D_8010D0C0`, `D_8010D0E0`: the clip areas of the model window and of the full screen. Not named, because the exe has other clip primitives with no name.
- The objects that this page lists as "keep the splat name", for example `D_8010D230`.

### Not named yet

- `JOB/VM.X` (11), `JOB/TM.X` (7) and `JOB/O1.X` (3) have only objects with no clear role, and the first address of VM and TM ([`names-vm-tm-o1.md`](names-vm-tm-o1.md)). The counts include the 2 objects of VM that only JP has.
- The exe (177) has only objects with no clear role, second names and labels of the JP library ([`names-exe.md`](names-exe.md)).
- `JOB/VS.X` (132) and `JOB/DM.X` (31) have only objects with no clear role ("Objects of VS and DM that keep the splat name"). The counts include the 49 and 15 objects that only JP has.
- `JOB/CM.X` (6) and `JOB/SM.X` (491) have only objects with no clear role and single text lines ("Objects of CM and SM that keep the splat name"). The counts include the 1 and 47 objects that only JP has.

## Names of the VS and DM pass

Status: **read** 2026-12-26 from the matched C, which is one source for the two discs, so a name has
the same role on both. "measured" means that the US image was read too. No name was checked in the
running game. After the renames, `make` and `make VERSION=jp` rebuild all 16 images to their retail
SHA-1.

The pass gave a name to 496 objects: 377 in `JOB/VS.X` and 119 in `JOB/DM.X`. "none" in a disc
column means that the object is not on that disc, or that its code does not read it. The number of
an effect is its row in `gFxAction` ([`battle-systems.md`](battle-systems.md)).

### JOB/VS.X

Shared by the effects:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gFxVerts` | `0x800EB8F8` | `0x800E99B8` | read: `Fx_DrawFighterEffects` and the mesh functions write the points of one polygon or mesh here, and give them to the GTE |
| VS | `gFxBufferSet` | `0x800EC322` | `0x800EA40A` | read: `gActiveBuffer + fighter * 2`: the index of each primitive table of the effects |
| VS | `gFxActionDone` | `0x800EC6F8` | `0x800EA800` | read: one word for each row of `gFxAction`: 0 when the action starts and 1 when it ends |
| VS | `gFxPrimPool` | `0x800CB870` | `0x800C9928` | read: `Fx_BuildPrims` sets `gFxPrimAlloc` to its start, and gives parts of it to the primitive tables |
| VS | `gFxSeqFunc` | `0x800EE0C8` | `0x800EB604` | read: the function that runs the current effect sequence step: read from `gFxSeqFuncs` and called at once |

The shot of a fighter: effects 1, 4 and 5:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gShotStartPos` | `0x800EDB08` | `0x800F9AE0` | read: effect 1 and `Fx_DrawShotLarge` copy `gModelShotPos` here at frame 0. A reflected shot writes the place of the reflector |
| VS | `gShotLength` | `0x800ECA40` | `0x800EAB98` | read: the frames of the flight: 13 for a normal shot and 10 for a reflected one |
| VS | `gShotHitFrame` | `0x800ED678` | `0x800ECA68` | read: the count of frames after the shot arrives. It is the index of the scale tables of the hit |
| VS | `gShotReturning` | `0x800EDB00` | `0x800F9AB8` | read: 0 at the start of a shot, and 1 after the reflector sends it back |
| VS | `gShotReturnFrame` | `0x800EC6F4` | `0x800EA7F0` | read: the frame count of the way back |
| VS | `gShotReturnHitFrame` | `0x800ED660` | `0x800EC9F8` | read: the count of frames after the way back ends |
| VS | `gFireShotPos` | `0x800ECF80` | `0x800EB118` | read: the place of the Fire shot in this frame |
| VS | `gFireShotSteps` | `0x800EBC18` | `0x800E9CD8` | read: the age of each part of the trail of the Fire shot |
| VS | `gFireShotAnglesX` | `0x800EBE08` | `0x800E9EC8` | read: effect 1, 4 or 5 makes the X offset of each part of the trail from this angle. `Fx_ResetState` sets steps of 1024 |
| VS | `gFireShotAnglesY` | `0x800EC898` | `0x800EA9B8` | read: the same for the Y offset. `Fx_ResetState` sets steps of 128, and each frame adds `0x50` |
| VS | `gFireShotCorePrims` | `0x800ED740` | `0x800ECDE0` | read: `Fx_InitFireShotCore` fills these polygons, and effect 1 draws them |
| VS | `gFireShotCoreStep` | `0x800ED798` | `0x800ECE40` | read: a counter. Its low 3 bits select the picture of the core |
| VS | `gFireShotPrims` | `0x800ED720` | `0x800ECDC0` | read: `Fx_InitFireShotParts` fills these polygons. Effect 1 draws the trail with them, and effect 9 uses the second picture |
| VS | `gShotModelRot` | `0x800ED020` | `0x800EB6C0` | read: the angles that turn the mesh of the shot. The Z angle grows by `0xB4` in each frame |
| VS | `gShotMediumPrims` | `0x800ED010` | `0x800EB6B0` | read: `Fx_InitShotPartsMedium` fills these polygons for size class 1 |
| VS | `gShotMediumPictureCount` | `0x800ECBD2` | `0x800EAD52` | read: `Fx_InitShotPartsMedium` reads it from the effect file: the count of the pictures |
| VS | `gShotTrailPaths` | `0x800C5A8C` | `0x800C3BB4` | read: three values (x, y, z) for each step and each part of the trail. Effects 1, 4 and 5 read it |
| VS | `gShotTrailSizes` | `0x800C689C` | `0x800C49C4` | read: the size of each part of the trail, before the perspective division |
| VS | `gShotTrailDepths` | `0x800C4ACC` | `0x800C2BF4` | read: the distance along the path for each step, for the Fire and the Aqua shot |
| VS | `gStormShotTrailDepths` | `0x800C4AF4` | `0x800C2C1C` | read: the same for the Storm shot |
| VS | `gShotHitScaleXy` | `0x800C4C20` | `0x800C2D48` | read: the X and Y scale of the mesh, by size class and `gShotHitFrame` |
| VS | `gShotHitScaleZ` | `0x800C4BDC` | `0x800C2D04` | read: the Z scale of the mesh, by the same indexes |
| VS | `gShotHitOffsets` | `0x800C4C64` | `0x800C2D8C` | read: the distance that the mesh moves on Z, by hit frame |
| VS | `gAquaShotPos` | `0x800EC1E8` | `0x800EA2D0` | read: the place of the Aqua shot in this frame |
| VS | `gAquaShotStartPos` | `0x800ED650` | `0x800EC9E8` | read: the place where the Aqua shot starts |
| VS | `gAquaShotFrame` | `0x800ED00C` | `0x800EB6AC` | read: the frame count of the Aqua shot. 0 starts it |
| VS | `gAquaShotHitFrame` | `0x800EDAF0` | `0x800F9A80` | read: the count of frames after the Aqua shot arrives |
| VS | `gAquaShotLength` | `0x800ED648` | `0x800EC9D8` | read: the frames of the flight of the Aqua shot |
| VS | `gAquaShotReturning` | `0x800ED008` | `0x800EB6A8` | read: 1 after the reflector sends the Aqua shot back |
| VS | `gAquaShotReturnFrame` | `0x800EBEAC` | `0x800E9F7C` | read: the frame count of the way back |
| VS | `gAquaShotReturnHitFrame` | `0x800EDAE4` | `0x800EE60C` | read: the count of frames after the way back ends |
| VS | `gAquaShotSteps` | `0x800ED3B8` | `0x800EBBE8` | read: the age of each part of the trail, for size class 0 |
| VS | `gAquaShotMediumSteps` | `0x800EC938` | `0x800EAA58` | read: the age of each part of the trail, for the other size classes |
| VS | `gAquaShotAnglesX` | `0x800EC9A0` | `0x800EAAD0` | read: effect 1, 4 or 5 makes the X offset of each part of the trail from this angle. `Fx_ResetState` sets steps of 1024 |
| VS | `gAquaShotAnglesY` | `0x800EC068` | `0x800EA138` | read: the same for the Y offset. `Fx_ResetState` sets steps of 128, and each frame adds `0x50` |
| VS | `gAquaShotPrims` | `0x800ED778` | `0x800ECE20` | read: `Fx_InitAquaShotParts` fills these polygons |
| VS | `gStormShotPos` | `0x800EC248` | `0x800EA330` | read: the place of the Storm shot in this frame |
| VS | `gStormShotStartPos` | `0x800ED668` | `0x800ECA58` | read: the place where the Storm shot starts |
| VS | `gStormShotFrame` | `0x800ED580` | `0x800EBDB0` | read: the frame count of the Storm shot. 0 starts it |
| VS | `gStormShotHitFrame` | `0x800EDAF4` | `0x800F9A84` | read: the count of frames after the Storm shot arrives |
| VS | `gStormShotLength` | `0x800ED64C` | `0x800EC9E0` | read: the frames of the flight of the Storm shot |
| VS | `gStormShotReturning` | `0x800ED4BC` | `0x800EBCEC` | read: 1 after the reflector sends the Storm shot back |
| VS | `gStormShotReturnFrame` | `0x800EC054` | `0x800EA124` | read: the frame count of the way back |
| VS | `gStormShotReturnHitFrame` | `0x800EDAE8` | `0x800F9A78` | read: the count of frames after the way back ends |
| VS | `gStormShotSteps` | `0x800EC258` | `0x800EA340` | read: the age of each part of the trail, for size class 0 |
| VS | `gStormShotMediumSteps` | `0x800ED350` | `0x800EB9F0` | read: the age of each part of the trail, for the other size classes |
| VS | `gStormShotAnglesX` | `0x800ED4C0` | `0x800EBCF0` | read: effect 1, 4 or 5 makes the X offset of each part of the trail from this angle. `Fx_ResetState` sets steps of 1024 |
| VS | `gStormShotAnglesY` | `0x800EC738` | `0x800EA840` | read: the same for the Y offset. `Fx_ResetState` sets steps of 128, and each frame adds `0x50` |
| VS | `gStormShotPrims` | `0x800ED750` | `0x800ECDF8` | read: `Fx_InitStormShotParts` fills these polygons |
| VS | `gStormArcPicture` | `0x800ECA38` | `0x800EAB80` | read: a counter from 0 to 4. With `gStormArcPhases` it selects the picture of each arc |
| VS | `gStormArcAngles` | `0x800ED598` | `0x800EBDC8` | read: the angle of each arc around the Storm shot |
| VS | `gStormArcPhases` | `0x800ED480` | `0x800EBCB0` | read: `Fx_InitStormShotArcs` gives each arc its first picture here |
| VS | `gStormArcPrims` | `0x800ECF98` | `0x800EB608` | read: `Fx_InitStormShotArcs` fills these polygons |
| VS | `gStormArcShapesMedium` | `0x8009D718` | `0x8009BB38` | read: the points of the arcs, for the size classes that are not 0 |
| VS | `gStormArcShapesSmall` | `0x8009D748` | `0x8009BB68` | read: the points of the arcs, for size class 0 |

The charge before a shot: effect 2:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gChargeGlowPrims` | `0x800ED7A0` | `0x800ED5E8` | read: `Fx_InitChargeGlow` fills this polygon, and effect 2 draws it at the shot point |
| VS | `gChargeLargeVertCount` | `0x800EC05C` | `0x800EA12C` | read: `Fx_InitChargeMeshLarge` reads it from the effect file: the count of the points |
| VS | `gChargeLargeVerts` | `0x800ECA48` | `0x800EABA0` | read: the same function: the points. Effect 2 makes them smaller while the timer runs |
| VS | `gChargeLargeFaceCount` | `0x800EC058` | `0x800EA128` | read: the same function: the count of the faces |
| VS | `gChargeLargeFaces` | `0x800EC998` | `0x800EAAB8` | read: the same function: the faces, in the effect file |
| VS | `gChargeLargePrims` | `0x800ECFF8` | `0x800EB680` | read: the same function: the polygons |
| VS | `gChargeMediumVertCount` | `0x800EC060` | `0x800EA134` | read: `Fx_InitChargeMeshMedium` reads it from the effect file: the count of the points |
| VS | `gChargeMediumVerts` | `0x800ECE30` | `0x800EAFC8` | read: the same function: the points |
| VS | `gChargeMediumFaceCount` | `0x800EC05A` | `0x800EA12A` | read: the same function: the count of the faces |
| VS | `gChargeMediumFaces` | `0x800ECA3C` | `0x800EAB84` | read: the same function: the faces, in the effect file |
| VS | `gChargeMediumPrims` | `0x800ED638` | `0x800EC210` | read: the same function: the polygons |
| VS | `gChargeRingPrims` | `0x800ECA18` | `0x800EAB58` | read: `Fx_InitChargeRings` fills these polygons |
| VS | `gChargeRingAngles` | `0x800C4BBC` | `0x800C2CE4` | read: the first angle of each polygon that goes around the shot point |
| VS | `gChargeRingTurns` | `0x800EC200` | `0x800EA2E8` | read: the angle that effect 2 adds to `gChargeRingAngles`. It grows by `0x1000` each time a part is too near |
| VS | `gChargeRingSteps` | `0x800ECB50` | `0x800EACA8` | read: the age of each of these polygons |
| VS | `gChargeRingRadii1` | `0x800C4B7C` | `0x800C2CA4` | read: the first of the two distances from the shot point at the start. Effect 2 makes it smaller, to 0 |
| VS | `gChargeRingRadii2` | `0x800C4B9C` | `0x800C2CC4` | read: the second of these distances |
| VS | `gChargeRingMinRadius` | `0x800EC320` | `0x800EA408` | read: `(38 - gFxChargeTimer) * 10`, and not below 0. Effect 2 does not draw a part that is nearer |
| VS | `gChargeRayPrims` | `0x800ECA28` | `0x800EAB70` | read: `Fx_InitChargeRays` fills these polygons |
| VS | `gChargeRayAngles` | `0x800C4B3C` | `0x800C2C64` | read: the first angle of each ray |
| VS | `gChargeRaySpeeds` | `0x800C4B1C` | `0x800C2C44` | read: the change of the angle of each ray in one frame |
| VS | `gChargeRayWidths` | `0x800C4B5C` | `0x800C2C84` | read: the width of each ray |

The small parts of the wait command: effect 3:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gWaitFrame` | `0x800ECA10` | `0x800EAB50` | read: the frame count of effect 3. 0 starts it |
| VS | `gWaitGroupCount` | `0x800EDAE0` | `0x800EE5B0` | read: the count of the groups of parts that effect 3 has started |
| VS | `gWaitGroupMax` | `0x800EDAEC` | `0x800F9A7C` | read: 50 divided by the count of points of the model, and not above 10. It is also the life of one part |
| VS | `gWaitPartAges` | `0x800EC118` | `0x800EA200` | read: the age of each part. -1 is a free entry |
| VS | `gWaitPartX` | `0x800ECBD8` | `0x800EAD70` | read: the X place of each part |
| VS | `gWaitPartY` | `0x800ECCA0` | `0x800EAE38` | read: the Y place of each part |
| VS | `gWaitPartZ` | `0x800ECD68` | `0x800EAF00` | read: the Z place of each part |
| VS | `gWaitPartSpeedX` | `0x800EC378` | `0x800EA470` | read: the X speed of each part. Effect 3 adds it to `gWaitPartX` |
| VS | `gWaitPartSpeedY` | `0x800EC540` | `0x800EA638` | read: the Y speed of each part |
| VS | `gWaitPartSpeedZ` | `0x800EC608` | `0x800EA700` | read: the Z speed of each part |
| VS | `gWaitPartStartScales` | `0x800C6930` | `0x800C4A58` | read: multiplies the direction of a point of the model to make the speed of a new part |
| VS | `gWaitPartSpeedScales` | `0x800C6944` | `0x800C4A6C` | read: multiplies the speed of a part, by its age |
| VS | `gWaitPartSizes` | `0x800C6958` | `0x800C4A80` | read: the size of a part, by its age |
| VS | `gWaitPartLights` | `0x800C691C` | `0x800C4A44` | read: the color of a part, by its age |
| VS | `gWaitPartPrims` | `0x800EC7F8` | `0x800EA918` | read: `Fx_InitWaitParts` fills these polygons |

The bursts: effects 6, 7 and 8:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gHitBurstFrame` | `0x800EC1F8` | `0x800EA2E0` | read: the frame count of effect 6. 0 starts it |
| VS | `gHitBurstPartCount` | `0x800ED718` | `0x800ECB18` | read: effect 6 sets it to 6 and draws that count of parts |
| VS | `gHitBurstPictureCount` | `0x800ECBD4` | `0x800EAD54` | read: the same function: the count of the pictures |
| VS | `gHitBurstPictures` | `0x800C4CA0` | `0x800C2DC8` | read: the picture of each part, by frame. `0xFF` does not draw the part |
| VS | `gHitBurstLights` | `0x800C4D38` | `0x800C2E60` | read: the brightness of each part, by frame |
| VS | `gHitBurstOffsets` | `0x800C4C88` | `0x800C2DB0` | read: the X and Y offset of each part from the hit point |
| VS | `gHitBurstSizes` | `0x800C4DD0` | `0x800C2EF8` | read: the size of each part, before the perspective division |
| VS | `gHitBurstPrims` | `0x800EC808` | `0x800EA928` | read: `Fx_InitHitBurst` fills these polygons |
| VS | `gReflectBurstFrame` | `0x800ED774` | `0x800ECE1C` | read: the frame count of effect 7 |
| VS | `gReflectBurstVertCount` | `0x800ECF90` | `0x800EB600` | read: `Fx_InitReflectBurst` reads it from the effect file: the count of the points |
| VS | `gReflectBurstVerts` | `0x800EBD08` | `0x800E9DC8` | read: the same function: the points |
| VS | `gReflectBurstFaceCount` | `0x800ED664` | `0x800ECA50` | read: the same function: the count of the faces |
| VS | `gReflectBurstFaces` | `0x800EB8F0` | `0x800E99AC` | read: the same function: the faces, in the effect file |
| VS | `gReflectBurstPrims` | `0x800EC0E8` | `0x800EA1C8` | read: the same function: the polygons |
| VS | `gReflectStormVertCount` | `0x800ED770` | `0x800ECE18` | read: `Fx_InitReflectBurstStorm` reads it from the effect file: the count of the points |
| VS | `gReflectStormVerts` | `0x800EC440` | `0x800EA538` | read: the same function: the points |
| VS | `gReflectStormFaceCount` | `0x800EDAF8` | `0x800F9AB0` | read: the same function: the count of the faces |
| VS | `gReflectStormFaces` | `0x800EC1E4` | `0x800EA2CC` | read: the same function: the faces, in the effect file |
| VS | `gReflectStormPrims` | `0x800ECA00` | `0x800EAB40` | read: the same function: the polygons |

The weapon attack: effects 9 and 10:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gStrikeImpactFrame` | `0x800EDAD4` | `0x800ED920` | read: the frame count of effect 9. 0 starts it |
| VS | `gStrikeImpactSpeeds` | `0x800ED030` | `0x800EB6D0` | read: the speed of each part of the impact |
| VS | `gStrikeImpactPositions` | `0x800ED7B0` | `0x800ED600` | read: the place of each part. Effect 9 adds the speed to it |
| VS | `gStrikeImpactStartX` | `0x800C4DDC` | `0x800C2F04` | read: the start speed on X of each part, for a normal hit |
| VS | `gStrikeImpactStartY` | `0x800C4E40` | `0x800C2F68` | read: the same on Y |
| VS | `gStrikeImpactStartZ` | `0x800C4EA4` | `0x800C2FCC` | read: the same on Z |
| VS | `gCriticalImpactStartX` | `0x800C4F08` | `0x800C3030` | read: the start speed on X of each part, for a critical hit |
| VS | `gCriticalImpactStartY` | `0x800C4F6C` | `0x800C3094` | read: the same on Y |
| VS | `gCriticalImpactStartZ` | `0x800C4FD0` | `0x800C30F8` | read: the same on Z |
| VS | `gCriticalImpactSizes` | `0x800C5034` | `0x800C315C` | read: the size of each part, for a critical hit |
| VS | `gStrikeFrame` | `0x800ECB48` | `0x800EACA0` | read: the frame count of effect 10. 0 starts it |
| VS | `gStrikeLength` | `0x800ECBD0` | `0x800EAD50` | read: effect 10 sets it to 12: the frames of the movement |
| VS | `gStrikeTrailCount` | `0x800ECBD6` | `0x800EAD68` | read: the count of the polygons of the trail: 4, and 5 for a critical hit |
| VS | `gStrikeAimOffsetX` | `0x800EC6EC` | `0x800EA7E8` | read: the X offset that effect 10 adds to the place that it aims at |
| VS | `gStrikeTargetX` | `0x800EC6E0` | `0x800EA7DC` | read: the X of the place that the strike goes to |
| VS | `gStrikeTargetY` | `0x800EC6E4` | `0x800EA7E0` | read: the Y of that place |
| VS | `gStrikeTargetZ` | `0x800EC6E8` | `0x800EA7E4` | read: the Z of that place |
| VS | `gStrikePos` | `0x800EC6D0` | `0x800EA7C8` | read: the place of the strike in this frame |
| VS | `gStrikeStartPos` | `0x800ED680` | `0x800ECA78` | read: the place where the strike starts |
| VS | `gStrikeDepth` | `0x800EC1E0` | `0x800EA2C8` | read: the target Z minus the start Z |
| VS | `gStrikeTrailSmallPrims` | `0x800ED588` | `0x800EBDB8` | read: `Fx_InitStrikeTrailSmall` fills these polygons for size class 0 |
| VS | `gStrikeTrailLargePrims` | `0x800ED690` | `0x800ECA88` | read: `Fx_InitStrikeTrailLarge` fills these polygons for the other size classes |
| VS | `gCriticalTrailSmallCluts` | `0x800C696C` | `0x800C4A94` | read: the CLUT of the small trail of a critical hit, by the low 2 bits of `gStrikeFrame` |
| VS | `gCriticalTrailLargeCluts` | `0x800C6974` | `0x800C4A9C` | read: the same for the large trail |
| VS | `gStrikeSparkFrames` | `0x800C5098` | `0x800C31C0` | read: one row for each frame: the count of the sparks, then Y, Z and the brightness of each spark |
| VS | `gStrikeSparkPrims` | `0x800ECB90` | `0x800EAD10` | read: `Fx_InitStrikeSparks` fills these polygons |

The defeat: effect 14:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gDefeatFrame` | `0x800C9230` | `0x800C72E8` | read: the frame count of effect 14 |
| VS | `gDefeatDomeVerts` | `0x800C9660` | `0x800C7718` | read: `Fx_InitDefeatDome` makes the points of the dome |
| VS | `gDefeatRingVerts` | `0x800C9770` | `0x800C7828` | read: the same function: the points of the ring |
| VS | `gDefeatDomeQuads` | `0x800C9650` | `0x800C7708` | read: the same function: the polygons of 4 points. The ring uses entries 24 to 31 |
| VS | `gDefeatDomeTris` | `0x800C9640` | `0x800C76F8` | read: the same function: the polygons of 3 points |

The hit after the burst: effects 15, 16 and 17:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gFireHitFrame` | `0x800C9234` | `0x800C72EC` | read: the frame count of effect 15 |
| VS | `gFireHitTarget` | `0x800C9238` | `0x800C72F0` | read: the fighter that effect 15 draws on |
| VS | `gFireHitScale` | `0x800C923C` | `0x800C72F4` | read: the scale of effect 15 |
| VS | `gFireHitParts` | `0x800C697C` | `0x800C4AA4` | read: one record for each part of effect 15 |
| VS | `gAquaHitFrame` | `0x800C9240` | `0x800C72F8` | read: the frame count of effect 16 |
| VS | `gAquaHitTarget` | `0x800C9244` | `0x800C72FC` | read: the fighter that effect 16 draws on |
| VS | `gAquaHitScale` | `0x800C9248` | `0x800C7300` | read: the scale of effect 16 |
| VS | `gAquaHitParts` | `0x800C6AE4` | `0x800C4C0C` | read: one record for each part of effect 16 |
| VS | `gAquaHitVert` | `0x800C9250` | `0x800C7308` | read: effect 16 makes one point here for each part, and gives it to the GTE |
| VS | `gStormHitFrame` | `0x800C9258` | `0x800C7310` | read: the frame count of effect 17 |
| VS | `gStormHitTarget` | `0x800C925C` | `0x800C7314` | read: the fighter that effect 17 draws on |
| VS | `gStormHitScale` | `0x800C9260` | `0x800C7318` | read: the scale of effect 17 |
| VS | `gStormHitSlots` | `0x800C9270` | `0x800C7328` | read: the index in `gStormHitParts` of each part on the screen. -1 is free |
| VS | `gStormHitParts` | `0x800C6BFC` | `0x800C4D24` | read: one record for each part of effect 17 |
| VS | `gStormHitLastFrame` | `0x800C6D1C` | none | read: the frame of the last call. New parts start only when the frame is different, so a pause starts none |
| VS | `gStormHitCenter` | `0x800C6D20` | `0x800C4E44` | read: the point that effect 17 gives to the GTE for the center of its parts |
| VS | `gHitPrims` | `0x800C97F0` | `0x800C78A8` | read: `Fx_BuildPrims` fills these polygons, and effects 15, 16 and 17 draw them |
| VS | `gFireUvFrames` | `0x800C47F8` | `0x800C2920` | read: the texture places of the 8 pictures of a Fire part |
| VS | `gAquaUvFrames` | `0x800C47B8` | `0x800C28E0` | read: the texture places of the 8 pictures of an Aqua part |
| VS | `gStormUvFrames` | `0x800C4790` | `0x800C28B8` | read: the texture places of the 5 pictures of a Storm part |

The charge of form 10: effects 11, 12 and 13:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gChargeFireRingAges` | `0x800C9290` | `0x800C7348` | read: the age of each ring of `Fx_DrawChargeFire10`. -1 is free |
| VS | `gChargeFireRingStarts` | `0x800C92B0` | `0x800C7368` | read: the value of `gFxChargeTimer` when each ring starts |
| VS | `gChargeFireLastFrame` | `0x800C6DEC` | none | read: the frame of the last call. A new ring starts only when the frame is different |
| VS | `gChargeFireRingFrames` | `0x800C6DF0` | `0x800C4F10` | read: the frames at which a ring starts |
| VS | `gChargeFireRingPrims` | `0x800C9340` | `0x800C73F8` | read: `Fx_InitChargeFire10` sets these addresses, and the draw function fills the ring polygons |
| VS | `gChargeFireBeamPrims` | `0x800C9350` | `0x800C7408` | read: the same for the thin upright polygons |
| VS | `gChargeFireBeamParts` | `0x800C6D38` | `0x800C4E5C` | read: one record for each thin upright polygon |
| VS | `gFireRingUv` | `0x800C4A24` | `0x800C2B4C` | read: the texture place of the rings of `Fx_InitChargeFire10` and of `Fx_InitShotFireLarge` |
| VS | `gChargeFireBeamUv` | `0x800C4A30` | `0x800C2B58` | read: the texture place of the thin upright polygons |
| VS | `gChargeAquaRingAges` | `0x800C92C8` | `0x800C7380` | read: the age of each ring of `Fx_DrawChargeAqua10`. 0 is free |
| VS | `gChargeAquaWallVerts` | `0x800C9490` | `0x800C7548` | read: `Fx_InitChargeAqua10` makes the points of the ring of 8 parts |
| VS | `gChargeAquaWallPrims` | `0x800C9630` | `0x800C76E8` | read: the polygons of that ring |
| VS | `gChargeAquaRingVerts` | `0x800C9510` | `0x800C75C8` | read: the same function makes the points of the rings of 16 parts |
| VS | `gChargeAquaRingPrims` | `0x800C9620` | `0x800C76D8` | read: the polygons of these rings |
| VS | `gChargeAquaUprightPrims` | `0x800C9610` | `0x800C76C8` | read: the upright polygons of `Fx_DrawChargeAqua10` |
| VS | `gChargeAquaUprightParts` | `0x800C6E00` | `0x800C4F20` | read: one record for each of these: the start, the length, the place and the angle |
| VS | `gChargeAquaLastFrame` | `0x800C6E50` | none | read: the frame of the last call, as `gChargeFireLastFrame` |
| VS | `gChargeAquaRingFrames` | `0x800C6E54` | `0x800C4F70` | read: the frames at which a ring starts |
| VS | `gAquaRingUv` | `0x800C4A00` | `0x800C2B28` | read: the texture place of the rings of `Fx_InitChargeAqua10` (8 parts) and of `Fx_InitShotAquaLarge` |
| VS | `gChargeAquaRingUv` | `0x800C49F4` | `0x800C2B1C` | read: the texture place of the rings of 16 parts |
| VS | `gChargeStormArcSlots` | `0x800C92E0` | `0x800C7398` | read: the index in `gChargeStormArcs` of each arc on the screen. -1 is free |
| VS | `gChargeStormUprightSlots` | `0x800C9300` | `0x800C73B8` | read: the index in `gChargeStormUprightParts` of each part on the screen. -1 is free |
| VS | `gChargeStormArcs` | `0x800C705C` | `0x800C5178` | read: one record for each arc of `Fx_DrawChargeStorm10` |
| VS | `gChargeStormUprightParts` | `0x800C6E5C` | `0x800C4F78` | read: one record for each upright part of that function |
| VS | `gChargeStormLastFrame` | `0x800C70EC` | none | read: the frame of the last call, as `gChargeFireLastFrame` |
| VS | `gChargeStormRingFrames` | `0x800C70F0` | `0x800C5208` | read: the frames at which a ring starts |
| VS | `gChargeStormRingVerts` | `0x800C9410` | `0x800C74C8` | read: `Fx_InitChargeStorm10` makes the points of the rings |
| VS | `gChargeStormRingPrims` | `0x800C93E0` | `0x800C7498` | read: the polygons of the rings |
| VS | `gChargeStormUprightPrims` | `0x800C93F0` | `0x800C74A8` | read: the polygons of the upright parts |
| VS | `gChargeStormArcVerts` | `0x800C9360` | `0x800C7418` | read: the same function makes the points of the strip that turns around the fighter |
| VS | `gChargeStormArcPrims` | `0x800C9400` | `0x800C74B8` | read: the polygons of the strip |
| VS | `gStormRingUv` | `0x800C4A0C` | `0x800C2B34` | read: the texture place of the rings of `Fx_InitChargeStorm10` |

The shots of forms 5 to 10: Fx_DrawShotLarge. n is its argument: 0 to 2 for form 10, 3 to 5 for forms 5 to 8, 6 to 8 for form 9, each in the order Fire, Aqua, Storm:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gShotLargeReach` | `0x800C7110` | `0x800C5228` | read: by n: the distance that the function takes from the length of the shot |
| VS | `gShotLargeHeadLights` | `0x800C4A6C` | `0x800C2B94` | read: by n: the brightness of the head of the shot |
| VS | `gShotLargeBeamLights` | `0x800C4A78` | `0x800C2BA0` | read: by n: the brightness of the beam and of the small rings |
| VS | `gShotLargeScales` | `0x800C711C` | `0x800C5234` | read: by n: the scale of the mesh of the head |
| VS | `gShotLargeRingColors` | `0x800C4A84` | `0x800C2BAC` | read: by n: red, green and blue of the rings that stay on the path |
| VS | `gShotLargeDistances` | `0x800C483C` | `0x800C2964` | read: by range: the distance between the two fighters that the function uses |
| VS | `gZeroTransMatrix` | `0x800C4750` | `0x800C2878` | read: the function gives it to `SetTransMatrix`. Its translation is 0 (measured on the US image) |
| VS | `gShotLargeMeshes` | `0x800C7564` | `0x800C567C` | read: by n, 0 to 5: the addresses of the parts of the mesh of the head |
| VS | `gShotLargeInsets` | `0x800C7624` | `0x800C573C` | read: by n - 3: the length that the function takes from the end of the small ring tube |
| VS | `gShotLargeOrigin` | `0x800C7108` | `0x800C5220` | read: the function gives this point to the GTE for the center of the head. It is 0 (measured on the US image) |
| VS | `gShotStormPartCounts` | `0x800C7134` | `0x800C524C` | read: by n: the count of the storm parts. 0 draws none |
| VS | `gShotStorm10Parts` | `0x800C7148` | `0x800C5260` | read: the storm parts for n = 2 |
| VS | `gShotStormLargeParts` | `0x800C72C4` | `0x800C53DC` | read: the storm parts for n = 5 |
| VS | `gShotStorm9Parts` | `0x800C73A4` | `0x800C54BC` | read: the storm parts for n = 8 |
| VS | `gShotFire9Puffs` | `0x800C762C` | `0x800C5744` | read: the parts along the path for n = 6. "Puff" is our word for one of these parts |
| VS | `gShotAqua9Puffs` | `0x800C776C` | `0x800C5884` | read: the same for n = 7 |
| VS | `gShotStorm9Puffs` | `0x800C78AC` | `0x800C59C4` | read: the same for n = 8 |
| VS | `gShot9PuffTables` | `0x800C78D4` | `0x800C59EC` | read: by n - 6: the address of one of the three tables above |
| VS | `gShot9PuffCounts` | `0x800C78E0` | `0x800C59F8` | read: by n - 6: the count of the parts in the table |
| VS | `gShot9PuffFades` | `0x800C78E4` | `0x800C59FC` | read: by the value of the shot: multiplies the frame at which a part starts to fade |
| VS | `gShot9PuffLives` | `0x800C78E8` | `0x800C5A00` | read: by the value of the shot: multiplies the life of a part |
| VS | `gShot9CurPuffs` | `0x800C9320` | `0x800C73D8` | read: the table of this call, from `gShot9PuffTables` |
| VS | `gShot9PuffPrims` | `0x800CB810` | `0x800C98C8` | read: the polygons of these parts. `Fx_BuildPrims` and `Fx_InitShotStorm9` fill them |
| VS | `gShotLargeRingTimes` | `0x800C7100` | `0x800C5218` | read: the start frame and the life of each ring that stays on the path |
| VS | `gShotLargeEndFrames` | `0x800C70F4` | `0x800C520C` | read: by the value of the shot: the frame at which the effect ends |
| VS | `gShotHeadVertCount` | `0x800C9920` | `0x800C79D8` | read: row 0 to 2 of `gShotLargeMeshes` points to it: the count of the points of the head for form 10 |
| VS | `gShotHeadVerts` | `0x800C9930` | `0x800C79E8` | read: the same: the points |
| VS | `gShotHeadTriCount` | `0x800C9B00` | `0x800C7BB8` | read: the same: the count of the faces of 3 points |
| VS | `gShotHeadTris` | `0x800C9B10` | `0x800C7BC8` | read: the same: the faces of 3 points |
| VS | `gShotHeadTriPrims` | `0x800C9B70` | `0x800C7C28` | read: the same: the polygons of these faces |
| VS | `gShotHeadQuadCount` | `0x800C9B80` | `0x800C7C38` | read: the same: the count of the faces of 4 points |
| VS | `gShotHeadQuads` | `0x800C9B90` | `0x800C7C48` | read: the same: the faces of 4 points |
| VS | `gShotHeadQuadPrims` | `0x800C9D10` | `0x800C7DC8` | read: the same: the polygons of these faces |
| VS | `gShotFireLargeVertCount` | `0x800CA710` | `0x800C87C8` | read: row 3 of `gShotLargeMeshes` points to it, and `Fx_InitShotFireLarge` fills it: the count of the points |
| VS | `gShotFireLargeVerts` | `0x800CA720` | `0x800C87D8` | read: the same: the points |
| VS | `gShotFireLargeTriCount` | `0x800CA8F0` | `0x800C89A8` | read: the same: the count of the faces of 3 points |
| VS | `gShotFireLargeTris` | `0x800CA900` | `0x800C89B8` | read: the same: the faces of 3 points |
| VS | `gShotFireLargeTriPrims` | `0x800CA960` | `0x800C8A18` | read: the same: the polygons of these faces |
| VS | `gShotFireLargeQuadCount` | `0x800CA970` | `0x800C8A28` | read: the same: the count of the faces of 4 points |
| VS | `gShotFireLargeQuads` | `0x800CA980` | `0x800C8A38` | read: the same: the faces of 4 points |
| VS | `gShotFireLargeQuadPrims` | `0x800CAB00` | `0x800C8BB8` | read: the same: the polygons of these faces |
| VS | `gShotAquaLargeVertCount` | `0x800CAD10` | `0x800C8DC8` | read: row 4 of `gShotLargeMeshes` points to it, and `Fx_InitShotAquaLarge` fills it: the count of the points |
| VS | `gShotAquaLargeVerts` | `0x800CAD20` | `0x800C8DD8` | read: the same: the points |
| VS | `gShotAquaLargeTriCount` | `0x800CAE30` | `0x800C8EE8` | read: the same: the count of the faces of 3 points |
| VS | `gShotAquaLargeTris` | `0x800CAE40` | `0x800C8EF8` | read: the same: the faces of 3 points |
| VS | `gShotAquaLargeTriPrims` | `0x800CAFC0` | `0x800C9078` | read: the same: the polygons of these faces |
| VS | `gShotAquaLargeQuadCount` | `0x800C4838` | `0x800C2960` | read: the same: the count of the faces of 4 points. This mesh has none, and the value is 0 |
| VS | `gShotStormLargeVertCount` | `0x800CAFD0` | `0x800C9088` | read: row 5 of `gShotLargeMeshes` points to it, and `Fx_InitShotStormLarge` fills it: the count of the points |
| VS | `gShotStormLargeVerts` | `0x800CAFE0` | `0x800C9098` | read: the same: the points |
| VS | `gShotStormLargeTriCount` | `0x800CB1B0` | `0x800C9268` | read: the same: the count of the faces of 3 points |
| VS | `gShotStormLargeTris` | `0x800CB1C0` | `0x800C9278` | read: the same: the faces of 3 points |
| VS | `gShotStormLargeTriPrims` | `0x800CB220` | `0x800C92D8` | read: the same: the polygons of these faces |
| VS | `gShotStormLargeQuadCount` | `0x800CB230` | `0x800C92E8` | read: the same: the count of the faces of 4 points |
| VS | `gShotStormLargeQuads` | `0x800CB240` | `0x800C92F8` | read: the same: the faces of 4 points |
| VS | `gShotStormLargeQuadPrims` | `0x800CB3C0` | `0x800C9478` | read: the same: the polygons of these faces |
| VS | `gShotStormBallVertCount` | `0x800CB3D0` | `0x800C9488` | read: `Fx_InitShotStormLarge` calculates a second mesh, with one point and rings of 16 points around it: the count of the points |
| VS | `gShotStormBallVerts` | `0x800CB3E0` | `0x800C9498` | read: the same mesh: the points |
| VS | `gShotStormBallTriCount` | `0x800CB5E8` | `0x800C96A0` | read: the same mesh: the count of the faces of 3 points |
| VS | `gShotStormBallTris` | `0x800CB5F0` | `0x800C96A8` | read: the same mesh: the faces of 3 points |
| VS | `gShotStormBallTriPrims` | `0x800CB650` | `0x800C9708` | read: the same mesh: the polygons of these faces |
| VS | `gShotStormBallQuadCount` | `0x800CB660` | `0x800C9718` | read: the same mesh: the count of the faces of 4 points |
| VS | `gShotStormBallQuads` | `0x800CB670` | `0x800C9728` | read: the same mesh: the faces of 4 points |
| VS | `gShotStormBallQuadPrims` | `0x800CB7F0` | `0x800C98A8` | read: the same mesh: the polygons of these faces |
| VS | `gShotStormBallDepths` | `0x800C6D28` | `0x800C4E4C` | read: the Z of each ring of points of that mesh |
| VS | `gShotStormBallRadii` | `0x800C6D30` | `0x800C4E54` | read: the radius of each ring of points of that mesh |
| VS | `gShotFireLargeRingVerts1` | `0x800CA390` | `0x800C8448` | read: the points of the first ring of the shot for n = 3, with 16 parts |
| VS | `gShotFireLargeRingVerts2` | `0x800CA490` | `0x800C8548` | read: the points of the second ring, with 8 parts |
| VS | `gShotFireLargeRingVerts3` | `0x800CA590` | `0x800C8648` | read: the points of the third ring, with 8 parts |
| VS | `gShotAquaLargeRingVerts1` | `0x800CAB10` | `0x800C8BC8` | read: the points of the first ring of the shot for n = 4, with 8 parts |
| VS | `gShotAquaLargeRingVerts2` | `0x800CAC10` | `0x800C8CC8` | read: the points of the second ring, with 8 parts |
| VS | `gShotLargeRingPrims1` | `0x800CA350` | `0x800C8408` | read: the polygons of the first ring for n = 3 and n = 4 |
| VS | `gShotLargeRingPrims2` | `0x800CA360` | `0x800C8418` | read: the polygons of the second ring for n = 3 and n = 4 |
| VS | `gShotLargeRingPrims3` | `0x800CA370` | `0x800C8428` | read: the polygons of the third ring for n = 3 |
| VS | `gShotFireSmallRingUv` | `0x800C4A3C` | `0x800C2B64` | read: the texture place of `gShotSmallRingPrims` for the Fire shot of forms 5 to 8 |
| VS | `gShotAquaSmallRingUv` | `0x800C4A48` | `0x800C2B70` | read: the same for the Aqua shot |
| VS | `gShotStormSmallRingUv` | `0x800C4A54` | `0x800C2B7C` | read: the same for the Storm shot |

Other effects:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gAuraMotes` | `0x800C4844` | `0x800C296C` | read: `Fx_DrawAuraMotes`: the 16 small lights around each fighter of form 10 |
| VS | `gAuraPrims` | `0x800CB820` | `0x800C98D8` | read: the polygon that this function fills for each fighter and sorts again for each light |
| VS | `gAuraUvIndices` | `0x800C78EC` | `0x800C5A04` | read: by element: the entry of `gShotGlowUvs` for these lights |
| VS | `gCriticalArcsFrame` | `0x800C9328` | `0x800C73E0` | read: the frame count of effect 27, from 0 to 24 |
| VS | `gVirtualRingUv` | `0x800C49E8` | `0x800C2B10` | read: `Fx_DrawVirtualRing` copies this texture place to a polygon |
| VS | `gVirtualRingFrame` | `0x800C9330` | `0x800C73E8` | read: the frame count that turns this ring. It does not change during a pause |
| VS | `gVirtualRingPhases` | `0x800C78FC` | `0x800C5A14` | read: the phase of each of the 8 parts of this ring. It gives the width and the color |

The files and the models of a battle:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gScreenBufferTops` | `0x8009D778` | `0x8009BB98` | read: by screen buffer: the Y of its first line. `Battle_ClipFloorToHorizon` reads it |
| VS | `gModelFileNames` | `0x8009D780` | `0x8009BBA0` | read: the file names that `gBattleDragonFiles` and `gArenaFiles` point into |
| VS | `gBattleTexFile` | `0x8009E2B0` | `0x8009C6D0` | read: the file name of `CD\EC.DAT`, which `Battle_LoadAssets` loads |
| VS | `gEffectTexFile` | `0x8009E2BC` | `0x8009C6E0` | read: the file name of `CD\EF\EF.DAT`, loaded after it |
| VS | `gWeaponFile` | `0x8009E2CC` | `0x8009C6F0` | read: the file name of `CD\WP.DAT` |
| VS | `gReflectorFile` | `0x8009E2D8` | `0x8009C6FC` | read: the file name of `CD\RF.DAT` |
| VS | `gEffectModelFile` | `0x8009E2E4` | `0x8009C708` | read: the file name of `CD\EF\EFFE.TMD`, the model that `Fighter_InitModels` links to `gFighterModels` |
| VS | `gFighterSoundBanks` | `0x800C7988` | `0x800C5A9C` | read: by species and form: the sound bank that `Battle_LoadAssets` loads for a fighter |
| VS | `gWeaponModelData` | `0x800C7970` | `0x800C5A84` | read: the addresses of the two weapon models of each fighter. `Fighter_InitModels` links them to model parts 0 and 1 |
| VS | `gReflectorModelData` | `0x800C7980` | `0x800C5A94` | read: the address of the reflector model of each fighter, for model part 2 |
| VS | `gFighterModelData` | `0x800C9100` | `0x800C71B4` | read: the address of the dragon model of each fighter |
| VS | `gModelPartCount` | `0x800EDBF4` | `0x800EB12C` | read: the count of the objects in the model file, which `Fighter_InitModels` reads |
| VS | `gFighterPartCounts` | `0x800EDB20` | `0x800E9F70` | read: the count of the parts of each dragon that the function shows |
| VS | `gEffectPartCount` | `0x800EDB30` | `0x800EA198` | read: the count of the objects in `CD\EF\EFFE.TMD` |
| VS | `gFighterEffectCoords` | `0x800EF898` | `0x800ED930` | read: the coordinates of the parts of `gFighterModels`. Their parent is the coordinate of the fighter |

The flow of a battle:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gCurPhaseFunc` | `0x800EF0EC` | `0x800ECDF0` | read: `Battle_RunFrame` copies an entry of `gBattlePhaseFuncs` here and calls it |
| VS | `gCurCommandFunc` | `0x800EE0B8` | `0x800EB5F0` | read: the same for `gCommandFuncs` |
| VS | `gCurEndFunc` | `0x800EE0D0` | `0x800EB65C` | read: the same for `gBattleEndFuncs` |
| VS | `gCurEvadeFunc` | `0x800EE0FC` | `0x800EB6A4` | read: the same for `gEvadeFuncs` |
| VS | `gPausedFlashStep` | `0x800FBA30` | none | read: US only: the pause keeps `gFlashStep` here, and writes it back at the end |
| VS | `gBattleOptions` | `0x800EE0E8` | `0x800EB690` | read: `Battle_Init` copies the option values here. They set the bits of `gBattleFlags` and select the time limit |
| VS | `gDemoFrame` | `0x800EDBA0` | `0x800EAB68` | read: `Battle_UpdateDemo` counts it. At `0x708` the demo battle fades out |
| VS | `gRoundLog` | `0x800EDC08` | `0x800EB140` | read: 100 rows. In mode 1 each round writes the clock, the HP, two commands, the range and the attacks left |
| VS | `gRoundLogIndex` | `0x800EE0CC` | `0x800EB658` | read: the row of `gRoundLog` for the next round. It goes from 99 back to 0 |
| VS | `gCommandButtons` | `0x800C7EC0` | `0x800C5FD4` | read: by button layout: the button of each command, then the button that removes a command |
| VS | `gButtonCommands` | `0x800C7F40` | `0x800C5FF4` | read: the command for each of these buttons |
| VS | `gPadControlBits` | `0x800C7F5C` | `0x800C6010` | read: the bit of `gBattleFlags` that says that a pad controls the fighter |
| VS | `gHelpPanelTexIds` | `0x8009E39C` | `0x8009C7BC` | read: by turn and page: the texture of the help panel in the first two turns of mode 0 |
| VS | `gHelpPanelSprites` | `0x8009E33C` | `0x8009C75C` | read: by turn and page: the place, the size and the texture offset of the two sprites of this panel |
| VS | `gCommandLabelSprites` | `0x8009E3BC` | `0x8009C7DC` | read: by command: the sprite that shows the command in mode 0 |
| VS | `gHudDigitSprites` | `0x8009E4F8` | `0x8009C900` | read: by style and digit: the size and the texture place, which `Hud_DrawNumber` reads |
| VS | `gVibrationPatterns` | `0x8009E674` | `0x8009CA7C` | read: by kind: the length and the values of the two motors, which `Battle_UpdateVibration` reads |
| VS | `gFighterStepDistances` | `0x800C8D4C` | `0x800C6E00` | read: the distance of one step of the forward command. The back command reads the entry of the other fighter |
| VS | `gCriticalBits` | `0x800C8D54` | `0x800C6E08` | read: the bit of `gBattleFlags` for a critical hit of each fighter |
| VS | `gCommandAnimFrames` | `0x800C8D5C` | `0x800C6E10` | read: by command: the frame of the round at which the animation starts |
| VS | `gCommandDamageFrames` | `0x800C8D78` | `0x800C6E2C` | read: by command: the frame of the round at which the damage goes to the other fighter |
| VS | `gCommandVibrations` | `0x800C8D94` | `0x800C6E48` | read: by command: the vibration of the pad of the fighter that is hit |
| VS | `gCommandFxFrames` | `0x800C8DB0` | `0x800C6E64` | read: by command: the frame of the round at which the effect sequence starts |
| VS | `gCommandFxSeqs` | `0x800C8DF4` | `0x800C6EA8` | read: by command: the effect sequence |
| VS | `gDamageShownBits` | `0x800C8DCC` | `0x800C6E80` | read: the bit of `gBattleFlags` that is set while `Hud_Draw` counts the damage down |
| VS | `gHitSounds` | `0x800C8DD4` | `0x800C6E88` | read: by fighter: the sound at frame 10 of the animations 7 and 10 |
| VS | `gHitAnims` | `0x800C8DDC` | `0x800C6E90` | read: the two animations of a hit. `Battle_PlayRound` selects one at random |
| VS | `gStrikeAnims` | `0x800C8DE4` | `0x800C6E98` | read: the two animations of command 3. It selects one at random |
| VS | `gWaitSounds` | `0x800C8DEC` | `0x800C6EA0` | read: by fighter: the sound of command 6 |
| VS | `gEvadeStates` | `0x800C8E04` | `0x800C6EB8` | read: by the two evade bits of `gBattleFlags`: the first value of `gEvadeState` |
| VS | `gEvadeSounds` | `0x800C8E14` | `0x800C6EC8` | read: by fighter: the sound at the start of the evade movement |
| VS | `gEvadeStartFrames` | `0x800C8E1C` | `0x800C6ED0` | read: by animation: the frame at which the evade movement starts |
| VS | `gEvadeTurns` | `0x800C8E3C` | `0x800C6EF0` | read: the first two entries are the angle that the arena turns in one frame, by fighter. The other two are the angle of the fighter |
| VS | `gDefeatSounds` | `0x800C8E5C` | `0x800C6F10` | read: by fighter: the sound at the start of animation 8, the defeat |
| VS | `gDefeatFxSounds` | `0x800C8E64` | `0x800C6F18` | read: by fighter: the sound when effect sequence 2 starts |
| VS | `gDefeatFxFrames` | `0x800C8E74` | `0x800C6F28` | read: by species and form: the frame of animation 8 at which this sequence starts |
| VS | `gVictorySounds` | `0x800C8E6C` | `0x800C6F20` | read: by fighter: the sound at frame `0x13` of animation 9, the victory |
| VS | `gDefeatCamModes` | `0x800C8F14` | `0x800C6FC8` | read: by species and form: the camera mode of the defeat |
| VS | `gDefeatCamYaws` | `0x800C8F84` | `0x800C7038` | read: by fighter: the camera angle of the defeat in a draw |
| VS | `gBattleStartCoords` | `0x800C8F88` | `0x800C703C` | read: the place and the angles of each entry of `gModelCoords` at the start of a battle |
| VS | `gBattleMusic` | `0x800C9018` | `0x800C70CC` | read: by league and opponent: the music of mode 1. `Battle_Init` gives it to `Snd_PlayXa` |
| VS | `gVersusMusic` | `0x800C907C` | `0x800C7130` | read: the four pieces of music of modes 2 and 3. `Battle_Init` selects one at random |
| VS | `gBattleLights` | `0x800C90A8` | `0x800C715C` | read: the direction and the color of the three lights |
| VS | `gArenaFogColors` | `0x800C90F0` | `0x800C71A4` | read: by arena: the far color of the fog |
| VS | `gFormSoundClasses` | `0x800C9108` | `0x800C71BC` | read: by form. When two fighters of one species have the same value and ask for the same sound, only one plays |
| VS | `gStrikeSounds` | `0x800C91B0` | `0x800C7264` | read: the sounds of the weapon attack, by weapon group and fighter. Row 3 is the critical hit, and rows 4 to 6 are the hits |
| VS | `gShotSounds` | `0x800C91E8` | `0x800C729C` | read: the sounds of the special attack: the charge, the shot and the hit by element, and the reflector |

The computer player:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gAiSettings` | `0x800EE0C0` | `0x800EB5F8` | read: the first word is the level of the opponent. The other two are the random personality of each fighter |
| VS | `gOpponentAiLevels` | `0x800C908C` | `0x800C7140` | read: by league and opponent: the level |
| VS | `gAiBehindGaps` | `0x800C7F64` | `0x800C6018` | read: by level: the mood is 1 when the HP percentage is lower than that of the other fighter by this value |
| VS | `gAiLowHpLimits` | `0x800C7F6C` | `0x800C6020` | read: by level: the mood is 1 when the HP percentage is below this value |
| VS | `gAiAheadGaps` | `0x800C7F74` | `0x800C6028` | read: by level: the mood is 2 when the HP percentage is higher than that of the other fighter by this value |
| VS | `gAiCommandWeights` | `0x800C7F7C` | `0x800C6030` | read: by personality, attacks left and range: the weight of each command |
| VS | `gAiCounterWeights` | `0x800C82DC` | `0x800C6390` | read: the same weights when the function knows the command of the other fighter |
| VS | `gAiRangeSteps` | `0x800C8CFC` | `0x800C6DB0` | read: by command: the change of the expected range |
| VS | `gAiCounterChances` | `0x800C8D18` | `0x800C6DCC` | read: by level: the chance out of 256 that mood 0 becomes mood 1 |
| VS | `gAiCounterHpLimits` | `0x800C8D20` | `0x800C6DD4` | read: by level: the HP percentage of the other fighter above which this can occur |

The camera and the arena:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| VS | `gCamHideFighterModes` | `0x800C790C` | `0x800C5A24` | read: six pairs of camera modes that do not show fighter 0 or fighter 1 |
| VS | `gCamShotPitches` | `0x800C9120` | `0x800C71D4` | read: by camera mode 1 to 4: the X angle |
| VS | `gCamShotYaws` | `0x800C9134` | `0x800C71E8` | read: by camera mode 1 to 4: the Y angle |
| VS | `gCamShotHeights` | `0x800C9148` | `0x800C71FC` | read: by camera mode 1 to 4: the height above the fighter |
| VS | `gCamEvadeTargets` | `0x800C915C` | `0x800C7210` | read: for camera modes 13 and 14: the coordinate that the camera looks at |
| VS | `gCamEvadeOffsets` | `0x800C9164` | `0x800C7218` | read: for camera modes 13 and 14: the X offsets of the view point and of the reference point |
| VS | `gCamSwingPitches` | `0x800C9178` | `0x800C722C` | read: the four values of the X angle of the slow movement. `Cam_StepOrbit` selects one at random |
| VS | `gCamOrbitSteps` | `0x800C9188` | `0x800C723C` | read: by fighter: the change of the Y angle in one frame when the camera goes around |
| VS | `gAnimRunBits` | `0x800C9190` | `0x800C7244` | read: by fighter: the bit of `gBattleFlags` that lets the animation run |
| VS | `gCamLastArenaYaw` | `0x800EEE4C` | `0x800ECA98` | read: `gModelRots[2].vy` of the last frame. `Cam_Update` uses the difference |
| VS | `gCamOrbitOffset` | `0x800EDB48` | `0x800EA410` | read: `Cam_ApplyOrbit` turns `gCamOrbit.pos` and writes the result here. It adds it to the reference point |
| VS | `gClipRect` | `0x800EF0F0` | `0x800ECE48` | read: the rectangle that `Battle_ClipFloorToHorizon` gives to `SetDrawArea` |
| VS | `gHorizonClipPrims` | `0x800EF0D0` | `0x800ECDA0` | read: the primitive that limits the draw area to the part below the horizon |
| VS | `gScreenClipPrims` | `0x800FB9E8` | `0x800F9A90` | read: the primitive that sets the full draw area again |
| VS | `gArenaVert` | `0x800EE640` | `0x800EC228` | read: one point of the floor, which `Battle_DrawArena` gives to the GTE |
| VS | `gArenaPoints` | `0x800EE660` | `0x800EC248` | read: the screen place of the 22 by 22 points of the floor |
| VS | `gArenaDepthCues` | `0x800EF0F8` | `0x800ECE50` | read: the fog value of each point, for `DpqColor` |
| VS | `gArenaFloorPrims` | `0x800F06B8` | `0x800EE750` | read: the polygons of the floor |
| VS | `gArenaBackPrims` | `0x800EE100` | `0x800EBA58` | read: the polygons of the picture behind the floor |
| VS | `gArenaNearPrims` | `0x800EE290` | `0x800EBE08` | read: the polygons of the second picture, which arenas 1 and 2 have |
| VS | `gArenaFloorCoord` | `0x800F0520` | `0x800EE5B8` | read: the coordinate of the floor. It moves in steps of 2400 with the camera |
| VS | `gArenaFloorRot` | `0x800FBA00` | `0x800F9AA8` | read: its angles |
| VS | `gArenaTopStripUs` | `0x800C9198` | `0x800C724C` | read: the texture U of the two polygons above the second picture of arena 2 |

### JOB/DM.X

The title menu, its options and the choice of the mode:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gTitlePicturesFile` | `0x8009D854` | `0x8009BEF4` | measured: the path of `D0.DAT`. `Title_Load` loads it and unpacks its pictures |
| DM | `gTitlePicturePlaces` | `0x800AFCCC` | `0x800ACB7C` | read: `Title_Load` loads picture 3 to 6 of the file to the place `x`, `y` and its palette to `w`, `h` of the row |
| DM | `gTitleGlowPalettes` | `0x800AFE20` | `0x800ACCD0` | read: `Title_DrawItemFrame` adds the entry of the glow frame (`gTitleGlowFrame`, 0 to 13) to the palette row of the frame |
| DM | `gOptionsItemUvs` | `0x800AFEE4` | `0x800ACD94` | read: `Title_Options` takes the texture place of the two parts of each of its three items from the row |
| DM | `gOptionsPicturePlaces` | `0x800AFEFC` | none | read: the US `Title_Options` loads the three pictures of the options menu to these places. The JP function has one fixed place, and JP does not read the table |
| DM | `gModeWordStory` | `0x800AFCA4` | `0x800ACB54` | read: `NewGame_CheckCard` and `LoadGame_Run` copy it to `gMode`: mode 3 with the start flag |
| DM | `gModeWordVm` | `0x800AFCAC` | `0x800ACB5C` | read: `Title_Menu` copies it to `gMode` for item 2: mode 4, which loads `VM.X` |
| DM | `gModeWordCm` | `0x800AFCB0` | `0x800ACB60` | read: `Title_Menu` copies it to `gMode` for item 3: mode 5, which loads `CM.X` |
| DM | `gModeWordTm` | `0x800AFCB4` | `0x800ACB64` | read: `Title_Menu` copies it to `gMode` for item 4: mode 6, which loads `TM.X` |
| DM | `gStoryStartWords` | `0x800AFCC4` | `0x800ACB74` | read: `Story_SelectStart` copies word 0 (load a game) or 1 (new game) to `gStoryState` |

The dragon viewers:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gDebugSpecies` | `0x800AFF64` | `0x800ACDFC` | read: `Debug_ViewModels` adds the entry of the row that the player selects to the species for `Model_LoadDragon` |
| DM | `gDebugForms` | `0x800AFF14` | `0x800ACDAC` | read: `Debug_ViewModels` gives the row to `Model_LoadDragon`: a number to add to the species, and the form |
| DM | `gDebugSpeciesNames` | `0x800AFF74` | `0x800ACE0C` | read: `Debug_ViewModels` draws 5 glyphs of the row of the selected `gDebugSpecies` entry |
| DM | `gDebugFormNames` | `0x800AFFC4` | `0x800ACE5C` | read: `Debug_ViewModels` draws 3 glyphs of the row of the selected `gDebugForms` entry |
| DM | `gDebugXaTracks` | `0x800AFE30` | `0x800ACCE0` | read: `Debug_ViewModels` plays the CD sound with the number of the entry `gDebugXaIndex` |
| DM | `gDebugXaIndex` | `0x800C2588` | `0x800BEEA8` | read: `Debug_ViewModels` moves it from 0 to 44 with two buttons. `Title_Options` sets it to 0 |
| DM | `gDebugXaIndexFormat` | `0x8009D900` | `0x8009BF98` | read: the format that `Debug_ViewModels` prints `gDebugXaIndex` with |
| DM | `gDebugXaStartFormat` | `0x8009D908` | `0x8009BFA0` | read: the same, for the first position of the CD sound (exe `gXaStart`) |
| DM | `gDebugXaPositionFormat` | `0x8009D910` | `0x8009BFA8` | read: the same, for `gXaPosition` |
| DM | `gDebugXaEndFormat` | `0x8009D918` | `0x8009BFB0` | read: the same, for the last position of the CD sound (exe `gXaEnd`) |
| DM | `gDebugXaDoneFormat` | `0x8009D920` | `0x8009BFB8` | read: the same, for `gXaDone` |
| DM | `gDebugBodyLabels` | `0x800B00D4` | `0x800ACF6C` | read: `Debug_ViewDragons` draws the four rows at the left of the name, the size, the weight and the HP |
| DM | `gDebugBodyUnits` | `0x800B00E4` | `0x800ACF7C` | read: the glyph that `Debug_ViewDragons` draws after each of these four values |
| DM | `gDebugStatLabels` | `0x800B00EC` | `0x800ACF84` | read: `Debug_ViewDragons` draws five rows at the left of the type, the special value, the attacks, the muscle and the speed |
| DM | `gDebugStatUnits` | `0x800B011C` | `0x800ACFB4` | read: the glyph that `Debug_ViewDragons` draws after each of these five values |
| DM | `gTypeNames` | `0x800A954C` | `0x800A76AC` | read: `Debug_ViewDragons` indexes it with the type of the dragon. Measured: the bytes of `gTypeNames` of VM |
| DM | `gRosterNames` | `0x800AB424` | `0x800A9154` | read: `Debug_ViewDragons` draws a dragon name from it. Measured: the bytes of `gRosterNames` of CM |
| DM | `gWeaponNames` | `0x800A9584` | `0x800A76BC` | measured: the bytes of `gWeaponNames` of VM. No C of DM reads it |
| DM | `gReflectorNames` | `0x800A9EE4` | `0x800A7CFC` | measured: the bytes of `gReflectorNames` of VM. No C of DM reads it |

The card check of a new game:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gCardBlocksFormat` | `0x8009D958` | `0x8009BFF0` | read: the format that `NewGame_CheckCard` prints the count of used blocks with |
| DM | `gSaveFilePrefix` | `0x8009D964` | `0x8009BFFC` | read: `NewGame_CheckCard` and `LoadGame_Run` compare the first 12 characters of each file name on the card with it |
| DM | `gCardHasSaveDebugText` | `0x8009D974` | none | read: `NewGame_CheckCard` prints it when the card is full and has a save of this game (US only) |
| DM | `gCardFullDebugText` | `0x8009D97C` | none | read: `NewGame_CheckCard` prints it when the card is full and has no save of this game (US only) |
| DM | `gNewGameCardResult` | `0x800C26F0` | `0x800BF038` | read: `NewGame_CheckCard` writes 0 (no card or no free block), 1 or 2, and selects the text with it. JP has only 0 and 1 |
| DM | `gNewGameCardTexts` | `0x800B0488` | none | read: the US `NewGame_CheckCard` draws the text of the entry `gNewGameCardResult` |
| DM | `gNewGameNoCardText` | `0x800B0128` | none | measured: entry 0 of `gNewGameCardTexts`. The text says that no card is there |
| DM | `gNewGameCardFullText` | `0x800B0248` | none | measured: entry 1 of `gNewGameCardTexts`. The text says that the card has no space |
| DM | `gNewGameHasSaveText` | `0x800B0368` | none | measured: entries 2 and 3 of `gNewGameCardTexts`. The text asks to write over the save |
| DM | `gNewGameCardText_jp` | none | `0x800ACFC0` | read: the JP `NewGame_CheckCard` draws it when `gNewGameCardResult` is 0 |
| DM | `gNewGameHasSaveText_jp` | none | `0x800AD060` | read: the JP `NewGame_CheckCard` draws it when the card is full and has a save of this game |
| DM | `gNewGameYesNoText` | `0x800B0498` | `0x800AD100` | read: `NewGame_CheckCard` draws it below the question. It shows the button for "yes" and the button for "no" |

The load screen:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gLoadGameTexts` | `0x800B09F4` | `0x800AD474` | read: `LoadGame_Run` draws three rows of the text of the entry `gLoadGameMessage[0]` |
| DM | `gLoadGameCheckText` | `0x800B04AC` | `0x800AD110` | measured: entry 0 of `gLoadGameTexts`, for the check of the card |
| DM | `gLoadGameNoCardText` | `0x800B053C` | `0x800AD16C` | measured: entry 1 of `gLoadGameTexts`, for no card |
| DM | `gLoadGameReadErrorText` | `0x800B05CC` | `0x800AD1C8` | measured: entry 2 of `gLoadGameTexts`, for a card that the game cannot read |
| DM | `gLoadGameNoSaveText` | `0x800B065C` | `0x800AD224` | measured: entry 3 of `gLoadGameTexts`, for no save of this game |
| DM | `gLoadGameFailedText` | `0x800B06EC` | `0x800AD280` | measured: entry 4 of `gLoadGameTexts`, for a load with an error |
| DM | `gLoadGameSelectText` | `0x800B077C` | `0x800AD2DC` | measured: entry 5 of `gLoadGameTexts`, for the list of saves |
| DM | `gLoadGameConfirmText` | `0x800B080C` | `0x800AD338` | measured: entry 6 of `gLoadGameTexts`, for the question before the load |
| DM | `gLoadGameLoadingText` | `0x800B089C` | `0x800AD394` | measured: entry 7 of `gLoadGameTexts`, for the time of the load |
| DM | `gLoadGameKeepCardText` | `0x800B092C` | `0x800AD3F0` | read: `LoadGame_Run` draws its two rows below the message when `gLoadGameMessage[1]` is 0. The text says not to remove the card |
| DM | `gLoadGameSaveHelpText` | `0x800B098C` | `0x800AD42C` | read: `LoadGame_Run` draws its two rows at the bottom in steps 12 to 16 and from step 100. The text says not to remove the card, because the game saves data |
| DM | `gCardSlotLabel` | `0x800B0AEC` | `0x800AD49C` | read: `LoadGame_Run` draws it before the digit 1, the number of the card slot |
| DM | `gDigitUv` | `0x800B0AF4` | `0x800AD4A4` | read: `Text_DrawNumber`, `LoadGame_Run` and `LoadGame_DrawSaveInfo` take the texture place of a digit from it. Measured: the bytes of `gDigitUv` of VM |
| DM | `gMonthNames` | `0x800B0A14` | `0x800AD494` | read: `LoadGame_DrawSaveInfo` indexes it with the month of the save. The JP table has one glyph for each unit of the date |
| DM | `gLoadGameDrawStep` | `0x800C2568` | none | read: the US `LoadGame_Run` copies its step to it when no pad pause is on, and the drawing code reads the copy |
| DM | `gLoadGamePollCount` | `0x800C2570` | `0x800BED74` | read: `LoadGame_Run` counts the new polls of a card with no save of this game, up to 4 |
| DM | `gLoadGameReadRetried` | `0x800C256C` | `0x800BED70` | read: `LoadGame_Run` sets it to 1 at the first read error of the save list. At the second error it stops |
| DM | `gLoadGamePollFormat` | `0x8009D9B0` | `0x8009C038` | read: the format that `LoadGame_Run` prints `gLoadGamePollCount` with |
| DM | `gBlankSaveTitle` | `0x8009D9BC` | none | read: `LoadGame_Run` and `NewGame_RunScenes` copy it over `gSaveTitleName` before the name. JP uses `gBlankNameString` there |
| DM | `gLoadFirstFileFormat` | `0x8009D9D4` | `0x8009C058` | read: the format that `LoadGame_Run` prints the file name with after it reads the first copy of the save |
| DM | `gLoadFirstNameFormat` | `0x8009D9E4` | `0x8009C068` | read: the same, for `gSaveTitleName` |
| DM | `gLoadFirstSumFormat` | `0x8009D9F4` | `0x8009C078` | read: the same, for the sum and the last byte |
| DM | `gLoadFirstErrorText` | `0x8009DA04` | `0x8009C088` | read: `LoadGame_Run` prints it when the read of the first copy has an error |
| DM | `gLoadSecondFileFormat` | `0x8009DA10` | `0x8009C094` | read: as `gLoadFirstFileFormat`, for the second copy of the save |
| DM | `gLoadSecondNameFormat` | `0x8009DA20` | `0x8009C0A4` | read: as `gLoadFirstNameFormat`, for the second copy |
| DM | `gLoadSecondSumFormat` | `0x8009DA30` | `0x8009C0B4` | read: as `gLoadFirstSumFormat`, for the second copy |
| DM | `gLoadSecondErrorText` | `0x8009DA40` | `0x8009C0C4` | read: as `gLoadFirstErrorText`, for the second copy |

The first scenes of a new game:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gNewGamePicturesFile` | `0x8009DC94` | `0x8009C314` | measured: the path of `G0.DAT`. `NewGame_LoadPictures` loads it and unpacks its pictures |
| DM | `gNewGameScenesFile` | `0x8009DCA0` | `0x8009C320` | measured: the path of `S0.DAT`. `NewGame_LoadPictures` loads it last, and `NewGame_RunScenes` unpacks pictures from it |
| DM | `gNewGamePicturePlaces` | `0x800AFD3C` | `0x800ACBEC` | read: `NewGame_LoadPictures` loads picture 3 to 9 of the file to the place `x`, `y` and its palette to `w`, `h` of the row |
| DM | `gNewGameBands` | `0x800B12D8` | `0x800ADAE0` | read: `NewGame_RunScenes` draws the three parts of the first picture from it (`DrawBand`) |
| DM | `gNewGameTownText` | `0x800B0B1C` | `0x800AD4CC` | read: `NewGame_RunScenes` shows it in step 7, before the first portrait. Its subject is the town ([`game-start.md`](game-start.md)) |
| DM | `gNewGameGreetingText` | `0x800B0B7C` | `0x800AD4FC` | read: `NewGame_RunScenes` shows it in step 17, before the name entry |
| DM | `gNewGameAfterNameText` | `0x800B0CD8` | `0x800AD62C` | read: `NewGame_RunScenes` shows it in step 25, after the name entry |
| DM | `gNewGameDragonText` | `0x800B0E20` | `0x800AD72C` | read: `NewGame_RunScenes` shows it in step 33, with the dragon model |
| DM | `gNewGameQuestionState` | `0x800C26D8` | `0x800BEFA8` | read: word 0 is the step of the question before the battle, and word 1 is the number of the question |
| DM | `gNewGameChoice` | `0x800C254C` | `0x800BED64` | read: `NewGame_RunScenes` moves it between 0 (yes) and 1 (no), and gives it to `Menu_DrawChoiceBox` |
| DM | `gNewGameQuestions` | `0x800B12C4` | `0x800ADACC` | read: `NewGame_RunScenes` shows the entry of the question number with the choice box |
| DM | `gNewGameAnswers` | `0x800B12B0` | `0x800ADAB8` | read: `NewGame_RunScenes` shows the entry of the question number after the player selects "yes" |
| DM | `gNewGameQuestion1Text` | `0x800B0EA0` | `0x800AD778` | measured: entry 0 of `gNewGameQuestions` |
| DM | `gNewGameQuestion2Text` | `0x800B10C8` | `0x800AD928` | measured: entry 1 of `gNewGameQuestions` |
| DM | `gNewGameQuestion3Text` | `0x800B117C` | `0x800AD988` | measured: entry 2 of `gNewGameQuestions` |
| DM | `gNewGameQuestion4Text` | `0x800B1234` | `0x800AD9F4` | measured: entry 3 of `gNewGameQuestions` |
| DM | `gNewGameQuestion5Text` | `0x800B1288` | `0x800ADA58` | measured: entry 4 of `gNewGameQuestions`. Its choice box has one row |
| DM | `gNewGameAnswerEarlyText` | `0x800B1004` | `0x800AD8C4` | measured: entries 0 and 1 of `gNewGameAnswers` |
| DM | `gNewGameAnswerLateText` | `0x800B106C` | `0x800AD8F8` | measured: entries 2 to 4 of `gNewGameAnswers` |
| DM | `gNewGameNameFormat` | `0x8009DBE8` | `0x8009C268` | read: the format that `NewGame_RunScenes` prints `gSaveTitleName` with after the name entry |
| DM | `gNewGameBattleDebugText` | `0x8009DBEC` | `0x8009C26C` | read: `NewGame_RunScenes` prints it before it sets the story state that loads `VS.X` |

The name entry:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gNameChars` | `0x8009D718` | `0x8009BB38` | measured: `gNameCellChars` points to its strings, one Shift-JIS character for each |
| DM | `gNameCharsBlank` | `0x8009D7E8` | `0x8009BE58` | measured: `gNameCellChars` points to its strings too. `NameEntry_Run` writes the first string, the blank, to erase a character |
| DM | `gNameCellChars` | `0x800AAF64` | `0x800A8C74` | read: `NameEntry_Run` copies the string of the entry `page * 90 + row * 10 + column` to `gPlayerNameString` |
| DM | `gNameGrids` | `0x800AAEA4` | `0x800A8A4C` | measured: `gNameGridPages` points to it. It has the glyphs of 9 rows of 10 cells |
| DM | `gNamePageLabels` | `0x800AB39C` | `0x800A90AC` | read: `NameEntry_Run` draws its rows below the grid. Measured: the US row 0 is the label of the cell that ends the entry |
| DM | `gBlankNameString` | `0x8009DCAC` | `0x8009C044` | read: `NameEntry_Reset` copies it to `gPlayerNameString` |

The movies:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gLogoMovieFile` | `0x8009DCCC` | `0x8009C32C` | measured: the path of `JLOGO.STR`. `Movie_PlayLogo` gives it to `Movie_Start`, which does not read it |
| DM | `gMovieFile` | `0x8009DD0C` | `0x8009C36C` | read: `Movie_Start` finds the file with this path, whatever its first parameter is |
| DM | `gMovieTimeoutText` | `0x8009DD1C` | `0x8009C37C` | read: `Movie_WaitFrame` prints it when a picture takes too long |

The prologue:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gPrologueRows1` | `0x800B1314` | `0x800ADB1C` | read: `Prologue_ScrollText` draws a text row from each entry (a texture page and a row) until an entry of zeros. `Prologue_Run` gives it this table with picture 1 |
| DM | `gPrologueRows2` | `0x800B1358` | `0x800ADB50` | read: the same, with picture 2 before it moves |
| DM | `gPrologueRows3` | `0x800B1364` | `0x800ADB60` | read: the same, while picture 2 moves |
| DM | `gPrologueRows4` | `0x800B1380` | `0x800ADB84` | read: the same, with picture 3 |
| DM | `gPrologueRows5` | `0x800B13A0` | `0x800ADBA8` | read: the same, with picture 4 before it moves |
| DM | `gPrologueRows6` | `0x800B13B0` | `0x800ADBB8` | read: the same, while picture 4 moves. The last text stops and does not go off the screen |
| DM | `gPrologueHoldFrames` | `0x800C274C` | `0x800BED7C` | read: `Prologue_ScrollText` counts the frames after the last text stops |
| DM | `gPrologueZoom` | `0x800C280E` | `0x800BEE3E` | read: `Prologue_LoadPicture1` sets it to `0xA00`, and `Prologue_DrawPicture1` adds 8 each frame up to `0x1000`. It is the scale of the back part of picture 1 |
| DM | `gPrologueFrontY` | `0x800C280C` | `0x800BEE3C` | read: `Prologue_LoadPicture1` sets it to 8. `Prologue_DrawPicture1` subtracts `gPrologueFrontScroll / 4` from it for the y of the front parts of picture 1 |
| DM | `gPrologueFrontScroll` | `0x800C2870` | `0x800BEE84` | read: `Prologue_Run` sets it to 0, and `Prologue_DrawPicture1` adds 1 for each front part until the parts are in place |
| DM | `gUnused_StubFuncs` | `0x800B13C0` | `0x800ADBD4` | read: two empty functions. Only `Unused_CallStub`, with no caller, reads it |
| DM | `gUnused_StubIndex` | `0x800C287E` | `0x800BEF30` | read: the index that `Unused_CallStub` reads `gUnused_StubFuncs` with |

The MDEC library:

| Image | Name | US | JP | Evidence |
|---|---|---|---|---|
| DM | `gMdecQuantPacket` | `0x800B13C8` | `0x800ADBDC` | read: `Mdec_SetTables` and `Mdec_Reset` send its `0x20` words to the MDEC: a command word and the two quantization tables |
| DM | `gMdecLumaQuant` | `0x800B13CC` | `0x800ADBE0` | read: the first table in `gMdecQuantPacket`. `Mdec_GetTables` and `Mdec_SetTables` copy its 16 words |
| DM | `gMdecChromaQuant` | `0x800B140C` | `0x800ADC20` | read: the second table in `gMdecQuantPacket`. The same functions copy its 16 words |
| DM | `gMdecScalePacket` | `0x800B144C` | `0x800ADC60` | read: `Mdec_SetTables` and `Mdec_Reset` send its `0x20` words to the MDEC: a command word and the scale table |
| DM | `gMdecScaleTable` | `0x800B1450` | `0x800ADC64` | read: the table in `gMdecScalePacket`. `Mdec_GetTables` copies its 32 words out |
| DM | `gMdecResetErrorFormat` | `0x8009DD34` | `0x8009C394` | read: `Mdec_Reset` prints a mode that it does not know with it |
| DM | `gMdecInSyncName` | `0x8009DD50` | `0x8009C3B0` | read: `Mdec_WaitIn` gives it to `Mdec_HandleTimeout` |
| DM | `gMdecOutSyncName` | `0x8009DD60` | `0x8009C3C0` | read: `Mdec_WaitOut` gives it to `Mdec_HandleTimeout` |
| DM | `gMdecTimeoutFormat` | `0x8009DD70` | `0x8009C3D0` | read: `Mdec_HandleTimeout` prints the name of the function with it |

### Objects of VS and DM that keep the splat name

- The objects with the tag `UNKNOWN`: no C reads them. There are 66 on US and 49 more that only JP
  has in VS, and 16 and 15 in DM.
- VS `D_8009E324`, `D_800EDBF0`: only JP code reads them. On US no C reads the table.
- VS `D_800EBCE0`: it has two uses. `Fx_InitHitBurst` writes it, and `Fx_DrawChargeAqua10` keeps the
  start of its rings in it.
- VS `D_800C78F4`, `D_800EC240`, `D_800ED772`: the code only adds to them. Nothing uses the value.
- VS `D_800EB870`, `D_800C92D0`, `D_800EDBF8`, `D_800EC328`, `D_800ECF38`, `D_800ED520`, `D_800EC798`,
  `D_800ED5D8`, `D_800F0578`: the code only writes a start value to them.
- VS `D_800EDAFA`, `D_800EDAFC`: counts that the code reads from a file. No reader was found.

## Names of the CM and SM pass

Status: **read** 2026-12-26 from the matched C, which is one source for the two discs, so a name has
the same role on both. "and text" means that the text of the two discs was decoded too, and
"measured" means that the bytes were compared. The rows give the subject of a text in our words. No
name was checked in the running game. After the renames, `make` and `make VERSION=jp` rebuild all 16
images to their retail SHA-1.

The pass gave a name to 246 objects: 21 in `JOB/CM.X` and 225 in `JOB/SM.X`. "none" in a disc
column means that the object is not on that disc. A name that ends in `Texts` is a table of
pointers to texts, and one that ends in `Uv` holds texture places.

The tables with the addresses and the evidence are in [`names-sm-cm.md`](names-sm-cm.md). They have
their own page because `tools/check-game-data.sh` accepts no file over 256 KB.

### Objects of CM and SM that keep the splat name

- CM: `D_800A8434`, `D_800A845C`, `D_800A8488`, `D_800A8494`, `D_800A8514` and `D_800A50BC_jp`. No C reads them.
- SM, texts: 409 texts that no C reads by name. A named table points to each of them, but no table points to `D_800E9CE0_jp`. The name of the table is sufficient.
- SM, `D_800FB54C`: a second copy of the type names. No C reads it.
- SM, 60 objects with the tag `UNKNOWN`: 32 of US, and 28 that only JP has. No C reads them.
- SM, `D_8010D288` and `D_8010D150`: `TownMap_Run` writes them. No reader is found.
- SM, the objects of "Objects that keep the splat name" and of the list after "The most-used objects". There is no new evidence for them.

## Names of the exe pass

Status: **read** 2026-12-26 from the matched C, which is one source for the two discs. No name was
checked in the running game. After the renames, `make` and `make VERSION=jp` rebuild all 16 images
to their retail SHA-1.

The pass gave a name to 194 objects of the main program, and 2 of them are only on JP. It removed
the second name `D_80092150`, and most uses of `D_80084670`. A name that ends in `DebugText` or
`DebugFormat` is a string for the console of the developer. A name that ends in `File` is a path,
and one that ends in `Rects` is a table of sprites.

[`names-exe.md`](names-exe.md) has the addresses, the evidence, the leads that were wrong, and the
objects that keep the splat name.

## Names of the VM, TM and O1 pass

Status: **read** 2026-12-26 from the matched C, which is one source for the two discs, and from the
decoded texts of the two discs. No name was checked in the running game. After the renames, `make`
and `make VERSION=jp` rebuild all 16 images to their retail SHA-1.

The pass gave a name to 98 objects: 51 in `JOB/VM.X`, 45 in `JOB/TM.X` and 2 in `JOB/O1.X`. VM and TM
have the same card panels, so 36 names are in the two overlays. The pass removed the second name
`D_800863AC` from TM and VM.

[`names-vm-tm-o1.md`](names-vm-tm-o1.md) has the addresses, the evidence, and the objects that keep
the splat name.

## Seen but not named yet

- `0x80084350` + `0xBC6` is the dragon name in the save record
  (`Breed_NameDragon` writes it).

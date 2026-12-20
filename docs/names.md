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
  load at one address.

## Exe

| Name | US address | Evidence |
|---|---|---|
| `Text_DrawGlyph` | `0x8001B490` | read: makes the sprite of one glyph code and sorts it into one of four ordering tables |
| `Text_DrawGlyphOt2` | `0x8001B7A4` | read: the same with a second sprite, always into the table at `0x8008A7B0` |
| `Text_SetGlyphSprite` | `0x8001B5A4` | read: sets position, texture page and size from a glyph code |
| `Text_SetGlyphStyle` | `0x8001B834` | read: stores colour, scale and rotation in `gTextSprite` |
| `gTextSprite`, `gTextSpriteOt2` | `0x800937F8`, `0x800937C8` | read: the sprites of the two draw functions |
| `Snd_PlaySe` | `0x8001A6DC` | read: takes an index into a table of pairs and calls two library functions with a volume. Menus call it with 0 on a move, 1 on confirm and 4 on cancel. The two library functions are not identified, so "sound effect" is inferred |
| `Rng_Range` | `0x800149F4` | read: returns the seed modulo the argument, then changes the seed |
| `Rng_Step` | `0x80014B58` | read: changes the seed only |
| `gRngSeed` | `0x8008A74C` | read: the two functions above |
| `gPadPressed` | `0x8008A938` | inferred: the menus test it with the confirm and cancel masks. The code that fills it is not read |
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

The five `_Run` functions are not matched yet, so their names are in the
US symbol file only. Add the JP twin to the JP region map when a twin is
found.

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
| Breeding | `Lab_BreedRoom` `0x800CC99C` | `gBreedSteps` `0x80100C98` (8) | `gBreedStep` `0x8010DAAC` | `Breed_Intro` `0x800CCA68`, `0x800CCD78` (not matched, no name), `Breed_PickSpecies` `0x800CD150`, `Breed_PhraseSelect`, `Breed_Combine` `0x800CE22C`, `Breed_PhraseConfirm`, `Breed_NameDragon`, `Breed_Explain` `0x800D6CEC` |
| Biobank | `Lab_Biobank` `0x800CF554` | `gBiobankSteps` `0x80100CB8` (4) | `gBiobankStep` `0x8010DAB0` | `Biobank_Greet` `0x800CF620`, `_Menu` `0x800CF904`, `0x800CFCA4` (not matched, no name), `Biobank_Explain` `0x800D6D10` |
| Nursery | `Lab_Nursery` `0x800D116C` | `gNurserySteps` `0x80100CC8` (5) | `gNurseryStep` `0x8010DAB4` | `Nursery_Greet` `0x800D1228`, `_Menu` `0x800D1584`, `_Explain` `0x800D6E3C`, `_ShowDragon` `0x800D189C`, `0x800D1F18` (not matched, no name) |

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
`func_8009FDD4` (matched) calls `gSmSceneFuncs[scene]` each frame.

| Index | Name | US address | Evidence |
|---|---|---|---|
| 0 | `Town_Load` | `0x8009FEB8` | read (matched C): loads `DT\G0.DAT` and the town pictures, then starts the scene in `D_8008A998` |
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
| 18 | `ForestFarewell_Run` | `0x800B88F8` | read (matched C): `func_8009FDD4` starts it from scene 1 when `D_8009386C` is not 0. `Dragon_ApplyGrowth` sets that byte when it clears a dragon record. The scene loads the file of the forest and shows one of two lines of the forest keeper. The name is inferred, and it agrees with the owner's account |
| 19 | `Scene_Unused` | `0x800BFD34` | read (matched C): the function is empty. No store of 19 to the scene number was found in the exe, CM, DM, SM, VM or VS |

The places of the map, in cursor order: 0 home, 1 weapon shop, 2 wager,
3 junk shop, 4 forest, 5 tournament, 6 Training Center, 7 Clone Lab.
`TownMap_Enter` has a jump table in this order, and each place puts its
own number back in the cursor (`D_8010D1F8[0]`) when it goes back to the
map.

Scenes 3, 4, 5, 16 and 17 have no table of step functions. Each has a
`switch` on a state word.

The names of the scenes that are not matched are in the US symbol file
only. The JP scene table (`0x800E0568`) has these addresses at the same
indexes: 1 `0x8009EE30`, 3 `0x800A1CC8`, 4 `0x800A34F0`, 5 `0x800A4CF4`,
8 `0x800A68EC`, 12 `0x800A945C`, 13 `0x800AC284`, 14 `0x800B3EAC`,
15 `0x800B6C74`, 16 `0x800D448C`, 17 `0x800D876C`. They are not in the
JP region map yet.

Not done: the value that `Wager_Run` stores to `D_8008A998` at
`0x800AD164`, the items of the exe menu of scene 7, and the two other
places where `Dragon_ApplyGrowth` sets `D_8009386C` (`0x800BE8F8`,
`0x800BE9C4`).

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
| `Nursery_MakeDragon` | `0x800D1F18` (not matched) |
| `Item_RaiseStat` | `0x800C8AEC` |
| `Dragon_ApplyGrowth` | `0x800BE048` (not matched, read in part) |
| `gJunkItemPrices` | `0x800FCF70` |

## Seen but not named yet

- `0x80084350` + `0xBC6` is the dragon name in the save record
  (`Breed_NameDragon` writes it).
- `0x8008A774` is probably a frame counter (the next icon and the random
  numbers use it).
- `0x8009FB58` is the table of the eight word lists of the name check.

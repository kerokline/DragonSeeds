# Evidence for the names of JOB/SM.X, third pass

Status: read 2026-12-25 from the matched C, which is the same source for both discs. Where a row says "and text", I also decoded the text of both discs in the scratch folder. The rows give the subject of the text in our words. No name is checked in the running game.

The list for `tools/rename.py` is [`names3-sm.txt`](names3-sm.txt). **The names are not applied yet.** Other branches change the same source files. The other docs and the source have the splat names until then.

To apply the list, run these commands in the repo root:

```
python3 tools/rename.py drafts/notes/names3-sm.txt
make DISC="<the US .cue file>"
make VERSION=jp DISC="<the JP .cue file>"
python3 tools/native/datamap.py --write
```

Then move the tables below to [`docs/names.md`](../../docs/names.md), and delete these two files. Status of the proof (2026-12-25): the list was applied in a scratch copy of commit `f5e24fe`. There, `make` printed OK for all 8 images of the US disc and all 8 images of the JP disc. `datamap.py --write` then changed 4 rows of `config/data-map.txt`. The tool prints "no JP map line" for the eight objects that are only in US code. This is correct. The native build also compiled and linked (GCC in WSL). Its tests were not run.

"none" in the JP column means that the object is only in US code. An address with "exe" is in the main program. The other addresses are in `JOB/SM.X`.

## Objects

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

## Fields of the dragon record

`tools/rename.py` cannot rename a struct member, so these are not in the list. [`docs/breeding.md`](../../docs/breeding.md) has the evidence for each one. A rename of `DragonRec` members changes files in SM, CM, DM, TM, VM and VS, and needs a decision first.

| Member now | Proposed name |
|---|---|
| `unk0`, `unk1`, `unk2`, `unk3` | `kind`, `species`, `type`, `awake` |
| `unk4` | `name` |
| `unk24[0]`, `unk24[1]` | `age`, `daySteps` |
| `unk28[0]`, `unk28[1]` | `stage`, `path` |
| `unk2A[0]`, `unk2A[1]` | `division`, `rank` |
| `unk5E`, `unk5F`, `unk60` | `greetBits`, `wisdom`, `attacks` |
| `unk69` | `stageDays` |
| `unk6F[0]`, `unk6F[1]` | `gear[0]`, `gear[1]` |
| `unk7C`, `unk7E` | `battleSpecies`, `battleForm` |

## Keep the splat name

- `D_80103600`: on US it is the line that asks to accept the phrase. On JP the twin is the line for a refused phrase, and `D_800F6094_jp` asks to accept. One name cannot be correct on both discs.
- `D_8010D228`: `TownMap_Run` uses it for the status panel, and `Forest_Run` uses it for the kind of menu. It has two meanings.
- `D_8010D38E`: `Breed_PickSpecies` uses it as a page on US and as a frame count on JP.
- `D_8010D29E`: `JOB/SM.X` only writes 1 to it. No reader is found.
- `D_8010D174`, `D_8010D188`: `Save_Run` clears them. No other use is found in it.
- `D_8010D190`: `TownMap_Run` clears it and adds it to the place of a label, so it has no effect.
- `D_8010D0C0`, `D_8010D0E0`: the clip areas of the model window and of the full screen. Not named, because the exe has other clip primitives with no name.
- The objects that [`docs/names.md`](../../docs/names.md) lists as "keep the splat name", for example `D_8010D230`.

## Not done

- `JOB/VS.X` (about 475 unnamed objects), `JOB/DM.X` (141), `JOB/VM.X` (60), `JOB/TM.X` (52), `JOB/CM.X` (25) and `JOB/O1.X` (6). The counts are `D_` names in the C files.
- In `JOB/SM.X`: about 670 objects remain. About 410 are single text lines that only a pointer table reads. A name for the pointer table is sufficient for them.
- The mini-game tables of `JOB/SM.X`, except the flame frames.

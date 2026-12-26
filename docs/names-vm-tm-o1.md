# Names of the VM, TM and O1 pass

These are the tables of the pass of 2026-12-26 on `JOB/VM.X`, `JOB/TM.X` and `JOB/O1.X`, in
[`names.md`](names.md), "Names of the VM, TM and O1 pass". `names.md` has the rules for a name.

Status: **read** 2026-12-26 from the matched C, which is one source for the two discs, so a name has
the same role on both. "and text" means that the text of the two discs was decoded too. The rows give
the subject of a text in our words. No name was checked in the running game. "none" in a disc column
means that the object is not on that disc.

After the renames, `make` and `make VERSION=jp` rebuild all 16 images to their retail SHA-1.

The pass gave a name to 98 objects: 51 in `JOB/VM.X`, 45 in `JOB/TM.X` and 2 in
`JOB/O1.X`. The first two counts include one object each that only JP has, `gSaveTitleEnd`.
[`two-player.md`](two-player.md) has the steps that the rows name.

## The card panels of VM and TM

`Card_LoadBoth`, `Card_RunLoadPanel`, `Card_RunSavePanel` and `Card_SaveBoth` are near copies in the
two overlays. Each row was read in the C of the two. The bytes of the objects are the same in VM and
TM, on US and on JP (measured), but not those of `gCardNoDragonText`.

| Name | VM US | VM JP | TM US | TM JP | Evidence |
|---|---|---|---|---|---|
| `gSaveFilePrefix` | `0x8009D754` | `0x8009BB74` | `0x8009D754` | `0x8009BB74` | read: `Card_RunLoadPanel` compares the first 12 characters of each file name on the card with it. DM and SM have the same name for the same use |
| `gBlankSaveTitle` | `0x8009D764` | `0x8009BB84` | `0x8009D764` | `0x8009BB84` | read: `Card_RunLoadPanel` copies it over `gSaveTitleName` before it copies the name of the player from the save. DM has the same name |
| `gLoadFirstFileFormat` | `0x8009D77C` | `0x8009BB98` | `0x8009D77C` | `0x8009BB98` | read: printed with the file name after the first read, which takes the copy of the save at file offset `0x1000`. DM has this name and the next six for the same prints |
| `gLoadFirstNameFormat` | `0x8009D78C` | `0x8009BBA8` | `0x8009D78C` | `0x8009BBA8` | read: the same, with `gSaveTitleName` |
| `gLoadFirstSumFormat` | `0x8009D79C` | `0x8009BBB8` | `0x8009D79C` | `0x8009BBB8` | read: the same, with the player, the sum and the last byte of the save |
| `gLoadFirstErrorText` | `0x8009D7B0` | `0x8009BBCC` | `0x8009D7B0` | `0x8009BBCC` | read: printed when the first read has an error |
| `gLoadSecondFileFormat` | `0x8009D7BC` | `0x8009BBD8` | `0x8009D7BC` | `0x8009BBD8` | read: as `gLoadFirstFileFormat`, for the second read, which takes the copy at offset 0 |
| `gLoadSecondNameFormat` | `0x8009D7CC` | `0x8009BBE8` | `0x8009D7CC` | `0x8009BBE8` | read: as `gLoadFirstNameFormat`, for the second read |
| `gLoadSecondSumFormat` | `0x8009D7DC` | `0x8009BBF8` | `0x8009D7DC` | `0x8009BBF8` | read: the sum and the last byte, for the second read. It does not print the player |
| `gLoadDragonCountFormat` | `0x8009D7EC` | `0x8009BC08` | `0x8009D7EC` | `0x8009BC08` | read: step 29 of `Card_RunLoadPanel` prints the count of the dragons that the mode can use |
| `gSaveTitleStart` | `0x8009D934` | `0x8009BD4C` | `0x8009D93C` | `0x8009BD54` | read: `Card_RunSavePanel` copies it to the title of the save. SM has the same name |
| `gSaveTitleEnd` | none | `0x8009BD60` | none | `0x8009BD68` | read: JP adds it after `gSaveTitleStart`. SM has the same name |
| `gSaveSumFormat` | `0x8009D950` | `0x8009BD74` | `0x8009D958` | `0x8009BD7C` | read: `Card_RunSavePanel` prints the sum two times with it, before each of the two writes. SM has the same name |
| `gSaveFileNameFormat` | `0x8009D95C` | `0x8009BD80` | `0x8009D964` | `0x8009BD88` | read: `Card_RunSavePanel` prints the file name with it. SM has the same name |
| `gSaveSizeFormat` | `0x8009D960` | `0x8009BD84` | `0x8009D968` | `0x8009BD8C` | read: `Card_RunSavePanel` prints the size of the save block with it |
| `gSaveIcons` | `0x800AA324` | `0x800A8040` | `0x800A7E3C` | `0x800A5848` | read: `Card_RunSavePanel` copies the palette and the three frames of the icon to the header of the save. SM has the same name |
| `gCardWaitPictures` | `0x800AA738` | `0x800A830C` | `0x800A823C` | `0x800A5B00` | read: the place and the texture place of the picture of each player, for flag 1 of the two card panels. It is the twin of `gTeamWaitPictures` of CM |
| `gCardLoadHeadText` | `0x800AA820` | `0x800A83F4` | `0x800A8308` | `0x800A5BCC` | read and text: `Card_LoadBoth` draws its three rows in the box at the top while `gCardBothReady` is 0. It asks for the cards with game data |
| `gCardKeepHeadText` | `0x800AA8B0` | `0x800A8450` | `0x800A8398` | `0x800A5C28` | read and text: the same box in `Card_LoadBoth` and `Card_SaveBoth` when `gCardBothReady` is not 0. It says not to remove the cards |
| `gCardSlotLabel` | `0x800AA940` | `0x800A84AC` | `0x800A8428` | `0x800A5C84` | read: drawn before the number of the slot of each player. DM has the same name |
| `gCardSaveHeadText` | `0x800AA948` | `0x800A84B4` | `0x800A8430` | `0x800A5C8C` | read and text: `Card_SaveBoth` draws it while `gCardBothReady` is 0. It asks for the cards that the load used |
| `gCardNoDataText` | `0x800AA9D8` | `0x800A8510` | `0x800A84C0` | `0x800A5CE8` | read and text: the two card panels draw it for each value of `CardPanel.unk1C` with no case of its own, such as 3, 4 and 5. It says that there is no save of the game |
| `gCardNoDragonText` | `0x800AAA18` | `0x800A853C` | `0x800A8500` | `0x800A5D14` | read and text: step 31 of `Card_RunLoadPanel`, when the count of dragons is 0. The two texts are different: VM counts only dragons that can fight |
| `gCardLoadFailedText` | `0x800AAA58` | `0x800A8568` | `0x800A8540` | `0x800A5D40` | read and text: step 27, after a read error or a wrong sum |
| `gCardLoadDoneText` | `0x800AAA98` | `0x800A8594` | `0x800A8580` | `0x800A5D6C` | read and text: the last step of `Card_RunLoadPanel`, when the save is loaded |
| `gCardLoadAskText` | `0x800AAAD8` | `0x800A85C0` | `0x800A85C0` | `0x800A5D98` | read and text: step 17, the question before the load, with the two buttons |
| `gCardInsertText` | `0x800AAB58` | `0x800A8618` | `0x800A8640` | `0x800A5DF0` | read and text: the two card panels draw it when `CardPanel.unk1C` is 2, for no card. It asks for a card |
| `gCardCheckText` | `0x800AAB98` | `0x800A8638` | `0x800A8680` | `0x800A5E10` | read and text: the two card panels draw it while they check the card |
| `gCardLoadingText` | `0x800AABD8` | `0x800A8658` | `0x800A86C0` | `0x800A5E30` | read and text: steps 18 to 26 of `Card_RunLoadPanel`, the time of the load |
| `gCardSelectText` | `0x800AAC18` | `0x800A8678` | `0x800A8700` | `0x800A5E50` | read and text: step 15, the list of the saves |
| `gCardWaitText` | `0x800AAC98` | `0x800A86BC` | `0x800A8740` | `0x800A5E7C` | read and text: the card of this player is good, and the panel waits for the other player (`CardPanel.unk1C` is 6 before step 5) |
| `gCardMissingText` | `0x800AACD8` | `0x800A86DC` | `0x800A8780` | `0x800A5E9C` | read and text: step 28: there is no card after the player selected a save |
| `gCardRemovedText` | `0x800AAD58` | `0x800A8734` | `0x800A8800` | `0x800A5EF4` | read and text: step 32: the card was removed after the list came (`gCardPort[].unk20[3]`) |
| `gCardSavingText` | `0x800AB06C` | `0x800A8958` | `0x800A89B4` | `0x800A5FE4` | read and text: steps 11 and 13 of `Card_RunSavePanel`, the two writes. The rows after the first are empty |
| `gCardSaveFailedText` | `0x800AB0AC` | `0x800A8984` | `0x800A89F4` | `0x800A6010` | read and text: step 14, after a write error. JP draws only the first row, and so does TM on US |
| `gCardSaveDoneText` | `0x800AB0EC` | `0x800A89B0` | `0x800A8A34` | `0x800A603C` | read and text: the last step of `Card_RunSavePanel` |

## JOB/VM.X only

| Name | US | JP | Evidence |
|---|---|---|---|
| `gCardNoWagerText` | `0x800AAC58` | `0x800A86A4` | read and text: step 30 of `Card_RunLoadPanel`: the player has less than 100 money, no weapon and no reflector |
| `gDuelWagerHeadText` | `0x800AAD98` | `0x800A8760` | read and text: `Duel_PlaceWagers` draws its two rows at the top. It asks for a dragon and a wager |
| `gDuelEmptySlotText` | `0x800AADD8` | `0x800A8794` | read and text: `Duel_RunWagerPanel` draws it below the list when the slot has no dragon |
| `gDuelNoGearText` | `0x800AADF8` | `0x800A87A8` | read and text: the same, for a dragon with no weapon or no reflector. The text names only the weapon |
| `gDuelCocoonText` | `0x800AAE18` | `0x800A87BC` | read and text: the same, for a dragon with `awake` 0 |
| `gDuelLabels` | `0x800AAE38` | `0x800A87D0` | read: the rows of the wager menu (0 to 3), and the label of the money that the player has (4). Rows 0 to 2 are the heads of the picks too. `gDuelLabelX` has the x of each row |
| `gGearGroupGlyphs` | `0x800AAEA0` | `0x800A8818` | read: one glyph for each entry of `gWeaponGroupStarts` and `gReflectorGroupStarts`. The head of the two item lists shows it |
| `gDuelWaitText` | `0x800AAEA8` | `0x800A8820` | read and text: the last step of `Duel_RunWagerPanel`: the wager is set, and the panel waits for the other player |
| `gDuelNoWeaponText` | `0x800AAEBC` | `0x800A882C` | read and text: step 7, when the player has no weapon to bet |
| `gDuelNoReflectorText` | `0x800AAEDC` | `0x800A8844` | read and text: step 9, when the player has no reflector to bet |
| `gDuelNoMoneyText` | `0x800AAEFC` | `0x800A8870` | read and text: step 11, when the player has less than 100 money |
| `gDuelRematchText` | `0x800AAF4C` | `0x800A88B8` | read and text: `Duel_Result` draws it above the two buttons when `gDuelLoserBroke` is 0. It asks for a new battle or the end |
| `gDuelEndText` | `0x800AAFDC` | `0x800A8908` | read and text: the same, when `gDuelLoserBroke` is 1: only the end is possible |
| `gDuelStepFunc` | `0x800AB234` | `0x800A8AE8` | read: `Duel_Run` copies the entry of `gDuelSteps` to it. The twin of `gTeamStepFunc` of CM. No C reads it |
| `gDuelResultVars` | `0x800AB2E0` | `0x800A8B98` | read: `Duel_Result` uses three entries: 0 is the cursor of the menu, 1 is the angle that moves the prize, and 2 is a count of frames or of the angle. `Card_LoadBoth` clears all 10 |

## JOB/TM.X only

| Name | US | JP | Evidence |
|---|---|---|---|
| `gTradeOfferHeadText` | `0x800A8840` | `0x800A5F20` | read and text: `Trade_Offer` draws its two rows at the top. It asks for a dragon and an amount |
| `gTradeEmptySlotText` | `0x800A88A0` | `0x800A5F54` | read and text: `Trade_RunOfferPanel` draws it below the list when the slot has no dragon |
| `gTradeLabels` | `0x800A88C0` | `0x800A5F68` | read: the label of the amount (0) and of the money that the player has (1). `gTradeLabelX` has the x of each row |
| `gTradeWaitText` | `0x800A8904` | `0x800A5F84` | read and text: the last step of `Trade_RunOfferPanel`: the offer is set, and the panel waits for the other player |
| `gTradeDoneText` | `0x800A8924` | `0x800A5F94` | read and text: `Trade_Exchange` draws it above the two buttons after the trade. It asks for the end or a new trade |
| `gTradeStatLabels` | `0x800A8A84` | `0x800A6078` | read: the four labels of `Dragon_DrawStats` |
| `gTradeWork` | `0x800A8AC0` | `0x800A6098` | read: the work words of each player. `Trade_RunOfferPanel` has the digit or the button that is selected in `unk0`, and the amount in `unk4`. `Trade_Exchange` has the angle that moves the dragon in `unk0`, how far it moved in `unk4`, and the waits before and after in `unk8` and `unkC` |
| `gTradeStepFunc` | `0x800A8B48` | `0x800A6118` | read: `Trade_Run` copies the entry of `gTradeSteps` to it. The twin of `gTeamStepFunc` of CM. No C reads it |
| `gTradeResultCursor` | `0x800A8BD8` | `0x800A61A8` | read: `Trade_Exchange`: the selected button after the trade. 0 is a new trade, and 1 is the save |

## JOB/O1.X

| Name | US | JP | Evidence |
|---|---|---|---|
| `gPictureRects` | `0x8009E6AC` | `0x8009C9FC` | read: `Story_RunAfterBattle` loads picture 3 of its file to the place `x`, `y` and its palette to `w`, `h` of the row. CM, TM and VM have the same name for the same use. The C uses only row 3 |
| `gStoryVars` | `0x8009E738` | `0x8009CA88` | read: the 15 work words of the scene. Word 2 is the face that `Dlg_AnimateFace` sets, word 4 a count of frames, and word 6 the x that brings the portrait in. DM has `gDmVars` for the same use |

## Objects that keep the splat name

`src/job/vm/` has 11, `src/job/tm/` has 7 and `src/job/o1/` has 3.

| Image | Object | Why |
|---|---|---|
| VM | `D_800AB13C`, `D_800AB14C`, `D_800AB16C`, `D_800AB19C`, `D_800AB1A8`, `D_800AB28C`, `D_800AB308`, `D_800A8AE4_jp`, `D_800A8AEC_jp` | No C reads or writes them. They have the tag `UNKNOWN`. The last two are only on JP |
| VM | `D_800AB190` | Step 5 of `Card_RunLoadPanel` writes 0 to the entry of the player. No reader was found |
| TM | `D_800A8ABC`, `D_800A8AE4`, `D_800A8B18`, `D_800A8B3C`, `D_800A8B4C`, `D_800A8BDC` | No C reads or writes them. They have the tag `UNKNOWN`. The first one is only on US |
| O1 | `D_8009E704`, `D_8009E72C`, `D_8009E734` | The same |
| VM, TM | `D_8009D718` | The first address of each overlay ([`names.md`](names.md), "The most-used objects"). In the two overlays it is the path of the file with the pictures. CM has the name `gTeamPicturesFile` for its own path since the CM pass, so a name is possible here too |

## The second name D_800863AC

It was a second name for `gSession[].unk4C`, the name of the file that the player loaded. TM and VM
used it 14 times in 4 files. The C uses the member now, and it matches on both discs. The two exe symbol
files give `gSession` a size (`0xD0`), so the link of the overlays has its symbol, as for `gChoiceBox`
in the exe pass ([`names-exe.md`](names-exe.md), "Second names").

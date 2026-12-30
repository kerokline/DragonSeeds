# The checklist of the smooth pictures outside the battles

Status: **measured** 2026-12-28, US and JP, with the marks of `2d4f8c8`. `tools/native/slide_report.py` played 40 runs on each
disc (all input files in `native/tests/` but `reload`) and listed each 2D part with no mark that moves or
changes its color. Function names are the same on both discs, and pass numbers are of the US disc. The numbers are US / JP.

[`frame-rate.md`](frame-rate.md), "The smooth scenes", tells how the marks work. This file tells what still has none.

## The summary

| Group | Items | Left |
|---|---|---|
| 1. Parts that slide | 3 | 0 |
| 2. Screens with fades and pulses only | 9 | 0 |
| 3. Pulses in scenes that are smooth now | 9 | 0 |
| 4. Decisions of the owner | 3 | 0 |

Sections 1 to 3 are done (2026-12-28). After the marks, the tool played the 13 runs that go to these screens again, on each
disc. Each line of the three sections is gone. The owner looked at these marks, and they are good (2026-12-30). The text of the three sections below tells what the tool found **before** the marks.

In these runs, no other 2D part slides at 30 steps a second. "Slides" means that it moves in two pictures or more, one
after the other, by 40 pixels at most in each one.

**When an item is done:** put the mark, run the tool again, and see that its line is gone. Then write the date in
the item, and change the summary.

## 1. Parts that slide

| Done | Screen | What moves | Steps with no mark | Work |
|---|---|---|---|---|
| 2026-12-28 | The result of the wager battle, `Duel_Result` (VM) | The prize goes to the center from the right, by 1 to 8 pixels (`wager-us`, pass 2,114). `DRAW_PRIZE` in `src/job/vm/800A45D0.c` | 372 / 248 | `SMOOTH_SCENE`, and `SMOOTH_SLIDE` in `DRAW_PRIZE` |
| 2026-12-28 | The save, `Save_Run` (SM) | The two buttons of the choice open, by 1 and 2 pixels (`biobank-lost-us`, pass 7,139) | 1,154 / 1,062 | `SMOOTH_SCENE`: `Menu_DrawChoiceBox` has marks. The pulse of the row has none (571 / 569 changes, `Save_Run`) |
| 2026-12-28 | The training menu, `Training_Run` (SM) | The picture of the program comes in and goes out, by 13 to 20 pixels (`training-us`, passes 1,201 and 3,592). `Training_DrawProgramPicture` | 240 / 240 | `SMOOTH_SLIDE`. The scene is smooth now, so the host moves at 60 and this picture at 30 |

## 2. Screens with fades and pulses only

These have no `SMOOTH_SCENE`, so all changes of a color have 30 steps a second. The black box of the fade has a mark
(`Fade_Update`), so `SMOOTH_SCENE` alone makes the fades smooth. A pulse is a highlight that goes brighter and darker. It
needs `SMOOTH_PULSE(number, row)` too. If the highlight goes to another row, it has no halfway picture there.

`SMOOTH_SCENE` also gives a screen the fine picture. Its look can change, so look at each one in a window.

| Done | Screen | Function | What changes |
|---|---|---|---|
| 2026-12-28 | The title | `Title_Run` (DM) | Two pulses in each picture, and the fades. It has the most changes of all screens: 16,783 / 14,033 |
| 2026-12-28 | The title menu | `Title_Menu` (DM) | The fades |
| 2026-12-28 | The options of the title | `Title_Options` (DM) | The fades |
| 2026-12-28 | Load a game | `LoadGame_Run` (DM) | The pulse of the row, and the fades |
| 2026-12-28 | The card check of a new game | `NewGame_CheckCard` (DM) | The fades |
| 2026-12-28 | The team battle: setup, rounds and result | `Team_RunSetupPanel`, `Team_Round`, `Team_RunRoundPanel`, `Team_Result` (CM) | The pulse of the row in the setup, and the fades |
| 2026-12-28 | The trade: offer and exchange | `Trade_Offer`, `Trade_RunOfferPanel`, `Trade_Exchange` (TM) | The pulse of the row, and the fades |
| 2026-12-28 | The wager battle: the wagers | `Duel_PlaceWagers`, `Duel_RunWagerPanel` (VM) | The pulses of the rows, and the fades |
| 2026-12-28 | The card panels: the list of saves, and the save after the mode | `Card_LoadBoth`, `Card_RunLoadPanel`, `Card_RunSavePanel` (TM, VM) | The pulse of the row, and the fades. The part that waits for a card is smooth now |

## 3. Pulses in scenes that are smooth now

The scene is smooth, but its highlight or color has no mark, so it changes 30 times a second.

| Done | Scene | The line | Changes |
|---|---|---|---|
| 2026-12-28 | The forest, the list of the wild dragons | `Forest_Run`, `sm/800B5EDC.c:518` | 206 / 135 |
| 2026-12-28 | The tournament | `Tournament_Run`, `sm/800ADF18.c:722` | 253 / 243 |
| 2026-12-28 | The weapon storage | `WeaponStorage_Run`, `sm/800A32D4.c:368` | 124 / 122 |
| 2026-12-28 | The reflector storage | `ReflectorStorage_Run`, `sm/800A4D80.c:370` | 83 / 82 |
| 2026-12-28 | The weapon shop, the list | `WeaponShop_Buy`, `sm/800C1D68.c:122` | 97 / 98 |
| 2026-12-28 | The breeding, the panel of the species | `Breed_DrawSpecies`, `sm/800D5E0C.c:57` | 208 / 91 |
| 2026-12-28 | The breeding, the phrase | `Breed_PhraseSelect`, `sm/800CD6C4.c:190` | 54 / 223 |
| 2026-12-28 | The Clone Lab, the background | `Lab_RunRoom`, `sm/800CB2AC.c:149` | 164 / 164 |
| 2026-12-28 | The name entry of a new game, the box | `NewGame_RunScenes`, `dm/800A35B4.c:309` and `375` | 155 / 155 |

## 4. Decisions of the owner

These jump on the PS1. A slide here is a new look, and not only more pictures. The owner decided that all three keep the jump.

| Decided | What jumps | Where |
|---|---|---|
| 2026-12-28: it keeps the jump | The highlight of a row, by 16 pixels. The halfway picture shows it at the new row | The lists of sections 2 and 3 |
| 2026-12-29: it keeps the jump | The name of a place on the town map, by 28 to 80 pixels | `TownMap_Run`, `sm/800A0040.c:386` |
| 2026-12-29: they keep the jump | The cursors of the option menu | `OptMenu_Main`, `OptMenu_BattleConfig`, `OptMenu_SoundConfig` |

## Not to do

| What | Why |
|---|---|
| The tiles and the cursor of the special training | They go from one cell to another cell: the steps are 40 and 41 pixels or a multiple of them. A tile halfway would show a wrong cell |
| The result and the icon of the muscle training | Another number or icon at another place |
| `Text_DrawGlyph` with steps of 2 pixels, US only | **Inferred**: one message replaces another one, and the letters have different heights. It is never in two pictures one after the other |
| The highlight of a button (`gMenuButtons`), the opponent of the wager place | The color has two values, and it changes at one press of a button |
| The dragon panel of the trade, the numbers of a save, one step of the Nursery | A new screen or a new object. The steps are more than 40 pixels |
| The window of the cells in the Biobank, `sm/800CFCA4.c:184` (it was in section 3) | A cell has one of two colors, and the color changes only when the cursor goes to another cell. It is not a pulse |
| The items of the title menu | The item that is selected has one color, and the other items have another one. They change at one press of a button |
| `Rest_Run`, `Load_DrawNowLoading` | Nothing moves, and no color changes |
| A face that talks, a flame, text that comes letter by letter | There is no picture between two others |
| The movies, the two debug screens (`Debug_ViewModels`, `Debug_ViewDragons`) | A movie has its own pictures. No US menu item goes to the debug screens |

## Not measured

- **Three functions that draw were in no run:** `JunkShop_Greet`, and the two pages for the buttons in the option menu,
  `OptMenu_KeyPickPlayer` and `OptMenu_KeyConfig`. `Menu_DrawYesNo` was in no run too. No C calls it or
  `JunkShop_Greet`, but the game can have their addresses in a table of its data.
- **The first half step** of a panel that comes in, and the last step of a menu that opens, have no halfway picture
  ([`frame-rate.md`](frame-rate.md)). The tool counts these parts as marked.
- **A mark is not a proof.** The tool knows that a part has a mark, and not that the halfway picture is correct.
  `native/tests/smooth_scenes_test.py` measures that for some ranges.
- **The models** are not in the log. `Model_Draw` has the mark for all of them, and it works only in a scene with `SMOOTH_SCENE`.
- **A wrong pair is possible** for parts that the game draws from one object. A line that draws more or fewer parts than in the
  picture before has no count.
- **The battles** are not in this file.

## Make the list again

The program must have its debug data. The 40 runs took about 8 minutes for each disc on the computer of the owner, and their
logs have 1.2 GB. Keep them in `build/`.

    python3 tools/native/slide_report.py --program PROGRAM --version us --disc CUE --out build/catalog-us

Give the logs as arguments to read them again with no run. `--least 1` prints each line.

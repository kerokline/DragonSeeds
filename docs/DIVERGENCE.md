# Divergence ledger

Each place where the native build does not do what the retail game does on a
PS1. [`PLAN.md`](PLAN.md) (section 1) has the rule: a difference is permitted
only with an entry here. Add the entry in the same pull request as the change.

An entry gives the place, the disc, what the PS1 does, what the host does, the
effect on play, and the evidence. If the effect is not measured, the entry
says so.

The PS1 build does not change: `make` gives the retail bytes for all 8 images
of each disc with each change below ([`native-plan.md`](native-plan.md)).

## 1. Differences in behavior

| Place | Disc | On the PS1 | On the host | Effect on play |
|---|---|---|---|---|
| The time of game code and loads | US, JP | Game code and disc reads take time, so a pass can come later. | They take less time, so more passes fit in the same number of frames. The full prologue has 32 more passes. | The title comes later than in the emulator by 32 passes, and its glow has another phase. Measured against PCSX-Redux, not a PS1 (`native-plan.md`, "The CD audio, and the prologue"). |
| `Nursery_MakeDragon` (`src/job/sm/800D1F18.c`), US `0x800D1F18` | US, JP | The function writes nine values to `float v[8]`. The ninth goes over the saved `$s0`, so the caller gets a changed `$s0`. | The array has nine entries (`STAT_SLOTS`), so nothing else changes. | **Not measured.** Nobody examined what the caller does with `$s0` after the call. |
| Effect 3 of `0x8009FCE0` (`src/job/vs/8009FCE0.c`) | US, JP | A dead point has the number -1, and the code still moves it with the entry -1 of `gWaitPartSpeedScales`. That is a word of the object before it. | Another object is there, so the dead point moves in another way (`gWaitPartX`, `gWaitPartY`, `gWaitPartZ`). | None. The code does not draw a dead point, and it sets the place again before the point lives again (read in the C). Measured against PCSX-Redux (`native-plan.md`, "The compare of the game objects"). |
| `GsSortObject4` (`native/platform/libgs_3d.c`) | US, JP | The library also writes numbers of its own to the scratchpad. | The native function does not write them. | None seen in the recorded runs. No search for a reader of these numbers is recorded. |
| The time of a memory card command (`native/platform/libmcrd.c`) | US, JP | Which slot the driver visits next depends on the time of the loads. | The loads take less time, so a command can end one vertical blank sooner or later. | A menu that waits for the card can go on some passes sooner or later. The cards at the end are the same in all sectors but 63, which the format test writes. Measured against PCSX-Redux in the six two-player runs (`native-plan.md`, "The two-player modes"). |
| The buttons of port 2 (`native/platform/libpad.c`) | US, JP | The library stores the buttons of port 2 one vertical blank after those of port 1. A pass has two vertical blanks, so the game sees this only when the driver loses one. | The two ports come in the same vertical blank. | A button of player 2 can come one pass sooner than on the PS1, and `gRngSeed` then has another value. Seen one time in six runs (JP, wager battle, pass 2,392), against PCSX-Redux. |
| The order of the saves (`CardFile_InsertFolder`, `native/platform/card_file.c`) | US, JP | A card keeps its files in the order of their creation. | With the folder `saves/`, the files are in the order of their names at each start of the program. A card file (`--card1`) keeps its order. | A list of saves can have another order after a new start. The data of each save is the same (`native/tests/save_test.py`, 2026-12-24). |

### The rules that the player selects

These are intentional (the owner, 2026-12-25). Each one is off with the rules "original", which `--data`
and `--input` use. The launcher has the rules "recommended", and then all of them are on.
[`regions.md`](regions.md) ("One set of rules") has the design. Only `trade-music`, `dragon-names`,
`random-dragons` and `shared-names` change the US game.

| Rule (`include/rules.h`) | Disc | On the PS1 | On the host, with the rule | Effect on play |
|---|---|---|---|---|
| `caught-dragon`: `Forest_Run`, JP `0x800B3EAC`, and `Biobank_Cells` | JP | A caught dragon gets division 5 and rank 0. The Biobank can remake it as a usual dragon, and its tournament match does not load. | It gets division 3 and rank 5, and a take-out of a wild dragon does not arm the remake, as on US. | A caught dragon has a correct rank. A lost wild dragon does not come back. |
| `skip-logo`: `Movie_PlayLogo`, JP `0x800A5188` | JP | The movie plays to its end. | START or Circle ends it, and the screen is then clear, as on US. The movie reads the controller, so each of its frames is a pass of the main loop. | A shorter start. |
| `skip-demo`: `Battle_UpdateDemo`, JP `0x800BE248` | JP | Only START ends the demo battle. | Each button ends it, as on US. | None in the game. |
| `skip-ending`: `Ending_Run`, JP `0x800C2FCC` | JP | The ending has no skip. | Circle goes to the poster and completes it. START ends the scene. | None after the ending. |
| `wdc-lines`: `Tournament_Run`, JP `0x800AC284` | JP | A lost title defense always shows the line `0x35`. | It shows one of the lines `0x35` to `0x37`, as on US. | Text only. It uses one more random number, so later random results differ. |
| `trade-music`: `Trade_Exchange`, US `0x800A20F8` | US | A controller-disconnect pause during the exchange of a trade stops the music. The fade-out before it cleared bit 1 of `gSndActive`, so the return from the pause does not start the music again. The trade screen then has no music. | The game starts the sequence again immediately before the fade-in. | Sound only. With no pause, the sound has the same bytes with and without the rule. |
| `dragon-names`: `gRosterNames` of `JOB/SM.X` (US `0x800DFD50`) and `JOB/CM.X` (US `0x800A37A8`), and `gRosterNames` of `JOB/DM.X` | US | 432 dragons of the forest and of the team battle have only `WDC` and a number for a name. The other 32 have names all in capitals. | The loader puts the names of `native/data/wdc-names.json` in the rows ([`shared-names.md`](shared-names.md)). In the other 32 rows, only the first letter of each word is a capital letter, except in one abbreviation. | Text only. A caught dragon keeps its name in the save, also with the original rules later. |
| `random-dragons`: `Forest_Run`, US `0x800B5EDC`, `Forest_PickWildDragons`, US `0x800B8558`, `Team_Setup`, US `0x8009D950`, `Team_RunSetupPanel`, US `0x8009DF18`, and `Team_MakeFromCard`, US `0x8009F43C` | US, JP | The names of the save files on the card select the three wild dragons (slot 2) and each team (slots 1 and 2). With no save file, they are the dragons 0, 1 and 2. With no card in slot 2, there is no catch, and the team battle waits for a card. | When the card has no save of another game, or there is no card, the dragons are random: two different usual ones, and a special one in the third place. The game selects them one time for each visit to the forest and each start of the team menu. The catch and the team battle need no card. A card with a save of another game still selects the dragons as on the PS1. | The player can catch wild dragons, also a strong special one on each visit. It uses more random numbers, so later random results differ. The host of the forest still tells the player to use a card. |
| `shared-names`: `Breed_NameDragon`, US `0x800CE924`, JP `0x800CC2E8` | US, JP | The game compares the name of a new dragon with the eight lists of its own disc. The capital letters (US) or the kana set (JP) must be the same. Three names are in different lists on the two discs. | The names of the other disc also have an effect, in the letters of this game. Capital letters, the kana set and spaces are not important. The three names use the JP list ([`shared-names.md`](shared-names.md)). | More names change the growth rates of a new dragon. On US, Sony, Sega and Gon give other rates than on the PS1. The type, the text of the name and the dragons that the player already has do not change. |

The evidence is `native/tests/rules_test.py` (2026-12-25; `random-dragons` 2026-12-26; `shared-names` 2026-12-29), and for the retail side of `caught-dragon`
also PCSX-Redux ([`regions.md`](regions.md)).

### The wide picture

Intentional (the owner, 2026-12-26), and off with the default ratio, 4:3.
[`widescreen.md`](widescreen.md) has the design and the evidence (`native/tests/wide_test.py`).

| Place | Disc | On the PS1 | On the host, with a wide ratio | Effect on play |
|---|---|---|---|---|
| The battles (`JOB/VS.X`): `Battle_DrawArena`, US `0x800C276C`, `Battle_DrawArenaStrip`, US `0x800C4318`, and the GPU model | US, JP | The picture has 320 columns. | It has 32, 53 or 120 more columns at each side (16:10, 16:9 or 21:9). The arena, the models, the effects, the fades and the flash go there. The last line of the background goes on behind the end of the floor there. The 320 columns in the center are the same. | The player sees more of the arena. No rule, no time and no sound changes. |
| The scenes of the town (`JOB/SM.X`), with the map: each `_Run` function with `WIDE_SCENE`, and the functions that it draws with ([`widescreen.md`](widescreen.md), "The town") | US, JP | The persons, the menus and the texts are in the 320 columns. | They go to the left and the right edge of the wide picture, at most as far as with 16:9. On US, the rows of the dialogue are longer, and each page has the same words. The background stays in the center, and the sides are black. The blue panels of the map are blue there. | The player sees more of each room. No rule, no time and no sound changes. |
| The opening, the name entry and the scenes before and after the first battle: `NewGame_RunScenes`, US `0x800A35B4`, `Story_RunAfterBattle`, US `0x8009D748`, `Load_O1`, US `0x80014E6C`, `Battle_EndOnePlayer`, US `0x800BD314`, `StoryMode_EnterTown`, US `0x8001BAD0`, `Load_Sm`, US `0x800150E8`, and `Town_Load`, US `0x8009FEB8` | US, JP | The persons and the texts are in the 320 columns. The field of the first battle is a picture of 320 columns. | The persons and the texts go to the edges, as in the town. The host makes the sides of the field from the files of the player's disc before the battle. After the battle, it keeps the sides of the last picture of the battle. The name entry stays in the center. | The player sees more of the field. No rule, no time and no sound changes. |

### The smooth battles

Intentional, a trial (the owner, 2026-12-26), and off by default. [`frame-rate.md`](frame-rate.md), "The smooth
battles", has the design and the evidence (`native/tests/smooth_test.py`). The section "The smooth scenes" there has the
same for the other scenes (2026-12-27, `native/tests/smooth_scenes_test.py`).

| Place | Disc | On the PS1 | On the host, with the option | Effect on play |
|---|---|---|---|---|
| The battles (`JOB/VS.X`): `Battle_RunFrame`, US `0x800B9644`, `Fighter_DrawBoth`, US `0x800BFFF4`, the functions that draw the effects, US `0x8009FCE0` and `0x800B06F4` to `0x800B7C54`, `Hud_Draw`, US `0x800C1594`, `Fx_UpdateScreenFlash`, US `0x800C3E58`, and `Fade_Update` of the exe, US `0x80014790` | US, JP | The screen shows each picture for two vertical blanks, and for three in the evade. | The second vertical blank shows a picture between this one and the next one. The fighters, the effects, the camera, the arena, the bar of a hit, the flash and the fade are halfway in it. In the evade, the second and the third vertical blank show pictures at one third and two thirds of the way. The cuts of the camera have none. | The movement is smoother. No rule, no time and no sound changes, and the memory of the game is the same. |
| The prologue (`src/job/dm/800A718C.c`), the muscle and the special training (`src/job/sm/800DB6F4.c`, `800D71EC.c`), the row of tanks of the breeding (`800D49EC.c`), the other scenes of the town, the new game, the records, the ending, the title, the load and the save of a game, the two-player modes and the card panels (each function with `SMOOTH_SCENE`, [`frame-rate.md`](frame-rate.md), "The smooth scenes", with `Portrait_Draw` and `Menu_DrawChoiceBox` of the exe) | US, JP | The screen shows each picture for two vertical blanks, with each part at a full pixel. | The two vertical blanks show two pictures with 4 times the width and 4 times the height: the picture of the game, and the one halfway to the next. The slow parts are at a part of a pixel. The dragon and the shot of the special training have finer edges than on the PS1. | As above. |

### The resolution

Intentional, a trial (the owner, 2026-12-27), and off by default (1x). [`frame-rate.md`](frame-rate.md), "The resolution", has the
design and the evidence (`native/tests/resolution_test.py`).

| Place | Disc | On the PS1 | On the host, with 2x to 9x | Effect on play |
|---|---|---|---|---|
| The battles, the prologue, the new game, the two training games, the scenes of the town and the card panels (the functions of "The smooth battles", above) | US, JP | The picture has 240 lines. The points of the models are at full pixels. | The picture has 480 to 2,160 lines. The points of the models and of the floor are at a part of a pixel. If a picture is late, the last one stays for 4 vertical blanks at most. The graphics card can draw these pictures ([`frame-rate.md`](frame-rate.md), "The renderer on the graphics card"). Some pixels at the edges are then different from those of the processor. | The models have finer edges. No rule, no time and no sound changes, and the memory of the game is the same. |

### The double speed

Intentional (the owner, 2026-12-28), and off at each start. A key (F1) or a controller button turns it on and off. [`double-speed.md`](double-speed.md) has
the design and the evidence (`native/tests/double_speed_test.py`).

| Place | Disc | On the PS1 | On the host, at double speed | Effect on play |
|---|---|---|---|---|
| The frame clock, the window and the CD drive (`native/platform/frame_clock.c`, `window.c`, `libcd.c`) | US, JP | The screen shows 59.8 frames in one second. | It shows two times as many. The sound chip, LIBSND and the music from the disc go on in each second frame only, so the sound keeps its speed. The movies have their normal speed. The smooth pictures stop. | The player has half of the time for each action. The memory of the game is the same, but not the place of the music on the disc (`gXaPosition`). |
| The end of the prologue: `Prologue_Run`, US `0x800A718C` | US, JP | It ends when its music ends. | Its timer ends it, before the end of the music. | The title comes 15 passes later (measured). Random results after it can differ. |

### The screen sync

Intentional (the owner asked for the option, 2026-12-29). "Screen sync" of the launcher and `--screen-sync` select it, and VSync is the default.
[`performance.md`](performance.md) has the design and the measurements.

| Place | Disc | On the PS1 | On the host, with VSync | Effect on play |
|---|---|---|---|---|
| The time of a vertical blank (`ReadScreen` and `FollowScreen`, `window.c`) | US, JP | The game has 59.826 vertical blanks in one second. | On Windows, the game follows a screen that has 1 % of difference at most. With 60 Hz, it is 0.3 % faster, and the sound too. Mailbox and Immediate keep 59.826. | None that a player can see. The memory of the game is the same. |

## 2. Defects of the retail C that the host form avoids

The PS1 result is defined by its compiler or its memory layout. The host form
gives that same result, so play does not change.

| Place | Disc | The defect | The host form |
|---|---|---|---|
| `gNurseryBoosts` (`src/job/sm/sm.h`) | US, JP | Two objects are read as one array, and the loop reads entry 2 before it tests the limit. | One array of three entries, `gNurseryBoostsHost`. |
| `STATUS_LABEL_JP` (`src/job/sm/sm.h`), used in `800A1E58.c` and `800B816C.c` | JP | `gStatusUnits[2]` is read as 6 entries, into the next object, `gStatusUnitsRest`. | The macro selects the correct object. GCC puts 4 bytes between the two (`nm`, 2026-12-24). |
| `Tournament_Run` (`WDC_WEIGHT_SPREAD`, `src/job/sm/sm.h`) | US, JP | The WDC bout of state 30 reads row 5 of `gTournamentStatSpread`, which has 4 rows. The number is a part of the weight of the opponent. | The macro reads the same two bytes of `gTournamentArenas`, the object after the table. |
| `Wager_Run` (`WAGER_LOST_SPRITE`, `src/job/sm/sm.h`) | US, JP | It writes two colors of `gSprites[13]` to `[15]`, and the array has 10 entries. The bytes go into `gCardFileInfo` (`0x800922F0`), the list of the card files (US), or `gCdToc`, the table of contents of the disc (JP). | The macro writes the same bytes of the same object. |
| `Battle_EndTwoPlayerWin` (`END_FX_SEQ`, `src/job/vs/vs.h`) | US | It writes `gFxSeq[2]` or `[3]`, and the array has 2 entries. The number goes into `gCamSwing.unk0`, an angle of the camera. | The macro writes the same half of `gCamSwing.unk0`. |
| `Fx_DrawShotLarge` (`MESH_QP`, `src/job/vs/vs.h`) | US, JP | It reads `gShotLargeMeshes[4].qp[idx]`, and that pointer is null. The PS1 reads a word at the start of the RAM. The entry has 0 quads (`gShotAquaLargeQuadCount`), so nothing uses the word. | The macro gives 0 for a null pointer. |
| `Fx_DrawShotLarge` (`SHOT_LARGE_*`, `src/job/vs/vs.h`) | US, JP | The shot number can be 6 to 8, and `gShotLargeReach`, `gShotLargeHeadLights` and `gShotLargeBeamLights` have 6 entries. The PS1 reads the numbers in the object after each table. | The macros read the same bytes of the same objects. |
| `Dlg_DrawText` (`DLG_NEXT_PAGE`, `src/job/sm/sm.h`) | US | It reads the first glyph of the next page. `gForestTopicText`, a text of the forest, has one page and no row after it. The PS1 reads two bytes between two objects, and they are 0. | The macro gives 0 there. |
| `Dragon_ApplyGrowth` (`WEIGHT_QUOTIENT`, `src/job/sm/sm.h`) | US, JP | It divides by the weight of a dragon with its gear, also for the empty slot of the Nursery. After the player takes the dragon from there, that weight is 0. The `div` of the PS1 then gives -1, and the function changes it to 0. A host stops the program. | The macro gives the result of the PS1. |
| `Biobank_DrawRemake` (`src/job/sm/800D6158.c`) | US, JP | It sets the tag and the code of the local polygon `p` only in its first call. On the PS1 the stack keeps them for the later calls. | The host sets them in each call. |
| Two VS functions and six step tables of SM (`PS1_INDEX`, `include/ps1_addr.h`) | US, JP | A number with a flag in bit 31 is an index. A PS1 address of 32 bits drops the flag. | The macro removes the flag. |
| Ten functions (`PS1_PARAM`, `PS1_ARG`, `include/ps1_addr.h`) | US, JP | A declaration is narrower than the function. | The host uses the type of the function, and cuts the value as the PS1 caller does. |

The evidence for the rows of `WDC_WEIGHT_SPREAD` and `WAGER_LOST_SPRITE` is the C and the
addresses of the objects on each disc (2026-12-24). Now `wdc-us.txt` and `wdc-jp.txt` go to
the first place, and `bets-us.txt` and `bets-jp.txt` to the second. The objects agree with
PCSX-Redux in each compared pass, except for differences of time (2026-12-24). The evidence for
`END_FX_SEQ` was the C and the addresses too. Now the US team battle and the US wager battle go there, with `gFxSeq[2]`, and
`gCamSwing` agrees with PCSX-Redux in each compared pass (2026-12-24).

The evidence for the row of `MESH_QP` is a run (2026-12-24): the US team battle stopped the
native program at this read. With the macro, the battle agrees with PCSX-Redux.

The evidence for the row of `SHOT_LARGE_*` is a run (2026-12-24): `wdc-us.txt` draws the shot 8
from pass 1,924. In each pass from 1,915 to 1,990, all packets agree with PCSX-Redux. No run
drew the shots 6 and 7, and no JP run went there. For them the evidence is the C and the
addresses.

The evidence for the row of `Biobank_DrawRemake` is a run (2026-12-24): the native program stopped
in the remake on the two discs, with the GPU command `0xFF`. In PCSX-Redux (JP), all 7,008
polygons of the effect had the tag `0x09000000` and the code `0x2C`, the values of the first call.

The evidence for the row of `DLG_NEXT_PAGE` is the memory of PCSX-Redux (US, 2026-12-24): the
two bytes at `0x800F1DE6` are 0 while the town is loaded (`shops-us.txt`). `forest-us.txt` shows
the text, and it agrees with PCSX-Redux. JP has one more row, so it has no such read.

The evidence for the row of `WEIGHT_QUOTIENT` is a run too (2026-12-24): `nursery-us.txt` and
`nursery-jp.txt` stopped the native program at this `div`. The retail code has no test and no
trap around it (`div`, `mflo`, `bgez`, US object of `800BE048.c`). With the macro, the two runs
go to their end, and the card and the save agree with PCSX-Redux.

The evidence for the other rows is in `native-plan.md`, "The 3D functions, and the
battles". The runs there have the same GPU words as PCSX-Redux.

**An open point.** The first two rows, `STAT_SLOTS` above, and the later macros use
`#ifdef PSX` in game code. The seam rules in `PLAN.md` (section 4) permit only
`AVOID_UB` there. The owner permitted the three changes (2026-12-23), but
not the name of the conditional.

## 3. What is not in this ledger

- **A difference from the emulator only.** PCSX-Redux is not a PS1. The known
  differences in dither, reverb and the end of a CD sound are in
  `native-plan.md`. A measurement on a PS1 can move one of them here.
- **A stop.** A platform function that gets a case that it does not have stops
  the program with a message. That is not a silent difference.

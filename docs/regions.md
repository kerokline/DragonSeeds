# How the JP game and the US game differ

Status: **measured** 2026-12-25 on both discs (US `SLUS_007.34`, JP
`SLPS_015.14`), by a read of the `VERSION_JP` and `VERSION_US` conditionals of
the matched C. The section about a caught dragon also has runs of PCSX-Redux. A
line that says more than the C shows is marked **inferred**.

This page tells what the differences do. [`discs.md`](discs.md) has the files,
the function counts and the compilers.

All 534 JP game functions have a US twin. 9 functions are on US only (see "The
US-only functions"). Most of the conditionals are for text layout, buttons, or
the US pause. Some only steer the compiler. Few of them change play.

To find the conditionals:

```
git grep -nE '#\s*(if|ifdef|ifndef|elif).*VERSION_(JP|US)' -- src include
python tools/match/pairs.py --counts
```

An address without a disc name is a US address.

## Play and game flow

| Subject | US | JP | Function (US, JP) |
|---|---|---|---|
| A caught wild dragon | Record offsets `0x2A` and `0x2B` (division, best rank) become 3 and 5, as for a new dragon | `0x2A` becomes 5, and `0x2B` stays 0. See the next section | `Forest_Run` (`0x800B5EDC`, `0x800B3EAC`), [source](../src/job/sm/800B5EDC.c) |
| The numbers of the forest card | `gForestProductIds` has 32 numbers | It has 32 other numbers, so the same card can give other dragons | `Forest_PickWildDragons` (`0x800B8558`, `0x800B62DC`), [source](../src/job/sm/800B8558.c) |
| The breeding phrase | Each phrase is accepted | A phrase in `gBreedRefusedPhrases` (365 numbers, JP `0x8009C924`) is refused, and the player selects again ([`breeding.md`](breeding.md), "The phrases that JP refuses") | `Breed_PhraseSelect` (`0x800CD6C4`, `0x800CAE80`), [source](../src/job/sm/800CD6C4.c) |
| The name lists of a new dragon | 100 names. The check compares 10 codes | 226 names. The check compares 6 codes. The effects are the same ([`breeding.md`](breeding.md)) | `Breed_NameDragon` (`0x800CE924`, `0x800CC2E8`), [source](../src/job/sm/800CE924.c) |
| A change of weapon in the storage | A dialog comes before the change, and another dialog tells of a refusal | The change comes at once. A refusal has a sound only | `WeaponStorage_Run` (`0x800A32D4`, `0x800A1CC8`), [source](../src/job/sm/800A32D4.c) |
| A change of reflector in the storage | The same | The same | `ReflectorStorage_Run` (`0x800A4D80`, `0x800A34F0`), [source](../src/job/sm/800A4D80.c) |
| Commands in a battle | Each player has one of four button layouts (`gOptions.unk4`) | One layout for the two players. SELECT shows or hides a help panel, and the first battle of a new game (mode 0) starts with it | `Battle_EnterCommands` (`0x800BA3B4`, `0x800B84B0`), [source](../src/job/vs/800BA3B4.c); `Battle_Init`, [source](../src/job/vs/800BEA9C.c) |
| The text after a lost WDC title defense | One of three texts, at random | Always the first one | `Tournament_Run` (`0x800ADF18`, `0x800AC284`), [source](../src/job/sm/800ADF18.c) |
| The title menu | Triangle goes back to the title screen | No such button | `Title_Menu`, [source](../src/job/dm/8009E908.c) |
| The logo movie | START or Cross stops it | It plays to its end | `Movie_PlayLogo` (`0x800A6DF0`, `0x800A5188`), [source](../src/job/dm/800A6DF0.c) |
| The demo battle | Each button stops it | Only START stops it | `Battle_UpdateDemo` (`0x800BFEB8`, `0x800BE248`), [source](../src/job/vs/800BFEB8.c) |
| The ending | Cross goes forward to the poster, and START ends the scene | No skip. Circle ends the scene when the poster is complete | `Ending_Run` (`0x800C566C`, `0x800C2FCC`), [source](../src/job/sm/800C566C.c) |

### The division of a caught dragon on JP

JP writes the value 5 to `0x2A`, and US writes 5 to `0x2B`. A value of 5 in
`0x2B` means "no rank", and `0x2A` has only the values 0 to 3
([`tournament.md`](tournament.md)). `Forest_Run` clears the record first, so
`0x2B` is 0 on JP. The Nursery writes 3 and 5 on both discs
([source](../src/job/sm/800D1F18.c)).

**measured** (JP disc in PCSX-Redux, 2026-12-25): JP has a defect here. Such a
dragon can go into the tournament, and the match then does not load.

1. **The catch.** After the catch of `native/tests/forest-jp.txt`, the record
   has the marker 2 (wild), the division 5 and the rank 0.
2. **The usual way is closed.** `Tournament_Run` refuses a dragon with the
   marker 2, on both discs.
3. **The way around it.** The Biobank can make a lost dragon again (the
   remake, [`biobank.md`](biobank.md)), and the remake sets the marker to 1.
   On US, a take-out arms the remake only for a dragon with the marker 1. JP has
   no such test ([source](../src/job/sm/800CFCA4.c)). A run took a wild dragon
   out of the cell B, and `gBiobankLastCell` became 2. After the loss of the
   dragon and a remake, the record in the cell had the marker 1, the division 5
   and the rank 0.
4. **The loss.** The Wager Place accepts a wild dragon. A run with a dragon of
   marker 2, division 5 and rank 0 lost the battle there, and slot 0 was then
   empty.
5. **The tournament.** A run with a dragon of marker 1, division 5 and rank 0
   selected division 4 and rank 4. `gTournamentPrizes` has only the rows 0 to 3,
   so the prize came from the bytes after it: 20,496. The battle did not start in
   the time of the run. The emulator reported a read from an address that is not
   there, and the disc reads tried again and again.

These were separate runs. The cards had changed bytes, to start near each step.
In the run of step 3, a script changed the marker, the division and the rank of
the active dragon, so that it could go into the tournament and die there. No run
did all the steps with one dragon. The rule `caught-dragon` corrects the two
places ("One set of rules").

## The pause

The two discs have a pause in a battle. Only US has a pause for the full game.

**US only.** The main loop calls `Pad_DisconnectPause` (`0x80013B54`) in each
pass. It tests the controllers and can stop the game with a menu
([`modes.md`](modes.md)). The result is `gPadPaused`. "Quit" sets
`gSoftReset`, and `Game_Main` then goes back to the start of the game
([source](../src/main/80012F08.c)).

- The frame counter, the fades, the models, the timers of the menus and the
  battle effects stop when `gPadPaused` is not 0. Many of the small conditionals
  are only this test.
- `Snd_UpdatePause` stops the sound and starts it again. `gSndActive` records
  what played, so the sound functions have more statements on US
  ("What `gSndActive` records").
- Each overlay loader writes `gPadCheckMode`, which tells the pause what to test.
- `Card_RunLoadPanel` and `Card_RunSavePanel` keep the draw flags of the last
  frame in `gCardPanelFlags`, so the panel stays on the screen.
- `Battle_RunFrame` has one more battle phase, 8 (`Battle_PadPause`).

**START in a battle** (`Battle_PauseMenu`, `0x800BE954`, JP `0x800BCB08`,
[source](../src/job/vs/800BE954.c)):

| Mode | US | JP |
|---|---|---|
| 0, the first battle of a new game | The menu with "go on" and "quit" of `Pad_DisconnectPause` | Nothing: `Battle_EnterCommands` does not test START in this mode |
| 1 and 2, a battle from the town and two players | The page "give up" of the option menu | The main page of the option menu. The player can give up, or change the battle options and the sound options |
| 3, the demo battle | No buttons | No buttons |

[`battle-systems.md`](battle-systems.md) has the modes. The demo battle has its own
test for the buttons that stop it (`Battle_UpdateDemo`).

### What `gSndActive` records

Status: **measured** 2026-12-25 in PCSX-Redux on the US disc, with
`tools/native/sound_state_record.lua`. The script compares `gSndActive`
(`0x800884DC`) with the sequence in LIBSND, the notes that LIBSND starts, and the CD
drive of the emulator. Six runs gave 4,902 samples, one each 15 vertical blanks: no
input, `story-us`, `breeding-us`, and `trade-us` with and without a pause.

Bit 0 is the CD stream, and bit 1 is the music. Each bit holds the last order of the
game, and not the state of the sound. The two agree in these cases:

- **A stream.** `Snd_PlayXa` sets bit 0. `Snd_StopXa` clears it, also when
  `Snd_UpdateXa` finds the end of the stream (the prologue and the two words of the
  breeding).
- **The music.** `Snd_PlayBgm` sets bit 1. `Snd_PauseBgm` clears it.
- **A pause.** It clears the two bits, and all sound stops. The return starts only the
  parts that played: the stream, the music, or the two together.

The music does not end by itself. `Snd_PlayBgm` is the only function that starts a new
sequence, and it always asks for endless repeat (**read**).

They differ in 706 samples:

| Case | Flag | What plays | Samples |
|---|---|---|---|
| The opening movie | 0 | The movie has its own stream and does not use the `Snd_` functions | 97 |
| A stream starts or stops | New value | The drive follows some vertical blanks later | 11 |
| A fade-out of the music | Bit 1 clears when the fade starts | The music, until the fade ends. Then the sequence goes on with volume 0 | 16 |
| The second prologue, after the demo battle | 3 | The stream only. `Title_Run` calls `Snd_ResumeBgm`, but the old fade-out in LIBSND is still on and sets the volume to 0 again | 438 |
| After a pause in the exchange of a trade | 2 | Nothing | 144 |

**The last case is a defect of the US game.** The exchange fades the music out, and bit 1
clears. A pause then stops the sequence, and the return does not start it again. After
the exchange, `Snd_FadeBgm` fades the music in and sets bit 1, but the sequence stays
stopped. In the run, LIBSND started no note from there to the end of the trade screen.
Without the pause, it started 1,128 notes there. The player hears only the sound
effects. A second pause starts the music again. `Trade_Exchange` has the only
fade-in of the game, so no other place has this defect (**read**).

The script makes the pause: it writes "no controller" to `gPadTypes` (`0x8005AC50`), and then
presses START. No controller was removed in the emulator. The pause of START in the first battle
(`story-us`) needs no write.

**JP does not have the flag.** No JP code reads or writes it, because each use is in a US-only
conditional (**read**). Only the pause of the full game reads it, and JP has no such
pause. So the player of JP loses nothing more than that pause, and JP cannot have the
defect of the trade.

## The option menu

US has 6 pages and JP has 4 (`gOptMenuPageFuncs`). The two pages of the button layouts,
`OptMenu_KeyPickPlayer` and `OptMenu_KeyConfig`, are on US only. The battle page
and the sound page have a line to go back on US only. `OptMenu_Run`
([source](../src/main/8001BF7C.c)) and `OptMenu_Main`
([source](../src/main/8001C25C.c)) have a separate body for each disc.
`GameOptions` is 8 bytes on US and 4 on JP.

## The buttons

| Work, in `JOB/SM.X` | US | JP |
|---|---|---|
| OK (`SM_PAD_OK`) | Cross, `0x40` | Circle, `0x20` |
| Back (`SM_PAD_BACK`) | Triangle, `0x10` | Cross, `0x40` |
| Close a text (`SM_PAD_CLOSE`) | Square, `0x80` | Circle or Cross, `0x60` |

The masks are in [`sm.h`](../src/job/sm/sm.h). The names of the buttons come from
the usual PsyQ pad bits (**inferred**).

US has a separate close button, so many shop and Lab functions have other
branches there. On JP, OK and back do that work. US also draws a line of button
help in the shops and the Lab (`Shop_DrawButtonHelp`, `0x800D70C4`).

## The text

JP glyphs are 12 to 16 pixels wide, and US glyphs are 8. So the number of glyphs
and each x position differ in most functions that draw text.

| Item | US | JP |
|---|---|---|
| Glyphs of a dragon name | 10 | 6 |
| Columns of the text box (`DLG_COLS`) | 19 | 13 |
| Character grids for the entry of a name (`NAME_GRIDS`) | 1 | 3 |

- `Text_DrawGlyph` ([source](../src/main/8001B3FC.c)) and `Text_DrawGlyphOt2`
  skip the code `0xFA0` on US, and draw codes from `0x5AD` 2 pixels lower. JP
  draws each code directly.
- `Dlg_DrawText` gets a position in the text on JP, for a change of color. US
  gives -1 at most of these places.
- US draws an icon when a text has one more page. JP does so at fewer places.
- The town map and the rest scene show the date in different layouts
  ([source](../src/job/sm/800A0040.c), [source](../src/job/sm/800A7800.c)).

These functions have a separate body for each disc, for the screen and the
buttons:

| Function | Source |
|---|---|
| `Title_Menu`, `Title_Options` | [8009E908.c](../src/job/dm/8009E908.c), [8009F658.c](../src/job/dm/8009F658.c) |
| `LoadGame_DrawSaveInfo` | [800A32A4.c](../src/job/dm/800A32A4.c) |
| `NameEntry_Run` (DM), `NameEntry_Update` (SM) | [800A5D00.c](../src/job/dm/800A5D00.c), [800BCF50.c](../src/job/sm/800BCF50.c) |
| `Save_DrawFileInfo` | [800AACB0.c](../src/job/sm/800AACB0.c) |
| `Tournament_DrawPanel` | [800B4E2C.c](../src/job/sm/800B4E2C.c) |
| `Breed_PickSpecies` | [800CD150.c](../src/job/sm/800CD150.c) |
| `Nursery_MakeDragon` | [800D1F18.c](../src/job/sm/800D1F18.c) |
| `MuscleTraining_Run` | [800D71EC.c](../src/job/sm/800D71EC.c) |
| `Card_DrawSaveInfo`, `Dragon_DrawName`, `Dragon_DrawStats` (TM) | [800A55A0.c](../src/job/tm/800A55A0.c), [800A58EC.c](../src/job/tm/800A58EC.c), [800A5B94.c](../src/job/tm/800A5B94.c) |
| `Card_DrawSaveInfo`, `Dragon_DrawName` (VM) | [800A7CC8.c](../src/job/vm/800A7CC8.c), [800A8014.c](../src/job/vm/800A8014.c) |

## The save

The save of one disc does not have the layout of the other disc
([`exe_types.h`](../include/exe_types.h), [`save.md`](save.md)).

| Item | US | JP |
|---|---|---|
| `SaveData` | `0x1000` | `0xD80` |
| `DragonRec` | `0x82` | `0x72` |
| `ChampRec` | `0x38` | `0x24` |

## The numbers of the game

`stats.json` has the tables that the data pass tagged as numbers of the game
([`native-data.md`](native-data.md)). Measured 2026-12-25 with a compare of
`build/us/native/data/stats.json` and `build/jp/native/data/stats.json`:

- 62 objects have the same values.
- 3 objects differ, and all are lists of product numbers: `gForestProductIds`
  (SM), and `gRosterProductIds` in CM and in DM.
- 1 object is on JP only: `gBreedRefusedPhrases`.

`ai.json` (8 objects) is also the same. The other groups were counted only.
Most differences there are in the text, the names and the layout. Two sound
objects also differ: `gSeTones` and `gXaLengths`.

## The US-only functions

| Image | Function | Address |
|---|---|---|
| exe | `Pad_DisconnectPause` | `0x80013B54` |
| exe | `Pad_SetPauseSprite` | `0x80014C84` |
| exe | `Snd_UpdatePause` | `0x80014D7C` |
| exe | `Pad_OpenPauseMenu` | `0x80014E48` |
| exe | `OptMenu_KeyPickPlayer` | `0x8001D180` |
| exe | `OptMenu_KeyConfig` | `0x8001D454` |
| SM | `Shop_DrawButtonHelp` | `0x800D70C4` |
| VS | `Fx_InitShotRings` | `0x800AE9E0` |
| VS | `Battle_PadPause` | `0x800C46F4` |

JP has the body of `Fx_InitShotRings` in its callers. So this one is not a
difference in what the game does.

## One set of rules

The owner decided (2026-12-25): the native build keeps the retail game of each
disc, and it can also use the better form of a difference on the two discs. The
player selects this in the launcher. A rule can also correct a defect of one disc
(owner, 2026-12-25): `trade-music` is the first one.

- **Original**: each disc plays as it did on the PS1.
- **Recommended**: all rules of the table are on. This is the default of the
  launcher.

| Rule | What it does | What changes on JP | On US |
|---|---|---|---|
| `caught-dragon` | A caught dragon gets division 3 and rank 5, and a wild dragon does not arm the remake | `Forest_Run`, `Biobank_Cells` | No change: US does this |
| `skip-logo` | START or the confirm button ends the logo movie | `Movie_PlayLogo` | No change |
| `skip-demo` | Each button ends the demo battle | `Battle_UpdateDemo` | No change |
| `skip-ending` | The confirm button goes to the poster, and START ends the scene | `Ending_Run` | No change |
| `wdc-lines` | A lost title defense shows one of three lines. JP has the texts of all three | `Tournament_Run` | No change |
| `trade-music` | A controller-disconnect pause during the exchange of a trade does not end the music | No change: JP has no such pause | `Trade_Exchange` |
| `dragon-names` | A dragon of the forest or of the team battle has a real name, not `WDC` and a number, and no name is all in capitals ([`shared-names.md`](shared-names.md)) | No change: JP has real names | The loader (`native/platform/wdc_names.c`), not the game C |
| `random-dragons` | When no memory card has a save of another game, the forest and the two teams of the team battle have random dragons: two usual ones and a special one | `Forest_Run`, `Forest_PickWildDragons`, `Team_Setup`, `Team_RunSetupPanel`, `Team_MakeFromCard` | The same functions |
| `shared-names` | A name has the same effect on the growth of a new dragon in the two games. Capital letters, the kana set and spaces are not important ([`shared-names.md`](shared-names.md)) | `Breed_NameDragon` | The same function |

The confirm button is Circle on JP and Cross on US.

[`include/rules.h`](../include/rules.h) has the rules. In the game C, `RULE` selects
one of two values, and `RULE_DO` is code for a rule. In the PS1 build, `RULE` is the
retail value and `RULE_DO` is nothing, so `make` still gives the retail bytes.
`--rules` selects the rules for one run. With `--data` or `--input`, the rules are
original, so a compare with PCSX-Redux needs no option.

**measured** (2026-12-25): `native/tests/rules_test.py` plays the same buttons with
and without each rule of JP, and with and without `trade-music` and `dragon-names` on US. On US, all rules together, without
`dragon-names`, change no byte of the game objects in the menus. With the original rules, no picture of the 54 saved runs differs
from PCSX-Redux outside the limits of the compare. [`DIVERGENCE.md`](DIVERGENCE.md) has the entry of each rule.

**measured** (2026-12-26): `rules_test.py --dragons` tests `random-dragons` on the two discs
([`forest.md`](forest.md), "Random dragons in the native build").

**measured** (2026-12-29): `rules_test.py --names` tests `shared-names` on the two discs
([`shared-names.md`](shared-names.md), "The check").

To add a rule: a name in `include/rules.h` and in
`native/platform/rule_select.c`, the use in the game C, a test, and an entry in
the ledger.

**Later.** These can become rules too: the way back to the title from the title
menu, the messages for a refused exchange of gear, the button layouts, the SELECT
help panel, and the game-wide pause on JP. The last one is large. Two ideas of the
owner need a design first ([`HANDOFF.md`](HANDOFF.md), "One game from two discs").

## The native build

The native program has the game C two times: one copy with `VERSION_US` and one
with `VERSION_JP` (`GAME_DISCS`, [`CMakeLists.txt`](../native/CMakeLists.txt)). The
disc of the player, or `--game us|jp`, selects one. The platform layer asks
`Version_IsJp()` when the program runs.

So the selection of the language in the launcher ([`launcher.md`](launcher.md),
"The selection of the language") also selects each difference on this page.

## Not checked

- One run on JP from the catch to the tournament, with one dragon.
- What the differences in the two sound objects do.
- The conditionals that only steer the compiler are not listed. See
  [`refactor-targets.md`](refactor-targets.md).

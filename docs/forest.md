# The forest: wild dragons and release

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`Forest_Run` (`JOB/SM.X`, US `0x800B5EDC`-`0x800B816B`) and the matched C of its
callees. `Forest_Run` is C since round 14: `src/job/sm/800B5EDC.c`. Lines marked **inferred** or **guess**
are not measured. All addresses are US. An SM address is valid in SM only.

The text lines were decoded with `tools/glyphtext.py` and the US code map
([`text.md`](text.md)). This doc says what a line is about. It does not
quote it.

## Summary

- The forest has a host, a menu and four actions: release the current
  dragon, catch a wild dragon, ask a question, and leave.
- The game does **not** make a wild dragon at random. It reads the
  directory of the memory card in slot 2. The names of the save files on
  that card select three wild dragons from a fixed list of 464.
- 32 of the 464 dragons are special. Each one belongs to one product
  number. When the card holds a save file of that product, the third of
  the three dragons is the special one.
- A caught dragon goes into the first empty Biobank cell. Its record is
  copied from two tables. It has no growth rates and no WISDOM, and its
  record marker is 2, not 1.
- Release clears the record of the current dragon. Nothing else happens.

## The state machine

The scene state is `D_8010D1FC` (`gSceneState[1]`). The matched
`ForestFarewell_Run` (scene 18, `src/job/sm/800B88F8.c`) uses the same word.
A jump table `jtbl_8009DE80` (24 entries, `.rodata`) selects the state. A
state of 24 or more leaves the scene. The catch has a second state word,
`D_8010D204` (`gSceneState[3]`), with a jump table `jtbl_8009DEE0` (16
entries). Out of that range, the catch goes back to state 4.

The setup (when `D_8008A77A` is not 0) is the same as in
`ForestFarewell_Run`. It loads the forest file `gForestPicturesFile`, clears
`D_8010D230[0..14]`, sets the sprites, and sets `gCardPort[0].unk1C` and
`gCardPort[1].unk1C` to 8. `ForestFarewell_Run` does not set these two.

| State | Address | What it does | Next |
|---|---|---|---|
| 0 | `0x800B61F0` | Fade in. Start the host slide (`D_8010D230[0]` = `0xB0`) | 1 |
| 1 | `0x800B6234` | Each frame, call `Card_Probe(1)` and keep the result in `D_8010D258`. Slide the host in, 16 pixels each frame. Wait 30 frames, a non-zero card result, and the end of the slide. Then work out the menu kind (see "The menu") | 2 |
| 2 | `0x800B63CC` | Select the greeting (see "The greeting") | 3 |
| 3 | `0x800B644C` | Show the greeting. Wait for the close button (`0x80`) | 4 |
| 4-5 | `0x800B6518`, `0x800B656C` | Open the menu of the current kind (10 frames) | 6 |
| 6-7 | `0x800B660C`, `0x800B6634` | The menu. Up and down move the cursor `D_8010D200` and wrap. Confirm goes to the state in the next-state table. Cancel goes to 8 | 8, 10, 16, 22 |
| 8-9 | `0x800B684C`, `0x800B686C` | A goodbye line, then fade out | 100 |
| 10-13 | `0x800B693C`-`0x800B6A9C` | "What would you like to know": a menu of 4 topics. Cancel goes back to 4 | 14 |
| 14-15 | `0x800B6C78`, `0x800B6CA4` | Show the topic. Close goes back to 10 | 10 |
| 16-17 | `0x800B6D7C`, `0x800B6DAC` | The release talk and a yes/no choice (`D_8010D244`) | 18 (yes), 20 (no or cancel) |
| 18-19 | `0x800B6EE8`, `0x800B6F0C` | The release (see "Release") | 4 |
| 20-21 | `0x800B6FE8`, `0x800B7008` | A line that asks the player to come back when ready | 4 |
| 22 | `0x800B70B4` | `Forest_PickWildDragons(1, D_8010D258)` selects the three wild dragons | 23 |
| 23 | `0x800B70EC` | The catch, with its own sub-states (below) | 4 |
| 100 | `0x800B80C0` | Call `Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0)`: one 3-hour step. Then go to scene 1, the town map (`gSmScene` (`0x8008A778`) = `0x10001`) | |

In state 14, the function stores `Rng_Range(5)` to `D_8010D234`. No code
in the function reads that value before state 2 sets it again.

### The catch sub-states

| Sub-state | Address | What it does |
|---|---|---|
| 0-1 | `0x800B7150`, `0x800B7170` | A line about attracting dragons |
| 2-3 | `0x800B71E8`, `0x800B7224` | Fade in to the three dragons. Draw a panel for each: the species name, and the type name. The cursor `gForestWildCursor` (0 to 2) moves with the pad and wraps. Confirm goes to 4. Cancel sets the state to 4 (the menu) |
| 4-5 | `0x800B75A8`, `0x800B75D8` | Fade out |
| 6 | `0x800B7770` | Copy the six values of the selected dragon to `D_8010D23C`-`D_8010D250`. Load the model (see "The model"). Fade in |
| 7 | `0x800B7A30` | Wait for the fade. Draw the status panel `Forest_DrawWildStatus(0xA0, 0x18)` |
| 8-9 | `0x800B7A60`, `0x800B7AB0` | Ask "this dragon?" with a yes/no choice (`D_8010D234`). Yes goes to 10. No or cancel sets `D_8010D25C` to 1 and goes to 14 |
| 10-11 | `0x800B7BCC`, `0x800B7BF4` | A line that the dragon goes to the Biobank. On close, write the record (see "The record of a wild dragon") |
| 12-13 | `0x800B7F28`, `0x800B7F58` | Fade out. Then sub-state 100, so the scene goes back to the menu |
| 14-15 | `0x800B7F9C`, `0x800B7FCC` | Fade out. Then sub-state 2: the three dragons again |

## The menu

State 1 sets two bits in `D_8010D228`:

- Bit 0: there is no dragon to release. It is set when record slot 0
  (`0x80084670`) has offset `0x00` equal to 0, or offset `0x03` equal to 0.
- Bit 1: the player cannot catch a dragon. The rule is below.

The catch is possible only when all of these are true (`0x800B6360`-`0x800B63C4`):

1. The card result `D_8010D258` is 1.
2. One of record slots 1 to 16 has offset `0x00` equal to 0. These slots
   are the 16 Biobank cells ([`biobank.md`](biobank.md)).
3. Bit 3 of the save halfword at `0xC4E` is set, **or** slot 0 has offset
   `0x03` not 0 and the stage (`0x28`) equal to 3.

Stage 3 holds the four adult forms ([`breeding.md`](breeding.md), "The form").
**inferred**: offset `0x03` equal to 0 is the cocoon. `Dragon_ApplyGrowth`
sets it to 0 at the end of a stage and to 1 at the next stage step. The
Biobank refuses a dragon with this byte at 0, and the line that it shows is
about a cocooned dragon.

`Tournament_Run` sets bit 3 of `0xC4E` at `0x800B47DC`. It does this on the
path that adds 1 to record offset `0x2E` and adds the prize money. No store
that clears the bit was found in the eight US images (search for stores at
offset `0xC4E` and to `0x80084F9E`). The meaning of the bit is not known.

The two bits give the menu kind, 0 to 3. Three tables of 4 words select the
menu:

| Table | US address | Use |
|---|---|---|
| Item sprites | `0x800F3530` | One pointer for each kind |
| Item counts | `0x800F3540` | 4, 3, 3, 2 |
| Next states | `0x800F3550` | 4 rows of 4 states |

| Kind | Bits | Items, in cursor order |
|---|---|---|
| 0 | none | release (16), catch (22), leave (8), ask (10) |
| 1 | 0 | catch, leave, ask |
| 2 | 1 | release, leave, ask |
| 3 | 0 and 1 | leave, ask |

## The greeting

State 2 (`0x800B63CC`) selects a line from the table `0x800F1938` (5
pointers):

1. When bit 0 of the save halfword `0xC4A` is 0, it sets the bit and shows
   entry 3: the host introduces himself. So this is the first visit.
   `ForestFarewell_Run` also sets this bit.
2. If not, when the catch is possible, it shows entry 4: a wild dragon is
   near, and the player can try to catch it now.
3. If not, it shows entry `Rng_Range(3)`: a plain hello, a question about
   the dragon with advice to release an old dragon here, or news that
   someone caught a fine dragon today. The third line is flavour only. No
   state goes with it.

## The memory card read

Status: **measured** for the calls and the data, **inferred** where a line
says so.

1. State 1 calls `Card_Probe(1)` (exe, matched C `src/main/80017F34.c`) each
   frame. It drives the card code of the exe (`Card_Update` (`0x80018218`))
   for port 1. It returns 0 while it works. Then it returns 1, 2, 3 or 4.
2. The result is 4 when the card state is 1 and the file count is 0. So a
   result of 1 needs a card with one or more save files, of any game.
3. The card code reads the directory of the card with `MemCardGetDirentry`
   (`0x8004C738`, called at `0x80018690` in `Card_Update`). The arguments
   are the channel, the pattern `"*"` (`0x80010154`), the address `gCardDir +
   port * 600`, the address of the count `gCardPort[port].unk18`, 0 and 15.
   The channel is `port << 4`, so it is `0x10` for port 1
   (`src/main/80017F34.c`). The name is measured (2026-12-22, PsyQ object
   signatures, [`sdk.md`](sdk.md)). **inferred**: the call fills up to 15
   40-byte directory entries, and the first 20 bytes of an entry are the file
   name.
4. **inferred**: port 1 is memory card slot 2. A forest topic line says that
   the catch needs a card in slot 2. The save messages name slot 1.

## How the three dragons are selected

`Forest_PickWildDragons` (matched C, `src/job/sm/800B8558.c`) writes three indexes
to `gForestWildIds[0..2]`. With `arg1` 1 and one or more files:

1. For each file `i`, it reads the 5 characters at offset 7 of the file name.
   It drops the leading zeros and converts the rest with `atoi` (`0x80049AD0`,
   [`sdk.md`](sdk.md)). **inferred**: this is the number part of a PS1 product
   code. A save name starts with a 2-letter region, then a 4-letter prefix and
   a hyphen ("BASLUS-" for example), so offset 7 is the first digit. The code
   does not check the prefix.
2. It adds `v / 2`, `v / 3` and `v / 5` to three sums, and `v` to a total.
3. `m = total % 429`. Each index is `sum % (m + 3)`, so it is from 0 to
   `m + 2`.
4. When two indexes are the same, the later one becomes the earlier one
   plus 1. When that is `m + 4` or more, it becomes 0. The order of the
   checks is 0 against 1, 0 against 2, then 1 against 2. The plus 1 gives
   `m + 3` at most, so the test for `m + 4` never passes. An index is from
   0 to 431, and `m` is 428 at most.
5. It compares each number with a table of 32 numbers (`gForestProductIds`). For
   the first table entry `j` (in table order) that matches any file, it
   sets the third index to `432 + j`.
6. With no file, or `arg1` not 1, the indexes are 0, 1 and 2.

No random number is used. **inferred**: the same card gives the same three
dragons each time. The forest reads the card again on each visit.

**measured** (PCSX-Redux, 2026-12-24, `native/tests/forest-us.txt` and
`forest-jp.txt`): the card of `card_make.py --player 11` gives the three
indexes of these rules.

| Disc | Numbers on the card | Indexes |
|---|---|---|
| US | 10207, 20411, 402 | 119, 79, 460 |
| JP | 10207, 20411, 1000 | 0, 202, 440 |

The third number is in `gForestProductIds`, so the third dragon is special.

`gForestProductIds` has 22 three-digit numbers and 10 five-digit numbers that
start with 94. **inferred**: these are the number parts of US product codes
(`SLUS-00xxx` and `SCUS-94xxx`). The number of Dragon Seeds itself (734) is
not in the table. The games that the numbers name are not checked.

## The wild dragon tables

Three tables have one row for each of the 464 wild dragons. The row is the
index from `Forest_PickWildDragons`.

| Table | US address | Shape | Use |
|---|---|---|---|
| `gRosterNames` | `0x800DFD50` | 464 rows of 10 glyph codes (20 bytes) | The name of the dragon |
| `gWildDragonForms` | `0x800E2190` | 464 rows of 6 bytes | Species, type, stage, path, two gear indexes |
| `gWildDragonStats` | `0x800E2C70` | 464 rows of 7 signed halfwords (14 bytes) | The six values of the status panel |

Each table ends where the next one starts (`0x800E2190 + 464 * 6 =
0x800E2C70`, and `0x800E2C70 + 464 * 14 = 0x800E45D0`). In `JOB/SM.X`, only
`Forest_Run`, `Forest_DrawWildStatus` and `Forest_PickWildDragons` read these three tables
(scan of the SM disassembly for their `%hi` references). [`text.md`](text.md)
calls `0x800DFD50` the names of the ranked opponents. In SM, the forest is
its only user.

The columns of `gWildDragonForms`:

| Byte | Meaning | Values (all 464 rows) |
|---|---|---|
| 0 | Species code: record offset `0x01` | 0, 1, 2, 3, 5, 6, 8, 9, and each of these plus 10. About 29 rows each |
| 1 | Type: record offset `0x02`, and the attribute name on the panel | 0, 1, 2 |
| 2 | Stage: record offset `0x28` | 2, 3, 4 |
| 3 | Path: record offset `0x29` | 0, 1, 2, 3, 6, 9 |
| 4 | Record offset `0x6F` | even values from 6 to 80 |
| 5 | Record offset `0x75` | even values from 16 to 62 |

The species code skips 4 and 7 because rows 4 and 7 of the species name
table `0x800DFA00` are empty. `Breed_NameDragon` makes the same codes from
the 8 breeding species (`src/job/sm/800CE924.c`, `off.v[s] + s`). What the
plus 10 means is not known.

Stage and path give the form through the form table `0x800E4694` (12 rows
of 6, the same shape as the VM table in [`breeding.md`](breeding.md)). The
464 rows give these forms:

| Rows | Stage | Forms |
|---|---|---|
| 128 | 2 | 3 or 4, 64 of each |
| 256 | 3 | 5, 6, 7 or 8, about 64 of each |
| 48 of the first 432, and all 32 special rows | 4 | 9 (path 1) or 10 (path 2) |

So the first 432 rows hold young, adult and final forms. The 32 special
rows are all final forms (class 5 or 6 of `0x800E46DC`).

The columns of `gWildDragonStats`, and the record field that each one fills:

| Halfword | Record offset | Meaning |
|---|---|---|
| 0 | `0x36` | weight, whole part (**inferred**, as in breeding.md) |
| 1 | `0x38` | weight, hundredths |
| 2 | `0x3A` | HP |
| 3 | `0x46` | SPECIAL |
| 4 | `0x60` (one byte) | ATTACKS |
| 5 | `0x42` | MUSCLE |
| 6 | `0x3E` | SPEED |

The special rows have higher values. For example, MUSCLE is 302 to 590 in
the first 432 rows, and 420 to 999 in the special rows.

## The record of a wild dragon

Sub-state 11 (`0x800B7C28`-`0x800B7F24`) writes the record. The slot is the
first of slots 1 to 16 with offset `0x00` equal to 0.

1. `Mem_Clear(record, 0x82)` sets all `0x82` bytes to 0.
2. It writes these fields:

| Offset | Value |
|---|---|
| `0x00` | 2 |
| `0x01` | species, from `gWildDragonForms` byte 0 |
| `0x02` | type, byte 1 |
| `0x03` | 1 |
| `0x04`-`0x17` | the 10 codes of the name from `gRosterNames` |
| `0x28`, `0x29` | stage and path, bytes 2 and 3 |
| `0x2A`, `0x2B` | 3 and 5 |
| `0x36`, `0x38`, `0x3A`, `0x3E`, `0x42`, `0x46`, `0x60` | the six values of `gWildDragonStats` (table above) |
| `0x6F`, `0x75` | bytes 4 and 5 |

3. Then it looks for another empty slot. When there is none, it sets bit 1
   of `D_8010D228`, so the catch item leaves the menu.

Compared with `Nursery_MakeDragon` ([`breeding.md`](breeding.md)):

- The marker at `0x00` is 2, not 1. `Dragon_ApplyGrowth` works only on a
  record with 1 at `0x00`. **inferred**: a wild dragon does not age, grow or
  change form, in slot 0 or in a cell.
- The growth rates (`0x4A`-`0x5C`), WISDOM (`0x5F`) and the stage lengths
  (`0x69`-`0x6E`) stay 0.
- `0x03` is 1, where the Nursery writes 0.
- `0x2A` and `0x2B` are 3 and 5 on US, as in the Nursery. On JP they are 5 and
  0, which is a defect ([`regions.md`](regions.md), "The division of a caught
  dragon on JP").
- The Nursery writes `0x6F` and `0x75` nowhere. The Biobank writes 100 and
  78 to them (see [`biobank.md`](biobank.md)). The weapon list of the save
  has 100 entries and the reflector list 78 (names.md, scenes 3 and 4).
  **inferred**: `0x6F` is the weapon and `0x75` the reflector of the dragon,
  and 100 and 78 mean "none". This agrees with the guess in breeding.md
  ("Not done", record offsets `0x6F` and `0x75`).

A catch does not end the visit. The scene goes back to the menu, and the
catch item stays while a cell is empty. **inferred**: the player can catch
the same three dragons again, one for each empty cell. Not tried in an
emulator.

## The model

Sub-state 6 (`0x800B7770`) loads the dragon for the 3D view:

- `Model_LoadDragon(0, species, form)`, with the form from `0x800E4694`.
- `Model_UnpackGear(0, byte 4, byte 5)`. **inferred**: the two gear models.
- For species code 8 or 18 with form 1, 2, 9 or 10, it sets
  `gModelCoords.unk1C` (`gModelCoords` is `0x80091DF8`) to `0x300` in place
  of `0x200`. **guess**: the camera distance for a large model.

## Release

States 16 to 19:

1. State 16 clears `D_8010D244` and calls `Menu_ResetChoiceBox(0)`.
2. State 17 shows the release talk (`0x800F194C`) with a yes/no choice.
3. State 18 clears `gBiobankLastCell`, the cell of the last dragon that the
   Biobank gave out ([`biobank.md`](biobank.md)). So a released dragon
   cannot be made again from its cell.
4. State 19 shows a line that the host takes the dragon. On close, it calls
   `Dragon_ClearRecord(0)`, which sets all `0x82` bytes of slot 0 to 0. It sets
   bit 0 of `D_8010D228`. When bit 3 of `0xC4E` is 0, it also sets bit 1.

There is no test of age or stage. There is no money, item or other reward.
The release is not the same as the automatic departure of an old dragon,
which `Dragon_ApplyGrowth` and scene 18 do ([`breeding.md`](breeding.md)).

## The topics

The ask menu has 4 items. The table `0x800F321C` has one line set for each,
in cursor order: skills and battle tips with the three attributes; cocoons,
adult forms and the final form; capturing wild dragons; and life in the
city (rest, weight, gear, the Biobank). The capture topic gives the three
conditions of the catch. It does not name the `0xC4E` flag.

## What this means for a player

- To catch a wild dragon, put a memory card with one or more saves into
  slot 2. Keep a Biobank cell empty. The current dragon must be an adult
  that is not in a cocoon, unless the tournament flag (bit 3 of `0xC4E`) is
  set.
- The saves on the card select the three dragons. The same card gives the
  same three. A different set of saves gives a different set.
- A save of one of 32 listed products adds a special dragon in the final
  form, with high values.
- A wild dragon does not grow, so its values stay as caught.
- Each visit to the forest costs 3 hours when the player leaves.

## Not done

- Which product each of the 32 numbers is, and which special dragon each
  gives. Compare `gForestProductIds` with a list of US product codes.
- The meaning of bit 3 of `0xC4E`. Read the tournament path at
  `0x800B4710`-`0x800B47E4` in full.
- The meaning of the species codes plus 10.
- Whether other overlays (VS, CM) refuse a record with `0x00` equal to 2.
  The text says that wild dragons cannot enter official bouts.
- The sprites of the menu items (`0x800F3500`-`0x800F3528`).

## For a matching try

| Item | Value |
|---|---|
| Size | `0x2290` bytes, 2212 instructions (`nonmatching Forest_Run, 0x2290`) |
| Frame | `0x60` bytes. Saves `$ra`, `$fp`, `$s7`-`$s0` at `0x5C` down to `0x38`. Stack arguments at `0x10`-`0x30` |
| Jump tables | `jtbl_8009DE80` (24 cases, states 0-23), `jtbl_8009DEE0` (16 cases, catch sub-states), both in `sm_rodata_2D0.rodata.s` |
| Shared exit | All states end at `.L800B80F0`-`.L800B813C`, a loop that calls `GsSortSprite(&D_80092290[i], gOt3[gActiveBuffer], 1)` (`gOt3` is `0x8008A7D8`) (`0x80035610`) for `i` 0 and 1, as in `ForestFarewell_Run` |

Callees: `File_Load` (`0x800168F4`), `Box_Set` (`0x8001AF50`),
`Dlg_InitWindow` (`0x800197AC`), `Sprite_Set` (`0x8001AE4C`) (9 calls),
`Tim_LoadBackground` (`0x8001ACC4`), `Portrait_Load` (`0x80019130`),
`Fade_Start`, `Card_ResetProbe` (`0x8001A6A8`), `Card_Probe` (`0x80017F34`),
`Dlg_AnimateFace` (`0x800BFC08`), `Portrait_Draw` (`0x800193DC`),
`Dlg_ResetText` (`0x800BF980`), `Dlg_DrawText` (14),
`Dlg_DrawPageIconIfMore` (`0x800BFAE4`), `Dlg_DrawPageIcon` (`0x800BFB7C`),
`GsSortPoly` (`0x80035440`), `GsSortSprite`, `GsSortBoxFill` (`0x80035360`),
`Menu_DrawList` (`0x800BCA04`), `Snd_PlaySe` (20), `Rng_Range` (2),
`Snd_FadeBgm` (`0x8001A840`), `Menu_ResetChoiceBox`, `Menu_DrawChoiceBox`,
`Dragon_ClearRecord`, `Forest_PickWildDragons`, `Text_SetGlyphStyle`,
`Text_DrawGlyph`, `Mem_Clear`, `Gfx_InitView` (`0x800139F8`),
`Model_LoadDragon` (`0x8001B06C`), `Model_LoadGearFiles` (`0x8001B034`),
`Model_UnpackGear` (`0x800199AC`), `Model_InitCoords` (`0x80019F28`),
`Model_LinkObjects` (`0x80019B74`), `Model_SetAnim` (`0x8001AFEC`),
`Forest_DrawWildStatus`, `Model_Draw` (`0x80019E44`), `AddPrim`
(`0x80049960`), `Dragon_ApplyGrowth`.

Globals, with proposed C types:

| Global | Type | Use |
|---|---|---|
| `gSceneState` (`0x8010D1F8`) | `s32[4]` | `[0]` map cursor, `[1]` state (`D_8010D1FC`), `[2]` menu cursor, `[3]` sub-state or topic cursor (`D_8010D204`) |
| `D_8010D230` | `s32[15]` | `[0]` host slide, `[1]` greeting index and yes/no (`D_8010D234`), `[2]` draw value, `[3]` open counter, then weight; `[4]` frame counter, then HP; `[5]` release yes/no, then SPECIAL; `[6..8]` the other values; `[10]` card result (`D_8010D258`); `[11]` decline flag (`D_8010D25C`) |
| `D_8010D228` | `s32` | menu kind bits |
| `gForestWildCursor` | `s32` | wild dragon cursor, 0 to 2 |
| `gForestWildIds` | `s32[3]` | the three wild dragon indexes |
| `gWildDragonForms` | `struct { u8 species, type, stage, path, gear0, gear1; }[464]` | |
| `gWildDragonStats` | `s16[464][7]` | |
| `gRosterNames` | `s16[464][10]` | the names, as in `Forest_DrawWildStatus` |
| `gSpeciesNames` | `s16[][12]` | the species names, as in `Dragon_DrawSummary` (`0x800A18AC`) |
| `gTypeNames` (`0x800DDBA8`) | `s16[][7]` | the attribute names, as in `Forest_DrawWildStatus` |
| `gModelForms` | `u8[12][6]` | the form table |
| `gForestGreetTexts` | `u16 *[5]` | greetings |
| `gForestTopicTexts` | `u16 *[4]` | topics |
| `gForestMenuLists`, `gForestMenuCounts`, `gForestMenuActions` | `u8 *[4]`, `s32[4]`, `s32[4][4]` | the menus |
| `gSave` | the save block | `0x320 + slot * 0x82` records, `0xC4A`, `0xC4E` |
| `gBiobankLastCell` | `u8` (exe) | last Biobank cell |

Siblings to start from: `ForestFarewell_Run` (`src/job/sm/800B88F8.c`) has
the same setup, the same fade and slide code and the same exit loop.
`WeaponShop_*` and `JunkShop_*` show the menu idiom with `Menu_DrawList`.

Odd things:

- The record write searches for an empty slot with the result in `$s3`,
  which starts at 0. With no empty slot, it would write slot 0, the current
  dragon. The menu gate makes this path unreachable.
- State 14 stores `Rng_Range(5)` and nothing reads it.
- The `$s2 = 0` in many branch delay slots feeds the exit loop counter, so
  the C must jump into the exit loop with the counter at 0.
- The two panel loops (sub-states 3 and 5) draw 10 and 5 species glyphs.

## Random dragons in the native build

The native build has no card of another game, unless the player gives one with `--card1` or
`--card2`. So the rule `random-dragons` ([`regions.md`](regions.md), "One set of rules") selects the
dragons at random (the owner, 2026-12-26). It is in
[`include/random_dragons.h`](../include/random_dragons.h):

- Two different usual dragons (rows 0 to 431) and one special dragon (rows 432 to 463), with
  `Rng_Range`. The special one is in the third place, where the retail game puts it.
- The forest selects them at the start of the visit. So a player who opens the list again sees the
  same three dragons.
- The two teams of the team battle come from the same function, at the start of the menu.
- A card with a save of another game selects the dragons as on the PS1. The product number in the
  name of a save tells the game: `00734` is this game on US, and `01514` on JP.

**measured** (2026-12-26, US and JP, `native/tests/rules_test.py --dragons`): with no card in slot 2,
four times of arrival give four different lists, and the player catches a dragon. The team battle
goes to its teams with no card. With cards that hold saves of other games, the dragons are the same
as with the original rules.

The random numbers of the game depend on the number of the pass, and very little on the time of a
button. A copy of the two formulas gave each of the 432 usual and 32 special dragons in 20,000 passes
of arrival, and no two passes in a row gave the same three.

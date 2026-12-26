# The town map, the home screens and the records screen

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`JOB/SM.X` (`asm/us/job/sm/`, made by `make`) and the matched C of the
callers and siblings. Lines marked **inferred** or **guess** are not
measured. All addresses are US. An overlay address is valid in `JOB/SM.X`
only. Names are in [`names.md`](names.md). The save block is in
[`panels.md`](panels.md).

The functions:

| Function | US address | Scene | Size |
|---|---|---|---|
| `TownMap_Run` | `0x800A0040` | 1 | 1369 instructions |
| `TownMap_Enter` | `0x800A15A4` | (called by scene 1) | 194 instructions |
| `WeaponStorage_Run` | `0x800A32D4` | 3 | 1707 instructions |
| `ReflectorStorage_Run` | `0x800A4D80` | 4 | 1697 instructions |
| `Records_Run` | `0x800A6804` | 5 | 1023 instructions |

Scenes 3, 4 and 5 are started from `Home_Run` (scene 2, matched C): its
items 0 to 5 start scenes 3 to 8. Each of the three scenes goes back to
scene 2 on the BACK mask `0x10` (`0x800A3588`, `0x800A77C0`).

## The town map (scene 1)

### Setup

The setup runs when `D_8008A77A` is not 0 (`0x800A0070`):

1. It clears `D_8010D230[0..14]`, sets the camera and the screen sprites,
   and loads `DT\S108.DAT` to `0x80160000` (`0x800A0338`).
2. When the active dragon exists (record slot 0, byte `0x00` at
   `0x80084670`), it draws the 9 place pictures from the table
   `0x800E4C6C` (9 rows of 12 bytes).
3. When record byte `0x03` is not 0, it loads the 3D model of the
   dragon. The form comes from the table `0x800E4694` (the form tree of
   [`breeding.md`](breeding.md)), from stage `0x28` and path `0x29`. The
   model gets the equipped weapon (record `0x6F`) and the equipped
   reflector (record `0x75`). A value of 100 or more for the weapon, or
   78 or more for the reflector, is changed to "none". A debug print
   (`0x8009D8B0`) shows the two numbers (`0x800A046C`).
4. When record byte `0x03` is 0, it draws a still picture in place of the
   model (`0x800A04F0`). **inferred**: this is the cocoon. Wager text
   (`0x800E6124`) and tournament text (`0x800EB404`) talk of a cocooned
   dragon, and a stage step clears `0x03` (`breeding.md`). The link
   between the text and this byte is not read.
5. Species 8 and 18 (record `0x01`) with a form of 1, 2, 9 or 10 move
   the camera (`0x800A0548`). **guess**: these forms are taller.
6. It calls `Dragon_ApplyGrowth(0, 0, 0, 0, 0, 0, 0)` (`0x800A0660`).
   With 0 steps no time passes. The call only sets the two derived
   values (record `0x62` and `0x64`) again.
7. At 06:00 (save `0x234` = 6) it puts the cursor on place 0 (home). On
   year 201, month 1, day 1 at 06:00, when `D_800863A0` is not 0, it puts
   the cursor on place 7 (Clone Lab) (`0x800A0668`-`0x800A06D8`). The
   new game in `JOB/O1.X` sets this date (`src/job/o1/8009D748.c`). At
   any other hour the cursor stays where it was.
8. It sets the state `gTownMapStep` and the panel word `D_8010D228` to 0.

### The states

The state word is `gTownMapStep`. The jump table is `0x8009D8C0` (5 cases,
`0x800A0758`).

| State | What it does | Next |
|---|---|---|
| 0 | Starts the fade-in (`Fade_Start(0x10000, ...)`) | 1, then the code of state 1 runs in the same frame |
| 1 | Waits until `D_8008A756` is 0 (the fade is done) | 2 |
| 2 | The map. See "The cursor" | 3 on OK |
| 3 | Starts the fade-out (`Fade_Start(0x10001, ...)`, `Snd_FadeBgm` (`0x8001A840`)) | 4, then the code of state 4 runs |
| 4 | Waits until `D_8008A756` is 0 | 5 |
| 5 or more | Calls `TownMap_Enter(cursor)` | (the scene changes) |

### The cursor

The cursor is `gSceneState[0]` (`gSceneState` is `0x8010D1F8`), from 0 to 7
(the place order is in [`names.md`](names.md)). In state 2, with panel word
0:

- Each place has two pad masks that move the cursor to the next place
  (`0x800E4BEC`, 8 rows of 2 words), and two masks that move it to the
  place before (`0x800E4C2C`). So the d-pad follows the map. The cursor
  wraps from 7 to 0 (`& 7` at `0x800A0960`).
- OK (`0x40`) plays sound 1 and goes to state 3.
- The mask `0x20` opens the status panel (panel word 1), but only when
  the active dragon exists.

The panel word `D_8010D228`:

| Value | Panel | Keys |
|---|---|---|
| 0 | none | as above |
| 1 | `Dragon_DrawStatusPanel(0, 0x90, 0x20)`: the dragon status panel | `0x20` goes to 2. BACK (`0x10`) goes to 0 |
| 2 | `Dragon_DrawGearPanel(0, 0x90, 0x20)`: the gear and rank panel | `0x20` or BACK goes to 0 |

The place markers are at the 8 positions of `0x800E4BCC`. The marker of
the cursor place uses sprite `0x1EE`, the others `0x1EF`. The name label
of the cursor place comes from `0x800E4B6C` (8 rows of 6 halfwords).

### The calendar on the map

The map draws the date in the same way as `Rest_Run` (matched C,
`src/job/sm/800A7800.c`), at `0x800A1010`-`0x800A124C`:

- The year (save `0x228`) as 4 digits (`Num_SplitDigits` (`0x8001B324`)
  splits it).
- The month name: 9 glyphs of the month table `0x800E4CD8`, row
  `month - 1`.
- The day (`0x230`) and the hour (`0x234`) with `Text_DrawNumber`
  (`0x800BF5CC`).
- Two zeros for the minutes, a comma glyph and a colon glyph.

Then `Dragon_DrawSummary(0, 0, 0xB8)` draws the species and stage name of
the active dragon.

### The light of the day

At `0x800A1484` the map takes `hour / 3 - 2` as a row of the table
`0x800E4AE4` (rows of 16 bytes). It copies a word and three colour bytes
from the row to the sprite `gBoxes[2]` (`gBoxes` is `0x800931F8`), and draws
it. It does this for the hours 06-11 (rows 0, 1) and 18-23 (rows 4, 5). From
12:00 to 17:59 it draws no tint. **inferred**: the map is tinted in the
morning, the evening and the night.

### Which places open when

`TownMap_Run` and `TownMap_Enter` have no test of the date or the hour
for a place. Each place can be selected at any time. A place can still
refuse the player in its own scene (for example, the tournament text
`0x800EB404` has a registration hour). Those tests are in the scene of
each place and are not traced here.

## TownMap_Enter

`TownMap_Enter(place)` (`0x800A15A4`) clears `gSceneState[1..7]`, calls
`Snd_Unload(4)`, and runs a jump table on the place (`0x8009D908`, 8
cases). For each place it loads the file of the place to `0x80160000`
and sets the scene word `gSmScene` (`0x8008A778`) to `0x10000 + scene`:

| Place | Case | File | Scene |
|---|---|---|---|
| 0 home | `0x800A1710` | `DT\S100.DAT`, then 3 pictures from the table `0x800E4DB0` | 2 |
| 1 weapon shop | `0x800A167C` | `DT\S101.DAT` | 9 |
| 2 wager | `0x800A1618` | none. It calls `Wager_PickOpponents` | 12 |
| 3 junk shop | `0x800A16E4` | `DT\S103.DAT` | 10 |
| 4 forest | `0x800A164C` | none | 14 |
| 5 tournament | `0x800A1640` | none | 13 |
| 6 Training Center | `0x800A16BC` | none | 15 |
| 7 Clone Lab | `0x800A183C` | `DT\S107.DAT` | 11 |
| 8 or more | `0x800A187C` | none | 2 |

Each case except the junk shop clears bit 0 of the save byte `0x238`.
The weapon shop sets that bit with one of its lines
(`WeaponShop_Leave`, `src/job/sm/800C1744.c`), and the junk shop reads
and clears the byte (`src/job/sm/800C6540.c`, `800C6A84.c`). So the bit
lives until the player enters a place that is not the junk shop.
**inferred**: the weapon shop owner sends the player to the junk shop
with this line.

## The two storage scenes (scenes 3 and 4)

Status: **measured** from the disassembly, and from a line-by-line
compare of the two functions after the addresses and labels were
removed (`diff` of the two listings: 307 changed lines in 3483).

`WeaponStorage_Run` lists the weapons that the player has in storage.
`ReflectorStorage_Run` does the same for reflectors. The player can equip
an item on the active dragon or sell it.

### The lists

The counts of the stored items are bytes in the save block (see
[`panels.md`](panels.md)). Each scene shows one group at a time. LEFT and
RIGHT (`0x8000`, `0x2000`, state 0 only) change the group, from 0 to 2,
with a wrap. Each frame the scene makes the list again: it takes each
item of the group whose count is not 0, in item order, into a byte array
on the stack (`sp + 0x38`).

| | Weapons | Reflectors |
|---|---|---|
| Count bytes | save `0x239`, 100 items | save `0x29D`, 78 items |
| Group starts | `0x800E4F20`, `0x800E4F24`, `0x800E4F28`: 0, 26, 52 | `0x800E4F38`, `0x800E4F3C`, `0x800E4F40`: 0, 16, 36 |
| Group sizes | `0x800E4EF4`: 26, 26, 48 | `0x800E4F2C`: 16, 20, 42 |
| Equipped item | record `0x6F` (save `0x38F`), 100 = none | record `0x75` (save `0x395`), 78 = none |
| Stat table | `0x800DEC90`, 12-byte rows | `0x800DF14C`, 12-byte rows |
| Name table | `0x800DDBE0`, 12 glyphs a row | `0x800DE540`, 12 glyphs a row |
| Picture file | `DT\S1000.DAT` | `DT\S1001.DAT` |
| Jump table | `0x8009D938` | `0x8009D960` |

The list shows 8 rows (`Menu_MoveListCursor(8, pad, count, &top, &cursor)`).
Each row is the name and the count. An item with an odd number is drawn
in green (`0x28, 0x80, 0x28`), an even one in white. The picture of the
item is entry `item / 2` of the picture file (`0x800A368C`). So two
items share one picture. The decoded name tables hold each name two
times, so the odd item is a second version of the even item with the
same name. **guess**: the green item is a better or rarer version.

The scene keeps the top row and the cursor of each group
(`D_8010D230[8 + 2 * group]` and `[9 + 2 * group]`), so a group opens
where the player left it.

### The states

The state word is `gSceneState[3]` (`D_8010D204`). The jump table has 6
cases. A value outside 0 to 5 sets the state to 0 (`0x800A4024`). The
code uses 100 for "back to the list".

| State | What it does | Next |
|---|---|---|
| 0 | The list. BACK goes to scene 2. With an empty group, only the frame is drawn. A cursor move sets the flag `D_8010D230[2]`, and the next frame loads the picture of the item. OK, when no picture is to load, plays sound 1 | 1 on OK |
| 1 | A choice of two buttons, `D_8010D230[7]`. UP or DOWN (`0x5000`) changes it. Choice 0 is equip, choice 1 is sell (**inferred** from the states that each one starts). BACK goes to 0 | 2 for choice 0. 5 for choice 1 |
| 2 | The equip test. See "Who can equip what" | 3 (sound `0xA`) or 4 (sound 4) |
| 3 | Does the equip and shows a box until any button (`0xF0F0`) | 100 |
| 4 | Shows the refusal box until any button | 100 |
| 5 | The sale. Shows a text line (`0x800E4EA4`) and the price, and a yes or no choice (`D_8010D230[5]`). It waits until `gChoiceBox.unk8` is not 0. OK on yes sells the item (sound 9). OK on no, or BACK, goes to 1 | 100 after a sale |

When state 1 goes to 5, it calls `Dlg_ResetText()` and
`Menu_ResetChoiceBox(0)`, and stores the price in `D_8010D230[14]`.

### Who can equip what

State 2 (`0x800A39A0`) refuses the equip when the active dragon does not
exist, or when record byte `0x03` is 0 (the cocoon, **inferred**). If
not, the stage (record `0x28`) sets the limit:

| Stage | Weapons that can be equipped | Reflectors that can be equipped |
|---|---|---|
| 0 and 1 | group 0 (items 0-25) | group 0 (items 0-15) |
| 2 | groups 0 and 1 (items 0-51) | groups 0 and 1 (items 0-35) |
| 3 and more | all | all |

The weapon shop and the junk shop sell from the same three groups. The
weapon shop selects its stock list from the stage in the same way: 0
for stages 0 and 1, 1 for stage 2, 2 for stage 3 and more
(`WeaponShop_Buy`, `src/job/sm/800C1D68.c`). So a dragon can always
equip what the shop shows it.

### The equip (state 3)

At `0x800A3B68`:

1. When an item is equipped (weapon below 100, reflector below 78), its
   count goes up by 1. So the old item goes back to storage.
2. The new item is written to the record (`0x6F` or `0x75`), and its
   count goes down by 1.
3. The list cursor is moved up when the list gets shorter. The code
   counts the list as shorter when the count left is 0 **or 1**
   (`sltiu 2` at `0x800A3C54`). With a count of 1 left, the item is still
   in the list, so the cursor can move up one row with no need. This
   changes only the cursor.

### The sale (state 5)

At `0x800A3E90`:

- The price is the stat-table halfword at row offset 0, divided by 4
  (rounded toward zero) (`0x800A3960`). **guess**: row offset 0 is the
  shop price, so a sale pays a quarter of it. The weapon detail shows
  the same value beside a 5-letter label.
- The count of the item goes down by 1, and the price is added to the
  money (save `0x224`). The money stops at 99,999,999 (`0x800A3F80`).
- The scene shows the money with 6 digits. It shows 999,999 when the
  money is more (`0x800A48A8`).

### The detail panel

Below the list the scene draws the values of the item under the cursor,
and the difference from the equipped item, with a plus or minus glyph
(`0x4D7`, `0x4DA`). The labels come from `0x800E47B8`, the table of the
gear rows of the rank panel.

| Weapon (`0x800A4310`) | Reflector |
|---|---|
| Row `0x02`: the first value, and its difference | Row `0x04`: the first value, and its difference |
| | Row `0x02`: the second value, and its difference |
| Rows `0x06`, `0x08`: weight (whole, hundredths shown as tenths), and its difference | The same |
| Row `0x0A`: the attribute. 7 glyphs of `0x800DDBA8`, row `attribute` | none |
| Row `0x04`: one glyph, code `0x2F - (value - 1) / 2`, beside a 4-letter label | none |
| Row `0x00` / 4: the sale price | The same |

The rank panel `Dragon_DrawGearPanel` (`0x800A24F4`, matched C) draws the
same rows. By the row order of its labels (`0x800E47B8`, read in
`build/us/text/SM.txt`), the weapon row `0x02` is the power, the reflector
row `0x04` is the reflect value, and the reflector row `0x02` is the reflect
percentage (**inferred** from the position of each label).

### The exact differences between the two storage scenes

The second function is the first function with these changes. The
offsets are from the start of the save block.

1. The picture file: `0x8009D950` (`DT\S1001.DAT`) for `0x8009D928`
   (`DT\S1000.DAT`).
2. The group starts: `0x800E4F38` for `0x800E4F20`, `0x800E4F3C` for
   `0x800E4F24`, `0x800E4F40` for `0x800E4F28`.
3. The group sizes: `0x800E4F2C` for `0x800E4EF4`.
4. The count bytes: `0x29D` for `0x239`, at each load and store (8
   places).
5. The equipped item: `0x395` for `0x38F`, and the "none" value 78
   (`0x4E`) for 100 (`0x64`).
6. The jump table: `0x8009D960` for `0x8009D938`.
7. The stat table: `0x800DF14C` for `0x800DEC90`.
8. The name table: `0x800DE540` for `0x800DDBE0`.
9. The detail panel. The weapon draws its first value from row `0x02`
   with 3 digits, the label row at `0x800E47B8 + 0x00`, and the weight
   at y `0xD0`. The reflector draws row `0x04` with 2 digits and the
   label at `+0x36`, then a second block for row `0x02` with the label at
   `+0x48` (y `0xC0`, with the glyph `0x800E4850`), then the weight. The
   weapon block of the attribute name, the luck glyph and its label
   (`0x800A4658`-`0x800A47C8`) is not in the reflector.
10. Register allocation: the selected item and the equipped item swap
    `$s3` and `$s4` in the detail panel, and a few `$t1`/`$t2` choices
    in the frame sprites change order. These come from the code change
    in item 9, not from a change in the C of the other parts.

So one C file with a macro or an `#if` for items 1 to 9 can give both
functions. Matching one gives most of the other.

## The records screen (scene 5)

### Setup

When `D_8008A77A` is not 0 (`0x800A6834`):

1. It loads `DT\S1002.DAT` to `0x80160000`, and uploads 15 trophy
   pictures (3 rows of 5) and one more picture.
2. It counts the champion entries: each of the 16 entries at save
   `0xC54` (`0x38` bytes each) whose byte `0x34` is not 0. The count goes
   to `D_8010D230[8]`.
3. It sets `D_8010D230[0]`, `[1]` and the state `D_8010D1FC` to 0.

### The states

The state word is `gSceneState[1]` (`D_8010D1FC`). The jump table is
`0x8009D988` (8 cases). A value of 8 or more sets the state to 0
(`0x800A6CF0`).

| State | What it does | Next |
|---|---|---|
| 0 | Sets the page position (`[2]`, `[3]` = `0x18`) | 1 |
| 1 | The trophy page. LEFT and RIGHT move the column `[6]` (0 to 4, with a wrap). UP and DOWN move the row `[7]` (0 to 2, with a wrap). RIGHT on column 4 goes to state 2 when there is at least one champion entry | 2 |
| 2 | Starts the slide to the champion page (`[4]` = `0x400`, `[5]` = 0) | 3 |
| 3 | The slide: each frame `[4]` goes down by `0x80`, `[5]` goes up by `0x80`, and the x position is `rsin([4]) * 160 / 4096 - 0x88` (`rsin` is `0x800340D0`). It ends when `[5]` reaches `0x800` | 4 (or 8 after state 7) |
| 4 | Sets the champion page position (`[2]` = `-0x128`) | 5 |
| 5 | The champion page: a list of 8 rows (`Menu_MoveListCursor` (`0x80019540`)) over the champion count. LEFT goes to 6 | 6 |
| 6 | Starts the slide back (`[4]` = `0xC00`) | 7 |
| 7 | The slide, as in state 3 | 8, then 0 |

BACK (`0x10`) in any state plays sound 4 and goes to scene 2.

### The trophy page

The 15 trophy bytes are at save `0xFD4`, in 3 rows of 5 (`0x800A6FE4`).
The scene draws the picture of a trophy only when its byte is not 0.
The row label is a row of the label table `0x800E4DC8`, and the column
label is the glyph `0x2B + column`. **inferred**: the rows are three
tournament divisions and the columns are the five ranks E to A. The
tournament text (`0x800EA8F4`) has four divisions of five ranks, so one
division has no row here. **guess**: the missing division is the top
one, and its wins go to the champion list.

### The champion page

Each visible entry (`0x800A720C`) shows the 10-glyph name at entry
offset `0x00`. The entry under the cursor also shows:

| Entry offset | Size | Shown as |
|---|---|---|
| `0x00` | 10 glyphs | the name |
| `0x20` | 2 | a number below 100, or the glyph `0x470` for 100 and more. Its label is the age label (`0x800E478C`) |
| `0x22` | 2 | the species: less 10 when it is 10 or more, times 3, as a row of the species names (`0x800DFA00`), as `Dragon_DrawSummary` (`0x800A18AC`) does |
| `0x24` | 4 | the year, 4 digits |
| `0x28` | 4 | the month, as a month name |
| `0x2C` | 4 | the day |
| `0x34` | 1 | not 0 when the entry is used |

**inferred**: an entry is a dragon that won, with its age and the date
of the win. `Tournament_Run` writes the entries (`names.md`). That code
is not traced here.

## What this means for a player

- The map does not close a place at any hour. A place refuses the player
  in its own scene.
- On the first day of a new game the map cursor starts on the Clone Lab.
  Each morning at 06:00 it starts on the home.
- A dragon in a cocoon cannot get new gear in storage.
- A young dragon (stage 0 or 1) can use only the first group of weapons
  and reflectors. Stage 2 opens the second group, and stage 3 opens all.
- A sale in storage pays a quarter of the value in the stat table
  (**guess**: a quarter of the shop price).
- Gear comes in pairs that share a name and a picture. The odd item of a
  pair is drawn in green.
- The map tints the screen in the morning, the evening and the night,
  but not in the afternoon.
- The records screen has 15 trophies (3 rows of 5) and a list of up to 16
  champion dragons with their age and the date.

## Not done

- The meaning of the pad mask `0x20` (it opens the status panels).
- What `D_800863A0` is. `JOB/DM.X` writes it.
- What `Wager_PickOpponents` does before the wager scene.
- The three sprite rows of the home case (`0x800E4DB0`).
- The weapon row `0x04` glyph: the glyph codes from `0x2F` down are not
  decoded, so the luck scale is not known.
- Who writes the trophy bytes and the champion entries, and when.
- The colour rows of `0x800E4AE4`.
- JP: the JP twins of these five functions are not compared.

## For a matching try

Common to all five:

- `D_8008A77A` (`s16`, matched C uses it as `gSmScene.unk2`) is the
  "scene starts" flag. Clear it at the end of the setup.
- `gSceneState[8]` (`s32`) and `D_8010D230[15]` (`s32`) are the shared
  scene words. The matched C of `Home_Run` and `Rest_Run` uses them.
- Sprites: `Sprite_Set` (`0x8001AE4C`, 13 arguments) sets up a sprite of
  `gSprites[]` (`gSprites` is `0x80092170`) (`Unk24`, 0x24 bytes), and
  `GsSortSprite(&sprite, gOt0[gActiveBuffer], ot)` (`0x80035610`) draws it.
  `Box_Set` (`0x8001AF50`, 9 arguments) draws a window frame.
  `GsSortBoxFill(&gBoxes[n], ...)` (`0x80035360`) draws a filled box, the
  tint.
- Text: `Text_SetGlyphStyle` (9 arguments), `Text_DrawGlyph(code, x, y,
  3)`, and `Text_DrawNumber(value, x, y, digits)` for numbers.
- The save block is `gSave`. The matched C uses a struct with US
  offsets (`Unk84350` in `src/job/sm/800A7800.c`).

### TownMap_Run `0x800A0040`

- 1369 instructions. Frame `0x88`. Saves `$ra`, `$fp`, `$s0`-`$s7`. One
  stack local at `sp + 0x58` is the loop counter in all loops (it is not
  kept in a register). It is the `s32 i` whose address the function
  passes to `Num_SplitDigits(&i, buf)` (matched in round 8).
- Jump table `0x8009D8C0` (5 cases) on `gTownMapStep`. Cases 1 and 4 share
  one label (`0x800A09AC`), and cases 0 and 3 fall into it. The matched
  C has the plain form: state 0 falls into state 1, state 3 falls into
  state 4, and cross-jumping shares the wait block.
- The panel word `D_8010D228` has a nested `switch` (values 0, 1, 2).
- Callees: `Snd_Unload` (`0x80018BBC`), `Snd_LoadSeBank` (`0x800189FC`),
  `Snd_LoadBgm` (`0x800187F4`), `Box_Set`, `Sprite_Set`, `File_Load`
  (`0x800168F4`), `Tim_LoadBackground` (`0x8001ACC4`), `Tim_LoadEntryAt`
  (`0x8001AD7C`), `Gfx_InitView` (`0x800139F8`), `Model_LoadDragon`
  (`0x8001B06C`), `Model_LoadGearFiles` (`0x8001B034`), `printf`
  (`0x8004A140`, a debug print), `Model_UnpackGear` (`0x800199AC`),
  `Model_InitCoords` (`0x80019F28`), `Model_LinkObjects` (`0x80019B74`),
  `Model_SetAnim` (`0x8001AFEC`), `Snd_PlayBgm` (`0x8001A7B8`),
  `Gfx_SetClipAreas`, `Dragon_ApplyGrowth`, `Fade_Start`, `Snd_FadeBgm`,
  `Snd_PlaySe`, `Dragon_DrawStatusPanel` (`0x800A1E58`),
  `Dragon_DrawGearPanel`, `TownMap_Enter`, `GsSortSprite`, `Model_Draw`
  (`0x80019E44`), `Text_SetGlyphStyle`, `Num_SplitDigits`, `Text_DrawGlyph`,
  `Text_DrawNumber`, `GsSortBoxFill`, `Dragon_DrawSummary`.
- Data: `gTownPlacePos` (`s32 [9][3]`), `gModelForms` (`u8 [12][6]`),
  `gTownNextMasks` and `gTownPrevMasks` (`s32 [8][2]`), `gTownMarkPos` (`s16 [8][2]`),
  `gTownLabelSprites` (`s16 [8][6]`), `gTownLightColors` (16-byte rows), `gDigitRects`
  (`0x800E4B44`, `u8 [][4]`, the digit sprites), `gMonthNames` (`s16
  [12][9]`).
- Start from: `Home_Run` (`src/job/sm/800A2C80.c`) for the fade states,
  and `Rest_Run` (`src/job/sm/800A7800.c`) for the calendar block, which
  is the same code.
- Odd: the date test at `0x800A0668` loads the save base once and
  compares four words. The `D_800863A0` test is inside the date test.

### TownMap_Enter `0x800A15A4`

- 194 instructions. Frame `0x50`. Saves `$ra`, `$s0`-`$s4`. One
  argument: the place.
- Jump table `0x8009D908` (8 cases). Cases 5 and 6 share the tail
  `0x800A16C4`, which stores the scene word before it clears the bit
  (the other cases clear the bit first). The default and case 0 share
  `0x800A1880`.
- The clear loop starts at `gSceneState[1]` with `i = 1` (`0x800A15B0`).
- Case 0 copies 3 rows of `gHomePictureRects` (`s16 [3][4]`) to `gTextures`
  (`0x8008D830`) (10-byte rows), with `Lzss_Decode` (`0x80016AE0`),
  `Tim_LoadAt` (`0x8001AC08`), `DrawSync` (`0x80046C6C`) and `GsGetTimInfo`
  (`0x80037CF0`). The O1 matched C (`src/job/o1/8009D748.c`) has the same
  upload loop.
- The save byte `0x238` is `u8`.

### WeaponStorage_Run `0x800A32D4` and ReflectorStorage_Run `0x800A4D80`

- 1707 and 1697 instructions. Frame `0xD0`. Saves `$ra`, `$fp`,
  `$s0`-`$s7`. `u8 list[100]` at `sp + 0x38`. Two spills at `sp + 0xA0`
  and `sp + 0xA4`.
- Jump tables `0x8009D938` and `0x8009D960` (6 cases each). The state
  is `gSceneState[3]`. The default case sets it to 0.
- Scene words in `D_8010D230[]`: `[0]` top row, `[1]` cursor, `[2]`
  picture flag, `[3]` list count, `[4]` group, `[5]` sale choice, `[6]`
  last index, `[7]` equip or sell choice, `[8..13]` the saved top and
  cursor of each group, `[14]` the sale price.
- Callees: `File_Load`, `Sprite_Set`, `Snd_PlaySe`, `Menu_MoveListCursor`
  (the list helper; matched in `src/job/tm/8009E1E8.c`), `Tim_LoadEntryAt`,
  `GsSortSprite`, `Dlg_ResetText` (`0x800BF980`), `Menu_ResetChoiceBox`,
  `Menu_DrawChoiceBox`, `Text_DrawNumber`, `Text_DrawLines` (`0x800BF9AC`),
  `Text_SetGlyphStyle`, `Text_DrawGlyph`, `Box_Set`, `GsSortBoxFill`.
- Gear row type: `{ s16 price; s16 v2; s16 v4; s16 weight; s16
  weightFrac; s16 attr; }`, 12 bytes. The matched C has it as `Stat` in
  `src/job/sm/800A24F4.c`.
- Odd: the price division `x / 4` is signed (`bgez` and `+3` at
  `0x800A3968`). The weight hundredths are divided by 10 with the
  multiply by `0x66666667`. The weight difference is `(w * 100 + f)`
  for both items, then `/ 100` and `% 100 / 10`.
- Start from: one C file for both, with the differences above behind a
  macro. `Dragon_DrawGearPanel` (matched) has the gear rows and the colour rule
  for odd items.

### Records_Run `0x800A6804`

- 1023 instructions. Frame `0x88`. Saves `$ra`, `$fp`, `$s0`-`$s7`. The
  loop counter is spilled at `sp + 0x58`, and `sp + 0x5C` holds the page
  y offset.
- Jump table `0x8009D988` (8 cases). Cases 3 and 7 share `0x800A6C88`.
  Cases 2 and 6 share the tail `0x800A6C78`.
- Champion entry type: `{ s16 name[10]; u8 pad[12]; s16 age; s16
  species; s32 year; s32 month; s32 day; s32 unk30; u8 used; u8
  pad2[3]; }`, `0x38` bytes, 16 entries at save `0xC54`. Trophies: `u8
  [3][5]` at save `0xFD4`.
- Callees: `File_Load`, `Lzss_Decode`, `Tim_LoadAt`, `DrawSync`,
  `Sprite_Set`, `Snd_PlaySe`, `Menu_MoveListCursor`, `rsin`,
  `Text_SetGlyphStyle`, `Text_DrawGlyph`, `GsSortSprite`, `Box_Set`,
  `GsSortBoxFill`, `Num_SplitDigits`, `Text_DrawNumber`.
- Start from: `Rest_Run` for the year and month code, and `Home_Run` for
  the layout.

## Corrections and additions of round 8 (US)

`TownMap_Run`, `Records_Run` and `WeaponStorage_Run` matched in round 8
(`src/job/sm/800A0040.c`, `800A6804.c`, `800A32D4.c`). The lanes found
these facts.

- The detail panel of the reflector scene is not the weapon body with
  changed constants. It has three rows of its own: record `unk4` at y
  `0xB0` (the difference has 2 digits, label row 3), record `unk2` at y
  `0xC0` (label row 4), and `unk6`/`unk8` at y `0xD0` as in the weapon
  scene. Three loops and one glyph of the weapon scene are not in it.
- The label table at `0x800E47B8` is rows of 9 `s16`. The weapon scene
  uses rows 0 and 5. The reflector scene uses rows 3, 4 and 5.
- One more difference between the two scenes: one panel call has y
  `0x80` in the reflector scene and `0x60` in the weapon scene.
- The file name string of the reflector scene is `gReflectorStoragePicturesFile`. The
  weapon scene has `gWeaponStoragePicturesFile`.
- In `TownMap_Run`, the panel draw after the `switch` is a second
  `switch` on `D_8010D228` (0, then 1 and 2 together). The
  light-of-the-day block stores 2 to `i` and then indexes
  `gBoxes[i]`.
- `gOt1` (`0x8005AC80`) and `gOt2` (`0x8008A7B0`) are records of 20 bytes
  for each draw buffer. Word 1 is the pointer to the ordering table.
  `D_8010D0C0` and `D_8010D0E0` are draw-area packets of 12 bytes, one for
  each buffer. `Gfx_SetClipAreas` (`0x8001AA94`) fills them with
  `SetDrawArea`. `D_8010D190` is an `s32[2]`, the offset of the label. These
  have no name yet.

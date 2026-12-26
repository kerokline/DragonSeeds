# Shared panels, helpers and the save block

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`JOB/SM.X` (`asm/us/job/sm/`, made by `make`) and the matched C of the
callers. Lines marked **inferred** or **guess** are not measured. All
addresses are US, and an overlay address is valid in `JOB/SM.X` only.
The scenes that use these helpers are in [`town.md`](town.md),
[`breeding.md`](breeding.md) and [`names.md`](names.md).

## The helpers

| Function | Size | Frame | Callers | What it does |
|---|---|---|---|---|
| `Dlg_DrawText` | 372 instructions | `0x68` | about 120 call lines in 13 functions: `Wager_Run`, `Tournament_Run`, `Forest_Run`, `Training_Run`, scenes 16 and 17, `ForestFarewell_Run`, `WeaponShop_RunStep` (`0x800BFF48`), `WeaponShop_Buy`, `JunkShop_RunStep` (`0x800C6390`), `JunkShop_BuyItem`, `JunkShop_BuyGear`, `Lab_RunRoom` (`0x800CB2AC`, a count of the asm and the matched C, both regions) | Draws dialogue text one glyph at a time, in pages of 3 lines. Puts in the player name and a dragon name |
| `Tournament_DrawPanel` | 1068 instructions | `0x88` | 6 sites in `Tournament_Run` | Draws a menu panel of sprites with up to 3 rows, a number of 4 digits, and highlight bars. Partly traced |
| `WeaponShop_DrawStock` | 441 instructions | `0x80` | `WeaponShop_Browse`, `_Buy`, `_AskEquip`, `_SendHome` | Draws the stock list of the weapon shop: names and prices |
| `JunkShop_DrawItems` | 370 instructions | `0x60` | `JunkShop_Menu`, `_BuyItem`, `_UseItem` | Draws the two items of the day of the junk shop, with prices and a slide effect |
| `Breed_DrawTanks` | 1288 instructions | `0x80` | `Breed_Combine` (1), `Breed_PhraseConfirm` (0), `Breed_NameDragon` (0) | An effect of the breeding room with random sprites. Partly traced |
| `Biobank_DrawRemake` | 334 instructions | `0x88` | 2 sites in `Biobank_Cells` (Biobank) | An effect of the Biobank with random values and glyphs. Partly traced |

No helper has a jump table.

### Dlg_DrawText: the dialogue text

Status: **measured** from the disassembly (`0x800BC434`-`0x800BCA00`)
and from the matched callers `WeaponShop_RunStep` and `ForestFarewell_Run`.

`Dlg_DrawText(text, x, y, playerAt, dragonAt)`:

| Argument | Meaning |
|---|---|
| `text` | The address of the line: an array of glyph codes (`s16`) |
| `x`, `y` | The screen position of the first glyph |
| `playerAt` | The glyph position where the player name goes, or -1 |
| `dragonAt` | Bits 0-15: the glyph position where a dragon name goes, or -1 for the whole word. Bits 16-23: the record slot of that dragon |

The state of the text is `gDlgTextState[]` (`s32`):

| Word | Meaning |
|---|---|
| `[0]` | The step: 0 start of page, 1 typing, 2 page full, 3 wait for the next page, other values: at the end |
| `[1]` | The glyph index of the start of the page |
| `[2]` | The count of glyphs shown |
| `[3]` | Set to `0x39` at the start of a page |
| `[4]` | The count of line ends in the page |
| `[7]` | Set to 1 in step 2 when there is a next page |

The rules:

1. A page has 3 lines of 19 glyphs (`0x39` = 57 glyphs). A glyph is 8
   pixels wide and a line 16 pixels high (`0x800BC994`).
2. In step 1 the count goes up by 1 every second frame (bit 0 of the frame
   counter `gFrameCount` (`0x8008A774`)), but not while `gPadPaused` is set.
3. A glyph code 0 ends the line. The count jumps to the next multiple of
   19, and `[4]` goes up. After 3 line ends the page is full (step 2).
4. The pad mask `0x80` (`SM_PAD_CLOSE` on US, `src/job/sm/sm.h`) in step
   1 shows the full page at once.
5. In step 2 the code looks at the glyph after the page. When it is 0
   the text is at its end (step 10). If not, step 3 waits for the mask
   `0x80`, plays sound 3 and starts the next page.
6. In the steps after the end, it sets `gDlgTextDone` to 1.
   **inferred**: the callers test `gDlgTextDone` to know that the text is
   done (`Biobank_Cells` tests it before it calls `Biobank_DrawRemake`).
7. The space code `0xFA0` is drawn as code 0.

The names:

- The player name is 10 glyphs at save offset `0x200` (`0x80084550`).
  It is drawn in red (`0x80, 0x28, 0x28`).
- The dragon name is 10 glyphs at record offset `0x04` of the slot that
  bits 16-23 give (save `0x324 + slot * 0x82`). It is drawn in green
  (`0x28, 0x80, 0x28`).
- The code counts the zero glyphs at the end of each name, and moves the
  rest of the line back by that count. So the line closes up after a
  short name.

Name proposal: `Dlg_DrawText`.

### Tournament_DrawPanel: a tournament menu panel

Status: **measured** for the arguments and the calls that are listed,
**not traced** for each row.

`Tournament_DrawPanel` has 11 arguments (4 in registers, 7 on the stack at
`sp + 0x98`-`0xB0` of its frame). Each caller passes 3 or 0 in most stack
arguments. It draws sprites only, from the rectangle table `0x800F0B54`
(groups of 4 bytes: u, v, w, h) with `Sprite_Set` (`0x8001AE4C`) and
`GsSortSprite` (`0x80035610`). It does not draw glyph text.

What was read:

- Argument 9 (`sp + 0xB0`) and argument 10 (`sp + 0xA8`) select a row,
  0 to 2, at `y + row * 0x30`. A value of 3 or more draws no row.
- Argument 4 (`sp + 0x98`) is split into digits with `Num_SplitDigits`
  (`0x8001B324`). The code at `0x800B5BA8` draws 4 digits and skips the
  leading zeros. This is the "digit loop".
- Argument 0 is a count of highlight bars at the end (`0x800B5DE4`).
- It reads `gBattleCtx[5]`, `D_8010D244`, and `D_8010D230[7]`, `[8]`.
  With `[8]` and `[7]` it selects a row of `0x800F0C4C` (`[8] * 3 + [7]`).
  **inferred**: these are the division and the rank of the tournament.

Not done: the meaning of arguments 1, 2, 3 and 5 to 8, and the text of
the panel. Read the six call sites in `Tournament_Run` with the
tournament text (`0x800EA8F4`).

### WeaponShop_DrawStock: the weapon shop list

Status: **measured** from the disassembly and the matched weapon shop C.

`WeaponShop_DrawStock(arg0)`. `arg0` goes to `Shop_SlidePos` (`0x800D701C`),
which places the window (as in `WeaponShop_OldGear`,
`src/job/sm/800C3144.c`).

1. The price factor is 1.0. When `gWeaponShopSale` is not 0 it is 0.8
   (`0x800C426C`). `WeaponShop_Greet` sets `gWeaponShopSale` to 1 with one
   event line, and `WeaponShop_Buy` uses the same factor (`gWeaponBuyRate`).
   So the shop sells at 20% off after that line.
2. `gShopGearKind & 1` (`gShopGearKind` is `0x800F874D`) selects the list: 0
   weapons, 1 reflectors.
3. `gShopStockList` (`0x8010D34C`) is the stock list, 0 to 2. `WeaponShop_Buy` sets it from
   the stage of the active dragon (see [`town.md`](town.md)).
4. The row count is `gShopWeaponExtra[list] + 2` for weapons and
   `gShopReflectorExtra[list] + 1` for reflectors.
5. Row `r` is the item `(gShopWeaponStock[list][r] + gShopRowStarts[list]) * 2`
   (weapons) or `(gShopReflectorStock[list][r] + gShopRowStarts[list + 3]) * 2`
   (reflectors). The row
   tables have 8 bytes for each list.
6. For each row it draws 12 glyphs of the name (`0x800F6E2C` or
   `0x800F778C`, rows of 12 glyphs) and the price: the halfword of
   `gShopWeaponStats` (`0x800F7EDC`) or `gShopReflectorStats`
   (`0x800F8398`, rows of 12 bytes, six `s16`) times the factor,
   changed to an integer, drawn by `Shop_DrawNumber` (`0x800C3EE0`).

The price uses `__floatsisf`, `__mulsf3` and `__fixsfsi`. So the price
is rounded toward zero after the 20% cut.

### JunkShop_DrawItems: the junk shop items of the day

Status: **measured** for the data, **inferred** for the animation.

`JunkShop_DrawItems()` has no argument. `JunkShop_Init`
(`src/job/sm/800C6540.c`) picks two different items from 10 with
`Rng_Range(10)` into `gJunkDayItems[0]` and `[1]`, when the save byte
`0x238` is 0. `JunkShop_DrawItems` draws them:

- The name: 10 glyphs of `0x800FCEA8`, row `gJunkDayItems[i]`.
- The price: `gJunkItemPrices[gJunkDayItems[i]]`, drawn by `Shop_DrawNumber`.
- `gJunkItemsLeft` (`0x800FCEA4`) (set to 3 by `JunkShop_Init`) and `gJunkItemCursor` (`0x8010D380`) drive a
  slide or fade of the two rows (`0x800CAFD0`-`0x800CB058`).

### Breed_DrawTanks: a breeding room effect

Status: **partly traced**.

`Breed_DrawTanks(mode)`. The first call sets `gBreedTanksReady` to 1, makes the
sprites of the effect (`gTankSprite`, `gTankBaseSprite`, `gTankCreatureSprites`) with
`Sprite_Init` (`0x800D6FCC`), clears `gTankFlashDir`, sets `gTankFlashCount` to 3,
and stores `mode` in `gTankScrollStep`. Each call then moves the sprites. It
takes random numbers with `Rng_Range(3)` and `Rng_Range(0x20)`
(`0x800D59D0`). `mode` 1 comes from `Breed_Combine`, and 0 from the phrase
and name steps. **guess**: mode 1 is the effect of the mixing.

### Biobank_DrawRemake: a Biobank effect

Status: **partly traced**. The function is matched since round 14
(`src/job/sm/800D6158.c`), and the match adds two facts. Before the glyphs, it
draws 4 rows of 24 textured quads (`GsSortPoly` (`0x80035440`)). The quads
move with `gRemakeTextFrames`, and they turn back at x = -0x20 and 0x20. It returns 1
when `j` is 120 or more after the glyph loops, else 0. `j` is at most 24
there, so the result is always 0, and `Biobank_Cells` uses no result.

`Biobank_DrawRemake()` copies 12 bytes from `0x8009FC74` to the stack. The
first call (`gRemakeReady` is 0) sets `gRemakeReady`, loads a picture
(`Tim_LoadEntryAt` (`0x8001AD7C`)), and fills `gRemakeGlyphs` and `gRemakeLineStarts`
with random values. Then it draws glyphs from those arrays (`Text_DrawGlyph`
at `0x800D65F0`). `Biobank_Cells` calls it when `gDlgTextDone` is set and
`gRemakePhase` (`0x8010D3D6`) is 1 or 2. **guess**: it shows a scramble of
glyphs while the Biobank stores or takes out a dragon.

## The save block

The block is `0x1000` bytes at `0x80084350` (US exe). The offsets below
are from its start. Rows that were in [`breeding.md`](breeding.md)
before are marked "known".

| Offset | Address | Size | Meaning | Evidence |
|---|---|---|---|---|
| `0x200` | `0x80084550` | 10 glyphs | The player name | `Dlg_DrawText` draws it at the `playerAt` position, in red |
| `0x224` | `0x80084574` | `s32` | Money (known) | Storage sale adds to it and stops it at 99,999,999 (`0x800A3F80`). The new game sets 200 (`src/job/o1/8009D748.c`) |
| `0x228` | `0x80084578` | `s32` | Year | Drawn as 4 digits by the map and `Rest_Run`. The new game sets 201 |
| `0x22C` | `0x8008457C` | `s32` | Month, 1 to 12 | The row of the month names is `month - 1` |
| `0x230` | `0x80084580` | `s32` | Day (known) | |
| `0x234` | `0x80084584` | `s32` | Hour, 6 to 21 in steps of 3 (known) | The map tint uses `hour / 3 - 2` |
| `0x238` | `0x80084588` | `u8` | Flags of the shops. Bit 0: set by a weapon shop line, cleared when the player enters a place that is not the junk shop | `TownMap_Enter`, `WeaponShop_Leave`, `JunkShop_Init` |
| `0x239` | `0x80084589` | 100 bytes | The count of each weapon in storage | `WeaponStorage_Run` |
| `0x29D` | `0x800845ED` | 78 bytes | The count of each reflector in storage | `ReflectorStorage_Run` |
| `0x320` | `0x80084670` | 18 records of `0x82` bytes | The dragon records. Slot 0 is the active dragon, slot 17 the new one (known) | `breeding.md` |
| `0xC54` | `0x80084FA4` | 16 entries of `0x38` bytes | The champion list | `Records_Run` (see [`town.md`](town.md)) |
| `0xFD4` | `0x80085324` | 15 bytes | The trophies, 3 rows of 5 | `Records_Run` |

`JunkShop_Init` also reads this byte as `D_80084588` (`u8`) and picks
new items of the day only when it is 0.

### New dragon record fields

The offsets are from the start of a record. See
[`breeding.md`](breeding.md) for the others.

| Offset | Size | Meaning | Evidence |
|---|---|---|---|
| `0x03` | 1 | 0 while a stage step is due. **inferred**: the dragon is a cocoon then. The map draws a still picture in place of the model, and storage refuses gear | `TownMap_Run` `0x800A0D0C`, `WeaponStorage_Run` `0x800A39B8` |
| `0x62` | `s16` | Evasion (**inferred**: the label at its row of the rank panel). `Dragon_ApplyGrowth` makes it from SPEED and the weight of the dragon and its gear | `Dragon_DrawGearPanel` (`0x800A24F4`) row 7 |
| `0x64` | `s16` | Damage (**inferred**: the label at its row). Made from MUSCLE and the power of the weapon, plus 10% when the weapon attribute is the type of the dragon | `Dragon_DrawGearPanel` row 6 |
| `0x6F` | 1 | The equipped weapon, 0 to 99. 100 is none | The storage equip writes it (`0x800A3C38`) |
| `0x75` | 1 | The equipped reflector, 0 to 77. 78 is none | The storage equip writes it |

This answers a guess of [`breeding.md`](breeding.md): the tables at
`0x800DEC90` (101 rows) and `0x800DF14C` (79 rows) are the weapon and
reflector stats. The last row of each is the "none" item.

### The gear stat rows

Rows of 12 bytes, six `s16`:

| Row offset | Weapon (`0x800DEC90`) | Reflector (`0x800DF14C`) |
|---|---|---|
| `0x00` | The value that storage divides by 4 for a sale. **guess**: the price | The same |
| `0x02` | Power | The reflect percentage (**inferred** from the label) |
| `0x04` | A luck rating, drawn as one glyph (**inferred** from the label) | The reflect value (**inferred** from the label) |
| `0x06` | Weight, whole part (signed) | The same |
| `0x08` | Weight, hundredths | The same |
| `0x0A` | Attribute: a row of `0x800DDBA8` (fire, aqua, storm, neutral) | not read |

## Rename list

Each name follows [`names.md`](names.md). The evidence is above.

| Name | Evidence |
|---|---|
| `Dlg_DrawText` | draws a line of glyphs in pages of 3 by 19, with the player and dragon names put in |
| `gDlgTextState` | the step, page start and count of `Dlg_DrawText` |
| `gDlgTextDone` | set to 1 when the text is at its end (**inferred** use) |
| `WeaponShop_DrawStock` | draws the names and prices of the stock list, times 1.0 or 0.8 |
| `JunkShop_DrawItems` | draws the two items of `gJunkDayItems` with `gJunkItemPrices` |
| `gJunkDayItems` | `JunkShop_Init` puts two different random items in it |
| `gWeaponShopSale` | when not 0 the price factor is 0.8 |
| `gTownMapStep` | the state word of `TownMap_Run` |
| `D_8010D228` (no name: three scenes use it) | 0 none, 1 status panel, 2 gear and rank panel |
| `gWeaponStats` | the stat rows that storage, the rank panel and `Dragon_ApplyGrowth` read for the weapon of record `0x6F` |
| `gReflectorStats` | the same for the reflector of record `0x75` |
| `gWeaponNames` | the name rows that weapon storage and the rank panel draw |
| `gReflectorNames` | the same for reflectors |

`Tournament_DrawPanel`, `Breed_DrawTanks` and `Biobank_DrawRemake` keep
their names: their purpose is not read well enough.

## Not done

- `Tournament_DrawPanel`: the meaning of most arguments.
- `Breed_DrawTanks` and `Biobank_DrawRemake`: the full effect, and what `mode`
  changes.
- `JunkShop_DrawItems`: the slide states of `gJunkItemsLeft`.
- The save block from `0x000` to `0x1FF`, and from `0x340` to `0xC53`
  except the records.
- JP: the JP save block has shorter name fields (`breeding.md`). The JP
  offsets of the fields above are not measured.

## For a matching try

### Dlg_DrawText `0x800BC434`

- 372 instructions. Frame `0x68`. Saves `$ra`, `$fp`, `$s0`-`$s7`. The
  fifth argument is read from `sp + 0x78`. It is kept as a whole word at
  `sp + 0x2C`, its low half at `sp + 0x30`, and bits 16-23 at `sp +
  0x34`. Expect `s32 dragonAt` with `(u16)dragonAt` and
  `(dragonAt >> 16) & 0xFF` as two locals.
- `playerAt` stays in `$fp`. The two name lengths are counted into the
  stack slots `sp + 0x38` and `sp + 0x3C` (spilled counters).
- The step test compares 1 first, then `< 2`, 0, 2, 3 (`0x800BC548`).
  A `switch` with cases 0 to 3 and a default gives that code. This doc
  said "an `if` chain, not a `switch`" before the match of round 14
  (`src/job/sm/800BC434.c`).
- Callees: `Snd_PlaySe`, `Text_SetGlyphStyle`, `Text_DrawGlyph`.
- Globals: `gDlgTextState` (`s32 [8]`), `gDlgTextDone` (`s32`),
  `gFrameCount` (`s32`), `gPadPaused` (`s32`), `gPadPressed`,
  `gSave` (as `s16` at `0x200` and the record names at `0x324`).
- Start from: `WeaponShop_RunStep` (`src/job/sm/800BFF48.c`) for the call
  form. The JP and US calls differ in their arguments.

### Tournament_DrawPanel `0x800B4E2C`

- 1068 instructions. Frame `0x88`. Saves `$ra`, `$fp`, `$s0`-`$s7`.
  Stores `$a0`-`$a3` to their home slots (`sp + 0x88`-`0x94`) and reads
  them back many times with `$t4`. Expect many uses of each argument.
- The digit loop at `0x800B5BA8` tests the four digits of
  `Num_SplitDigits` with an `if` chain for each position. This is the
  "12 differences from a match" spot named in the brief. It looks like
  `if (i == 0 && !d0) skip; if (i == 1 && !d1 && !d0) skip; ...`.
- Callees: `Sprite_Set`, `GsSortSprite`, `Num_SplitDigits`.
- Globals: `gTournamentPanelRects` (`u8 [][4]`), `gTournamentClassPlaces`, `gOpponentNamePlaces`,
  `gBattleCtx`, `D_8010D244`, `D_8010D230`, `D_80092224` (`Unk24`).

### WeaponShop_DrawStock `0x800C4228`

- 441 instructions. Frame `0x80`. Saves `$ra`, `$fp`, `$s0`-`$s7`. The
  float factor is a local at `sp + 0x50`, set from `1.0f` or `0.8f`
  before any call.
- Two loops, one for weapons and one for reflectors, that differ only in
  their tables. The row counters are `s16` (`sll 16`, `sra 16` on each
  use).
- Callees: `Shop_SlidePos`, `Sprite_Init`, `GsSortFastSprite`
  (`0x80035E30`), `GsSortBoxFill` (`0x80035360`), `Text_SetGlyphStyle`,
  `Text_DrawGlyph`, `__floatsisf`, `__mulsf3`, `__fixsfsi`, `Shop_DrawNumber`.
- Start from: `WeaponShop_Buy` (`src/job/sm/800C1D68.c`), which uses the
  same stock tables and factor, and `Shop_DrawNumber` for the price draw.

### JunkShop_DrawItems `0x800CAC94`

- 370 instructions. Frame `0x60`. Saves `$ra`, `$fp`, `$s0`-`$s7`.
- Two rows, with `s16` counters. The slide uses `gJunkItemsLeft` (`u8`) and
  `gJunkItemCursor` (`s16`).
- Callees: `GsSortSprite`, `GsSortBoxFill`, `Text_SetGlyphStyle`,
  `Text_DrawGlyph`, `Shop_DrawNumber`.
- Start from: `JunkShop_BuyItem` (`src/job/sm/800C73E8.c`) and
  `WeaponShop_DrawStock` above (the same row layout).

### Breed_DrawTanks `0x800D49EC` and Biobank_DrawRemake `0x800D6158`

- 1288 and 334 instructions. Frames `0x80` and `0x88`. `Biobank_DrawRemake`
  does not save `$fp`.
- `Biobank_DrawRemake` copies a 12-byte struct from `.rodata` (`0x8009FC74`)
  with `lwl`/`lwr`: a local `struct` initialized from a constant.
- Both use `Rng_Range`, so both change the random seed. A match must
  keep the order of the calls.

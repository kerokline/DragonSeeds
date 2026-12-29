# Breeding: from the phrase to the dragon record

Status: **measured** 2026-12-20 on the US disc, from the matched C of
`JOB/SM.X`, which includes `Nursery_MakeDragon` (`0x800D1F18`,
`src/job/sm/800D1F18.c`). Lines marked **inferred** or **guess** are
not measured. Names are in [`names.md`](names.md).

## The inputs

| Input | Where | Set by |
|---|---|---|
| Species | `gBreedSpecies` `0x80100BE0`, bits 0-2 | `Breed_PickSpecies` |
| Phrase | `gBreedPhrase` `0x80100BE6` | `Breed_PhraseSelect`, then `Breed_Combine` |
| Name | `gNameEntryText` `0x8010D1C0`, 10 codes on US | `Breed_NameDragon` |
| Name sum | `gBreedNameSum` `0x80100BE4` | `Breed_NameDragon`: the sum of the first 6 codes of the name, modulo 6 |
| Name category | `gBreedNameCategory` `0x80100CDC` | `Breed_NameDragon`: 0, or 1 to 8 when the name is in one of the eight word lists (`0x8009FB58`) |
| Two boosts | `gNurseryBoosts` `0x8010DAA2`, two bytes | A Nursery step. Each is 1 to 6: one of the six values on the panel |

## The phrase becomes one byte

1. `Breed_PhraseSelect` keeps the first word index in bits 8-11 of
   `gBreedPhrase` and the second in bits 0-3.
2. `Breed_Combine` packs it: `first * 16 + second`. So a phrase is a
   number from 0 to 255.
3. Three times of four (`Rng_Range(4) > 0`), `Breed_Combine` adds
   `Rng_Range(5) - 2` to the number, and wraps it at 0 and 255. So the
   result can be up to 2 rows from the phrase that the player chose.

## The tables

All are in the `.rodata` of `JOB/SM.X`.

| Table | US address | Shape | Use |
|---|---|---|---|
| `gBreedPhraseStats` | `0x8009E400` | 256 rows of 9 unsigned bytes | Base values for each phrase number |
| `gBreedSpeciesStats` | `0x8009ED00` | 8 rows of 9 signed bytes | Added to the phrase row |
| `gBreedPhraseRates` | `0x8009ED48` | 256 rows of 5 unsigned bytes | A second set of five values for each phrase number |
| `gBreedSpeciesRates` | `0x8009FBC0` | rows of 5 bytes, one row for each species | When a byte is not 0, it replaces the value from `0x8009ED48` |
| `gBreedCategoryRates` | `0x8009FBE8` | rows of 5 signed bytes, one row for each name category | Changes the second set (see below) |

The tables are the same on both discs (**measured** 2026-12-25, see
"Compared with JP").

`Breed_DrawStats` (`0x800D3F18`) draws columns 0 to 6 of the sum of the
phrase row and the species row. This is the panel that the player sees
in the breeding room and in the Nursery.

## What Nursery_MakeDragon writes

The code is at US `0x800D2A2C`-`0x800D30A4`. It runs when the player
confirms in the last Nursery step. It works in `float`.

For each column `i` from 0 to 8:

1. `v[i] = phrase row[i] + species row[i]`.
2. `v[0]` is divided by 10.
3. `v[i]` is multiplied by 1.2 when `i + 1` is one of the two boosts,
   and by 1.1 when it is not.

The second set, for `i` from 0 to 4:

1. `g[i]` is the byte from `0x8009ED48` for the phrase, or the species
   byte from `0x8009FBC0` when that byte is not 0.
2. When the name category is 1, `g[i]` is replaced by the category row of
   `0x8009FBE8`. For any other category, the category row is added.

The record is slot 17 of the 0x82-byte dragon records in the save block:
`0x80084350 + 0x320 + 17 * 0x82 = 0x80084F12`. Offsets are from the start
of the record.

| Offset | Size | Value | Meaning |
|---|---|---|---|
| `0x01` | 1 | from the species (`Breed_NameDragon`) | The species number. `Dragon_DrawSummary` (`0x800A18AC`) uses it, less 10 when it is 10 or more, times 3, as the row of the species name table `0x800DFA00` |
| `0x02` | 1 | from `gBreedNameSum`, by species (see "The type") | The index of the TYPE label on the status panel: 0 Fire, 1 Aqua, 2 Storm. So the name selects the type |
| `0x04` | 20 | the name | |
| `0x36`, `0x38` | 2, 2 | whole part of `v[0]`, and its fraction times 100 | Weight (**measured** 2026-12-25, see "Weight") |
| `0x3A`, `0x3C` | 2, 2 | the same for `v[1]` | HP |
| `0x3E`, `0x40` | 2, 2 | the same for `v[4]` | SPEED |
| `0x42`, `0x44` | 2, 2 | the same for `v[2]` | MUSCLE |
| `0x46`, `0x48` | 2, 2 | the same for `v[5]` | SPECIAL |
| `0x4A`-`0x5C` | 2 each | five pairs: `g[i] / 100`, then `g[i]`, less 100 when it is 100 or more. The order is `g[0]`, `g[1]`, `g[3]`, `g[2]`, `g[4]` | The growth rate of each of the five values above, in the same order: `0x4A` for `0x36`, `0x4E` for HP, `0x52` for SPEED, `0x56` for MUSCLE, `0x5A` for SPECIAL. A rate of 1.00 is stored as 1 and 0 (see "Growth rates") |
| `0x5F` | 1 | `v[3]` | WISDOM |
| `0x60` | 1 | `v[6]` | ATTACKS: the count of special attacks |
| `0x66` | 1 | 0 when a boost is value 3 (Muscle), 1 when a boost is value 6 (Special), and 2 when not. The first boost is tested first, so with both values the first boost decides | The branch of the form tree: 0 and 1 select a branch, and 2 lets the game select one at random (see "The form") |
| `0x67` | 1 | 1 for the phrase numbers `0x20`, `0x23`, `0x24`, `0x25`, `0x2A` and `0x2B` (a `switch` with the jump table `0x8009FC3C`), 0 for all others | When it is 1, the fourth stage step always gives the third last form (see "The form") |
| `0x68` | 1 | 0 | not known. No reader is found in the C of any image |
| `0x69`, `0x6A` | 1, 1 | `v[7]`, `v[8]`. The array of the nine values has eight slots in the stack frame, so `v[8]` is written to the slot where the function saved `$s0` | The first two of six bytes, one for each stage step. A stage step adds the byte of the step before it to WISDOM (see "The form") |

The meaning of SPEED, MUSCLE, SPECIAL, WISDOM and ATTACKS is measured:
the status panel `0x800A1E58` draws each of these labels beside the
record field at that offset. HP is measured from `JunkShop_UseItem`:
the item that shows the HP line of the table `0x8010036C` changes the
field at `0x3A`.

### Weight

Status: **measured** 2026-12-25 from the matched C, and from the glyph
codes of the JP disc.

1. `Nursery_MakeDragon` multiplies `v[0]` by 1.2 when a boost is 1.
2. The help text of boost 1 is row 1 of `gNurseryBoostTexts`. Its subject
   is the weight, on both discs.
3. `Nursery_MakeDragon` writes `v[0]` to record offset `0x36`.
4. The JP `Dragon_DrawSummary` draws two label glyphs to the left of
   record offset `0x36`. The JP help text of boost 1 starts with the same
   two glyphs.

So record offset `0x36` is the weight.

## The type

`Nursery_MakeDragon` has a jump table on the species (`0x8009FC1C`, 8
cases, code at `0x800D2430`-`0x800D2714`). `n` is `gBreedNameSum`, from 0
to 5. The species order is the order of the species name table.

| Species | Rule | Types |
|---|---|---|
| 0 Saurian, 1 Winged | `n / 2` | Fire, Aqua, Storm |
| 2 Beetle, 7 Evil | `(n / 3) * 2` | Fire, Storm |
| 3 Wasp | `n / 3 + 1` | Aqua, Storm |
| 4 Crustacean | 1 | Aqua |
| 5 Natura | 2 | Storm |
| 6 Spirit | `n / 3` | Fire, Aqua |

## The form

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`Dragon_ApplyGrowth` (`0x800BE048`-`0x800BE7E0`) and the matched C of
`Dragon_DrawSummary` (`JOB/SM.X`) and `Duel_PlaceWagers` (`0x800A0D88`,
`JOB/VM.X`).

The form of a dragon is not stored. Two record bytes give it:

| Offset | Meaning |
|---|---|
| `0x28` | The stage, from 0 to 5. A stage step adds 1 |
| `0x29` | The path, from 0 to 11. It is `6 * a + 3 * b + c` (below) |

`Duel_PlaceWagers` of `JOB/VM.X` reads the form number from a table of 12
rows of 6 bytes (`0x800AA664`): the row is the path and the column is the
stage. The table has 11 form numbers, 0 to 10, and it is a tree:

| Stage | Form number |
|---|---|
| 0 | 0 |
| 1 | 1 when `a` is 0, 2 when `a` is 1 |
| 2 | 3 when `a` is 0, 4 when `a` is 1 |
| 3 | 5, 6, 7 or 8, from `a` and `b` |
| 4 and 5 | The form of stage 3 when `c` is 0. 9 when `c` is 1. 10 when `c` is 2 |

So each species has 11 forms. The record offset `0x01` is the species.

Only one function in the eight US images reads record offset `0x66`:
`Dragon_ApplyGrowth`, at `0x800BE2C0`. A scan of each image for a load
of a byte at that offset, from a record pointer, from the save block or
from an absolute address, found no other reader.

`Dragon_ApplyGrowth` adds its time argument to the record offset `0x26`. The
argument is a count of 3-hour steps, and a game day from 06:00 to 24:00 has
6 of them (`Rest_Run` (`0x800A7800`), matched C). Each 6 steps add 1 to the
age at `0x24` (999 at most), so the age is in days. Then, when the record
offset `0x03` is 0, the function sets it to 1 and makes a stage step. A jump
table on the stage (`0x8009E0C8`, 5 cases) sets the path:

| Stage before the step | What the step does |
|---|---|
| 0 | `a` is the byte at `0x66` when that byte is 0 or 1. If not, `a` is `Rng_Range(2)`. The path becomes `6 * a` |
| 1 | No change to the path |
| 2 | `b`: with `n` = record `0x2C` and `age` = record `0x24`, `b` is 1 when `n * 100 / (age * 6)` is more than 40, and 0 when not, or when `n` is 0. A debug print calls the two results "A TYPE" and "B TYPE". The path grows by `3 * b` |
| 3 | `c`: see below. The path grows by `c` |
| 4 | No change to the path |
| 5 or more | The step sets the record offset `0x00` to 0, but not for slot 17. It also sets `gDragonDeparted`, and the town map then runs scene 18 (`0x800B88F8`), which shows a line of the forest keeper. **inferred**: the dragon leaves for the forest. A debug string calls this "DRAGON DIE". The owner's account (not measured): an old dragon is sent to the forest, and only a dragon that dies in combat is dead |

The value `c` of the fourth step:

1. When the record offset `0x67` is 1, `c` is 2.
2. If not, `p` is 10 when the record offset `0x30` is 0. In all other
   cases `p` is WISDOM divided by 4, and 25 at most.
3. The game makes up to 10 rounds. In each round it takes three random
   numbers from 0 to 100. When the first is 10 or less, `c` is 1. If not,
   when the second is `p` or less, `c` is 2. If not, when the third is
   `90 - p` or less, `c` is 0. If not, the next round starts.
4. After 10 rounds with no result, `c` is 0.

So a high WISDOM makes form 10 more probable, and some phrases give form
10 always.

The names agree with this. `Dragon_DrawSummary` draws the species name from
the table `0x800DFA00`, which has three names for each species. A table
of 3 rows of 6 bytes (`0x800E46DC`) gives a class from `path % 3` (the
value `c`) and the stage. Class 5 draws the second name and class 6 the
third. Classes 5 and 6 are only at stages 4 and 5, in the rows of `c` 1
and 2. `Dragon_ApplyGrowth` makes no time step and no growth for a
record of class 6. It sets only the two derived values (see "What
Dragon_ApplyGrowth does").

Other facts from the stage steps (read from the disassembly):

- A step adds a byte to WISDOM, 99 at most. The bytes are at record
  offsets `0x69` to `0x6E`, one for each stage, and a step uses the byte
  of the stage before it. `Nursery_MakeDragon` writes the first two. The
  steps write the others: the step of stage 1 writes 2 to the last four,
  the step of stage 2 writes 8 to 12, the step of stage 3 writes 4 to 6
  when `c` is 0 or 1, and the step of stage 4 writes 3.
- The same bytes are the length of each stage in days (see "What
  Dragon_ApplyGrowth does"). So a stage that lasts longer also gives more
  WISDOM.
- The 8 to 12 of stage 2 comes from `record 0x2E * 100 / record 0x2C`:
  8 below 50, 9 below 75, 10 below 90, 11 below 95, and 12 from 95.
  `0x2E` is the count of wins (**measured** 2026-12-21, US: the ending
  poster, [`two-player.md`](two-player.md)). **inferred**: `0x2C` is the
  count of fights, because the quotient is used as a percentage.
- A step with a stage above 0 also adds `(100 - that percentage) / 20`
  to ATTACKS, 99 at most, when `0x2C` is more than 0.

## The classes

Status: **measured** 2026-12-25 on both discs. The two tables have the same
bytes on US and JP. The row is `c`, which is `path % 3`, and the column is
the stage.

| Table | US | JP | Row 0 | Row 1 | Row 2 |
|---|---|---|---|---|---|
| `gDragonClassTable` | `0x800E46DC` | `0x800E02C8` | 0 1 2 3 4 4 | 0 1 2 3 5 5 | 0 1 2 3 6 6 |
| `gStageNameIndex` | `0x800E46F0` | `0x800E02DC` | 0 1 2 3 4 4 | 0 1 2 3 5 4 | 0 1 2 3 6 6 |

`Dragon_DrawSummary` draws row `gStageNameIndex` of `gStageNames`. In our
words, the rows are: 0 and 1 baby, 2 adult, 3 senior, 4 old, 5 mutant,
6 super, 7 wild. `Dragon_ApplyGrowth` also reads this table for the decline
and for the end of the dragon (see "Each record"). The result:

| `c` | Decline (10% each day) and the end at a stage sum |
|---|---|
| 0 | At stages 4 and 5 |
| 1 | At stage 5 only |
| 2 | Never. `gDragonClassTable` is 6, so the function makes no step for the record |

## The dragon record

Status: **read** from the matched C, except where another doc is named.
The type is `DragonRec` in `include/exe_types.h`. The US record is `0x82`
bytes. The JP record is `0x72` bytes, and its name has `0x10` bytes less.
So each JP offset after the name is the US offset less `0x10`.

These members have a name in the C: `kind`, `species`, `type`, `awake`, `name`, `age[2]`, `stage[2]`,
`rank[2]`, `greetBits`, `wisdom`, `attacks`, `stageDays[6]`, `gear[2]`, `battleSpecies` and `battleForm`. `age`,
`stage` and `rank` are arrays, because the matched C uses them with an index: `stage[1]` is the path, and
`rank[0]` is the division. The other members have the US offset as their name (`unk36`).

| US | JP | Meaning |
|---|---|---|
| `0x00` | `0x00` | 0 is an empty record, 1 is a dragon, 2 is a wild dragon |
| `0x01` | `0x01` | Species. Wild dragons have a value of 10 or more |
| `0x02` | `0x02` | Type: 0 Fire, 1 Aqua, 2 Storm |
| `0x03` | `0x03` | 0 while a stage step is pending (the cocoon), 1 when not |
| `0x04` | `0x04` | Name: `0x20` bytes on US, `0x10` bytes on JP |
| `0x24` | `0x14` | Age in days |
| `0x26` | `0x16` | 3-hour steps of the current day |
| `0x28`, `0x29` | `0x18`, `0x19` | Stage and path |
| `0x2A`, `0x2B` | `0x1A`, `0x1B` | Division and best rank ([`tournament.md`](tournament.md)) |
| `0x2C`-`0x34` | `0x1C`-`0x24` | Battles, wins, losses, KO wins, draws ([`two-player.md`](two-player.md)) |
| `0x36`-`0x48` | `0x26`-`0x38` | Weight, HP, SPEED, MUSCLE, SPECIAL: a whole part and a fraction for each |
| `0x4A`-`0x5C` | `0x3A`-`0x4C` | The growth rates, in the same order |
| `0x5E` | `0x4E` | Greeting bits: `0x10` training, `0x20` weapon shop, `0x40` junk shop. A title sets them, and each place clears its bit. Bit 0: the champion entry is written |
| `0x5F`, `0x60` | `0x4F`, `0x50` | WISDOM and ATTACKS |
| `0x62`, `0x64` | `0x52`, `0x54` | Evasion and attack power, from `Dragon_ApplyGrowth` |
| `0x66`, `0x67` | `0x56`, `0x57` | Branch of the form tree, and the byte that forces the third form |
| `0x69`-`0x6E` | `0x59`-`0x5E` | The length of each stage in days |
| `0x6F`-`0x74` | `0x5F`-`0x64` | The weapon (`GearSlot`). Byte 0 is the item, and 100 is none |
| `0x75`-`0x7A` | `0x65`-`0x6A` | The reflector. Byte 0 is the item, and 78 is none |
| `0x7C`, `0x7E` | `0x6C`, `0x6E` | Species and form for the battle |

### The battle fields

The scene that starts a battle copies offsets `0x70` to `0x7E` from the
other fields and the gear tables. These functions write the species and
the form (read, US):

| Image | File | Use |
|---|---|---|
| SM | `src/job/sm/800AAFC0.c` | Wager battle |
| SM | `src/job/sm/800ADF18.c` | Tournament |
| SM | `src/job/sm/800B8EF0.c` | Training |
| CM | `src/job/cm/8009F830.c` | Two players with memory cards |
| VM | `src/job/vm/800A0D88.c` | `Duel_PlaceWagers` |
| DM | `src/job/dm/8009DF50.c`, `800A35B4.c` | The demo |

`JOB/VS.X` is the only reader: `src/job/vs/800B98B4.c` selects the sound
bank and the model file, and `800BEA9C.c` selects the fighter values.

## Compared with JP

Status: **measured** 2026-12-25 with a byte compare of the two `JOB/SM.X`
files. These tables have the same bytes on both discs:

| Table | US | JP |
|---|---|---|
| `gBreedPhraseStats` | `0x8009E400` | `0x8009CC00` |
| `gBreedSpeciesStats` | `0x8009ED00` | `0x8009D500` |
| `gBreedPhraseRates` | `0x8009ED48` | `0x8009D548` |
| `gBreedSpeciesRates` | `0x8009FBC0` | `0x8009E9AC` |
| `gBreedCategoryRates` | `0x8009FBE8` | `0x8009E9D4` |
| `gModelForms` | `0x800E4694` | `0x800E0280` |
| `gWeaponStats` | `0x800DEC90` | `0x800DB6E4` |
| `gReflectorStats` | `0x800DF14C` | `0x800DBBA0` |
| `gMonthDays` | `0x800E486C` | `0x800E03E8` |

The form tree is also in CM, DM, TM and VM. All copies have the same 72
bytes on both discs. `JOB/VS.X` and `JOB/O1.X` do not have these bytes.

## The phrases that JP refuses

Status: **measured** 2026-12-27 on the JP disc, from the tables of
`JOB/SM.X`, decoded with `tools/native/textcodec.py`. The reason for the
list is **inferred**.

A JP phrase has three parts. The player also selects the link word, which
is always "is" on US:

| Bits of `gBreedPhrase` | Part | JP table | Count |
|---|---|---|---|
| 8-11 | First word | `gBreedWordsFirst` `0x8009C7D8` | 16 |
| 4-7 | Link word | `gBreedWordLink` `0x8009C878` | 5: で, に, は, の, が |
| 0-3 | Second word | `gBreedWordsSecond` `0x8009C884` | 16 |

So there are 1,280 phrases. `Breed_PhraseSelect` (JP `0x800CAE80`)
compares the phrase with the 365 numbers of `gBreedRefusedPhrases`
(`0x8009C924`), which are sorted and all different. When it finds the
phrase, it shows the text at `0x800F602C`: the host says that the phrase
is strange, and asks the player to think again.

| Link | Refused, of 256 | Pattern |
|---|---|---|
| の | 144 | Exactly the second words that are verbs (0 to 6, 11 and 14), with all 16 first words |
| で | 118 | Most second words that are nouns: 10 with all first words, 12 with 15, 8 and 9 with 14, 7 with 12. Also first words 0 and 1 with all second words, and 4 with 15 |
| に | 53 | No single rule. Second words 10 (10 times) and 13 (9 times) are the most frequent |
| が | 30 | First words 13 and 14 (10 times each), second word 10, and three others |
| は | 20 | First word 13 (11 times), and second word 10 with 9 other first words |

**Inferred:** the list removes bad grammar and strange Japanese. The の
rule is exact, because の cannot join a noun to a verb at the end of a
phrase. The others have exceptions, so a person probably selected them.

A refusal has no effect on the dragons that are possible:

- `Breed_Combine` drops bits 4-7 when it makes the phrase number. So the
  link word does not change the values.
- No pair of words is refused with all five link words. So the player can
  select each of the 256 rows on JP.

The words are not a translation of each other, row by row. For example,
first word 9 is 炎 (flame) on JP and "The ice" on US. Compare phrases
between the discs by number, not by meaning.

## The small tables

- `gBreedSpeciesStats`: the Saurian row is all 0. Wisdom and the count of
  special attacks are 0 in all rows. Columns 7 and 8 are from -2 to 2.
- `0x8009FBC0` (species rates, in the order weight, HP, Muscle, Speed,
  Special): each species replaces one or two rates. Winged and Wasp
  replace the weight rate with 0.85, and Natura with 1.40. The other five
  species keep the weight rate of the phrase.
- `0x8009ED48` (phrase rates): the weight rate is from 0.70 to 2.00.
- `0x8009FBE8` (name categories): category 1 makes all five rates 0.10.
  Category 2 adds 0.20 to all five. Categories 3 to 8 add or subtract
  0.20 on one or two rates.

## The eight name lists

Status: **measured** 2026-12-21 on both discs, from `JOB/SM.X`. The
subject of each list is **inferred** from the decoded names. The lists
are game text, so this section gives counts and subjects, not the names.

How to measure: `Breed_NameDragon` copies a table of eight pointers to
its stack (`src/job/sm/800CE924.c`). Each pointer is one list. A list is
rows of 16-bit glyph codes, and a row with a first code of 0 ends it. No
tool in `tools/` prints the lists yet. The JP codes decode with the JP
code map in [`text.md`](text.md).

| | US | JP |
|---|---|---|
| Pointer table | `0x8009FB58` | `0x8009E958` |
| First list | `0x8009F248` | `0x8009DA48` |
| Category rows | `0x8009FBE8` | `0x8009E9D4` |
| Codes in a row | 10 | 8 |
| Codes that the check compares | 10 | 6 |
| Entries in all lists | 100 | 226 |

The category rows are the same bytes on both discs. Row 0 is for a name
that is in no list. The order of a row is weight, HP, Muscle, Speed,
Special.

| List | Change of the rates | US entries | JP entries | US subject | JP subject |
|---|---|---|---|---|---|
| 1 | All five become 0.10 | 10 | 41 | Rude words and two drugs | Rude words and body words. Most come in both kana sets |
| 2 | +0.20 on all five | 10 | 59 | Names from religion, and four given names | Japanese given names, names of the game's own dragons, and Sony and its console |
| 3 | +0.20 weight | 10 | 14 | Game companies | Game companies and two game magazines |
| 4 | +0.20 Muscle | 20 | 22 | Heroes of US comics | Film monsters, giant heroes and robots of Japanese film and TV, and three game shops |
| 5 | +0.20 Special | 10 | 29 | Fighters of one fighting game, and two more game heroes | Heroes and mascots of console games, and Jaleco and one of its heroes |
| 6 | -0.20 weight and Muscle | 20 | 30 | Villains, then women of comics, films and games | Monsters of a rival monster-raising game, Sega, fighters of one fighting game, the cast of one anime, and women of games |
| 7 | +0.20 HP | 10 | 15 | US presidents and generals | Warlords of old Japan, forms of address, and company ranks |
| 8 | -0.20 HP | 10 | 16 | Fighters of two fighting games, and others | Monsters of one monster-collecting game only |

What the comparison shows:

- The two discs have the same eight lists with the same effects. JP has
  more than two times the entries of US. 202 of the JP entries are
  different names (measured 2026-12-25), because a word in both kana sets is
  two entries. [`shared-names.md`](shared-names.md) has the one set of the native build.
- Each US list keeps the idea of its JP list, but with names that a US
  player knows. Four company names are in list 3 of both discs.
- On JP, Sony is in list 2 and Sega is in list 6. On US, both are in
  list 3.
- The given names of list 2 are probably names of the staff, on both
  discs. This is a **guess**: compare them with the credits to check it.
- Ten of the 11 dragon names of JP list 2 are in the fixed list of 464
  dragon names (JP `JOB/SM.X`, `gRosterNames`, measured 2026-12-25).
- Two JP names are in list 2 and also in list 6. The check stops at the
  first list that has the name, so the entries of list 6 are never used.
  One JP name is in list 2 three times, and one is in list 8 two times.

## Growth rates

Three places read the pairs at `0x4A`-`0x5C`. Each one multiplies a gain
by the rate. The active dragon is slot 0 of the records (`0x80084670`).

| Reader | US address | What it does |
|---|---|---|
| `JunkShop_UseItem`, `Item_RaiseStat` | `0x800C7BFC`, `0x800C8AEC` | An item adds `value * 0.04 * rate` to SPECIAL, MUSCLE, HP or SPEED. The matched C shows this |
| `Training_Run` | `0x800BB8B4` in `0x800B8EF0` | Multiplies the three battle counts by the rates of MUSCLE, SPEED and SPECIAL, only to show them on the result screen. `Dragon_ApplyGrowth` stores the growth, and `JOB/VS.X` makes the counts ([`training.md`](training.md)) |
| `Dragon_ApplyGrowth` | `0x800BE048` | For slot `arg2` and slot 17, multiplies a gain by each rate and adds the result to the value. The matched C shows this (see the next section) |

So the phrase, the species and the name category set how fast a dragon
grows, and not only where it starts.

## What Dragon_ApplyGrowth does

Status: **measured** 2026-12-20 on the US disc, from the matched C
(`src/job/sm/800BE048.c`). The function does integer arithmetic only. It
calls no soft-float helper.

`Dragon_ApplyGrowth(mode, save, slot, steps, g1, g2, g3)`:

| Argument | Meaning | Values that the callers give |
|---|---|---|
| `arg0` (mode) | 0: time passes. 1: time passes and the training gains apply | 0 or 1 |
| `arg1` | The save block index. The block is `0x1000` bytes (`gSave[arg1]`) | 0 in each caller that was read |
| `arg2` | The first record slot. The second pass always uses slot 17 | 0 in each caller that was read |
| `arg3` (steps) | The count of 3-hour steps | 1, 2, or the steps to 06:00 of the next day (`Rest_Run`) |
| `arg4`-`arg6` | The gains for SPEED, MUSCLE and SPECIAL | 0, or three words from `gBattleCtx + 0x28`-`0x30` (`Training_Run`, `0x800BB6F0`) |

The callers were read from the disassembly: `0x800AB91C`, `0x800B972C`,
`0x800B9DA4` and `0x800BB760` in `0x800B8EF0`, `0x800D8704` and
`0x800DCA74`, and the matched C of `Rest_Run` and three `_Leave` steps.
Only `0x800BB760` and the two at `0x800D8704` and `0x800DCA74` give mode
1. The two give zero gains, after they add to MUSCLE or SPECIAL of slot 0.
`Rest_Run` gives 10, 10 and 10 with mode 0, so those gains have no effect.

### The calendar

For each step, the function adds 3 to the hour (save offset `0x234`). At
24, the hour becomes 6 and the day (`0x230`) goes up by 1. The two bytes
`gShopStockAge[0]` and `[1]` also go up by 1. They are the age in days of the
weapon stock and the reflector stock of the weapon shop (see below). When
the day is more than the length of the month, the day becomes 1 and the
month (`0x22C`) goes up by 1. After month 12 comes month 1 of the next
year (`0x228`). After year 9999 comes year 0.

The month lengths are 12 halfwords at `0x800E486C`. Their sum is 365, and
the second is 28. So the year has no leap day.

`WeaponShop_Init` (`0x800C010C`, read) uses the two bytes:

- When byte 0 is not 0, the shop takes six new random weapons (two loops of
  three) and sets the byte to 0. If not, it reads the old ones from
  `gWeaponShopStock`.
- When byte 1 is 2 or more, the shop takes seven new random reflectors
  and sets the byte to 0. If not, it reads the old ones from `gReflectorShopStock`.

A new game sets both bytes to 3 (`src/main/80012F08.c`).

### Each record

The function does the steps below for slot `arg2`, and then for slot 17.
It does them only when record offset `0x00` is 1 and the class from
`0x800E46DC` is not 6 (see "The form").

1. It adds `steps` to record offset `0x26`. At 6 or more, it subtracts 6
   one time and adds 1 to the age (`0x24`), 999 at most. So a call adds 1
   day at most, and a remainder of 6 or more stays for the next call.
2. On that day step, when `0x03` is 0, it makes a stage step (see "The
   form").
3. It sets `0x03` to 0 when the age is the sum of the first 1, 2, 3, 4 or
   5 bytes at `0x69`. So these bytes are the length of each stage in days.
   The next day step then makes the next stage step. The same bytes go to
   WISDOM.
4. At the sums of 4 and 5 bytes, when the class from `0x800E46F0` is 4,
   it also clears the record (`0x00` = 0). For a slot that is not 17 it
   sets `gDragonDeparted`, as the stage step of stage 5 does.
5. On a day step, when the class from `0x800E46F0` is 4, MUSCLE, HP and
   SPECIAL each lose 10%: `v = v - v / 10`, in hundredths. **inferred**:
   this is the decline of an old dragon.

### Growth

A value and its rate are each read as `whole * 100 + fraction`, so both
are in hundredths. A rate of 1.00 is 100. Each division drops the
remainder.

| Value | When | Gain, in hundredths | Limit |
|---|---|---|---|
| Weight (`0x36`) | Mode 0 and a slot that is not 17, or slot 17 at stage 1 or more | `rate * steps * 3 / 10` | 99.90 (from 99.90 and more) |
| HP (`0x3A`) | The same | `rate * steps * 3` | 999.90 (above 999.89) |
| SPEED (`0x3E`) | Mode 1 and a slot that is not 17 | `rate * arg4 * 15 / 10` | 999.90 |
| MUSCLE (`0x42`) | The same | `rate * arg5` | 999.90 |
| SPECIAL (`0x46`) | The same | `rate * arg6` | 999.90 |

So with a rate of 1.00, a 3-hour step adds 0.30 to the weight and 3.00 to
HP. With a rate of 0.85, the weight gain is 0.25 (the remainder is
dropped). A training gain of `n` adds `1.5 * n * rate` to SPEED, and
`n * rate` to MUSCLE or SPECIAL.

### The two derived values

At the end of each pass, for both slots and with no test of `0x00`, the
function sets two halfwords:

- `0x64` = `(MUSCLE + 3 * T1[a].f2 * 100) / 2000`, with MUSCLE in
  hundredths, and 999 at most. `a` is
  record `0x6F`, 100 at most, and `T1` is the table of 12-byte rows at
  `0x800DEC90` (101 rows). When `0x6F` is less than 100 and the type
  (`0x02`) is the same as `T1[a].fA`, the value goes up by 10%, 999 at
  most, and a debug print follows.
- `0x62` = `SPEED * 25 / ((weight + T1[a].w + T2[b].w) * 10)`, from 0 to
  99. `b` is record `0x75`, 78 at most. `T2` is the table of 12-byte rows
  at `0x800DF14C`. `.w` is the pair at row offsets 6 and 8, in hundredths.

`T1` is `gWeaponStats` and `T2` is `gReflectorStats` (**read**: the shops,
the gear panel and the battle use them). `0x6F` is the equipped weapon and
`0x75` is the equipped reflector. `f2` is the power of the weapon, `fA` is
its type, and `.w` is the weight. So `0x64` is the attack power, and `0x62`
is the evasion. A heavy load makes the evasion lower.

Other facts from `JunkShop_UseItem` (matched C):

- Items 0 to 2 raise SPECIAL only when the item number is the same as
  the type of the dragon (record offset `0x02`).
- One item adds 1 to ATTACKS, up to 99. One adds 5 to WISDOM, up to 99.
- The money is at save offset `0x224` (`0x80084574`). The step compares
  it with `gJunkItemPrices` (`0x800FCF70`) and subtracts the price.
- `Item_RaiseStat` adds the whole part of the gain only. The fraction is
  changed to an integer before it is multiplied by 100, so the result is
  always 0. A value stops at 999.99.

## What this means for a player

- The species and the phrase give the starting values. The two word
  lists give 256 phrases, and each phrase is one table row.
- The game changes the phrase by a small random step three times of
  four. The same phrase can give different dragons.
- The name selects the type through the sum of its codes.
- A name from the first word list (category 1) replaces the five growth
  rates. A name from the other seven lists changes them by a fixed row.
- The two boosts give 1.2 times in place of 1.1 times on two values.
- A Muscle boost or a Special boost also selects the first branch of the
  form tree. With no such boost, the game selects the branch at random.

## Compared with the fan research

Status: **measured** 2026-12-20. The sources are the GameFAQs breeding
thread and the spreadsheet "Dragonseeds Phrase Stats" by Kieroni, which
are linked from the wiki page "Community research". The fan numbers come
from play.

| Fan finding | Result |
|---|---|
| A list of base values for each of the 256 phrases (Saurian) | 251 of 256 rows are the same as `gBreedPhraseStats`, when fan row `f` is table row `f - 2`. Two rows differ by 1 in one value (fan rows 82 and 114, counted from 0). Three rows in fan rows 140 to 143 are not the table rows: one row is in the list two times there |
| The game selects one of five sets, "five down" from the phrase in the list | The same thing: table rows `phrase - 2` to `phrase + 2`. The fan list starts 2 rows early, so the five rows start at the phrase. The chances are not equal: 40% for the middle row and 15% for each other row |
| The species differences (weight, HP, Muscle, Speed, Special) | All 8 species are the same as `gBreedSpeciesStats`. The table also has two more columns that the panel does not show |
| Wisdom and the attack count do not change with the species | Confirmed |
| The types that each species can have | All 8 species are the same as the jump table |
| The name selects the type, and the phrase does not | Confirmed. The rule is the sum of the first 6 glyph codes, modulo 6. It gives the type that the fan tests report for each name that they give |
| The form of a dragon looks random | Partly. The form comes from the stage and the path (see "The form"). The first branch is random only when the player selects neither Muscle nor Special in the Nursery. The last branch is random, and WISDOM changes its chances |
| The phrase and the species change the growth rates | Confirmed: `0x8009ED48` and `0x8009FBC0` |
| Weight has a digit that the game does not show | Confirmed for the record: it keeps hundredths, and the panel shows tenths. The phrase table has tenths only. The second decimal comes from the multiplication by 1.1 or 1.2 |
| To select weight in the Nursery raises the weight, not its rate | Confirmed |
| The weight growth is fixed for each species (0.30, 0.25, 0.90) | Partly. A 3-hour step adds `0.3 * rate` to the weight (see "Growth"). A rate of 1.00 gives 0.30, and 0.85 (Winged, Wasp) gives 0.25. Natura (1.40) gives 0.42, not 0.90. The stored weight rate comes from the phrase for five species, so it is not fixed for each species |
| Names can change what a dragon becomes when it grows | Partly: a name from a word list changes the growth rates. No other effect of the name is found yet |

Not checked: the effect of sleep on weight, the trade trick, the calendar
notes, the item count that goes around at 256, and the list of 16
champions.

The fan row numbers were compared by a hash of each row, in the browser
and on the table, so no fan data and no game data was copied.

## Other facts from the matched C

Status: **measured** 2026-12-20, from `src/job/sm/800D1F18.c` and
`src/job/sm/800BE048.c`, which match on both discs.

- When the last Nursery step starts, `Nursery_MakeDragon` writes these
  values to record slot 17 (US offsets): offset 0 is 1, offset 3 is 0,
  offsets `0x24`, `0x26`, `0x28` and `0x29` are 0, offsets `0x2A` and
  `0x2B` are 3 and 5, and offsets `0x2C` to `0x35` are 0.
- The boost loop reads `gNurseryBoosts[2]`, the byte after the array, when
  both boosts are set.
- WISDOM (`0x5F`) is converted as a signed value. ATTACKS (`0x60`) and the
  bytes at `0x69` and `0x6A` are converted as unsigned values.
- JP has the same logic for the values, the boosts, the type rule, the
  growth factors, the limits and the calendar. JP also has the `v[8]`
  write over the saved `$s0`. The JP record is `0x72` bytes with a
  `0x10`-byte name, so each field after the name is `0x10` lower.
- JP differs in the Nursery screen only: the TYPE label is one glyph, the
  help text has one page, there is no CLOSE button branch, and OK or BACK
  at the confirm step also leaves the screen.

## The menu of the breeding room

Status: **measured** 2026-12-20, US disc, from the disassembly of
`Breed_Menu` (`JOB/SM.X` `0x800CCD78`, step 1 of `gBreedSteps`). It is
matched since round 14 (`src/job/sm/800CCD78.c`).

- It shows the list of three choices at `0x80100BFC`. It has the same
  code shape as `Biobank_Menu`.
- Choice 0 starts step 2 (`Breed_PickSpecies`). Choice 2 starts step 7
  (`Breed_Explain`).
- Choice 1 and cancel show the line at `0x80102638`. Then the room goes
  back to Reception: `gLabRoom` gets `0x80000001` and `gReceptionStep`
  gets `0x80000002`.
- For a matching try: 246 instructions, a frame of `0x18`, and `$ra` and
  `$s0` saved. At `0x800CCE94`-`0x800CCEA4` the code tests `gDlgLineDone`
  and loads the address of `gSprites` (`0x80092170`) into `$v1`. The next
  instruction writes over `$v1`. This dead load is probably the cause of the
  4 differences ([`matching.md`](matching.md), round 5).

## Not done

- Record offsets `0x61`, `0x68`, `0x7B` and `0x80` have no known use. A
  search of the C found no reader of `0x61` and `0x68` (2026-12-25).
- `Breed_DrawTanks` is only an effect. Its tables are named in the list
  below, but the meaning of each picture is not checked.
- The JP list 2 of "The eight name lists" is not compared with the credits.
- No check in the running game is done for this doc.

## Next

1. Done: the state, the tables and the text of the Clone Lab and the two
   shops have names ([`names.md`](names.md), "Names of the third SM pass").
2. Check in an emulator that a dragon of class 6 does not grow (see
   "The classes"). The code says so, but no play shows it yet.

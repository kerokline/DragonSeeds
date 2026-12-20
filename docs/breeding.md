# Breeding: from the phrase to the dragon record

Status: **measured** 2026-12-20 on the US disc, from the matched C of
`JOB/SM.X` and from the disassembly of `Nursery_MakeDragon`
(`0x800D1F18`, not matched). Lines marked **inferred** or **guess** are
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
| (no name) | `0x8009ED48` | 256 rows of 5 unsigned bytes | A second set of five values for each phrase number |
| (no name) | `0x8009FBC0` | rows of 5 bytes, one row for each species | When a byte is not 0, it replaces the value from `0x8009ED48` |
| (no name) | `0x8009FBE8` | rows of 5 signed bytes, one row for each name category | Changes the second set (see below) |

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
| `0x01` | 1 | from the species (`Breed_NameDragon`) | not known |
| `0x02` | 1 | `gBreedNameSum / 2` or `/ 3`, by species | The index of the TYPE label on the status panel. So the name selects the type |
| `0x04` | 20 | the name | |
| `0x36`, `0x38` | 2, 2 | whole part of `v[0]`, and its fraction times 100 | **guess**: weight. The panel shows it with one decimal |
| `0x3A`, `0x3C` | 2, 2 | the same for `v[1]` | **guess**: HP |
| `0x3E`, `0x40` | 2, 2 | the same for `v[4]` | SPEED |
| `0x42`, `0x44` | 2, 2 | the same for `v[2]` | MUSCLE |
| `0x46`, `0x48` | 2, 2 | the same for `v[5]` | SPECIAL |
| `0x4A`-`0x5C` | 2 each | five pairs: `g[i] / 100`, then `g[i]`, less 100 when it is 100 or more. The order is `g[0]`, `g[1]`, `g[3]`, `g[2]`, `g[4]` | not known. **guess**: growth or limits of the five values above |
| `0x5F` | 1 | `v[3]` | WISDOM |
| `0x60` | 1 | `v[6]` | ATTACKS: the count of special attacks |
| `0x66` | 1 | 0 or 1 when a boost is value 3 or 6, and 2 when not | not known |
| `0x67` | 1 | 1 for some phrase numbers from `0x20` to `0x2B` (a jump table), 0 for all others | not known |
| `0x68` | 1 | 0 | not known |
| `0x69`, `0x6A` | 1, 1 | `v[7]`, `v[8]` | not known |

The meaning of SPEED, MUSCLE, SPECIAL, WISDOM and ATTACKS is measured:
the status panel `0x800A1E58` draws each of these labels beside the
record field at that offset.

## What this means for a player

- The species and the phrase give the starting values. The two word
  lists give 256 phrases, and each phrase is one table row.
- The game changes the phrase by a small random step three times of
  four. The same phrase can give different dragons.
- The name selects the type through the sum of its codes.
- A name from the first word list (category 1) replaces the second set of
  values. A name from the other seven lists changes it by a fixed row.
- The two boosts give 1.2 times in place of 1.1 times on two values.

## Not done

- Which columns of the table are weight and HP: read the code that draws
  the NAME, AGE, WEIGHT and HP labels.
- What the second set of five values is: find the code that reads record
  offsets `0x4A`-`0x5C`. Training or the level-up code is the first place
  to look.
- The jump tables at `0x8009FC1C` (type by species) and `0x8009FC3C`
  (offset `0x67`) are not read case by case.
- `Nursery_MakeDragon` is not matched. This doc is from its disassembly.
- JP is not checked. JP names are 6 glyphs, so the name sum can differ.

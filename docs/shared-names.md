# One set of names for the two discs (design)

Status: **design**, 2026-12-25. No code is written. The counts are **measured** on
US `SLUS_007.34` and JP `SLPS_015.14`, from the `sm` objects that
`tools/native/nativedata.py json` makes. The matches of names between the
languages are **inferred** from the decoded text.

The goal of the owner: a name has the same effect in the two games, and each game
shows and accepts the name in its own letters. One set of glyphs for the two games
is not part of this design.

## What there is today

A name has two effects on a new dragon ([`breeding.md`](breeding.md)):

1. **The type.** The sum of the first 6 glyph codes, modulo 6, and the species.
2. **The growth rates.** `Breed_NameDragon` (US `0x800CE924`, JP `0x800CC2E8`,
   [source](../src/job/sm/800CE924.c)) compares the name with eight lists. The number
   of the list selects a row of five rate changes, and those rows are the same on
   the two discs.

| | US | JP |
|---|---|---|
| Entries in the eight lists | 100 | 226 |
| Different names, with hiragana and katakana as one | 100 | 202 |
| Longest name that the player can enter | 10 | 6 |
| Letters of the name entry | Latin | Kana and Latin |

Facts that shape the design:

- **Only seven names are on the two discs**: six companies and one fighter. Four
  have the same list. Three do not: Sony (US 3, JP 2), Sega (US 3, JP 6) and the
  fighter (US 8, JP 6).
- So one set has 295 names: 100 + 202 - 7. US gets 195 names, and JP gets 93.
- **The row matters too.** In lists 4 and 6 the reply of the host depends on the row:
  rows 0 to 8 of list 4 and rows 0 to 9 of list 6 have their own replies.
- **The game does not store the list.** It stores the rates and the type in the
  dragon record. So a change here has an effect on new dragons only.
- **The second list of names.** `D_800DFD50` has 464 names for the wild dragons
  and the team roster. On US, 432 of them are only `WDC` and a number, and the last
  32 are words. JP has a real name in each row (460 different names). Ten of the
  JP names with an effect in list 2 are from this list.

## The design

**One record for each name, not for each spelling:**

| Field | Meaning |
|---|---|
| `id` | A stable word for the name |
| `list` | 1 to 8: the effect |
| `reply` | The group of host replies, for lists 4 and 6 |
| `en` | The spellings that the US game accepts, 10 letters at most |
| `ja` | The spellings that the JP game accepts, 6 characters at most |

**How to select the other form.** Use the first line that applies:

1. The official name in the other language, for a company, a hero or a game figure.
2. The usual transliteration, for a given name or a dragon of this game.
3. A usual short form, if the name is too long.
4. No form. The record then says so, and the check counts it.

A rude word gets a word of the same kind, not a transliteration. A form of address
or a company rank gets its translation.

**The search.** A new rule, `shared-names`, does this in order:

1. Search the shared records.
2. If there is no match, search the eight lists of the disc, as today.

The first step must come first, because it corrects the names that have a
different list on each disc. It gives the two numbers that the code uses after a
match: the list, and a row with the correct group of replies. The replies, the
rates and the PS1 build do not change. With the original rules, the search is the
retail search.

**The compare.** Retail needs the exact capital letters on US and the exact kana set
on JP. The shared search ignores the two, and it ignores spaces. JP already has 19
names in the two kana sets, so its authors wanted this.

**The type does not change.** It stays the sum of the glyph codes. Thus the same name
can give a different type in each game: Sega gives 0 on US and 3 on JP. One type
for each record would change results that players know, and it would do nothing for
the many names that are in no list. The spelling is also the way that a player
selects a type.

## Where the names live

A player has one disc, so the native program cannot read the other list. The
additions must come with our program: a file of our own, for example
`native/data/shared-names.json`, in UTF-8. `textcodec.py` has the code maps to
make the glyph codes.

The file has only the forms that a disc does not have, and the three names with two
lists. The names of the player's own disc still come from that disc.

This needs a decision under hard rule 1. The names are facts, and the wiki already
gives the US names in full. But together, the translated forms are close to a copy
of the lists of the other disc.

## The names of the 464 dragons

The same record can give US the real names in place of `WDC` and a number. The row
is the key on the two discs. The JP names have 2 to 6 characters, so most
transliterations will probably fit in 10 letters (**guess**: write them to check).

This is a separate rule, because it changes what the player sees. It belongs with the
new source for the forest dragons ([`HANDOFF.md`](HANDOFF.md), "One game from two
discs").

## The check

A test must stop on each of these:

- A form that is too long, or that has a character that the name entry does not have.
- Two records with the same form, after the compare removes capital letters,
  kana sets and spaces.
- A record with no list, or with a reply group that its list does not have.
- A name of a disc list that no record has, with the disc present.

A test of the game then breeds one dragon for each list on each disc. The rates must
be the same for the two forms of a name. With the original rules, no byte changes.

## Steps

1. Write the records and the check. This is the largest part: 288 other forms, which
   a person who reads Japanese must review.
2. Add the rule and the search, with the test of the game.
3. Decide on the 464 dragon names, together with the forest dragons.

## Open decisions

| Decision | Recommendation | Reason |
|---|---|---|
| The three names with two lists | Use the JP list | JP is the first version of the game |
| The file with the forms in git | Yes: our own forms only, and no copy of a disc list | A player has one disc, so there is no other source |
| Ignore capital letters and kana sets | Yes, with the recommended rules only | A player cannot know the exact spelling |
| Real names for the 432 `WDC` dragons on US | Yes, as a separate rule and later | It needs the same work on names, but not the same code |

## Not checked

- How many names have no form that fits. The JP limit of 6 characters is the
  difficult one.
- If a row of the 464 names is the same dragon in the two games. The code uses
  the same index on the two discs, but only the names were compared.

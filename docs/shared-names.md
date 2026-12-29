# One set of names for the two discs

Status: **done**, 2026-12-29. The rule `dragon-names` shows the names of the `WDC` dragons
(2026-12-26), and the rule `shared-names` gives a name the same effect on a new dragon in the
two games (2026-12-29). The counts are **measured** on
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
- Five rude words are also on the two discs, with the same meaning and the same list.
- So 12 names are on the two discs. US gets 186 names, and JP gets 88 (measured, the
  count of `tools/native/shared_names.py`).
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
| `at` | The places of the name on its own disc: the list (1 to 8) and the row (from 0). A name has two places if the disc has two spellings of it |
| `forms` | The spellings that the other game accepts |

`names` has the records of the names of each disc. `same` has the 12 names that are on
the two discs, with their places on each one and no form.

The place gives the effect. It also gives the reply of the host, because the replies of
lists 4 and 6 divide at the same row on the two discs, with the same meaning (read, the
reply texts). So a record needs no field for the reply. The place is not the text of the
name, so the file has no name of a disc.

**How to select the other form.** Use the first line that applies:

1. The official name in the other language, for a company, a hero or a game figure.
2. The usual transliteration, for a given name or a dragon of this game.
3. No form. The record then says so, and the check counts it.

**A name that is too long** (the owner decided this, 2026-12-25). Use the first line
that applies:

1. A known other spelling that fits. Example: Jefferson is ジェファーソン, and
   ジェファソン is also usual.
2. For an English form of two words, the name without the space.
3. The full name, cut after 10 letters on US or 6 characters on JP. That is what a
   player has when the name entry is full. Example: Spiderman is スパイダーマン, so
   the JP form is スパイダーマ.

We make no short forms of our own.

**Long vowels.** An English form of a Japanese name has two spellings, and the search
accepts the two (the owner decided this, 2026-12-25): the short one (Yuji) and the
doubled one (Yuuji), if it fits.

**Characters.** The name entry of JP has no ヴ (measured on JP, `gNameGrids` in the
US names). A name with that sound uses バ, ビ, ブ, ベ or ボ.

A rude word gets a word of the same kind, not a transliteration. A form of address
or a company rank gets its translation.

**The search.** The rule `shared-names` is one of the recommended rules
([`regions.md`](regions.md)). `native/platform/shared_names.c` does this in order:

1. Search the forms of the names of the other disc.
2. If there is no match, search the eight lists of the disc.
3. On US, if the match is a name that JP has in another list, use the JP list.

The result is a row of the disc's own lists that has the correct effect and the correct
group of replies. `Breed_NameDragon` then compares that row, not the typed name, with
its lists. So the replies, the rates and the PS1 build do not change. With the original
rules, the search is the retail search. The build makes the C tables from the JSON file.

Each game keeps its own limit: a name has 10 letters on US and 6 characters on JP. The dragon
keeps the name as the player typed it.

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
additions must come with our program: a file of our own,
[`native/data/shared-names.json`](../native/data/shared-names.json), in UTF-8. `textcodec.py` has the code maps to
make the glyph codes.

The file has only the forms that a disc does not have, and the places of the 12 names
that are on the two discs. The names of the player's own disc still come from that disc.

The names are facts, and the wiki already gives the US names in full. The owner decided
that our forms can be in git ("Decisions").

## The names of the 464 dragons

The US game can have real names in place of `WDC` and a number. The row
is the key on the two discs: the species, the type, the form, the gear and the stats of
all 464 rows are equal (measured 2026-12-25, `gWildDragonForms` and
`gWildDragonStats`).

[`native/data/wdc-names.json`](../native/data/wdc-names.json) has a name for each of the
432 `WDC` rows (2026-12-26). The key is the US text, and `WDC431` is row 0. The other 32
rows have words on US, all in capitals.

The rule `dragon-names` shows the names in the US game ([`regions.md`](regions.md)). It is one
of the recommended rules. After the load of an overlay, `native/platform/wdc_names.c` puts
them in the table of names. So the game C has no change, and a caught dragon gets the name
in its record. The program has the names in it: the build makes a C file from the JSON file.
The type and the growth rates of a dragon do not change.

With the same rule, only the first letter of each word of the other 32 names is a capital
letter (the owner, 2026-12-26). One of them is an abbreviation (row 455), and it stays in
capitals. The program changes the names that it reads from the disc, so git does not hold them.

**How a name was selected.** The first line that applies:

1. The English or usual form, if the JP name is a known word or a known name: 118 names.
   These are from memory, and the owner reviewed them.
2. A simple romanization: 314 names. A long vowel is short (Abisu), and there are no
   spaces and no marks.

A name that is too long is cut after 10 letters: 22 names. The names that are also in
the eight lists have the form that the owner reviewed for those lists.

Four JP names are on two rows each, so 432 rows have 428 different names.
`tools/native/wdc_names.py` checks the length, the letters and the rows. With `--discs`
it also checks that two rows have one US name only if they have one JP name.

This is a separate rule, because it changes what the player sees.

## The check

`tools/native/shared_names.py` has the check, and `native/tests/shared_names_test.py`
makes each error to test it. The check stops on each of these:

- A form that is too long, or that has a character that the name entry does not have.
- Two records with the same form, after the compare removes capital letters,
  kana sets and spaces.
- A record with no place, or with places in two lists.
- A form that the other disc already has.
- A row that the program uses for an effect, if an earlier list has the same name.
- A name of a disc list that no record has, with the disc present.

`native/tests/rules_test.py --names` tests the game on each disc. It types a name for each
list with the buttons of the name entry, and compares the list and the reply of the host. The
rates of the lists are the same on the two discs, so the same list gives the same rates.
`--all-names` types each form of the file and each name of the player's disc.

## Steps

1. Write the records and the check. **Done** 2026-12-25. The owner reviewed the
   uncertain forms. The other forms are from memory.
2. Add the rule and the search, with the test of the game. **Done** 2026-12-29.
3. The names of the 432 `WDC` dragons on US, and the rule that shows them. **Done**
   2026-12-26.

## Decisions

The owner decided on 2026-12-26 to give real names to the 432 `WDC` dragons on US. A
name with no clear translation gets a simple romanization. The owner reviewed all 432
names.

The owner decided these on 2026-12-25:

- The three names with two lists use the JP list, because JP is the first version of
  the game. So this rule changes the result of these names on US. The original rules
  keep the US result.
- The file with our new forms is in git. It has no copy of a disc list.
- The shared search ignores capital letters and kana sets, with the recommended
  rules only.

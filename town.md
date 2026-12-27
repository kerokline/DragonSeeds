---
title: The town
nav_order: 11
---

# The town

*Summary of [`docs/town.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/town.md),
[`docs/panels.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/panels.md),
[`docs/save.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/save.md),
[`docs/game-start.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/game-start.md)
and the scene table of [`docs/names.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/names.md),
measured 2026-12-20 on the North American disc. The section "Saving" was
also measured in an emulator on both discs, up to 2026-12-26. Those files
have the addresses and the evidence.*

This page shows the town map, the home menu, saving and the start of a
new game. It comes from the game's code on the North American disc, not
from play. Only the section "Saving" is also checked in an emulator and on
the Japanese disc. The names of the scenes come from the code and are not checked in the game.

A dragon record has a byte that is 0 while a stage step is due. This page
calls that state a **cocoon**. The link between the byte and the cocoon
is inferred from the game's text, not measured.

## The map

The town map has eight places. The cursor moves from place to place.

| Place | Where to read more |
|---|---|
| Home | "The home menu" on this page |
| Weapon shop | "The shops" on this page |
| Wager | [Tournament and wager battles](tournament.html) |
| Junk shop | "The shops" on this page |
| Forest | [The forest and the Biobank](forest.html) |
| Tournament | [Tournament and wager battles](tournament.html) |
| Training Center | [Training Center](training.html) |
| Clone Lab | [Breeding](breeding.html) and [the Biobank](forest.html) |

The d-pad moves the cursor in the directions of the map. The cursor wraps
from the last place to the first. One button opens the status panel of
your current dragon. The same button then opens the gear and rank panel.

The map shows the date, the hour and your current dragon. When your
dragon is in a cocoon, the map shows a still picture of it.

### No place closes on the map

The map has no test of the date or the hour. You can select each place
at any time. A place can still refuse you in its own scene. For example,
the tournament text gives a registration hour. Those tests are not traced
yet.

### Where the cursor starts

- At 06:00, the cursor starts on the home.
- On the first day of a new game, at 06:00, the cursor starts on the
  Clone Lab.
- At other hours, the cursor stays on the place that you left.

### The light of the day

The map puts a colour tint on the screen from 06:00 to 11:59, and from
18:00 to the end of the day. From 12:00 to 17:59 there is no tint. So the
map probably shows the morning, the evening and the night.

## The home menu

The home menu has seven items:

| Item | What it does |
|---|---|
| 1 | Weapon storage |
| 2 | Reflector storage |
| 3 | The records screen |
| 4 | Rest |
| 5 | Options (inferred: its items are not read) |
| 6 | Save |
| 7 | Back to the map |

## Weapon and reflector storage

The game keeps a count of each weapon and each reflector that you have.
There are 100 weapons and 78 reflectors. Storage lists each item with a
count above 0, with its name and its count.

The items are in three **groups**. Left and right change the group.

| Group | Weapons | Reflectors |
|---|---|---|
| 1 | 26 items | 16 items |
| 2 | 26 items | 20 items |
| 3 | 48 items | 42 items |

### Equip an item

You can equip a stored item on your current dragon. The stage of the
dragon sets the limit:

| Stage of the dragon | Groups that it can equip |
|---|---|
| 0 and 1 | Group 1 |
| 2 | Groups 1 and 2 |
| 3 and more | All groups |

Storage refuses the equip when you have no current dragon, or when your
dragon is in a cocoon. The old item goes back to storage.

The weapon shop selects its stock from the stage in the same way. So a
dragon can always equip what the shop shows it.

### Sell an item

A sale pays a quarter of a value in the item's stat row. The game drops
the fraction. That value is probably the shop price, so a sale probably
pays a quarter of the shop price.

The money stops at 99,999,999. The storage screen shows 6 digits. When
you have more than 999,999, it shows 999,999.

### Pairs of items

The items come in pairs. The two items of a pair have the same name and
the same picture. The second item of each pair shows in green. The green
item is probably a better or a rarer version. This is a guess.

Below the list, the screen shows the values of the item under the cursor,
and the difference from the item that your dragon has now.

## The records screen

The records screen has two pages.

- **The trophy page** has 15 trophies, in 3 rows of 5. The screen shows
  a trophy only when you have it. The rows are probably three tournament
  divisions, and the columns the five ranks E to A.
- **The champion page** lists up to 16 champion dragons. It opens when
  the list has one or more entries.

The tournament has four divisions, so one division has no trophy row. A
guess is that the top division goes to the champion list.

Each champion entry has:

| Field | Shown as |
|---|---|
| Name | 10 characters |
| Age | A number below 100, or a special mark for 100 and more |
| Species | The species name |
| Date | The year, the month and the day |

An entry is probably a dragon that won, with its age and the date of the
win. The tournament writes the entries.

## The shops

The weapon shop sells weapons and reflectors. It has three stock lists,
and the stage of your dragon selects one (see "Equip an item"). One line
of the shop owner starts a **sale**. After that line, the prices are 20%
less. The game drops the fraction of the price.

Each list has some fixed items and some random items. The game selects
the random items when you go into the shop:

- Six new weapons, when one day or more has passed since the last
  selection.
- Seven new reflectors, when two days or more have passed.

The random items can go into any of the three lists. So you do not always
see all of them.

The junk shop has two **items of the day**. The game selects two
different items from a list of 10, at random. It selects new items only
when a shop flag is clear. One line of the weapon shop sets the flag.
When you go into a place that is not the junk shop, the game clears the
flag. The code suggests that the weapon shop owner sends you to the junk
shop with this line.

## Rest

The rest screen shows the date and three choices:

| Choice | Time that passes |
|---|---|
| 1 | One 3-hour step |
| 2 | Two 3-hour steps |
| 3 | All steps to 06:00 of the next day |

[Breeding](breeding.html) shows what each step does to your dragon.

## Saving

The game keeps all of the game data in one **save block** of 4,096 bytes.
The save block is also the save file on the memory card. It starts with
the card header and the icon. Then it has your name, the money, the date,
the count of each item and 18 dragon records. The records are the current
dragon, the 16 Biobank cells and the new dragon of the Nursery. The block
also has the flags, the champion list, the trophies and a checksum.

The **checksum** is the sum of all other bytes of the block, modulo 256.
A tool that changes a save must also change this byte.

### The save file name

A new save file gets a new name. The name has three parts:

1. The product code of the North American disc, `BASLUS-00734`.
2. Four characters, 0 to 9 and A to F, from the letters of your name. The
   game adds the character codes at the even places and at the odd
   places. It keeps the low byte of each sum.
3. One character, 0 to 9 or A to E: the first one that no file on the
   card has.

So the game never uses a name that the card has already.

### Load a game

The game loads from the memory card in slot 1 only. It lists only the
save files whose name starts with the product code of this disc.

A save file holds two copies of the save block: one at the start of the
file and one after it. The game reads the later copy first, and checks
its checksum. When that copy is bad, it reads the copy at the start.
When both copies are bad, the load fails, and you go back to the title
menu.

### Two copies in each save

A save writes the block at the start of the file, and then the same block
again. The Japanese game does the same, with a block of 3,456 bytes.

The two copies protect your save. When the card goes out during a save,
the game tells you that the save failed. One copy is still good, and the
game can load the file:

| The card goes out during | What the file then has |
|---|---|
| The first copy | Your old save |
| The second copy | Your new save |

### A full card

- When the card is full and has no save of this game, the game tells you
  that there is no space. It does not change the card.
- When the card is full and has saves of this game, the game shows them.
  You can select one, and the game asks before it writes over it.

## The start of a new game

Before a new game, the game checks the memory card. When the card has no
space for a save, it asks if you want to continue with no save. Then the
game clears the whole save block.

After some opening scenes, you enter your name, up to 10 characters. The
game probably also makes the parts of the save file name here. Then it
shows a Saurian dragon with weapon 2 and reflector 2.

The host asks if you want to fight. You can say no four times. After
that, the choice box has one answer only. So the first battle always
happens.

The first battle then starts. It has fixed values:

| Value | Your dragon | The opponent |
|---|---|---|
| HP | 160 | 420 |
| Special | 184 | 440 |
| Count of special attacks | 4 | 99 |
| Type | Aqua | Fire |
| Weapon | Item 2 | Item 56 |
| Reflector | Item 2 | Item 36 |

The opponent is much stronger, so the first battle is probably a
scripted battle. The story continues after the battle, whatever the result.

The new game then sets the money to 200, and the date to the first day
of year 201. On that day the map cursor starts on the Clone Lab.

## What is not known

- The hours at which each place refuses you. Each place tests this in
  its own scene.
- The items of the options menu.
- When the weapon shop sale starts and stops.
- What the tournament writes to the trophies and the champion list, and
  when.
- Most of the Japanese disc. [How the two versions differ](versions.html)
  has the known differences.

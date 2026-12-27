---
title: The forest and the Biobank
nav_order: 10
---

# The forest and the Biobank

*Summary of [`docs/forest.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/forest.md)
and [`docs/biobank.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/biobank.md),
measured 2026-12-20 on the North American disc, with checks in an emulator
on both discs from 2026-12-24 to 2026-12-26. Those files have the
addresses and the evidence.*

This page shows how the forest gives wild dragons, and how the Biobank
keeps dragons. It comes from the game's code on the North American disc,
not from play. Two parts are also checked in an emulator on both discs:
the selection of the wild dragons, and the remake. This page gives the rules and not the game's tables: the table contents are game
data.

A dragon record has a byte that is 0 while a stage step is due. This page
calls that state a **cocoon**. The link between the byte and the cocoon
is inferred from the game's text, not measured.

## The forest

The forest has a host and a menu with four items:

| Item | What it does |
|---|---|
| Release | The host takes your current dragon |
| Catch | You select one of three wild dragons |
| Ask | The host tells you about one of four topics |
| Leave | You go back to the town map |

The menu shows only the items that you can use. Release is not in the
menu when you have no current dragon, or when your dragon is in a
cocoon. Catch is not in the menu when a condition of "Catch a wild
dragon" is false. When a catch is possible, the host tells you that a
wild dragon is near.

When you leave the forest, the game applies one 3-hour step of time.

## Where wild dragons come from

The game does not make a wild dragon at random. It reads the list of
save files on the memory card in **slot 2**. The names of those save
files select three wild dragons from a fixed list.

The save files can be of any game. A save file name on a North American
card has a product code in it, for example `BASLUS-00734`. The code
probably reads the 5-digit number of that product code (the
**product number**). The code does not check the letters before the
number.

### The arithmetic

For each save file on the card, the game takes the product number `v`.
It divides `v` by 2, by 3 and by 5, and drops each remainder. It adds the
results to three sums, and it adds `v` to a total:

```
sum1  = sum1 + v / 2
sum2  = sum2 + v / 3
sum3  = sum3 + v / 5
total = total + v
```

Then it gets the three wild dragons from the sums:

```
m       = total modulo 429
dragon1 = sum1 modulo (m + 3)
dragon2 = sum2 modulo (m + 3)
dragon3 = sum3 modulo (m + 3)
```

Each result is a row of the list of wild dragons. When two results are
the same, the game adds 1 to the later result. It compares the first with
the second, the first with the third, and then the second with the third.

A small total gives a small `m`, so only the first rows of the list can
come out. The largest `m` is 428, so the rows 0 to 431 can come out.

The game uses no random number here. The same card always gives the same
three wild dragons. A different set of save files gives a different set
of wild dragons. The game reads the card again on each visit.

### The list of wild dragons

The fixed list has 464 wild dragons:

| Part of the list | Count | Forms |
|---|---|---|
| Usual dragons, rows 0 to 431 | 128 | Stage 2: young forms |
| | 256 | Stage 3: adult forms |
| | 48 | Stage 4: final forms |
| Special dragons, rows 432 to 463 | 32 | Stage 4: final forms |

Each of the 8 species of the breeding room is in the list. Each species
has two codes in the list, and each code has about 29 rows. The meaning
of the second code is not known. [Breeding](breeding.html) shows the
stages and the forms.

### The 32 special dragons

The game has a list of 32 product numbers. Each special dragon belongs
to one of these numbers. The numbers are probably North American product
codes: 22 numbers have three digits, and 10 numbers start with 94. The
number of Dragon Seeds is not in the list. Which games the numbers name
is not checked.

When a save file on the card has one of these numbers, the third wild
dragon is a special dragon. When the card has more than one of these
numbers, the game uses the number that comes first in its own list.

The Japanese disc has 32 other numbers in this list. So the same card can
give another special dragon there.

A special dragon has high values. For example, the Muscle of a usual wild
dragon is 302 to 590. The Muscle of a special dragon is 420 to 999.

## Catch a wild dragon

The catch is possible only when all three conditions are true:

1. The memory card in slot 2 has one or more save files.
2. One or more of the 16 Biobank cells is empty.
3. Your current dragon is an adult (stage 3) and is not in a cocoon. A
   flag from the tournament also makes this condition true.

The tournament sets that flag on the path that gives the prize money. No
code that clears the flag is found. The meaning of the flag is not known.

The game shows the three wild dragons, with the species and the type of
each. You select one, and the game shows its model and its status panel.
When you confirm, the dragon goes into the first empty Biobank cell.

A catch does not end the visit. The catch item stays in the menu while a
cell is empty. So you can probably catch the same dragons again, one for
each empty cell. This is not tried in an emulator.

### The record of a wild dragon

A wild dragon gets a record, as a bred dragon does. Its record has the
species, the type, the name, the stage and the path. It also has the six
values of the status panel: weight, HP, Special, the count of special
attacks, Muscle and Speed. Two more fields are probably a weapon and a
reflector.

Its record does not have growth rates, Wisdom or stage lengths. These
stay 0. The record also has a different marker from a bred dragon. The
growth code works only on a record with the marker of a bred dragon. So
a wild dragon probably does not age, grow or change form. Its values
probably stay as caught. This is inferred from the code, not checked in
play.

The tournament refuses a wild dragon. This is checked in an emulator on
both discs. The wager place accepts one.

## Release

When you release your current dragon, the host takes it. The game clears
the record of the dragon. There is no test of age or stage, and there is
no reward.

A release also stops the Biobank remake of that dragon (see "The
remake"). A release is not the same as the departure of an old dragon.
[Breeding](breeding.html) describes that departure.

## The Biobank

The Biobank is a room of the Clone Lab. It has **16 cells**, A to P, in
two columns of 8. A full cell shows the name of its dragon. You can open
the status panels of a stored dragon from its cell.

A stored dragon probably does not age or grow. The growth code works on
the current dragon and on the new dragon of the Nursery only. This is
inferred from the code.

### The actions

You select a cell. The action comes from your current dragon and from
the cell:

| Current dragon | Cell | Action |
|---|---|---|
| None | Full | Take out the stored dragon |
| None | Empty, with the memory of the last dragon | Remake (see "The remake") |
| None | Empty, other cases | None |
| In a cocoon | Full or empty | None. A dragon in a cocoon cannot go into a cell |
| Not in a cocoon | Empty | Store the current dragon |
| Not in a cocoon | Full | Exchange the current dragon with the stored dragon |

A **take out** empties the cell, but the old data of the dragon stays in
the cell. A copy does not change a value. The age, the stage and the
values stay as they were.

### The remake

When you take a bred dragon out of a cell, the game keeps the memory of
that cell. Later, if you lose that dragon, the cell can make it again.

The remake is offered only when all of these are true:

1. You have no current dragon.
2. The cell is empty.
3. The cell is the last cell that a bred dragon came out of.

These actions cancel the remake: a store or an exchange in the Biobank,
a release in the forest, a new dragon from the Nursery, and the end of a
remake. The growth code also cancels it when it removes a dragon, for
example an old dragon that leaves.

A dragon that dies in a tournament match can come back this way. This is
checked in an emulator on both discs.

On the North American disc, a wild dragon does not start the memory, so a
wild dragon cannot be made again. The Japanese disc does not have this
test, and that causes a defect
([How the two versions differ](versions.html)).

The remake has a chance of 1 in 2, and you get one try. On success, the
dragon comes back from its old data in the cell. It has the age and the
values that it had when it left the cell. It has no weapon and no
reflector. On failure, nothing changes. After either result, the memory
is cleared.

## In the native build

The [native build](native.html) has a rule for players who have no saves of
other games. With the recommended rules, the forest then has two usual
dragons and one special dragon, selected at random for each visit. A
catch does not need a memory card. A card with a save of another game
still selects the dragons as on the PlayStation.

## What is not known

- Which game each of the 32 product numbers names, and which special
  dragon each one gives.
- The full meaning of the tournament flag that opens the catch.
- The meaning of the second species code in the list of wild dragons.
- The code that clears your dragon after a lost battle.

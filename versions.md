---
title: How the two versions differ
nav_order: 13
---

# How the two versions differ

*Summary of [`docs/regions.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/regions.md),
measured 2026-12-25 on both discs. That file has the addresses and the
evidence.*

This page shows what is different when you play the North American game
and the Japanese game. It comes from the matched C of the two discs.
[The retail discs](discs.html) compares the files and the code.

Most differences are in the text, the buttons and the screen positions.
Few of them change play. The numbers of the game are almost the same: 62
tables have the same values. Only three tables differ, and all three are
lists of product numbers for the wild dragons and the team battle. One
more table is only on the Japanese disc (see "The breeding phrase").

## Play

| Subject | North America | Japan |
|---|---|---|
| A caught wild dragon | Gets the division and the rank of a new dragon | Gets a division that does not exist (see below) |
| The 32 special dragons of [the forest](forest.html) | 32 product numbers | 32 other product numbers |
| The breeding phrase | Two words. Each phrase is accepted | Two words and a link word. 365 of the 1,280 phrases are refused, and you select again |
| The [name lists](breeding.html) of a new dragon | 100 names, compared to 10 characters | 226 entries, compared to 6 characters |
| A change of gear in the storage | The game asks first, and tells you why it refuses | The change comes at once. A refusal has only a sound |
| Battle commands | Four button layouts | One layout. SELECT shows or hides a help panel |
| A lost title defense in the WDC | One of three lines, at random | Always the same line |
| Names of the forest dragons | 432 of the 464 are `WDC` and a number | Each dragon has a real name |

## Skips and pauses

| Subject | North America | Japan |
|---|---|---|
| The logo movie | START or Cross stops it | It plays to its end |
| The demo battle | Each button stops it | Only START stops it |
| The ending | Cross goes to the last picture, and START ends the scene | No skip |
| The title menu | Triangle goes back to the title | No such button |
| A controller that is disconnected | The full game stops and shows a menu | The game does not stop |
| START in the first battle of a new game | A menu to continue or quit | Nothing |
| START in other battles | A page to give up | The option menu: give up, or change the battle and sound options |

## The buttons

These are the buttons of the town. The names come from the usual button
codes of the PlayStation library (inferred).

| Action | North America | Japan |
|---|---|---|
| OK | Cross | Circle |
| Back | Triangle | Cross |
| Close a text | Square | Circle or Cross |

The North American option menu has six pages, and the Japanese one has
four. The two extra pages are for the button layouts.

## Text and saves

| Subject | North America | Japan |
|---|---|---|
| Characters in a dragon name | 10 | 6 |
| Characters in a row of dialogue | 19 | 13 |
| Size of the save block | 4,096 bytes | 3,456 bytes |

A save of one version does not have the layout of the other version, so
the two games cannot share a save.

## The breeding phrase

On the North American disc, the word between your two words is always "is".
In the Japanese game, you also select this link word. There are five link
words, so there are 1,280 Japanese phrases.

The game has a list of 365 of these phrases. When your phrase is in the
list, the host says that the phrase is strange, and asks again.

The refused phrases are almost all bad grammar or strange Japanese:

| Link word | Refused, of 256 | Which phrases |
|---|---|---|
| の ("of") | 144 | All phrases with a verb as the second word, and no others. There are nine verbs |
| で ("at", "by") | 118 | Most phrases with a noun as the second word. Also almost all phrases that start with "old", "eternity" or "now" |
| に ("to", "in") | 53 | No single rule. "Days" and "sold out" are the most frequent second words |
| が (subject) | 30 | Most start with "special" or "ordinary", or end with "days" |
| は (topic) | 20 | All start with "special" or end with "days" |

The rule for の is exact. The disc has the list only, and it does not give
a reason. So the grammar is our explanation of the pattern.

A refusal does not keep a dragon from you:

- The game does not use the link word to find the values of the dragon.
- Each pair of words has a minimum of one link word that the game accepts.

**Compare phrases by number, not by meaning.** The two discs have the same
values for each [phrase number](breeding.html), but some words changed in
the translation. For example, first word 9 is "flame" in the Japanese game
and "The ice" in the North American game.

## A defect of the Japanese game

The Japanese game writes the wrong division to a wild dragon that you
catch. It writes 5, and the divisions have only the numbers 0 to 3.

You do not see this at first, because the tournament refuses each wild
dragon. But the Biobank remake can change a wild dragon into a usual one.
On the Japanese disc, the remake also works for a wild dragon.

1. Catch a wild dragon, store it in the Biobank, and take it out.
2. Lose the dragon, for example in a battle at the wager place.
3. Remake it in the Biobank.
4. Go into the tournament with it.

In an emulator, the tournament then showed a prize of 20,496, and the
battle did not start. Each of these steps was tested by itself, with
changed saves. No test did all the steps with one dragon.

## A defect of the North American game

During the exchange of a [trade](two-player.html), the music fades out.
When a controller is disconnected at that moment, the game stops. When it
continues, the music does not come back on the trade screen. A second
pause starts the music again. The Japanese game has no such pause, so it
does not have this defect.

[The native build](native.html) has a rule that corrects each of the two
defects.

## What is not known

- What the differences in two sound tables do.

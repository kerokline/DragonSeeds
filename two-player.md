---
title: Two-player modes
nav_order: 12
---

# Two-player modes

*Summary of [`docs/two-player.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/two-player.md)
and [`docs/modes.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/modes.md),
measured 2026-12-20 on the North American disc. Those files have the
addresses and the evidence.*

This page shows the rules of the three two-player modes: the team
battle, the trade and the wager battle. They come from the game's code
on the North American disc, not from play. They are not checked in an
emulator or on the Japanese disc.

Each mode has its own code overlay: `CM.X` for the team battle, `TM.X`
for the trade and `VM.X` for the wager battle
([The JOB overlays](overlays.html)). The battles use the same battle code
as the rest of the game ([Battle](battle.html)).

## How to start a mode

The title menu starts each mode. The item numbers below count from 0.
The order of the items on the screen is not checked.

| Title-menu item | Mode |
|---|---|
| 0 | Load a game |
| 1 | New game |
| 2 | Wager battle |
| 3 | Team battle |
| 4 | Trade |

Each two-player mode needs two controllers. When a controller is
disconnected, the game stops and shows a panel. When the controller is
connected again, a menu lets you continue or quit to the title.

Player 1 uses the memory card in slot 1. Player 2 uses the memory card in
slot 2. Each player has a column on the screen and works it with their
own controller.

## Team battle

Each player gets a team of three dragons. The dragons are **not** the
dragons of the player. They come from a fixed list of 464 dragons in the
game. The two teams fight one battle at a time.

### Where the teams come from

The game reads the save files on the memory card of each player. These
can be saves of other games.

1. For each save file, the game reads a number from its file name. This
   is probably the number of the product code of the game that made the
   save.
2. The game adds these numbers in three ways, and makes three dragon
   numbers from the sums. Duplicates are removed.
3. These usual numbers select dragons 0 to 431 of the list.
4. The game also has a list of 32 product numbers. When a save on the
   card has one of these numbers, the third dragon is one of 32 special
   dragons.
5. When the card has no save files, or in some other card states, the
   team is dragons 0, 1 and 2.

So a card with the same save files gives the same team each time. The
order of the team is fixed, and you cannot change it.

The [native build](native.html) has a rule that gives random teams when
no card has a save of another game.

Before the match, each player can look at the team. The stat page of a
dragon shows HP, damage, speed, special, attacks, and two values of the
reflector. The damage comes from MUSCLE and the weapon value, 999 at
most.

### The rules of a round

Before each battle, each player selects "fight" or "quit".

- When both select "fight", the battle starts.
- A player who selects "quit" loses the match at once. The game tests the
  choice of player 1 first.

The current dragon of each team fights. The game copies it into the first
dragon slot of the player's save block in memory for the battle. Each
battle uses one of two stages. The code suggests that the game selects
the stage at random.

### The result of a battle

- The loser gets one loss, and its next dragon fights.
- The winner keeps the same dragon. Its HP for the next battle is its HP
  left plus half of its maximum HP. The HP cannot go above the maximum.
- Every other dragon starts at full HP.
- In a draw where the HP of both dragons went to 0, both players get a
  loss.
- In another draw, nothing changes, and the battle is fought again.

### How a player goes out

A player with three losses is out, and the other player wins. When both
players get their third loss at the same time, the match is a draw.

After the match, a menu has two items. One starts a new match with new
teams. The other goes back to the title.

## Trade

Each player gives one dragon and an amount of money. The two dragons
change places, and each player gets the money of the other player.

1. Each player selects a dragon from their own 17 dragon slots. The game
   refuses an empty slot.
2. The game shows the stat panel of the dragon. The player confirms it.
3. The player enters an amount of money.
4. The player confirms with "yes".

The amount has three digits: 10,000s, 1,000s and 100s. So it is from 0 to
99,900, in steps of 100. It starts at 100. It cannot be more than the
money of the player. An amount of 0 is allowed.

What moves in the exchange:

| What | Where it goes |
|---|---|
| The dragon of player 1 | The slot that player 2 selected |
| The dragon of player 2 | The slot that player 1 selected |
| The amount of player 1 | To player 2 |
| The amount of player 2 | To player 1 |

The money of a player cannot go above 99,999,999. Each player must give a
dragon. A player cannot give money only.

After the exchange, a menu lets the players trade again, or save. The
trade does not write to the memory card until the players save.

The North American game has a small defect here: a controller that is
disconnected during the exchange can stop the music
([How the two versions differ](versions.html)).

## Wager battle

Each player selects one dragon from their own card and a wager. The two
dragons fight. The loser's wager goes to the winner.

### The dragon

The game refuses these dragons:

- An empty slot.
- A dragon with no weapon or no reflector.
- A dragon that is probably a cocoon.

### The wager

The wager is one of three things:

| Wager | Rules |
|---|---|
| A weapon | One weapon from the weapons that the player owns |
| A reflector | One reflector from the reflectors that the player owns |
| Money | The player must have at least 100. The amount is from 100 to all the money of the player |

The list of weapons has three tabs. Each tab is a range of weapons. The
list of reflectors is the same. When the player has no item of that kind,
a message shows.

The list does not remove the weapon or the reflector that the dragon has
equipped. The code does not compare with them.

### After the battle

The game counts each battle in the records of both dragons. The code
suggests these counts: battles, wins, losses, wins by KO and draws. Each
count stops at 9,999.

Then the loser pays:

- **Weapon or reflector:** the winner gets one more of that item, when
  the winner has fewer than 200. The loser has one fewer.
- **Money:** the winner gets the amount, up to a total of 99,999,999. The
  loser loses the amount.

Only the loser pays. The winner keeps their own wager. A draw moves
nothing.

### The rematch rule

After the battle, a menu lets the players fight again, or end and save.

- To fight again, both players select a new dragon and a new wager.
- When the loser has less than 100 money and no weapons or reflectors,
  the players cannot fight again. The menu then lets them only end.
- After a draw, the players can always fight again.

Nothing is written to the memory card until the players save.

## What is not known

- In the team battle: the meaning of the card statuses, and how the
  stage of a battle is used.
- The names of the title-menu items on the screen.
- In the trade: three values that the game sets in a dragon record after
  the exchange. Their meaning is not known.
- In the wager battle: why some items in the lists have another colour.
- The two-player modes of the Japanese disc.

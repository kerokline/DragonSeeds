---
title: Tournament and wager battles
nav_order: 9
---

# Tournament and wager battles

*Summary of [`docs/tournament.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/tournament.md)
and [`docs/wager.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/wager.md),
measured 2026-12-20 on the North American disc. Those files have the
addresses and the evidence.*

This page shows the rules of the two places where your dragon fights for
money: the tournament and the wager place. It comes from the game's code
on the North American disc, not from play. Only the refusals in "Who can
enter" are also checked in an emulator, on both discs.

Some facts on this page are inferred from the code and not measured.
The page says "probably" or "the code suggests" for these facts.

## Divisions and ranks

The tournament has four divisions. Each division has five ranks, from E
(the lowest) to A (the highest).

| Division | Order |
|---|---|
| Baby | The first division of a new dragon |
| Junior | The second division |
| Fighter | The third division |
| WDC | The top division |

The division names and the rank letters are inferred. They come from the
lines that the code selects for each division, and from the order of the
values.

Each dragon keeps two values: its division, and the best rank that it
won in that division. A new dragon is in Baby, with no rank won.

- When you win rank A, your dragon moves up to the next division. It
  starts there at rank E.
- In Baby, Junior and Fighter, you can select any rank of the division,
  also rank A. The code does not require the lower ranks first. This is
  not tested in play.
- The game keeps the best rank. A win at a lower rank does not lower it.
- In the WDC, you cannot select the rank. You fight the rank above your
  best win.

## Who can enter

The host checks these conditions in this order. Each failed condition
gives its own refusal line.

1. The hour is 18:00 or later.
2. You have no dragon.
3. Your dragon is a wild dragon.
4. Your dragon is in a cocoon.
5. Your dragon has no weapon or no reflector.

The game counts time in 3-hour steps: 06:00, 09:00, 12:00, 15:00, 18:00
and 21:00. So you can enter until the 15:00 step.

## Number of matches

| Division | Matches in one entry |
|---|---|
| Baby, Junior, Fighter | 3. Win all three to win the rank |
| WDC | 1 for each rank |

A match that you do not win ends the tournament.

## How the opponents are made

The division and the rank also set the level of the CPU
([The level of the opponent](battle.html#the-level-of-the-opponent)).

The game makes a new opponent for each match. The opponent comes from a
table row for the division, the rank and the match number.

1. Each row has two candidates. A candidate has a species, a type and a
   form.
2. The game does not use a candidate with the same species and form as
   your dragon. When it has no reason to prefer one, it selects one at
   random.
3. The row gives the base values: weight, HP, SPEED, MUSCLE, SPECIAL and
   ATTACKS.
4. The game adds a random amount to each value. The maximum of the
   random amount depends on the division.
5. The game selects the weapon and the reflector from a gear tier, with a
   random part.

The opponent gets no name, no age and no WISDOM from this code.

The WDC uses its own tables for the candidates and the base values. But
its same-form test reads the table of the lower divisions. So in the WDC
the test compares your dragon with a candidate that the game does not
use. This looks like a mistake in the game, and it is not checked in
play.

## Prizes

A win at a rank pays the prize of that rank. The prize goes up with the
rank and with the division.

| Rank | WDC | Fighter | Junior | Baby |
|---|---|---|---|---|
| A | 5000 | 2000 | 800 | 400 |
| B | 3000 | 1200 | 500 | 300 |
| C | 2000 | 1000 | 400 | 200 |
| D | 1500 | 800 | 300 | 100 |
| E | 1000 | 500 | 200 | 60 |

The money stops at 99,999,999.

### What a loss pays

A loss also pays a part of the prize. A loss in which your dragon dies
also pays.

| Where you lose | Payment |
|---|---|
| Baby, Junior or Fighter, first match | One fifth of the prize |
| Baby, Junior or Fighter, second match | One quarter of the prize |
| Baby, Junior or Fighter, final match | One half of the prize |
| WDC match, or the first WDC event | One quarter of the prize |
| The second WDC event (the champion match) | Nothing |

The game drops the remainder of each division.

### Death

When your dragon dies in a battle, the game removes it. The tournament
then ends.

## What a battle changes

Each battle trains your dragon. It gives gains for SPEED, MUSCLE and
SPECIAL, as the virtual battle of the [Training Center](training.html)
does. The growth rates apply. A battle in the tournament takes no time.

Each battle also changes the counters of the dragon. These meanings are
inferred:

- The fight count goes up by 1.
- On a win, the win count goes up by 1. When the opponent died, the kill
  count also goes up by 1.
- On a loss, the loss count goes up by 1.

Each counter stops at 9999.

## Time

| Action | Time |
|---|---|
| Leave from the menu | 3 hours |
| Each battle | None |
| The end of a three-match entry | 9 hours |
| The end of a WDC match or a WDC event | 3 hours |
| The champion has no challenger (see below) | 3 hours |

## The top division

### The two WDC events

Two ranks of the WDC have an event with its own dialogue. The flags of
the events are in the saved game, not in the dragon.

| Event | When it comes | Win | Loss |
|---|---|---|---|
| First event | You enter rank B, and no dragon in this saved game won this event yet | The rank-B prize. The dragon has won rank B | One quarter of the prize |
| Second event, the champion match | You enter rank A, and no dragon in this saved game won this event yet | The rank-A prize. The dragon is the champion. The full ending plays | Nothing |

When you refuse in the event dialogue, you go back to the menu. The event
then comes again at the next entry. The introduction is shorter after you
saw it one time.

### The ending

A WDC title plays the ending.

- After the second event, the game plays the full ending.
- After a normal win at WDC rank A, the game plays a shorter ending.
  This happens when the second event was already won in this saved game.
- A title defense does not play the ending.

### The champion and the title defense

A dragon that won WDC rank A is the champion.

When a champion comes to the tournament before 18:00, the host checks for
a challenger. The chance of a challenger is one in three.

- With a challenger, the title defense starts. The opponent is the rank-A
  opponent of the WDC, and the prize is the rank-A prize.
- With no challenger, 3 hours pass, and you leave.

A champion that enters from the menu also goes to the title defense.

When the champion loses a defense, the best rank becomes B. So the dragon
must win rank A again. A won defense adds no second entry to the
champion list.

## Trophies and the champion list

### Trophies

The game keeps one trophy for each rank of Baby, Junior and Fighter. That
is 15 trophies. A rank win sets its trophy. The WDC has no trophies. The
records screen shows the trophies.

The second win at Fighter rank A sets one more flag. Its use is not
known.

### The champion list

The first WDC title of a dragon adds it to the champion list. The list
has 16 places. Each entry keeps:

- The name of the dragon.
- Its age.
- Its species.
- The year, month, day and hour of the title.

When all 16 places are full, the oldest entry goes out. So the list
keeps the 16 latest champions. The records screen shows the list.

## The wager place

At the wager place, your dragon fights for a stake. You win the stake or
you lose it.

### The three opponents

On each visit, the game selects three opponents from a set of 10. The
three are different. They change each time that you come in.

Each opponent is made from your own dragon:

| Part | How the game makes it |
|---|---|
| Species | Fixed for each of the 10 opponents |
| Type | Random, from the types that the species can have |
| Form | The other branch of your dragon's form tree, at your dragon's stage |
| Weapon and reflector | Random, from a set for your dragon's stage |
| HP, SPECIAL, ATTACKS | Your dragon's values, multiplied by a strength percent |
| Two values that the battle calculates | One is multiplied by the strength percent. The other is fixed |

The three opponents have these strengths:

| Opponent | Strength |
|---|---|
| First | 100 to 104 percent |
| Second | 104 to 108 percent |
| Third | 108 to 116 percent |

The game does not write the weight, SPEED or MUSCLE of the opponent. The
values from the last battle stay in its record. The code suggests that
the battle uses the two calculated values in place of SPEED and MUSCLE.

### The stakes

| Your money | First | Second | Third |
|---|---|---|---|
| 1000 or less | 50 | 100 | 1000 |
| More than 1000 | 500 | 1000 | 1000 |

You can change the stake of the third opponent only. It goes from 1000 to
9000, in steps of 1000. You cannot select a stake that is more than your
money.

### The payout

- A win adds the stake to your money. The money stops at 99,999,999.
- A loss subtracts the stake from your money.
- Your dragon can die in a wager battle. The game then removes it.

A wager battle counts as a fight in the counters of the dragon. It
trains the dragon, as a tournament battle does. It takes 3 hours.

### Who can enter

The wager place refuses these dragons:

- No dragon, a dragon in a cocoon, or a dragon with no weapon or no
  reflector. These are the same tests as the tournament.
- Some forms at stage 4 and 5. These are the forms that the code marks
  with one class in a form table. The dialogue suggests that the host
  calls the dragon too strong for this place.

The wager place has no closing hour. It does not refuse a wild dragon.

One time, the host warns you about the WDC champion. This comes when
your dragon won WDC rank B, and you did not see the champion match yet.
This meaning is inferred from the dialogue.

When the host refuses you, or when you leave from the menu, 3 hours pass.

## What is not known

- What the battle does with the division, the rank and the other battle
  settings.
- The order of the dialogue in the two WDC events.
- The opponent tables are not compared with play.
- Whether time passes when you say no to a wager opponent.
- Whether the weight, SPEED and MUSCLE of a wager opponent can come from
  a tournament opponent. Both use the same record.
- The Japanese code of the two places is not compared in full.
  [How the two versions differ](versions.html) has the known differences.

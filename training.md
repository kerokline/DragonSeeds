---
title: Training Center
nav_order: 8
---

# Training Center

*Summary of [`docs/training.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/training.md),
measured 2026-12-20 on the North American disc. That file has the
addresses and the evidence.*

This page shows what the Training Center does and how it calculates its
results. It comes from the game's code on the North American disc, not
from play. It is not checked in an emulator or on the Japanese disc.

Some facts on this page are inferred from the code and not measured.
The page says "probably" or "the code suggests" for these facts.

## The answer in short

- The Training Center has three programs: muscle training, special-attack
  training and a virtual battle.
- You pay the fee before you select a program. After you pay, you must
  train.
- The two minigames add their points directly to MUSCLE or SPECIAL. The
  growth rates do not change these points.
- The virtual battle gives gains for SPEED, MUSCLE and SPECIAL. The growth
  rates change these gains.
- Each visit takes one 3-hour step, also a visit with no training.

## At the door

When you come in, the host first checks your active dragon. The host
checks these conditions in this order.

| Condition | What happens |
|---|---|
| You have no dragon | The host says a line, and you leave |
| A stage step is waiting (the dragon is in a cocoon) | The host asks about the cocoon, and you leave |
| The dragon has no weapon or no reflector | The host says that the dragon has no gear, and you leave |
| This is your first visit | The host welcomes you, and the menu opens |
| The dragon won a division, and the host did not talk about it yet | The host congratulates you, and the menu opens |
| All other cases | The host says one of 8 small-talk lines at random, and the menu opens |

The gear test is probably a test for "no weapon" and "no reflector". The
code suggests this from the size of the two gear lists.

The host congratulates you one time after each division win. There is
one line for each division. This is inferred from the code that writes
the best division and rank.

When you leave at the door, one 3-hour step passes.

## The menu

The main menu has three items:

1. Train. This item asks for the fee.
2. Leave. One 3-hour step passes.
3. An explanation of the Center.

## The fee

The fee depends on the stage of the dragon. It is the same for the three
programs.

| Stage | Fee |
|---|---|
| 0 | 10 |
| 1 | 10 |
| 2 | 50 |
| 3 | 100 |
| 4 | 100 |
| 5 | 100 |

When you have less money than the fee, the only choice is to go back.

You pay the fee before you select a program. The program menu has no
cancel. The panel of a program has a quit choice, but it goes back to the
program menu. So a paid fee commits you to a program.

## The three programs

| Program | What it trains | Growth rates apply |
|---|---|---|
| Muscle training | MUSCLE, up to 30 points | No |
| Special-attack training | SPECIAL, up to 20 points | No |
| Virtual battle | SPEED, MUSCLE and SPECIAL | Yes |

Each program has a panel with three choices: start, the rules, and quit.

## Muscle training

Muscle training is a timing minigame of 3 rounds.

1. Set the time. The setting is 5 to 9, and it starts at 5. Up adds 1 and
   down subtracts 1. After 9 comes 5 again.
2. Start the run. A counter starts.
3. Push the slash button at the time that you set.

The game measures the time with one decimal. Probably the unit is one
second, but the frame rate is not measured. When you do not slash, the
run stops after a little less than 10 units, and the round gives 0.

| Time of the slash | Points |
|---|---|
| Exactly on the setting | 10 |
| 0.1 or 0.2 early or late | 5 |
| 0.3 early or late | 3 |
| Any other time, or no slash | 0 |

The setting changes only the target time. The points are the same for
each setting.

The maximum is 30 points for 3 rounds. The game adds the total to the
whole part of MUSCLE, up to 999. The fraction of MUSCLE does not change.

The growth rates do not apply. So each dragon gets the same points for
the same play.

## Special-attack training

Special-attack training is a memory minigame of 3 rounds. There are three
tiles and 12 cells. The host asks for the red, the blue or the yellow
tile. The colors are inferred from the order of the host's lines.

1. The tiles jump to random cells. A jump does not go to a cell next to
   the last one. It can go to any cell.
2. The jumps come faster and faster. Then they stop.
3. The host asks for one of the three tiles, at random.
4. Move the cursor to the cell of that tile, and confirm.

The jumps speed up in this way, with about 30 counts in one unit of time:

| Time of the shuffle (counts) | One jump each |
|---|---|
| 0 to 30 | 30 counts |
| 31 to 60 | 15 counts |
| 61 to 120 | 8 counts |
| 121 to 150 | 4 counts |
| 151 to 180 | 2 counts |
| 181 to 210 | 1 count |

At 211 counts the shuffle stops. Only the last cells count.

| Hits in 3 rounds | Points |
|---|---|
| 0 | 0 |
| 1 | 5 |
| 2 | 10 |
| 3 | 20 |

The game adds the points to the whole part of SPECIAL, up to 999. The
growth rates do not apply.

The pictures of the tiles probably change with the type of the dragon.
The code loads a picture set from the type.

### When a minigame gives nothing

Both minigames give no points in two cases:

- Some forms at stage 4 and 5. The code marks these forms with one class
  in a form table. This class also stops growth over time.
- A dragon with a special value in its first record byte. This is
  probably a wild dragon, but it is not identified.

In these cases, and when the value is already 999, the host says a
"maximum" line.

## The virtual battle

In the virtual battle, your dragon fights an image of itself. The code
copies your whole dragon record to the opponent slot. So the opponent is
probably an exact copy of your dragon. The CPU always has level 5, which is
higher than in the Baby division
([The level of the opponent](battle.html#the-level-of-the-opponent)).

The battle counts three things for your dragon. The meaning of each
count is inferred from the battle code, not from play.

| Count | Gain for |
|---|---|
| The attacks of the opponent that your dragon evaded | SPEED |
| The normal attacks that your dragon made, less the ones that the opponent evaded | MUSCLE |
| The special attacks that your dragon made, less the ones that the opponent evaded | SPECIAL |

After the battle, the game applies the three counts with the growth
rates of the dragon ([Breeding](breeding.html), "Growth over time"):

```
SPEED gain   = 1.5 * count * SPEED rate
MUSCLE gain  = count * MUSCLE rate
SPECIAL gain = count * SPECIAL rate
```

So with a rate of 1.00, each count adds 1.00 to MUSCLE or SPECIAL. Each
evaded attack adds 1.50 to SPEED. The limit is 999.90 for each value.

The gains apply only to a bred dragon that is not of the marked forms.
For other dragons, the three gains are 0.

### The result screen

After the battle, a result screen shows three numbers. Each number is
the whole part of a gain. It is the same calculation as the real gain.

The screen shows only two digits of each number. So a gain of 100 or
more shows only its last two digits.

The rows of the screen have the labels Muscle, Special and Speed, in this
order. The code writes MUSCLE to the first row, SPECIAL to the second row
and SPEED to the third row. So each row shows the gain of its label.

An earlier version of this page said that the SPEED and SPECIAL numbers
were in the rows of the other. That was an error. The decompiled code of
the training scene now matches the North American disc, and it shows the
correct order.

After the numbers, the host says a comment. The game selects it at random
from 8 lines. It does not depend on the result.

## Time

| Action | Time |
|---|---|
| Leave at the door or from the menu | One 3-hour step |
| A minigame | One 3-hour step |
| The virtual battle | One 3-hour step |

A training step gives no weight or HP growth to the active dragon. A
step with no training gives the usual growth.

## Where you go next

| After | You go to |
|---|---|
| A minigame | The town map, not the Training Center |
| The virtual battle | The result screen, then the town map |
| Leaving | The town map, with the cursor on the Training Center |

## What is not known

- The Japanese code of the Training Center is not read.
- The battle code that loads the two fighters is not traced. So "the
  opponent is a copy of your dragon" is inferred.
- The meaning of the three battle counts is inferred from the code, not
  from play.
- The label mistake on the result screen is not checked in an emulator.
- The frame rate is not measured. So the unit of time in the muscle game
  is a guess.
- The record value that stops both minigames is not identified.
- The buttons for each action are not measured on the controller.

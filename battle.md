---
title: Battle
nav_order: 7
---

# Battle

*Summary of [`docs/battle.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/battle.md)
and [`docs/battle-systems.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/battle-systems.md),
measured 2026-12-20 on the North American disc. Those files have the
addresses and the evidence.*

This page shows the rules of a battle. They come from the game's code on
the North American disc, not from play. They are not checked in an
emulator. Only the tables of the CPU are also checked on the Japanese disc. The battle code is in the overlay
`VS.X` ([The JOB overlays](overlays.html)).

## How a battle starts

The game loads `VS.X` for each battle. These parts of the game start a
battle ([`docs/modes.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/modes.md)):

- A new game: the first battle comes after the first scenes.
- The town: after each battle, the game goes back to the town.
- The team battle and the wager battle ([Two-player modes](two-player.html)).
- The title screen: probably a demo battle when you press no button.

Fighter 1 uses a dragon from the first save block. Fighter 2 uses a
dragon from the second save block.

## Turns and commands

The battle is turn based. In each turn, each player enters two commands.
Then the game plays the turn as two rounds, one round for each command.

Each turn has a time limit. The game has four settings: 10, 20 or 30
seconds, or no limit. Which setting a battle uses is not read yet. When
the time ends, each empty command becomes "wait".

There are six commands:

| Command | What it does |
|---|---|
| Move nearer | Decreases the distance by 1. At the near distance, it becomes "wait" |
| Move away | Increases the distance by 1. At the far distance, it becomes "wait" |
| Physical attack | Hits only at the near distance |
| Special attack | Uses one of the ATTACKS. The type rule changes its damage |
| Reflect | Cancels a special attack, and can send part of it back |
| Wait | Gives a damage bonus when you take no damage |

The command names come from what the code does. The game has two
"move nearer" commands with the same code, and the difference is not
found. Seven command buttons give the commands: two of them give "wait".

In a round, the command higher in the table acts first. With the same
command, fighter 1 acts first.

When one fighter moves nearer and the other moves away, the distance
usually does not change. One of the two "move nearer" commands is an
exception in the code: with it, the distance increases.

The **distance** has three steps: near, middle and far. Each battle
starts at the middle distance. Press START in the command entry to open
the pause menu.

## Physical attack

At the middle or far distance, a physical attack does nothing. The
attacker loses 5 points of bonus (see "The bonus").

At the near distance, the game first makes an evasion test:

1. The game takes a random number from 0 to 99.
2. When the evasion of the target is that number or more, the target
   evades. So the chance is about the evasion in percent.
3. When the target also makes a physical attack, it cannot evade.
4. When the target evades, the attacker loses 5 points of bonus.

The mood of the CPU also changes this test (see "The three moods"). In some
moods there is no test, and the attack cannot be evaded. In others the
random number is halved, so evasion is easier.

Then the game calculates the damage:

```
v = random from -10 to +10  +  bonus
v = v + 50                         on a critical hit
damage = attack power * (100 + v) / 100
```

A **critical hit** comes when a random number from 0 to 99 is less than
the critical chance. It adds 50% to the damage. An evaded attack cannot
be a critical hit.

## Special attack

A special attack needs ATTACKS above 0, and uses one of them. With no
ATTACKS left, it does nothing.

A physical attack at the near distance stops a special attack at the same
time. The special attack is lost, unless its attacker evades.

```
v = random from -5 to +5  +  bonus  +  type change
damage = special power * (100 + v) / 100
```

The type change is +10, 0 or -10 (see "The type rule"). After the
damage, the target can evade the special attack with the same evasion
test.

## The type rule

Fire beats Storm, Storm beats Aqua, and Aqua beats Fire.

| Attacker | Target Fire | Target Aqua | Target Storm |
|---|---|---|---|
| Fire | 0 | -10 | +10 |
| Aqua | +10 | 0 | -10 |
| Storm | -10 | +10 | 0 |

The value goes into `v`, so the damage changes by about 10%. The type
rule changes the special attack only.

## Reflect

A reflect works against a special attack only.

1. The special attack does no damage to the fighter that reflects.
2. When the reflect value of that fighter is above 0, the attacker takes
   part of the damage.
3. That part is a percentage from `x - 5` to `x + 5`, at random. `x` is a
   value from the record of the reflecting dragon.

Each reflect probably uses one charge of the reflect value. The code
subtracts one when a special attack meets a reflect.

## The bonus

Each fighter has a bonus from -50 to +50. It starts at 0. Each point adds
1% to the damage of each attack of that fighter.

| Event | Change to the bonus |
|---|---|
| A physical attack at the middle or far distance | -5 |
| A physical attack that the target evades | -5 |
| A wait, when the fighter takes no damage or evades | +10 |

## How a battle ends

- When the HP of one fighter goes to 0, the other fighter wins.
- When the HP of both fighters goes to 0, the battle is a draw.
- The battle also has a clock. When the clock is at 0 at the end of a
  round, the fighter with more HP wins. With the same HP, the battle is
  a draw.

The clock starts at 2:00. It counts down only while the rounds play. It does
not count down while you enter commands.

After the battle, the game gives the result and the HP of both fighters
to the mode that started it. It also gives three counts of fighter 1.
The Training Center uses these counts as the gains of SPEED, MUSCLE and
SPECIAL ([Training](training.html)). The code suggests that they are:

| Gain | Count, probably |
|---|---|
| SPEED | The physical attacks that the other fighter made out of range |
| MUSCLE | The physical attacks that fighter 1 made |
| SPECIAL | The special attacks that fighter 1 made |

## From the dragon record to the battle

Each fighter gets its values from its dragon record
([Breeding](breeding.html)).

| Battle value | From the record |
|---|---|
| Type | TYPE: Fire, Aqua or Storm |
| ATTACKS left | ATTACKS |
| Special power | SPECIAL, whole part, divided by 7 |
| HP | HP, whole part |
| Evasion, in percent | A speed rating, divided by 5 |
| Attack power | A power value |
| Critical chance, in percent | A record value. Probably from the weapon |
| Reflect value | A record value. Probably from the reflector |
| Reflect percentage | A record value. Probably from the reflector |

The game calculates the power value and the speed rating from other
values ([`docs/breeding.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/breeding.md)):

- The **power value** comes from MUSCLE and a value of the weapon. It is
  999 at most. When the weapon has the same type as the dragon, it is 10%
  more.
- The **speed rating** is SPEED, with a fixed scale, divided by the
  total weight of the dragon, its weapon and its reflector. It is from 0
  to 99. So a heavy load gives less evasion.

The weapon and the reflector here are probably the equipped items. This
is inferred and not checked.

## How the CPU picks commands

*Read on 2026-12-29 in the matched code
([`800BAF20.c`](https://github.com/kerokline/DragonSeeds/blob/main/src/job/vs/800BAF20.c),
[`800BA3B4.c`](https://github.com/kerokline/DragonSeeds/blob/main/src/job/vs/800BA3B4.c),
[`800BEA9C.c`](https://github.com/kerokline/DragonSeeds/blob/main/src/job/vs/800BEA9C.c))
and in the tables of the two discs. The tables of the CPU are the same on
the two discs. The rules are not checked in play.*

The CPU picks at random, but the commands do not have equal chances. In
some turns, it reads your two commands before it picks. The HP of the two
fighters decides which of these occurs.

### The three moods

In each turn, the CPU compares the HP of the two fighters in percent. The
result is its **mood**. The names of the moods are ours.

| Mood | When | Reads your commands | Evasion |
|---|---|---|---|
| Normal | The HP is almost equal | No | The usual test |
| Trying hard | The CPU is far behind, or its HP is very low | Yes | You cannot evade its attacks. Its own chance to evade is about two times as high |
| Easing off | The CPU is far ahead | Yes, but its answers are weaker | It cannot evade your attacks. Your chance to evade is about two times as high |

After three turns of "easing off" in a row, the CPU plays one turn in
"trying hard".

The clock does not change the mood. The first battle of a new game is the
only exception.

### The normal mood

The chances depend on three things:

- The distance that the CPU expects.
- Which fighters have ATTACKS left.
- A personality. Each CPU fighter gets one of five personalities at
  random when the battle starts.

This table shows the average of the five personalities, when the two
fighters have ATTACKS left:

| Distance | Nearer | Away | Physical | Special | Reflect | Wait |
|---|---|---|---|---|---|---|
| Near | 3% | 35% | 43% | 12% | 6% | 0% |
| Middle | 19% | 10% | 15% | 28% | 27% | 2% |
| Far | 24% | 0% | 0% | 28% | 36% | 12% |

The CPU removes some pairs and picks again, for example "move nearer,
then move away".

### The answers to your commands

In the other two moods, the CPU waits for your two commands. Then it picks
an answer to each one. The answer is also random, with chances that depend
on your command and on the distance.

This table shows how frequently the CPU reflects your special attack, when
the two fighters have ATTACKS left:

| Distance | Normal | Trying hard | Easing off |
|---|---|---|---|
| Near | 6% | 32% | 10% |
| Middle | 27% | 44% | 10% |
| Far | 36% | 54% | 10% |

### What a player can use

You cannot know the next command of the CPU. But you can know its mood
from the HP, and thus its chances. These rules are for a battle where the
two fighters have ATTACKS left:

- **At the far distance, the CPU does not use a physical attack.** This is
  true in each mood.
- **At the middle and far distances, a special attack has the lowest risk of
  a reflect when the CPU eases off.** When it tries hard, the risk is the
  highest.
- **At the near distance, the CPU frequently uses a physical attack.** That
  attack stops your special attack.
- **When the CPU tries hard, it moves away from about half of your physical
  attacks at the near distance.** Your attack then misses.
- **When the CPU tries hard, it does not use a special attack against your
  reflect at the near or far distance.** At the middle distance, the chance
  is 5%. So a reflect rarely gives you a hit in that mood.

### The level of the opponent

Each opponent has a level. The level changes the limits of the moods. It
does not change the chances of the commands.

| Battle | Level |
|---|---|
| Baby, ranks E and D | 3 |
| Baby, ranks C to A | 4 |
| Junior, rank E | 3 |
| Junior, ranks D and C | 4 |
| Junior, ranks B and A | 5 |
| Fighter, rank E | 4 |
| Fighter, ranks D to A | 5 |
| WDC, ranks E to C | 5 |
| WDC, rank B | 6 |
| WDC, rank A | 7 |
| The three opponents of the wager place | 3, 4 and 5 |
| The virtual battle of the Training Center | 5 |

The limits are in points of HP percent:

| Level | Tries hard when it is behind by | Or when its HP is below | Eases off when it is ahead by |
|---|---|---|---|
| 3 | 30 | No limit | 10 |
| 4 | 25 | No limit | 15 |
| 5 | 25 | 5% | 20 |
| 6 | 20 | 5% | 25 |
| 7 | 20 | 10% | 35 |

From level 5, a CPU in the normal mood can also change to "trying hard" at
random. The game makes this test one or more times in each turn, after you
enter your commands. The chance of each test is about 3% at levels 5 and
6, and about 6% at level 7. Your HP must be above 30% at level 5, and above
20% at levels 6 and 7. It does not matter which fighter has more HP.

### The first battle of a new game

The first battle has its own rules:

- The CPU never eases off.
- The random change to "trying hard" is that of level 5.
- It tries hard when its HP is below 80%, or when the clock is below 1:00.
- When the clock is below 0:30, it uses a third table of answers. No other
  battle uses this table. With it, the CPU makes more attacks.
- The opponent has 420 HP and 99 ATTACKS. Your dragon has 160 HP and 4
  ATTACKS.
- A help panel shows for the first two turns.

## Arenas and models

| Part | Count and structure |
|---|---|
| Arenas | Four arena files. Each arena has a floor and strips of a panorama, probably the far background |
| Dragon models | A table of 20 rows by 11 forms. The 11 forms follow the form tree on [Breeding](breeding.html) |
| Weapons | One file of weapon models. Each entry serves two weapon numbers. The game has 100 weapons |
| Reflectors | One file of reflector models. Each entry serves two reflector numbers. The game has 78 reflectors |
| Sound | One sound bank for each species and form |

In the model table, the first two forms use the same file. Rows 10 to 19
use other files from form 3 onward.

The battle has a camera with 24 modes. One large function draws 27
visual effects for each fighter
([`docs/vs-split.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/vs-split.md)).
A dragon in form 10 probably has a glow in the colour of its type.

## What is not known

- The difference between the two "move nearer" commands.
- Which setting selects the time limit of a turn.
- Which code writes the critical chance and the two reflect values.
- What each effect looks like on screen.
- The battle rules of the Japanese disc.

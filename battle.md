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
emulator or on the Japanese disc. The battle code is in the overlay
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

The value that the CPU uses as its mood (see "The CPU") also changes this
test. In some moods the test is skipped. In others the random number is
halved, so evasion is easier. What this means in play is not known.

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

The clock starts at 3600. Where it counts down is not read yet, so its
unit is not known.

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

A CPU player waits 30 frames before it picks. It usually waits until the
other player has entered both commands.

1. The CPU calculates the HP of each fighter in percent.
2. It sets a **mood** of 0, 1 or 2 from the two percentages. The limits
   come from a table for each opponent.
3. It picks each command from a **weighted table** of the six commands.
   The table depends on a personality, on which fighters have ATTACKS
   left, and on the distance that it expects. Each fighter gets one of
   five personalities at random when the battle starts.
4. The CPU removes some pairs and picks again, for example "move nearer,
   then move away".

A fourth mood, mood 3, comes in one battle mode only (see below). In
moods 1 to 3, the CPU picks both commands again after the other player
has entered both. It then uses a second table that also depends on the
**command of the other player** in the same round. So the CPU can read
your commands. It probably does this to give a harder fight when it is
behind.

Against a human player, a CPU in mood 0 can change to mood 1 at random.
This happens only when the human has more HP.

In one battle mode, which is not named yet, the rules are different. The
mood depends on the HP and the clock, and a help panel shows for the
first two turns.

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
- Where the clock counts down, and its unit.
- What the moods mean for the evasion test in play.
- Which code writes the critical chance and the two reflect values.
- What each effect looks like on screen.
- The battle rules of the Japanese disc.

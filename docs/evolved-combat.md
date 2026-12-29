# Evolved combat: a design

Status: **design, on hold (owner, 2026-12-29)**. Nothing is built. The facts about the
retail game are read in the matched C and measured in the tables of the US
`JOB/SM.X` and `JOB/VS.X`. The odds are worked from those tables. The win rates
come from a model of the battle in a scratch script, not from the game (see "The
model"). The AI tables are the same on JP. The opponent tables were read on US only.

The idea is the owner's: the stats of a CPU dragon change how it fights. A
physical dragon comes near. A special dragon stays back. A dragon with no ATTACKS
left comes near.

## The design in short

1. One number, the **preference**, from -1 (special) to +1 (physical). It compares
   the attack power, which includes the weapon, with the special power and the
   ATTACKS left.
2. The preference changes the weights of the normal mood. The CPU still picks at
   random. The moods, the levels and the answers to the player's commands stay.
3. A second, separate part gives the opponents a wider spread of stats. Without it,
   most opponents have almost no preference.

## What the opponents are today

How each opponent gets its stats:

| Battle | Stats |
|---|---|
| Tournament and WDC | A fixed row for the division, rank and match, plus a random part: 0 to 40 for MUSCLE and for SPECIAL, 0 to 20-40 for HP, 0 to 10-20 for SPEED, 0 to 2 for ATTACKS. The gear is random in a tier |
| Wager | The player's HP, SPECIAL, ATTACKS and attack power, times 100-104%, 104-108% or 108-116% for the three opponents. The evasion rating is always 40 |
| Virtual battle | A copy of the player's dragon |
| First battle | Fixed |

So the stats are not fully random. For preferences, the rows have two problems:

- **The rows are balanced.** In all 30 rows of Junior and Fighter, the base MUSCLE
  and SPECIAL are equal. In Baby, SPECIAL is 60 or 70 higher. Only the WDC has
  two real specialists: rank C (MUSCLE 600, SPECIAL 350, ATTACKS 8) and rank D
  (400, 700, 4).
- **The two powers do not have the same scale.** The attack power is
  `(MUSCLE + 3 * weapon power) / 20`, and the special power is `SPECIAL / 7`. For
  the usual opponent of Junior and Fighter, the attack power is about 0.62 of the
  special power. With a plain "which is higher", almost all are special dragons.

## Part 1: the preference

```
P = attack power * 8
Q = special power * 5 * min(ATTACKS left, 2) / 2
preference = 4 * (P - Q) / (P + Q), from -1 to +1
```

- The 8 and 5 put a dragon with a power ratio of 0.62 at 0.
- The two powers are `gFighterStats[p].unk24` and `unk8`, and ATTACKS is `unk4`.
  All three are in `JOB/VS.X`. They are also correct for a wager opponent, which gets no MUSCLE.
- With no ATTACKS, Q is 0 and the preference is +1. So "out of specials" needs no
  rule of its own. With one ATTACK left, the dragon already leans to physical.

| Sample dragon | Attack power | Special power | ATTACKS | Preference |
|---|---|---|---|---|
| Balanced: usual Fighter rank C | 37 | 58 | 6 | +0.04 |
| Physical: WDC rank C | 54 | 52 | 9 | +0.99 |
| Special: WDC rank D | 44 | 102 | 5 | -0.73 |
| The balanced dragon, last special | 37 | 58 | 1 | +1.00 |
| The balanced dragon, no ATTACKS | 37 | 58 | 0 | +1.00 |

### The weights

Each weight of the row of `gAiCommandWeights` is multiplied. Then the row is scaled
back to 1024. `p` is the size of the preference, 0 to 1.

| Command | Physical dragon | Special dragon |
|---|---|---|
| Move nearer | 1 + 1.5p | 1 - 0.7p |
| Move away | 1 - 0.7p | 1 + p, at the middle range only |
| Physical attack | 1 + p | 1 - 0.5p |
| Special attack | 1 - 0.5p | 1 + p |
| Reflect | 1 | 1 + 0.25p |
| Wait | 1 | 1 |

A weight of 0 stays 0. So a dragon still never makes a physical attack at the far
range when the two fighters have ATTACKS.

### The worked odds

The average of the five personalities in percent, when the other fighter has
ATTACKS. The balanced dragon stays within 2 points of the retail game.

| Range | Dragon | Nearer | Away | Physical | Special | Reflect | Wait |
|---|---|---|---|---|---|---|---|
| Near | Retail | 3 | 35 | 43 | 12 | 6 | 0 |
| Near | Physical | 7 | 9 | **73** | 5 | 5 | 0 |
| Near | Special | 2 | 38 | 30 | **23** | 7 | 1 |
| Middle | Retail | 19 | 10 | 15 | 28 | 27 | 2 |
| Middle | Physical | **35** | 3 | 25 | 12 | 23 | 2 |
| Middle | Special | 9 | 15 | 9 | **39** | 27 | 2 |
| Far | Retail | 24 | 0 | 0 | 28 | 36 | 12 |
| Far | Physical | **45** | 0 | 0 | 13 | 32 | 10 |
| Far | Special | 11 | 0 | 0 | **41** | 37 | 11 |

With no ATTACKS left:

| Range | Dragon | Nearer | Away | Physical | Reflect | Wait |
|---|---|---|---|---|---|---|
| Near | Retail | 6 | 28 | 56 | 10 | 0 |
| Near | New | 8 | 7 | **78** | 6 | 0 |
| Middle | Retail | 34 | 5 | 27 | 30 | 4 |
| Middle | New | **49** | 1 | 31 | 17 | 3 |
| Far | Retail | 39 | 8 | 0 | 39 | 13 |
| Far | New | **63** | 2 | 0 | 26 | 9 |

### Where it applies

- **The normal mood only.** This is about 60% to 80% of the turns in the model. In
  the other moods the CPU answers the player's command, and that table must stay good.
- **Not in the first battle** of a new game. It is a scripted loss.
- **The random personality stays.** It makes two dragons with the same stats differ.
- **The virtual battle and the wager need nothing more.** Their opponents copy the
  player's powers, so they fight like the player's own dragon.

## Part 2: a wider spread

Part 1 alone changes little in Junior and Fighter: 80% of the opponents have a
preference between -0.14 and +0.24. The owner's proposal is a wider random part.
Two separate random parts also make some opponents stronger in both stats and some weaker in both.
So this design moves points and keeps the sum:

```
shift = a random part from -30% to +30% of the lower of MUSCLE and SPECIAL
MUSCLE = MUSCLE + shift
SPECIAL = SPECIAL - shift
```

The median preference with a fixed shift (3,000 opponents for each division):

| Division | -30% | -15% | 0 | +15% | +30% |
|---|---|---|---|---|---|
| Baby | -1.00 | -0.71 | -0.44 | -0.15 | +0.23 |
| Junior | -0.80 | -0.40 | +0.03 | +0.48 | +0.99 |
| Fighter | -0.78 | -0.36 | +0.05 | +0.50 | +1.00 |

- Baby leans to special, because its rows have more SPECIAL. This can stay.
- The WDC rows do not need the shift. They have their own specialists.
- We also tried the pattern of the two WDC specialists, which changes ATTACKS by 2.
  It is too strong for the lower divisions: the two kinds were 7 to 22 points of win
  rate apart in the retail rules.

## What it does to the difficulty

Win rate of the CPU in the model, with a shift of 30%. The other fighter is an
opponent of the same row that picks with the retail normal mood. "Half" uses half of
each change of the weights.

| Opponent | Retail choices | Half | Full |
|---|---|---|---|
| Baby C, physical | 48% | 45% | 45% |
| Baby C, special | 45% | 39% | 35% |
| Junior C, physical | 46% | 45% | 45% |
| Junior C, special | 48% | 46% | 45% |
| Fighter C, physical | 51% | 52% | 51% |
| Fighter C, special | 58% | 57% | 55% |
| Fighter C, balanced | 55% | 53% | 55% |
| WDC C (physical, no shift) | 59% | 57% | 56% |
| WDC D (special, no shift) | 58% | 56% | 56% |
| Fighter C, with no ATTACKS from the start | 23% | 17% | 14% |

The error is about 1 to 1.5 points.

- **The rule gives character, not strength.** Most opponents lose 0 to 4 points.
- **The largest loss is a dragon with no ATTACKS.** It fights more, so fewer battles
  go to the limit of turns, and the other fighter still has its specials. This test
  is an extreme case.
- **Baby special dragons lose 10 points.** Their ATTACKS end early, and then they
  come near with a low attack power.
- **A player who sees the preference has an advantage** that the model does not
  have. That is the purpose of the idea. So the rule probably makes the game easier
  (**inferred**).

To give the strength back, raise the level of the opponent by 1. It is one number
that exists already. The effect is not measured.

### The model

A scratch script plays the rules of [`battle.md`](battle.md) and
[`battle-systems.md`](battle-systems.md): order, range, evasion, critical hits, the
bonus, reflect, the type rule, the moods and the random change of mood. It uses the
retail tables, with 5,000 or 8,000 battles for each cell. Its limits:

- The player is a CPU in the normal mood. A person plays in another way.
- It stops at 15 turns, and the fighter with more HP wins. The real clock counts
  frames, and the frames of a turn are not measured.
- It was not compared with a battle in the game.

So use the numbers to compare two rules, not to predict a real win rate.

## How it would go into the game

- **Its own switch.** All rules in `include/rules.h` are on with "Recommended", the
  default ([`regions.md`](regions.md), "One set of rules"). This rule changes the
  balance, so it needs a switch that is off by default.
- **The seam.** One step in `Ai_PickCommands` (`0x800BAF20`) on a copy of the row,
  behind `RULE_DO`. Part 2 is one step in `Tournament_Run` (`0x800ADF18`), before
  `Dragon_CalcDamageEvasion`.
- **Whole numbers only**, and one `rand` call for each pick, as in retail. With the
  switch off, each pick and each random number must stay the same.
- An entry in [`DIVERGENCE.md`](DIVERGENCE.md) for each part, and a test of the picks
  with the switch off and on.

## Decisions for the owner

| Question | Proposal |
|---|---|
| Full or half strength? | Full. Half is hard to see in play, and saves 4 points at most |
| Does the preference change the answers in the other moods? | No |
| Is Part 2 in the same switch? | Yes. Part 1 has little to show without it |
| Is the loss of strength corrected? | Not at first. Play it, then raise the level if necessary |
| Does the player get a sign of the preference? | No. The moves show it |

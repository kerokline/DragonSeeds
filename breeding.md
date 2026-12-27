---
title: Breeding
nav_order: 6
---

# Breeding

*Summary of [`docs/breeding.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/breeding.md),
measured 2026-12-20 on the North American disc. The name lists were
measured 2026-12-21 on both discs, and the tables 2026-12-25 on both discs. That file has the addresses and the
evidence.*

This page shows the arithmetic that makes a new dragon. It comes from the
game's code, not from play. It gives the rules and not the game's tables:
the table contents are game data.

The two functions that this page depends on most are matched on both
discs: the one that writes a new dragon, and the one that makes a dragon
grow. The Japanese disc has the same rules for the Nursery and for
growth. The phrase tables, the species tables and the growth tables are
the same, byte for byte. It also has the same eight name lists, with
other names (see "The name"). The Japanese game has a third part in each
phrase, and it refuses some phrases. This does not change the values
([How the two versions differ](versions.html)).

## The inputs

A new dragon comes from five inputs.

| Input | Where you give it | Range |
|---|---|---|
| Species | The breeding room | One of up to 8 |
| First word of the phrase | The breeding room | 0 to 15 |
| Second word of the phrase | The breeding room | 0 to 15 |
| Name | The breeding room | Up to 10 characters |
| Two values to improve | The Nursery | Two of the six values on the panel |

## Step 1: the phrase becomes a number

The two words make one phrase number:

```
phrase = first word * 16 + second word
```

There are 16 first words and 16 second words. So there are 256 phrases,
numbered 0 to 255.

## Step 2: the game changes the phrase

Before the game uses the phrase number, it rolls two random numbers.

1. Three times of four, the game changes the phrase number.
2. When it does, it adds a number from -2 to +2. Each of the five results
   has the same chance. The result 0 is one of them.
3. A number below 0 or above 255 goes around to the other end.

This gives these chances:

| Change to the phrase number | Chance |
|---|---|
| 0 (the phrase that you chose) | 40% |
| -1 | 15% |
| +1 | 15% |
| -2 | 15% |
| +2 | 15% |

A change of 1 or 2 usually moves the second word to a word near it in the
list. At the end of the list, it also moves the first word.

This is why the same species, phrase and name can make different dragons.

## Step 3: the tables give the base values

The game has two tables for the base values.

- The **phrase table** has 256 rows. Each row has 9 numbers from 0 to 255.
- The **species table** has 8 rows. Each row has 9 numbers that can be
  negative.

The Saurian row is all zeros, so a Saurian has the values of the phrase
row. The other species add or subtract 10 to 20 points on one to four
values. No species changes Wisdom or the count of special attacks.

The game adds the species row to the phrase row:

```
value[i] = phrase row[i] + species row[i]
```

| Column | Value | Kept as |
|---|---|---|
| 0 | Weight | A number with two decimals. The game divides this column by 10 first |
| 1 | HP | A number with two decimals |
| 2 | Muscle | A number with two decimals |
| 3 | Wisdom | A whole number |
| 4 | Speed | A number with two decimals |
| 5 | Special | A number with two decimals |
| 6 | The count of special attacks | A whole number |
| 7 | The length of the Baby stage, in days | A whole number |
| 8 | The length of the Adult stage, in days | A whole number |

The panel in the breeding room and in the Nursery shows columns 0 to 6 of
this sum.

## Step 4: the Nursery multiplies the values

In the Nursery you select two values to improve. Then the game multiplies
each of the nine values:

```
value[i] = value[i] * 1.2    for the two values that you selected
value[i] = value[i] * 1.1    for all other values
```

So each value grows by 10%, and your two selections grow by 20%.

The game has a bug here, on both discs. The code keeps the nine values in
a list that has space for eight. The ninth value is written over a saved
register of the function that called it.

## Step 5: the growth rates

Each of the five values with decimals (weight, HP, Speed, Muscle, Special)
has a **growth rate**. The rate says how fast that value grows later.

1. A second phrase table gives five rates for the phrase number. A rate of
   100 in the table is 1.00.
2. Each species replaces one or two of the rates with its own rates. For
   example, a Winged and a Wasp always have a weight rate of 0.85, and a
   Natura always has 1.40. The weight rate of the other species comes
   from the phrase, from 0.70 to 2.00.
3. The name can change the rates (see "The name").

The game uses the rates in three places:

- An item from the junk shop adds `value * 0.04 * rate` to one value.
- The Training Center multiplies the result of a training by the rate.
- As time goes by, the game applies growth to your dragon with its
  rates. See "Growth over time".

An item cannot raise a value above 999.99.

## Growth over time

The game counts time in steps of 3 hours. Most actions, such as leaving a
shop, take one step. A rest takes all the steps to 06:00 of the next day.

For each step, a dragon gains weight and HP:

```
weight gain = 0.3 * weight rate
HP gain     = 3.0 * HP rate
```

The game calculates in hundredths and drops the remainder. So a weight
rate of 1.00 gives 0.30 for each step, and a rate of 0.85 gives 0.25.

Training gives Speed, Muscle and Special. The Training Center gives a
gain `n` for each of the three:

```
Speed gain   = 1.5 * n * Speed rate
Muscle gain  = n * Muscle rate
Special gain = n * Special rate
```

The limits are 99.90 for weight and 999.90 for each of the other four
values.

The new dragon in the Nursery slot gains weight and HP only after its
first stage step. Training does not change it.

### The calendar

- A day starts at 06:00. When the hour reaches 24, the next day starts at
  06:00.
- A year has 12 months and 365 days. February has 28 days, and there is
  no leap day.
- The year counts from 0 to 9999, and then starts at 0 again.

### Age and stages

A dragon gets one day older for each 6 steps, up to an age of 999 days.
One action adds one day at most.

Each stage has a length in days. The lengths of the Baby stage and the
Adult stage are columns 7 and 8 of the starting values. The game selects
the later lengths as the dragon grows. The length of a stage is also the
number that the game adds to Wisdom when the stage ends (see "The form").
When the age reaches the end of a stage, the next day gives the next
stage step (see "The form").

Some dragons get weaker with age. Muscle, HP and Special then each lose
10% on each new day. This depends on the form (see "The form"):

| Form | When it gets weaker |
|---|---|
| A usual form | At stage 4, its last stage |
| The first special form | At stage 5, its last stage |
| The second special form | Never. It also does not grow or get older. This comes from the code and is not checked in play |

### Attack power and evasion

The game calculates two more values each time that a dragon grows. They
use the equipped weapon and reflector.

- **Attack power** is `(Muscle + 3 * power of the weapon) / 20`. When the
  weapon has the same type as the dragon, the game adds 10%.
- **Evasion** goes up with Speed. It goes down with the total weight of
  the dragon, the weapon and the reflector. So heavy gear makes evasion
  lower. The value is from 0 to 99.

## The name

The name does two things.

### The name selects the type

Each character of the name has a code. The game adds the codes of the
first 6 characters, and divides the sum by 6. The remainder is a number
from 0 to 5.

To do this by hand, give each character a number and add them:

| Characters | Number |
|---|---|
| E K Q W, c i o u, 2 8 | 0 |
| F L R X, d j p v, 3 9 | 1 |
| A G M S Y, e k q w, 4 | 2 |
| B H N T Z, f l r x, 5 | 3 |
| C I O U, a g m s y, 0 6 | 4 |
| D J P V, b h n t z, 1 7 | 5 |

Add the numbers of the first 6 characters. Divide by 6 and keep the
remainder. An empty position adds 0. Punctuation is not in this table.

Then the species selects the type from the remainder:

| Species | Remainder 0, 1 | Remainder 2 | Remainder 3 | Remainder 4, 5 |
|---|---|---|---|---|
| Saurian, Winged | Fire | Aqua | Aqua | Storm |
| Beetle, Evil | Fire | Fire | Storm | Storm |
| Wasp | Aqua | Aqua | Storm | Storm |
| Spirit | Fire | Fire | Aqua | Aqua |
| Crustacean | Aqua | Aqua | Aqua | Aqua |
| Natura | Storm | Storm | Storm | Storm |

Example: a Saurian with the name `Fire`. The numbers are F = 1, i = 0,
r = 3 and e = 2. The sum is 6, and the remainder is 0. The type is Fire.

Example: a Saurian with the name `Storm`. The numbers are 2, 5, 0, 3 and
4. The sum is 14, and the remainder is 2. The type is Aqua, not Storm.

The name of a Crustacean or a Natura does not change the type.

Characters 7 to 10 of the name do not change the type.

### Some names change the growth rates

The game has eight lists of special words. When the name is the same as a
word in a list, the host says a special line. The list also changes the
five growth rates:

| List | Names | Change to the growth rates |
|---|---|---|
| 1 | Fuck, Shit, Cock, Pussy, Asshole, Cunt, Sex, Bitch, Heroin, Crack | All five rates become 0.10. This is a large penalty: a usual rate is near 1.00 |
| 2 | Matthew, Mark, Luke, John, Paul, Mohammed, Greg, Steve, Ed, Michael | Adds 0.20 to all five rates |
| 3 | Namco, Konami, Nintendo, Capcom, Sega, EA, THQ, Sony, Interplay, Activision | Adds 0.20 to the weight rate |
| 4 | Superman, Batman, Flash, Hawkman, Jordan, Manhunter, Spiderman, Hulk, Daredevil, Wolverine, Ascension, Spawn, Deadpool, Darkness, Nightwing, Preacher, Stormwatch, Crimson, Youngblood, Shaft | Adds 0.20 to the Muscle rate |
| 5 | Goro, Kintaro, Snake, Kung Lao, Cage, Motaro, Scorpion, Raiden, Reptile, Ryu | Adds 0.20 to the Special rate |
| 6 | Vader, Hummel, Gacy, Manson, Cobra, Sorcerer, Tesla, Hobgoblin, Red Skull, Sabretooth, Witchblade, Fathom, Vampirella, Kitana, Anna, Lady Jay, Scarlett, Lara, Sonya, Leia | Subtracts 0.20 from the weight rate and from the Muscle rate |
| 7 | Washington, Earp, Rommel, Clinton, Reagan, Bush, MacArthur, Churchill, Jefferson, Roosevelt | Adds 0.20 to the HP rate |
| 8 | Gon, Ling, Nina, Kuma, Panda, Chun Li, Cammy, Diddy, Daisy, Valentine | Subtracts 0.20 from the HP rate |

The game compares the character codes of the full name. So the capital
letters and the spaces must be the same as in the table. These are the
lists of the North American disc. They have 100 names.

The game stops at the first list that has the name.

### The lists of the Japanese disc

The Japanese disc has the same eight lists with the same changes to the
growth rates. It has 226 entries. Many words are there two times, one
time in hiragana and one time in katakana, so 202 entries are
different names. The game compares the first 6 characters of a name on
this disc.

This table gives the subject of each list. The subject is inferred from
the decoded names. The names are not listed here yet.

| List | Change to the growth rates | Entries | Subject on the Japanese disc |
|---|---|---|---|
| 1 | All five rates become 0.10 | 41 | Rude words and body words. Most come in both kana sets |
| 2 | Adds 0.20 to all five rates | 59 | Japanese given names, names of the game's own dragons, and Sony and its console |
| 3 | Adds 0.20 to the weight rate | 14 | Game companies and two game magazines |
| 4 | Adds 0.20 to the Muscle rate | 22 | Film monsters, giant heroes and robots of Japanese film and TV, and three game shops |
| 5 | Adds 0.20 to the Special rate | 29 | Heroes and mascots of console games, and Jaleco and one of its heroes |
| 6 | Subtracts 0.20 from the weight rate and from the Muscle rate | 30 | Monsters of a rival monster-raising game, Sega, fighters of one fighting game, the cast of one anime, and women of games |
| 7 | Adds 0.20 to the HP rate | 15 | Warlords of old Japan, forms of address, and company ranks |
| 8 | Subtracts 0.20 from the HP rate | 16 | Monsters of one monster-collecting game only |

What the two discs show together:

- Each North American list keeps the idea of its Japanese list, with
  names that a North American player knows. Four company names are in
  list 3 on both discs.
- On the Japanese disc, Sony is in list 2 and Sega is in list 6. On the
  North American disc, the two are in list 3.
- The given names of list 2 are probably names of the staff, on both
  discs. This is a guess: the credits can confirm it.
- Two Japanese names are in list 2 and also in list 6. The game stops at
  the first list, so their entries in list 6 are never used.

## The form

Each species has 11 forms. The game does not keep the form. It keeps a
**stage**, from 0 to 5, and a **path**. The form comes from the two.

| Stage | Forms |
|---|---|
| 0 | One form |
| 1 | Two forms: branch A or branch B |
| 2 | Two forms: the next form of the same branch |
| 3 | Four forms: each branch divides again |
| 4 and 5 | The form of stage 3, or one of two special forms |

A dragon goes to the next stage as time goes by. Three of these steps
select the path:

1. **The first step selects branch A or branch B.** A Muscle boost in the
   Nursery gives branch A. A Special boost gives branch B. With neither
   boost, the game selects the branch at random, with equal chances.
2. **The third step divides the branch.** The game divides a count in the
   dragon's record by its age. The result selects one of two forms. The
   count is probably the count of fights, but this is not confirmed.
3. **The fourth step can select a special form.** The chances are random.
   The first special form has a chance of about 11% in each round. The
   chance of the second special form is the Wisdom divided by 4, up to
   25%. The game makes up to 10 rounds, and each round can also stop
   with no special form.

Six phrases always give the second special form at the fourth step:
phrase numbers 32, 35, 36, 37, 42 and 43. The game marks the dragon for
this when it is made.

Each species has three names. The two special forms have their own
names, and all the other forms have the first name.

The game shows a label for each stage:

| Stage | Label |
|---|---|
| 0 and 1 | `BABY`. The first step, from stage 0 to stage 1, comes on the first new day |
| 2 | `ADLT` |
| 3 | `SNR` |
| 4 | `OLD` for a usual form, `MTNT` for the first special form, `SUPR` for the second |
| 5 | `OLD`. Only the first special form gets to this stage |

Each step after the first also adds to Wisdom, up to 99. The number is the
length in days of the stage that ends:

| Step | Added to Wisdom |
|---|---|
| Stage 0 to 1 | Nothing |
| Baby to Adult | Column 7 of the starting values, after the Nursery |
| Adult to Senior | Column 8 of the starting values, after the Nursery |
| Senior to Old, Mutant or Super | 8 to 12. More wins for each fight give a higher number (the count of fights is probable, not confirmed) |
| Mutant to Old | 4 to 6, at random |

An Old dragon leaves at the end of its last stage. This is stage 4 for a
usual form, and stage 5 for a dragon that was a Mutant. The game removes it
from your dragons and shows a scene of the forest keeper. A Super dragon
makes no more steps, so it does not leave. This comes from the code and is
not checked in play.

## Compared with community research

Players measured breeding from play before this project started
([Community research](community.html)). This section compares their
results with the code. The sources are the GameFAQs breeding thread and
the spreadsheet "Dragonseeds Phrase Stats" by Kieroni.

The player research is very accurate.

| Player finding | What the code shows |
|---|---|
| A list of the base values of all 256 phrases | 251 of the 256 rows are the same as the game's table. Two rows differ by 1 in one value. Three rows near each other are not in the correct position |
| A phrase gives one of five rows, "five down" from its position in the list | Correct. In the game's table, the five rows are 2 before the phrase to 2 after it. The player list starts 2 rows early, so the two descriptions are the same |
| The game selects one of the five rows at random | Correct. The chances are not equal: the middle row has 40%, and each of the other four has 15% |
| The species differences for weight, HP, Muscle, Speed and Special | Correct for all 8 species |
| The species does not change Wisdom or the count of special attacks | Correct |
| The types that each species can have | Correct for all 8 species |
| The name selects the type, and the phrase does not | Correct. The rule is in "The name" above. It gives the result of each name test in the player notes |
| A guess: the type comes from the sum of the letters of the name | Almost correct. The game adds its own character codes, not ASCII codes. It uses the first 6 characters only, and the remainder of a division by 6 |
| The phrase and the species change how fast a dragon grows | Correct. See "Step 5" |
| Weight has a second decimal that the game does not show | Correct. The game keeps two decimals and shows one. The table has one decimal. The second decimal comes from the multiplication in the Nursery |
| To select weight in the Nursery raises the weight, not its growth | Correct. It multiplies the weight by 1.2 in place of 1.1 |
| Each species has a fixed weight growth (0.30, 0.25 or 0.90) | Partly. A step of 3 hours adds 0.3 times the weight rate. A rate of 1.00 gives 0.30, and the rate of Winged and Wasp (0.85) gives 0.25. Natura (1.40) gives 0.42, not 0.90. For the other five species the rate comes from the phrase, so it is not fixed |
| The form of a dragon is random | Partly. See "The form". The first branch is random only when you select neither Muscle nor Special in the Nursery. The special forms are random, and Wisdom changes the chances |
| Some names change what a dragon becomes when it grows | Partly. A name from a word list changes the growth rates. No other effect of the name is found yet |

These player notes are not checked against the code yet: the effect of
sleep on weight, the trade trick for a new dragon, the calendar notes, the
item count that goes back to 0 at 256, and the list of 16 champions.

## What is not known

- Which count divides the branch at the third step of the form.
- How the Training Center makes the three training gains.
- A table for the type of a name on the Japanese disc. Its text codes are
  different, so the table in "The name selects the type" is for the North
  American disc only.
- The Japanese name lists are decoded, but they are not on this page yet.

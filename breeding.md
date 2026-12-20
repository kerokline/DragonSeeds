---
title: Breeding
nav_order: 6
---

# Breeding

*Summary of [`docs/breeding.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/breeding.md),
measured 2026-12-20 on the North American disc. That file has the
addresses and the evidence.*

This page shows the arithmetic that makes a new dragon. It comes from the
game's code, not from play. It gives the rules and not the game's tables:
the table contents are game data.

The Japanese disc is not checked yet.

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

The game adds the species row to the phrase row:

```
value[i] = phrase row[i] + species row[i]
```

| Column | Value | Kept as |
|---|---|---|
| 0 | Weight (inferred) | A number with two decimals. The game divides this column by 10 first |
| 1 | HP | A number with two decimals |
| 2 | Muscle | A number with two decimals |
| 3 | Wisdom | A whole number |
| 4 | Speed | A number with two decimals |
| 5 | Special | A number with two decimals |
| 6 | The count of special attacks | A whole number |
| 7, 8 | Not known | Whole numbers |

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

## Step 5: the growth rates

Each of the five values with decimals (weight, HP, Speed, Muscle, Special)
has a **growth rate**. The rate says how fast that value grows later.

1. A second phrase table gives five rates for the phrase number. A rate of
   100 in the table is 1.00.
2. A species can replace a rate with its own rate.
3. The name can change the rates (see "The name").

The game uses the rates in three places:

- An item from the junk shop adds `value * 0.04 * rate` to one value.
- The Training Center multiplies the result of a training by the rate.
- When you leave a shop or the Clone Lab, the game applies growth to
  each dragon with its rates.

An item cannot raise a value above 999.99.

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

Then the species selects one of two rules:

- For some species, the type is the remainder divided by 2, without the
  fraction. This gives one of three types.
- For other species, the type is the remainder divided by 3, without the
  fraction. This gives one of two types.

Which species use which rule is not read from the code yet.

Characters 7 to 10 of the name do not change the type.

### Some names change the growth rates

The game has eight lists of special words. When the name is the same as a
word in a list, the host says a special line. The list also changes the
five growth rates:

- A name from the first list **replaces** all five growth rates with the
  rates of that list.
- A name from one of the other seven lists **adds** a fixed number to each
  growth rate. The number can be negative.

This wiki does not print the lists, because they are game data.

## Compared with community research

Players measured breeding from play before this project started
([Community research](community.html)). The rules on this page come from
the code. A comparison of the two, point by point, is not written yet.

## What is not known

- The meaning of columns 7 and 8.
- Which species use which rule for the type.
- The growth that the game applies when you leave a place.
- The function that writes the new dragon is not matched yet. This page
  is from its disassembly.
- The Japanese disc. Its names are 6 characters, and its text codes are
  different, so the name arithmetic can be different.

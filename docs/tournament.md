# The tournament: Tournament_Run

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`Tournament_Run` (`JOB/SM.X`, US `0x800ADF18`-`0x800B4E2C`), read with
splat output in `asm/us/job/sm/sm_text_10800.s`, and from the matched C of
its callees. Lines marked **inferred** or **guess** are not measured. All
addresses are US. An overlay address is valid in `JOB/SM.X` only. Names
are in [`names.md`](names.md). The decoded dialogue was read to learn what
a state does (`tools/glyphtext.py`, [`text.md`](text.md)). This doc does
not quote it.

## The scene

`Tournament_Run` is scene 13 of `gSmSceneFuncs`. The map starts it from
place 5. It is one function with a `switch` of 40 cases on the scene step.

| Word | US address | Use |
|---|---|---|
| Map cursor | `gSceneState` (`0x8010D1F8`) | The default case writes 5 (the tournament place) |
| Scene step | `D_8010D1FC` (`gSceneState[1]`) | The state of the `switch`. `Town_Load` copies `gBattleCtx[1]` to it |
| Sub-step | `D_8010D200` (`gSceneState[2]`) | The state of the inner `switch` in steps 17, 19, 21, 27, 29, 33 and 35 |
| Sub-step of steps 3 and 5 | `gForestWildCursor`, `D_8010D1E4` | Used only by the greeting steps |
| Work words | `D_8010D230[0..16]` | The setup clears words 0 to 14. See "Work words" |

When the scene starts (`D_8008A77A` not 0), the function loads
`DT\S105.DAT` to `0x80160000`, clears `D_8010D230[0..14]`, and sets up
sprites. Then it clears `D_8008A77A`.

A step value of 40 or more goes to the default case (`0x800B4D50`). It
writes 5 to the map cursor and `0x10001` to the scene word `0x8008A778`.
So step 100 (`0x64`) means "go back to the map".

## The state machine

The jump table is `0x8009DCD8` (40 words). "Next" is the value that the
step writes to the scene step.

| Step | Code | What it does | Next |
|---|---|---|---|
| 0 | `0x800AE298` | Fade in. Sets the slide position `[0]` to `0x110` | 1 |
| 1 | `0x800AE2D4` | Slides the host in, 2 pixels each frame. Pad mask `0x40` skips the slide. Waits 10 frames | 2 on the first visit, 4 if not. The first visit is save flag `+0xC4E` bit 0 clear |
| 2 | `0x800AE5D0` | Sets save `+0xC4E` bit 0 | 3 |
| 3 | `0x800AE610` | First greeting (`0x800EA8F4`) with a yes/no choice. Yes shows the rules (`0x800EAAE4`) | 6 |
| 4 | `0x800AE810` | Clears the two sub-steps | 5 |
| 5 | `0x800AE834` | A greeting of three, at random (pointer table `0x800EB3F8`). Then the champion check (see "The champion") | 6, 20, or 100 |
| 6 | `0x800AEB98` | Fade in, button setup | 7 |
| 7 | `0x800AEBF8` | Registration text (`0x800EB404`). The three buttons open in 10 frames | 8 |
| 8 | `0x800AED9C` | Button setup | 9 |
| 9 | `0x800AEDDC` | The menu: three buttons, cursor `[1]` | 10, 12, 14, 16, 20, 24 or 30 |
| 10 | `0x800AF230` | Goodbye line (`0x800EB49C`), fade out | 100 |
| 12, 13 | `0x800AF338` | The rules again (`0x800EB534`) | 6 |
| 14, 15 | `0x800AF3DC` | A refusal line, from the pointer table `0x800EC084` and index `[6]` | 6 |
| 16 | `0x800AF494` | Division and rank from the record (see "Division and rank") | 17 |
| 17 | `0x800AF524` | Rank select, then a yes/no question. Inner table `0x8009DD90` (6) | 6 or 18 |
| 18 | `0x800B0010` | The match result, the payout, and the next opponent | 19 |
| 19 | `0x800B0844` | A comment line, then the next battle or the end. Inner `if` chain | 18 (through the battle) or 100 |
| 20 | `0x800B0DF4` | WDC: division and rank from the record, then the opponent | 21 |
| 21 | `0x800B13F4` | WDC: a line and a yes/no question, then the battle. Inner table `0x8009DDA8` (7) | 6 or 22 (through the battle) |
| 22 | `0x800B1AD8` | WDC: the match result and the payout | 23 |
| 23 | `0x800B2048` | WDC: a comment line | 37 or 100 |
| 24 | `0x800B2354` | First WDC event: sets up the rank-B match (see "The WDC events") | 25 |
| 25, 26 | `0x800B2850` | Event text and setup | 27 |
| 27 | `0x800B29F0` | Event dialogue, then the battle. Inner table `0x8009DDC8` (10) | 6 or 28 (through the battle) |
| 28 | `0x800B3268` | Event match result | 29 |
| 29 | `0x800B3468` | Event comment. Inner table `0x8009DDF0` (11) | 100 |
| 30 | `0x800B3820` | Second WDC event: sets up the rank-A match | 31 |
| 31, 32 | `0x800B3CFC` | Step on | 33 |
| 33 | `0x800B3D2C` | Event dialogue, then the battle. Inner table `0x8009DE20` (12) | 6 or 34 (through the battle) |
| 34 | `0x800B468C` | Event match result | 35 |
| 35 | `0x800B4A38` | Event comment. Inner table `0x8009DE50` (5) | 36 or 100 |
| 36 | `0x800B4C28` | Sets `[3]` to 0 | 38 |
| 37 | `0x800B4C38` | Sets `[3]` to 1 | 38 |
| 38 | `0x800B4C54` | Calls `Ending_Load`, which loads `DT\END.DAT`. Calls `Snd_PlayXa(0x30001)` | 39 |
| 39 | `0x800B4C74` | Calls `Ending_Run([3])` each frame. When it returns not 0, sets `gNowLoading` (`0x800884C0`) | 100 |

Step 11 is the second half of step 10. Each pair "N, N+1" in the table
above is a setup step and the step that runs.

**inferred**: steps 38 and 39 play the ending. `Ending_Load` loads
`DT\END.DAT`, and only `Tournament_Run` calls the two functions. Step 36
(after the second WDC event) passes 0. Step 37 (after a normal WDC rank-A
win) passes 1. `Ending_Run` (matched) starts at its case 4 when the
argument is not 0, so this ending is shorter.

### The menu (step 9)

The cursor moves up and down through three buttons and wraps. Pad mask
`0x40` selects. Pad mask `0x10` acts as button 1. The dialogue steps
advance on mask `0x80`. Which buttons the masks are is not checked.

| Button | Effect |
|---|---|
| 0 | Enter. The entry checks below decide the next step |
| 1, or mask `0x10` | `Dragon_ApplyGrowth(0, 0, 0, 1)`: 3 hours pass. Step 10 |
| 2 | Step 12: the rules |

The entry checks, in order. The record is slot 0 (`0x80084670`). Index
`[6]` (`D_8010D248`) selects the refusal line.

| Test | Result |
|---|---|
| Hour (`+0x234`) is 18 or more | Line 0, step 14 |
| Record `0x00` is 0 | Line 1, step 14 |
| Record `0x00` is 2 | Line 2, step 14 |
| Record `0x03` is 0 | Line 3, step 14 |
| Record `0x6F` is 100 or more, or record `0x75` is 78 or more | Line 4, step 14 |
| Division and rank (see "Division and rank") | Step 16, 20, 24 or 30 |

**inferred** from the order of the five refusal lines: record `0x00` is 0
for no dragon, 1 for a bred dragon and 2 for a wild dragon. `0x03` is 0
while the dragon is in a cocoon. This agrees with
[`breeding.md`](breeding.md): `Dragon_ApplyGrowth` makes a stage step when
`0x03` is 0. Record `0x6F` is the weapon (100 = none) and `0x75` the
reflector (78 = none). This confirms the guess in `breeding.md` that these
two bytes select the two items of the gear tables `0x800DEC90` (101 rows)
and `0x800DF14C` (79 rows).

**Measured** 2026-12-26 on both discs, in PCSX-Redux and in the native
program, with invented saves (`native/tests/refused-*.txt`,
[`native-plan.md`](native-plan.md), "A full card, a removed card and the
refusals of the tournament"): record `0x00` = 2 gives the refusal of a wild
dragon, `0x03` = 0 the refusal of a cocoon, and `0x6F` = 100 with `0x75` = 78
the refusal of a dragon with no gear. A player with no active dragon gets line
1. After each refusal, the player can go back to the map.

The hours of the calendar are 6, 9, 12, 15, 18 and 21. So a player can
enter until the 15:00 step.

## Division and rank

Two record bytes hold the progress of a dragon.

| Offset | Meaning | New dragon (`Nursery_MakeDragon`) |
|---|---|---|
| `0x2A` | Division: 0 WDC, 1 Fighter, 2 Junior, 3 Baby | 3 |
| `0x2B` | The best rank that the dragon won in its division, 0 to 4. 5 means none | 5 |

A rank is 0 to 4. **inferred**: rank 0 is A and rank 4 is E. The facts:
a new dragon starts below rank 4, and the A-rank tests below use rank 0.
The division names are **inferred** from the dialogue lines that the code
selects by division (pointer table `0x800ECB60`), and from the order: a
new dragon is in division 3, and a Fighter rank-A win leads to the WDC
(step 20).

Step 16 converts the bytes to the division `[7]` and the rank `[6]` of the
entry:

- When `0x2B` is 0, the division is `0x2A - 1` and the rank is 4. The
  dragon won rank A, so it moves up one division and starts at E.
- When not, the division is `0x2A` and the rank is `0x2B - 1`: one rank
  above the best win.

The step-9 checks select the path:

| `0x2A` | `0x2B` | Path |
|---|---|---|
| 1 | 0 | Step 20: the WDC, rank E |
| 2 or 3, or 1 with `0x2B` not 0 | any | Step 16: a normal tournament |
| 0 | 0 | Step 20: the title defense (see "The champion") |
| 0 | 1 | Step 30 if save `+0xC4E` bit 3 is clear, step 20 if set |
| 0 | 2 | Step 24 if save `+0xC4E` bit 5 is clear, step 20 if set |
| 0 | 3 to 5 | Step 20 |

### The rank select (step 17)

The cursor starts at the rank from step 16. Left and right move it through
all five ranks and wrap. No test limits it. So a player can enter any rank
of the division, also A. Mask `0x40` confirms, and mask `0x10` goes back to step 6.

Then the host asks a yes/no question. At rank 0 the line is the division
(pointer table `0x800ECB60`, index `[7]`). At other ranks the line is
`4 + Rng_Range(3)`, at random. Yes fades out. No goes back to the rank
select.

When the fade ends, the step fills the battle block (see "The battle
block"): division, rank, the prize from `0x800F0C24`, and zeros. Then it
goes to step 18 with the round count 0.

## A normal tournament (steps 18 and 19)

A tournament is three matches. The round count is `gBattleCtx[5]`. Step 19
adds 1 to it before each battle. So it is the number of the match that
just ended when step 18 runs.

### After a match (step 18)

When the round count is 0, step 18 only sets up the first opponent. When
it is not 0, the step reads the result of the battle:

1. `Dragon_ApplyGrowth(1, 0, 0, 0, g1, g2, g3)` with the three gains of the
   battle block (`+0x28`-`+0x30`). So a battle trains SPEED, MUSCLE and
   SPECIAL, and no time passes.
2. Record `0x2C` gets 1. It stops at 9999.
3. On a win (`+0x18` is 0): record `0x2E` gets 1. When `+0x24` is 1,
   record `0x32` gets 1. Both stop at 9999.
4. On no win: record `0x30` gets 1. When `+0x20` is 1, record `0x00`
   becomes 0: the dragon is dead. Then the tournament ends.

`0x2E` counts wins, `0x30` losses and `0x32` kills (**measured**
2026-12-21, US: the labels of the ending poster,
[`two-player.md`](two-player.md)). **inferred**: `0x2C` counts fights. This
agrees with the win percentage of [`breeding.md`](breeding.md). A
one-player draw stores 1 to `+0x18` (VS `Battle_EndOnePlayer`
`0x800BD314`), so step 4 counts it as a loss.

After three wins (round count 3), the dragon is champion of the rank:

- The money (`+0x224`) gets the full prize. It stops at 99,999,999.
- When the entry is better than the record (a lower division, or the same
  division and a lower rank), `0x2A` and `0x2B` take the division and rank
  of the entry. A worse entry changes nothing.
- The trophy flag of the rank gets bit 0: save `+0xFD4 + (division - 1) * 5
  + rank`. Only divisions 1 to 3 have flags, so there are 15. This is the
  table that `Records_Run` draws.
- At rank 0, record `0x5E` gets bits `0x70`.
- At Fighter rank A, when save `+0xC4E` bit 6 is clear and the trophy flag
  of Fighter A is already set, the step sets bit 6 and save `+0x238` bit 1.
  So this happens on the second Fighter-A win. Its use is not known.

A match that is not won ends the tournament. The money gets
`prize / d`, where `d` is the byte of `0x800F0C90` for the round count:
5 after the first match, 4 after the second, 2 after the final. Integer
division drops the remainder. A dead dragon is also paid.

### The next opponent

When the round count is less than 3, step 18 makes the opponent. The
opponent is slot 0 of the second save block (`gSave[1]`, record at
`0x80085670`). The row is `(division - 1) * 15 + rank * 3 + round`.

1. `0x800F0C94` has two candidates in each row: four halfwords each
   (species, type, stage, path).
2. A candidate is not used when its species and its form are the same as
   the player's dragon. The form is from the copy of the form table at
   `0x800E4694` (12 rows of 6). When one candidate is the same, the other
   is used. When neither or both are the same, `Rng_Range(2)` selects one.
   A debug print `MODEL:%d` names the skipped one.
3. The record gets the species (`0x01`), the type (`0x02`), the stage
   (`0x28`) and the path (`0x29`) of the candidate.
4. `0x800F0FC4` (45 rows of 16 bytes) gives the base values: weight, HP,
   SPEED, MUSCLE and SPECIAL (whole parts; the fractions become 0),
   ATTACKS (`0x60`), and a gear tier (halfword at row offset `0x0E`).
5. `0x800F12F4` (4 rows of 16 bytes, one for each division) adds random
   amounts: `Rng_Range(n + 1)` for each of weight (in hundredths), HP,
   SPEED, MUSCLE, SPECIAL and ATTACKS. The weight stops at 999.90.
   Step 30 takes the weight-hundredths term from row 5, at
   `0x800F12F4 + 0x52`. That read is after the 4 rows. The matched C of
   `Tournament_Run` shows it (round 14). The other terms of step 30 use
   the division row.
6. `Tournament_PickGear(0, tier)` and `Tournament_PickGear(1, tier)` set the weapon
   (`0x6F`) and the reflector (`0x75`). Each is `(base + Rng_Range(range))
   * 2` from the tier row of `0x800F1360` (weapon, two pairs, one at
   random) or `0x800F1380` (reflector). So the gear index is always even.
7. `Dragon_CalcDamageEvasion(1, 0)` sets the derived values `0x62` and
   `0x64` of the opponent.

The step writes no name, no age and no WISDOM to the opponent record.

### Before a battle (step 19)

The step shows a comment line from the pointer table `0x800EEF60`. The
index is `round * 3 + Rng_Range(3)` after a win, and 24 to 30 after a
loss or a death. `0x800EF040` holds two signed bytes for each line (the
two last arguments of `Dlg_DrawText`). Then it fades out.

When the tournament goes on, the step starts the battle:

1. For both records (player slot 0, opponent slot 0 of block 1), it writes
   the species to `0x7C`, the form number to `0x7E`, and four bytes of the
   weapon row (`0x800DEC90`) and of the reflector row (`0x800DF14C`) to
   `0x70`-`0x74` and `0x76`-`0x7A`. `Gear_Level` makes the level at
   `0x73` and `0x79` from byte 4 of the row: 0, 1 or 2 by the limits at
   `0x800E4F20` (weapon) and `0x800E4F38` (reflector).
2. It writes the battle parameters at `0x80084340`: halfwords `[0]` and
   `[1]` are 1, `[2]`, `[4]` and `[5]` are 0, and byte `+6` is the byte of
   `0x800F1334` for the division. **guess**: byte `+6` is the arena.
3. It writes `0x1000D` to `gBattleCtx[0]` and 18 to `gBattleCtx[1]`. Then
   the town comes back to scene 13, step 18, after the battle.
4. It clears the result words of the battle block and adds 1 to the round
   count.
5. It writes `0x10009` to the game mode `gStoryState` and 1 to
   `gNowLoading`.

When the tournament ends, `Dragon_ApplyGrowth(1, 0, 0, 3)` runs (9 hours,
no gains). Then the step goes to 100.

### How the battle starts

`gStoryState` is the game mode. The exe calls `gStoryModeFuncs[mode]` each frame
(`StoryMode_Run` (`0x8001BDC8`), matched). Mode 9 is `StoryMode_LoadBattle`
(`0x8001BAFC`). It calls `Load_Vs`, which loads `JOB\VS.X` (string
`0x80010118`). Then mode 10 (`StoryMode_RunBattle` (`0x8001BB54`)) runs
`Battle_RunFrame` (`0x800B9644`) of `VS.X` until the halfword `0x80084344`
(`[2]` of the battle parameters) is not 0. Then mode 7 loads `JOB\SM.X`, and
mode 8 runs the town. `Town_Load` starts the scene in `gBattleCtx[0]` at the
step in `gBattleCtx[1]`.

## The WDC (steps 20 to 23)

The WDC has one match for each rank, not three. Step 20 sets the
division and rank like step 16, without a rank select. A player enters
the rank above the best win.

The opponent is like the normal one, with these changes:

- The candidates come from `0x800F0F64` (6 rows of 16 bytes) and the base
  values from `0x800F1294` (6 rows). The row is the rank. Row 5 is used
  only by the second event.
- The same-model check reads row `rank` of `0x800F0C94`, the table of the
  normal tournaments, and not `0x800F0F64`. **inferred**: this is a bug in
  the original code. The check compares the player with a candidate that
  the step does not use.
- The random amounts come from the row of `0x800F12F4` for the division.
- Byte `+6` of the battle parameters is 2 (both branches store 2).

Step 21 shows a line and a yes/no question. On yes it starts the battle
as step 19 does, with step 22 as the return step.

Step 22 reads the result:

- A win pays the full prize, updates `0x2A`/`0x2B` if better, and counts
  the win and kill.
- A loss pays a quarter of the prize (`prize / 4`, rounded toward 0). A
  dead dragon is also paid.
- A win at rank A (division 0, rank 0) puts the dragon in the champion
  list, when record `0x5E` bit 0 is clear (see "The champion list").

Step 23 shows a comment and runs `Dragon_ApplyGrowth(1, 0, 0, 1)` (3
hours). After a win at rank A that was not a title defense, it goes to
step 37: the short ending. In all other cases it goes to 100.

### The WDC events (steps 24 to 35)

Two ranks of the WDC have an event the first time. The dialogue is in the
pointer tables `0x800F0008` and `0x800F0AFC`.

| Event | Entered when | Opponent | Prize | Flags |
|---|---|---|---|---|
| First (steps 24-29) | The next rank is B and `+0xC4E` bit 5 is clear | Row 1 of the WDC tables | Rank B prize | Bit 4 when the intro is seen, bit 5 on a win |
| Second (steps 30-35) | The next rank is A and `+0xC4E` bit 3 is clear | Row 5 of the WDC tables | Rank A prize | Bit 2 when the intro is seen, bit 3 on a win |

A refusal in the event dialogue goes back to step 6, and the event comes
again on the next entry. The intro text is shorter when its "seen" bit is
set.

Event results:

- First event, win: full prize, `0x2A`/`0x2B` become 0 and 1 (no "better"
  test), bit 5. Loss: a quarter of the prize. Step 29 then shows one of
  two lines (`0x800EFC78` after a win, `0x800EFF70` after a loss).
- Second event, win: full prize, `0x2A`/`0x2B` become 0 and 0, bit 3, and
  the champion list entry. Then step 36: the full ending. Loss: **no
  money**. The loss path skips the payout.

## The champion

A dragon with `0x2A` and `0x2B` both 0 is the WDC champion.

In step 5, after the greeting, the game tests the champion: record `0x00`
is 1, `0x03` is 1, both `0x2A` and `0x2B` are 0, and the hour is less than
16. Then `[6]` is `Rng_Range(3)`, and the line is from `0x800EC404`. Value
0 says that a challenger waits: step 20 starts the title defense. Values 1
and 2 say that there is no challenger: 3 hours pass, and the scene ends. A
debug print `WDC:%d` shows a value.

A champion who enters from the menu also goes to step 20. Step 20 then
sets a flag (`[5]` = 1), division 0 and rank 0. The defense uses row 0 of
the WDC tables and the rank-A prize. A lost defense sets `0x2B` to 1. So
the dragon must win rank A again. A won defense adds no second list entry,
because record `0x5E` bit 0 is set.

## The champion list

Save `+0xC54` holds 16 entries of `0x38` bytes. `Records_Run` draws them.
A WDC title (step 22 or step 34) writes one entry:

1. The first entry whose byte `+0x34` is 0 is used. When all 16 are in
   use, entries 1 to 15 move down one place, and entry 15 is used.
2. `+0x00`: 20 bytes, the name (record `0x04`).
3. `+0x20`: halfword, the age (record `0x24`).
4. `+0x22`: halfword, the species (record `0x01`).
5. `+0x24`: four words, the year, month, day and hour (save
   `+0x228`-`+0x234`).
6. `+0x34`: 1.

Then record `0x5E` gets bits `0x71`. `Records_Run` (`0x800A6804`) draws
the list ([`names.md`](names.md)). Its reads of each field are not checked
here.

## The battle block

`gBattleCtx` is in the exe (`.bss`). Both `Tournament_Run` and `Wager_Run`
fill it. The values below are measured from the code that writes or reads
them. [`battle-systems.md`](battle-systems.md) ("How the result goes back")
has what VS writes to the result words.

| Word | Offset | Meaning |
|---|---|---|
| `[0]` | `+0x00` | Scene to start after the battle, with bit 16 set (`0x1000D` here) |
| `[1]` | `+0x04` | Step to start in that scene |
| `[2]` | `+0x08` | Division (0 to 3). `Wager_Run` writes 4 |
| `[3]` | `+0x0C` | Rank (0 to 4). `Wager_Run` writes the opponent slot |
| `[4]` | `+0x10` | The prize, or the wager |
| `[5]` | `+0x14` | The round count |
| `[6]` | `+0x18` | Result: 0 for a win, not 0 for no win |
| `[7]` | `+0x1C` | Cleared. Not read here |
| `[8]` | `+0x20` | Result: 1 when the player's dragon died |
| `[9]` | `+0x24` | Result: 1 when the opponent died (a kill) |
| `[10]`-`[12]` | `+0x28`-`+0x30` | Gains for SPEED, MUSCLE and SPECIAL, given to `Dragon_ApplyGrowth` |

`Training_Run` uses words `[10]` to `[12]` the same way
([`breeding.md`](breeding.md)).

## Work words

`D_8010D230[i]`. The meaning changes with the step.

| Index | Address | Use |
|---|---|---|
| 0 | `0x8010D230` | Slide position of the host |
| 1 | `0x8010D234` | Menu cursor; comment line index |
| 2 | `0x8010D238` | Animation frame (`Dlg_AnimateFace` (`0x800BFC08`)) |
| 3 | `0x8010D23C` | Button timer; then the outcome: 0 next match, 1 champion, 2 out |
| 4 | `0x8010D240` | Frame counter; yes/no cursor of step 21 |
| 5 | `0x8010D244` | Yes/no cursor; title-defense flag in steps 20-23 |
| 6 | `0x8010D248` | Rank of the entry; refusal line; champion check |
| 7 | `0x8010D24C` | Division of the entry; then 0, 1 or 2 from the opponent form (9 gives 1, 10 gives 2) |
| 8 | `0x8010D250` | Line of step 17; then the opponent species (less 10 when 10 or more) |
| 9 | `0x8010D254` | Opponent type |
| 16 | `0x8010D270` | Index of the opponent candidate, 0 or 1 |

## Time

| Action | `Dragon_ApplyGrowth` call | Time |
|---|---|---|
| Leave from the menu | `(0, 0, 0, 1)` | 3 hours |
| Champion check finds no challenger | `(0, 0, 0, 1)` | 3 hours |
| Each battle | `(1, 0, 0, 0, gains)` | None. Only the gains |
| End of a three-match tournament | `(1, 0, 0, 3)` | 9 hours |
| End of a WDC match or an event | `(1, 0, 0, 1)` | 3 hours |

## What this means for a player

- There are four divisions with five ranks each. A tournament of the three
  lower divisions is three matches. A WDC rank is one match.
- A player can pick any rank of the division, also rank A. A win at rank A
  moves the dragon to the next division. **inferred** from the code, not
  tested in the game: the lower ranks of a division are not required.
- A better rank is kept. A win at a lower rank does not lower the record.
- The prize rises with the rank and the division. It goes from 60 (Baby E)
  to 5000 (WDC A). The 20 values of `gTournamentPrizes` were read from the
  US data on 2026-12-20, and the wiki page of the tournament lists them
  as facts. A loss still pays: one fifth after the first match, one
  quarter after the second, and one half after the final. In the WDC a
  loss pays one quarter. The champion match of the second event pays
  nothing for a loss.
- Registration closes at 18:00.
- The opponent is not the same species and form as the player's dragon,
  when the table offers a choice. This check is wrong in the WDC.
- The opponent's gear comes from a tier, and its values have a random
  part for each division.
- The first WDC title adds the dragon to the list of 16 champions, with
  its name, age, species and the date. The list keeps the 16 latest.
- A WDC title plays the ending.

## Compared with other docs

- [`text.md`](text.md) calls `0x800DFD50` "names of the ranked opponent
  dragons". `Tournament_Run` and `Wager_Run` do not use it. Its only users
  are `Forest_Run` (`0x800B7CD4`) and `0x800B816C`, which `Forest_Run`
  calls (`0x800B8004`). The tournament writes no name to the opponent.
- [`names.md`](names.md) says `Records_Run` draws "15 trophy flags". This
  doc confirms the count: 3 divisions times 5 ranks. The WDC has no flag.

## Not done

- The inner steps of the two WDC events (steps 25-27, 29, 31-35) are read
  for their flags, lines and results only. The order of their dialogue is
  not traced line by line.
- `Tournament_DrawPanel` (`0x800B4E2C`, 1068 instructions, matched in round
  7) is read only at the top level. It draws a panel of sprites from
  `0x800F0B54` and one number with `Num_SplitDigits` (`0x8001B324`). Its
  eleven arguments place the rows.
- What `VS.X` does with the battle parameters at `0x80084340` and with the
  derived values, as seen from the town. The battle docs have the VS side.
- The meaning of save `+0x238` bit 1.
- The values of the opponent tables are not compared with play.
- JP (`0x800AC284`) is not compared.

## For a matching try

| Item | Value |
|---|---|
| Size | `0x6F14` bytes, 7109 instructions |
| Frame | `0x88`. Saves `$ra`, `$fp`, `$s7`-`$s0` |
| Calls | 360 `jal` |
| Jump tables | `0x8009DCD8` (40), `0x8009DD78` (6, step 5), `0x8009DD90` (6, step 17), `0x8009DDA8` (7 and a zero word, step 21), `0x8009DDC8` (10, step 27), `0x8009DDF0` (11 and a zero word, step 29), `0x8009DE20` (12, step 33), `0x8009DE50` (5, step 35) |
| Strings | `0x8009DCB8` (`DT\S105.DAT`), `0x8009DCC4` (`WDC:%d`), `0x8009DCCC` (`MODEL:%d`) |

Callees, by count: `Rng_Range` 45, `Snd_PlaySe` 31, `Dlg_DrawText` 30
(**inferred**: draws a dialogue line), `Dlg_ResetText` (`0x800BF980`) 24,
`Fade_Start` 24 (**inferred**: fade), `Dlg_DrawPageIconIfMore`
(`0x800BFAE4`) 21, `Sprite_Set` (`0x8001AE4C`) 21, `GsSortSprite`
(`0x80035610`) 18, `Gear_Level` 16, `Dlg_AnimateFace` 16, `Snd_FadeBgm`
(`0x8001A840`) 11, `Dragon_ApplyGrowth` 10, `Tournament_PickGear` 8,
`Portrait_Load` (`0x80019130`) 8, `Dlg_DrawPageIcon` (`0x800BFB7C`) 7,
`Portrait_Draw` (`0x800193DC`) 7, `Tournament_DrawPanel` 6,
`Menu_DrawChoiceBox` 6, `printf` (`0x8004A140`) 5, `GsSortPoly`
(`0x80035440`) 5, `Menu_ResetChoiceBox` 5, `Dragon_CalcDamageEvasion`
(`0x800BF310`) 4, `Box_Set` (`0x8001AF50`) 4, and one to three calls each of
`GsSortBoxFill` (`0x80035360`), `Snd_PlayBgm` (`0x8001A7B8`), `Snd_LoadBgm`
(`0x800187F4`), `DrawSync` (`0x80046C6C`), `Tim_LoadAt` (`0x8001AC08`),
`Snd_Unload` (`0x80018BBC`), `Lzss_Decode` (`0x80016AE0`), `File_Load`
(`0x800168F4`), `Num_SplitDigits`, `Tim_LoadBackground` (`0x8001ACC4`),
`Snd_StopXa` (`0x8001A938`), `Dlg_InitWindow` (`0x800197AC`), `Snd_UpdateXa`
(`0x80018E8C`), `Snd_PlayXa` (`0x80018CC4`), `Ending_Load`, `Ending_Run`,
`Menu_OpenScale` (`0x800BFCCC`).

Globals and proposed C types:

| Global | Type |
|---|---|
| `gSceneState` | `s32[]`: `[0]` cursor, `[1]` step, `[2]` sub-step. The matched C also declares `D_8010D1FC` and `D_8010D200` as their own symbols |
| `gForestWildCursor` | `s32[2]` |
| `D_8010D230` | `s32[17]` |
| `gBattleCtx` | `s32[13]` (the battle block) |
| `gSave` | the save blocks, `0x1000` bytes each. Use the `Unk84350`/`Rec` layout of `src/job/sm/800BF310.c`, and add `+0x224` money, `+0x228`-`+0x234` calendar, `+0xC4E` flags (`u16`), `+0xC54` list (`[16]` of `0x38` bytes), `+0xFD4` trophies (`u8[15]`) |
| `gBattleSetup` | `s16[6]`, with byte `+6` written as `u8` |
| `gTournamentPrizes` | `s16[4][5]` |
| `gTournamentOpponents` | `s16[45][2][4]` |
| `gTournamentOpponentStats`, `gWdcOpponentStats` | 16-byte rows: `s16` at 0 to `0xA`, `u8` at `0xC`, `s16` at `0xE` |
| `gWdcOpponents` | `s16[6][2][4]` |
| `gTournamentStatSpread` | `s16[4][8]` |
| `gTournamentLossDivisors`, `gTournamentArenas` | `u8[4]` |
| `gModelForms` | `u8[12][6]` |
| `gWeaponStats`, `gReflectorStats` | the 12-byte `Tbl` of `800BF310.c`, read as bytes at 2, 4 and `0xA` |
| `gTournamentCommentTexts`, `gTournamentRefusedTexts`, `gTournamentRankTexts`, `gTournamentChampionTexts`, `gTournamentGreetTexts`, `gWdcFirstEventTexts`, `gWdcSecondEventTexts` | `u16 *[]` (pointer tables of lines) |
| `gTournamentMapPos` | `s8[][2]` |

Look-alike matched code to start from:

- `ForestFarewell_Run` (`src/job/sm/800B88F8.c`) has the same scene
  setup: `Snd_LoadBgm`, `File_Load`, the `D_8010D230` clear loop
  (15 words, from 14 down), `Box_Set`, `Dlg_InitWindow`, the
  `Sprite_Set` calls, and the `switch (gSceneState[1])` with
  fall-through and a default that writes the map cursor and `gSmScene`.
  Its frame epilogue calls `Dlg_AnimateFace` and `Portrait_Draw` as the
  tournament does.
- The dialogue steps (show a line with `Dlg_DrawText(line, 8, 0xB0, -1,
  -1)`, `Dlg_DrawPageIconIfMore(4)`, wait for `gDlgTextDone` and `gPadPressed &
  0x80`) are the same shape as the dialogue cases of
  `ForestFarewell_Run` (`800B88F8.c`, the `Dlg_DrawText` calls).

Odd things:

- One stack slot, `sp+0x58`, is the loop counter of most loops, and its
  address goes to `Num_SplitDigits` (`0x800AFCC4`) as the number to split.
  So the C has one `s32` local that is both, and the compiler keeps it in
  memory everywhere. The eight digits go to `sp+0x38`.
- Step 21 stores 2 to `D_80084346` on three paths: division not 0, rank
  not 0, and both 0 (`0x800B19AC` through `$a0`, `0x800B19B8` through
  `%lo`). The matched C (round 14) has two branches, and one of them
  writes byte 6 of `gBattleSetup` through `D_80084346`.
- The WDC same-model check reads the wrong table (see "The WDC").
- Eight steps jump to a shared tail at `0x800B4BD8`. It loads
  `D_8010D230[0]` and `[2]` and calls `Portrait_Draw`. Other steps enter
  the same tail at `0x800B4BE8` with their own arguments. This is
  cross-jumping of equal call tails ([`matching.md`](matching.md)).
- The four opponent setups (steps 18, 20, 24 and 30) are the same code
  four times with other tables. A macro or an inline
  function in the original is a **guess**. Try one `static inline` helper
  if the copies differ only in the table and the row.

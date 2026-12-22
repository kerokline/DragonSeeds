# The two-player modes: team battle (CM), trade (TM), wager battle (VM)

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`JOB/CM.X`, `JOB/TM.X` and `JOB/VM.X` (splat output, not in git), read
with the matched C of their siblings. Lines marked **inferred** or
**guess** are not measured. The subject of a message is from the decoded
text ([`text.md`](text.md)). This doc does not quote it. All addresses
are US, in the overlay that each section names. An overlay address is
valid in its own overlay only.

How each mode is started is in [`modes.md`](modes.md): the title menu
sets mode 5 (CM), 6 (TM) or 4 (VM). Each mode needs two controllers
(`0x80013B54` checks both ports for these modes).

## Shared shape

Each overlay has a main function that runs a step table by a step word.
The step word is s16 step plus s16 start flag, written as
`0x10000 + step`.

| Overlay | Main | Step word (exe) | Step table | Steps |
|---|---|---|---|---|
| CM | `0x800A1A94` | `0x8008A76C` | `0x800A82BC` | 0 `0x8009D7D0`, 1 `0x8009D950`, 2 `0x8009F830`, 3 `0x800A0D18` |
| TM | `0x800A61B0` | `0x8008A77C` | `0x800A82BC` | 0 `0x8009D9AC`, 1 `0x8009DB38`, 2 `0x800A09C8`, 3 `0x800A20F8`, 4 `0x800A2F60` |
| VM | `0x800A8698` | `0x8008A784` | `0x800AA724` | 0 `0x8009D9A4`, 1 `0x8009DB30`, 2 `0x800A0D88`, 3 `0x800A45D0`, 4 `0x800A595C` |

- Step 0 loads pictures, then copies the step from `0x8008A998[0]`. TM has
  no battle, so its step 0 (`0x8009D9AC`) always sets step 1. The exe
  sets that word to `0x10001` before it loads the overlay the first
  time. Before a battle, the overlay sets it to the step that must run
  after the battle. So after the exe loads the overlay again, the
  overlay goes on where it stopped.
- Player 0 reads `gPadPressed` and `gPadRepeat`. Player 1 reads
  `0x8008A93C` and `0x8008A944`, the second controller (exe
  `0x80015388`, [`modes.md`](modes.md)).
- In each overlay, one function runs one player's column of the screen
  with arguments `(player, noInput)` or `(noInput, player)`. The step
  calls it for both players each frame. The step goes on when both
  calls return "done". Each x position has `+ player * 0xA0`.
- A save block is `0x80084350 + player * 0x1000`. Each player uses the
  save block of their own card. Money is the s32 at `+0x224`. The dragon
  records (`0x82` bytes) are at `+0x320` ([`breeding.md`](breeding.md)).
- The battle block `0x8008A998` is shared with VS. These words are read
  here:

| Offset | Meaning |
|---|---|
| `+0x00` | The step to run after the battle |
| `+0x08`, `+0x0C` | 4 and 4. VS uses them as two table indexes |
| `+0x14` | CM: the round counter |
| `+0x18`, `+0x1C` | Lost flags of side 0 and side 1. 1: this side lost, 0: it won, 2: a draw. VS `Battle_EndTwoPlayerWin` (`0x800BE254`) writes 1 for the loser and 0 for the winner. VS `Battle_EndTwoPlayerDraw` (`0x800BDCD0`) writes 2 and 2 (read 2026-12-21) |
| `+0x20`, `+0x24` | HP of side 0 and side 1 reached 0 (VS `0x800BC248`) |
| `+0x34`, `+0x38` | HP left of side 0 and side 1 |

## Team battle (CM)

### Summary

Each player gets a team of three dragons. The dragons are **not** the
player's own dragons. They come from a fixed roster of 464 dragons in
`CM.X`, and the roster numbers come from the files on the player's
memory card. The two teams fight one battle at a time. A player whose
three dragons have lost is out.

### The roster

| Table (CM) | Entry size | Holds |
|---|---|---|
| `0x800A37A8` | 20 bytes | The name (10 codes) |
| `0x800A5BE8` | 6 bytes | Species, type, two bytes for record `+0x28` and `+0x29`, weapon, reflector |
| `0x800A66C8` | 14 bytes | Weight (two halves), HP, special, attacks, muscle, speed |

The count comes from the gaps between the tables: `0x2440 / 20`,
`0xAE0 / 6` and `0x1960 / 14` are each 464. `0x800A37A8` is the table
that [`text.md`](text.md) calls "names of the ranked opponent dragons".

### How the card gives a team

CM `0x8009F43C` (matched) makes the three roster numbers of a player:

1. Exe `0x80018218` reads the directory of the player's card into
   `0x80093250[card]` (15 entries of 40 bytes). Player 1 uses card slot 1 and
   player 2 uses card slot 2. The library call is `MemCardGetDirentry` (exe
   `0x8004C738`), with the pattern `*` and the count 15 (measured 2026-12-22
   from PsyQ object signatures, [`sdk.md`](sdk.md)).
2. For each file, characters 7 to 11 of its name are read as a number.
   **inferred**: the number of the product code of the game that made
   the save.
3. Three sums are made over all files, of the number divided by 2, by 3
   and by 5. Each is taken modulo `(total % 429) + 3`. Duplicates are
   removed. So the usual numbers are 0 to 431.
4. When a file's number is one of the 32 numbers in `0x800A3728`, the
   third dragon is roster entry `0x1B0 + k`, where k is the first match
   in that table. So entries 432 to 463 are special dragons for the
   saves of 32 games.
5. When the card class is not 1, or the card has no files, the team is
   entries 0, 1 and 2.

The order of the team is fixed. The player cannot change it.

### Step 1, the team panel: CM 0x8009DF18

Called by step 1 (`0x8009D950`, matched) for each player. It returns 1
when that player is ready. When both are ready, step 1 copies the teams
(`0x800A8440[p][0..2]`) into `0x80091DB8[p]` (exe, stride `0x1A`, three
s16 numbers at `+0`, `+8`, `+0x10`, and the loss count, a u8 at
`+0x18`). It then clears the round counter and sets step 2.

State word `0x800A84A8[p] + 0x00` (stride `0x20`). The state test is an
if-chain. The sub-state `+0x04` has the jump table `0x8009D750` (6
entries).

| State | What it does | Next |
|---|---|---|
| 0 | Clears `0x8008D770[p] + 0x2C` | falls into 1 |
| 1 | Waits until the card poll (`0x800A84E8`, filled by CM `0x8009F1DC`) has this card. Card class 4 (status 1 and no files): message 6, stays | 2 |
| 2 | Calls `0x8009F43C(p, class)`. Clears the sub-state, cursor and choice | 3 when the card is not busy, 0 when `+0x2C` is set |
| 3, sub 0-1 | A menu of 2 items. Item 0: ready (state 4). Item 1: look at the team (sub 2) | |
| 3, sub 2-3 | Up and down move over the 3 dragons. Confirm: the stat page (sub 4). Cancel: the menu (sub 0) | |
| 3, sub 4-5 | The stat page of one dragon. Confirm or cancel: back to sub 2 | |
| other | Ready: message 0, state 100, returns 1. Cancel (`0x10`) goes back to state 2, which reads the card again | |

When the card becomes class 4 in state 3, the panel goes back to state 0.

The stat page shows: HP, damage, speed, special, attacks, and two values
of the reflector. Damage is CM `0x8009EFF0(0, id)`: (muscle × 100 +
weapon value × 300) / 2000, at most 999.
There is no 10% bonus here for a weapon of the same type as the dragon. VM
`Dragon_CalcBattleStats` (`0x800A16EC`) has that bonus (read 2026-12-21).

Step 1 lets a player go back to the title with the cancel button (`0x10`
on US, `0x40` on JP), but only while both players are at the card stage
or the first menu.

### Step 2, the round: CM 0x8009F830

On its start flag (the first time, and after each battle):

- It clears the sub-state `0x800A8480`, the panel states and the carry
  block `0x800A8498` (`{carry, hp}` for each player).
- When the round counter (`0x8008A998 + 0x14`) is 0, it clears both loss
  counts.
- Otherwise it applies the result of the last battle (below).

Sub-state `0x800A8480`, jump table `0x8009D780` (10 entries). 10 or more
takes the battle set-up.

| Sub | What it does | Next |
|---|---|---|
| 0, 1 | Fade in | 2 |
| 2, 3 | Waits for the fade | 4 |
| 4 | Each player answers a prompt (CM `0x800A03D8`). Both item 0: 5. Player 1 item 1: the winner is 1, sub 7. Player 2 item 1: the winner is 0, sub 7 | 5 or 7 |
| 5, 6 | Fade out, music change (exe `0x8001A840`), `0x800884C0 = 1` | 100 |
| 7, 8 | Fade out | 9 |
| 9 | Step 3 | |
| 100 | The battle set-up | |

The battle set-up writes, for each player, the current dragon
(`0x80091DB8[p].id[losses]`) into record slot 0 of that player's save
block:

- species, type, `+0x28`, `+0x29`, weight, HP, speed, muscle, special
  and attacks from the roster;
- `+0x64` = the damage, and `+0x62` = CM `0x8009EFF0(1, id)` = speed ×
  2500 / ((dragon + weapon + reflector weight) × 10), from 0 to 99;
- the weapon at `+0x6F` and its values at `+0x70`, `+0x72`, `+0x73`,
  `+0x74` (table `0x800A2BE8`, 101 entries of 12 bytes);
- the reflector at `+0x75` and its values at `+0x76` to `+0x7A` (table
  `0x800A30A4`, 79 entries of 12 bytes);
- `+0x7C` = the species, and `+0x7E` = the form, from `0x800A81FC`.

Then it writes `0x80084340` (byte `+6` is one of two stages from
`0x800A83DC`, picked by `Rng_Range(2)`), and `0x8008A998` (`[0] =
0x10002`, `+0x14` up by 1). It sets the mode-5 state to 3, which loads
`VS.X`.

The per-player prompt `0x800A03D8` draws the three team names. It
crosses out each dragon that has lost, and points at the current one. It
has two items: fight (returns 1) and quit (returns 2). There is no
cancel after a confirm.

### The result of a battle

| `+0x18` | What happens |
|---|---|
| 0 | Player 2 gets a loss. Player 1's dragon keeps its HP (`+0x34`) |
| 1 | Player 1 gets a loss. Player 2's dragon keeps its HP (`+0x38`) |
| other | When `+0x20` is set, both players get a loss. Otherwise nothing changes, and the round is fought again |

Rules (measured):

- The winner of a battle keeps the same dragon. Its HP for the next
  battle is HP left + max HP / 2, at most max HP. Every other dragon
  starts at full HP.
- A player with 3 losses is out. When both are out at one time, the
  result is a draw (winner 2).
- A player who chooses "quit" in the prompt loses the match at once.
  Player 1's choice is tested first.
- Each battle has one of two stages, at random (**inferred** from the
  random byte at `0x80084340 + 6`).

### Step 3, the result: CM 0x800A0D18

It shows the result pictures by the winner `0x800A8430`: a win picture
and a lose picture in the two columns, or one draw picture (tiles
`0x1E1`, `0x1E2`, `0x1E3`; the meaning of each is **inferred**). Either
pad works its 2-item menu. Sub-state `0x800A8480`, jump table
`0x8009D7A8` (6 entries).

- Item 0: step 1, new teams.
- Item 1: fade out, music fade (exe `0x8001A840`), then `0x8009385C = 1`,
  `0x800884C0 = 1`, mode 2 and DM state 0 (the store at `0x800A0EF8`).
  This is the title.

## Trade (TM)

### Summary

Each player picks one dragon from their own card and enters an amount of
money. The two dragons change places, and each player gets the other
player's money. Step 4 then saves.

### Step 2, the offer: TM 0x800A0E18

Called twice each frame by step 2 (`0x800A09C8`, matched). Arguments
`(noInput, player)`. It returns 1 when that player has confirmed.

State word `0x800A8B50[p] + 0x00` (stride `0x24`). Jump table `0x8009D898`
(TM `.rodata`), 10 entries. 10 or more is "done".

| State | Code | What it does | Next |
|---|---|---|---|
| 0, 1 | `0x800A0ED0` | Clears the cursor and scroll (state 0 only) | 2 |
| 2 | `0x800A0F24` | The list of 17 dragon slots, 4 rows at a time (exe `0x80019540`). The row under the cursor shows the species and type. Confirm on an empty slot (record `+0x00 == 0`): refused (SE 4) | 3 |
| 3 | `0x800A15B8` | Stores the slot at `+0x1C` | 4 |
| 4 | `0x800A15EC` | The stat panel of the dragon (TM `0x800A5B94`). Confirm: 5. Cancel: 1 | 5 or 1 |
| 5, 6, 7 | `0x800A1654` | The amount entry (below). Confirm with a good amount: the amount goes to `+0x20`, state 8. Cancel: 1 | 8 or 1 |
| 8, 9 | `0x800A1CBC` | Yes or no. Yes: done. No or cancel: back to the amount | 10 or 6 |
| 10+ | `0x800A1FE8` | Waits for the other player. Returns 1 | |

The amount entry: three digits, for 10,000s, 1,000s and 100s. Left and
right move the column, and up and down change the digit. Each wraps. The
start value is 100. So the amount is 0 to 99,900, in steps of 100. The
amount must not be more than the player's money. 0 is allowed.

### Step 3, the exchange: TM 0x800A20F8

State word `0x800A8B14`. Jump table `0x8009D8C0` (TM `.rodata`), 19
entries.

- States 0 to 11 show each dragon in turn, with fades and a swing animation
  (`rsin`, exe `0x800340D0`).
- State 12 (`0x800A26D0`) does the exchange.
- States 13 to 18 show a menu of 2 items. Either pad works it.
- Then item 0 sets step 2 (trade again), and item 1 sets step 4 (save).

The start block sets up the two dragon models. The form comes from the
table `0x800A817C`, by `record[0x29] * 6 + record[0x28]`. Species 8 and
18 with forms 1, 2, 9 or 10 get a higher model position (`0x340` in
place of `0x240`).

The exchange (`0x800A26D0`-`0x800A2A04`):

1. Player 1's chosen record is copied to the stack. The slot is cleared,
   and player 2's record is copied into it.
2. Player 2's slot is cleared, and the saved record is copied into it.
   Each dragon goes to the slot number that the other player chose.
3. For each new record with byte `+0x2A` 0, the code sets `+0x2A = 1`,
   `+0x2B = 0` and `+0x5E = 0`. `+0x2A` is the division (0 is WDC),
   `+0x2B` the best rank and `+0x5E` the event bits
   ([`tournament.md`](tournament.md)). So a WDC dragon that is traded goes to
   the Fighter division with rank 0, and loses its event bits.
4. Money: player 1 gets player 2's amount and loses their own. Player 2
   gets player 1's amount and loses their own. Each total stops at
   99,999,999.

Rules (measured):

- Both players must give a dragon. A player cannot give money only.
- The amounts are checked only in step 2, against the money at that
  time.
- The trade does not write a card. Step 4 (`0x800A2F60`) saves.

## Wager battle (VM)

### Summary

Each player picks one dragon from their own card and a wager: a weapon,
a reflector or money. The two dragons fight. The loser's wager goes to
the winner. The players can fight again, or end and save.

### Step 2, the wager: VM 0x800A195C

Called twice each frame by step 2 (`0x800A0D88`, matched). It is the same
code as TM `0x800A0E18`, with a wager menu added (see "TM and VM"
below). Arguments `(noInput, player)`. It returns 1 when that player has
confirmed.

State word `0x800AB238[p] + 0x08` (stride `0x28`). The cursors are in
`0x800AB1B0[p]` (stride `0x40`). Jump table `0x8009D898` (VM `.rodata`),
14 entries. 14 or more is "done".

| State | Code | What it does | Next |
|---|---|---|---|
| 0 | `0x800A1A14` | Clears the cursors | 1 |
| 1 | `0x800A1A5C` | The list of 17 dragon slots. Refused: an empty slot; a dragon with no weapon (`+0x6F >= 100`) or no reflector (`+0x75 >= 78`); a dragon whose `+0x03` is 0. Each refusal has its own message | 2 |
| 2, 3 | `0x800A21D8` | Stores the slot at `+0x18`. State 3 does nothing | 4 |
| 4, 5 | `0x800A2244` | The wager menu: weapon, reflector, money, back. Cancel or "back": 0 | 6, 8, 10 or 0 |
| 6, 7 | `0x800A255C` | Pick a weapon (below). Cancel: 4 | 12 or 4 |
| 8, 9 | `0x800A2E50` | Pick a reflector (the same code with other tables) | 12 or 4 |
| 10, 11 | `0x800A37B8` | Enter an amount (the TM code) | 12 or 4 |
| 12, 13 | `0x800A3EC8` | Yes or no. Yes: done. No or cancel: 4 | 100 or 4 |
| 100 | `0x800A4374` | Waits for the other player. Returns 1 | |

It writes `+0x20` (the kind: 0 weapon, 1 reflector, 2 money) and `+0x24`
(an item number or an amount). Step 2 copies the kind, value and slot to
`0x80093820[p]` (exe, stride `0x10`) before the battle.

The item pick:

- The weapon list holds each weapon whose count in the save block
  (`+0x239`, 100 bytes) is not 0.
- Left and right change among three tabs. Each tab is a range of item
  numbers, from tables in the VM data. Each tab keeps its own cursor.
- The reflector list is the same, with the counts at `+0x29D` (78
  bytes).
- When the player has no item of that kind, a message shows, and a
  button goes back to the menu.
- The weapon that the dragon has equipped is not taken out of the list.
  The code does not compare with `+0x6F` or `+0x75`.

The money entry: the player must have at least 100. The amount must be
100 or more, and not more than the player's money.

### Step 3, after the battle: VM 0x800A45D0

Step 2 sets `0x8008A998[0] = 0x10003` and starts the battle. After the
battle, VM step 0 copies that word, so step 3 runs with its start flag
set.

On its start flag (`0x800A4600`-`0x800A4C34`) it settles the battle:

| Result `+0x18` | Counters | Winner `0x800AB230` |
|---|---|---|
| 0 | Player 1's dragon: wins +1. Player 2's dragon: losses +1. When `+0x24 == 1`, player 1's dragon also gets a KO +1 | 0 |
| 1 | The other way round. The KO test uses `+0x20` | 1 |
| other | Both dragons: draws +1 | 2 |

Every battle adds 1 to `+0x2C` of both dragons. The counters are s16
fields of the dragon record. Each stops at 9,999.

| Record offset | Proposed name | Status |
|---|---|---|
| `+0x2C` | battles | inferred: both dragons, each battle |
| `+0x2E` | wins | measured (below) |
| `+0x30` | losses | measured (below) |
| `+0x32` | kills (KO wins) | measured (below): the winner, when the other HP reached 0 |
| `+0x34` | draws | measured (below): both dragons, on a draw |

The measurement (2026-12-21, US): the picture of the ending poster
(`DT\END.DAT`, entry 5) has a label for win, loss, kill and tie.
`Ending_DrawPoster` (SM `0x800C5CC8`) draws `+0x2E`, `+0x30`, `+0x32` and
`+0x34` at these labels, in this order.

Then the loser's wager moves to the winner (`0x800A4A18`-`0x800A4B74`):

- Weapon or reflector: the winner's count of that item goes up by 1 when
  it is below 200. The loser's count goes down by 1, with no test.
- Money: the winner gets the amount, with the total at most 99,999,999.
  The loser loses the amount, with no low test here.
- The winner's own wager does not move. A draw moves nothing.

The "no stake" test (`0x800A4B78`-`0x800A4C24`): when the loser has less
than 100 money, and all their weapon and reflector counts are 0,
`0x800AB288 = 1`.

State `0x800AB144`, jump table `0x8009D8D0` (8 entries), with a second
table `0x8009D8F0` (6 entries) for the prize animation:

| State | What it does | Next |
|---|---|---|
| 0, 1 | Fade in. Draws the prize. A draw goes to 4 | 2 or 4 |
| 2, 3 | The prize turns half a circle from the loser's side to the winner's side (**inferred**), with a sound (SE 9 for money, SE 10 for an item) | 4 |
| 4, 5 | A menu of 2 items. Either pad works it. With "no stake", the cursor is held on item 1, item 0 is hidden, and another line shows | 6 |
| 6, 7 | Fade out | 8 |
| 8+ | Item 0: step 2 (fight again). Item 1: step 4 (`0x800A595C`, save) | |

Rules (measured):

- A dragon must have a weapon and a reflector to fight.
- Only the loser pays. The winner keeps their own wager.
- When the loser has nothing left to bet, the players cannot fight
  again. After a draw they always can.
- The players can fight again with new dragons and new wagers. Step 2
  runs again in full.
- Nothing is saved until step 4.

## TM and VM: the shared code

TM `0x800A0E18` and VM `0x800A195C` are one template. These parts are
the same shape:

| Part | TM | VM |
|---|---|---|
| Start and pad choice | `0x800A0E18`-`0x800A0EC8` | `0x800A195C`-`0x800A1A0C` |
| Dragon list | `0x800A0ED0`-`0x800A15B4` (states 0-2) | `0x800A1A14`-`0x800A21D4` (states 0-1) |
| Store the slot | `0x800A15B8` (state 3) | `0x800A21D8` (state 2) |
| Amount entry | `0x800A1654`-`0x800A1CB8` (states 5-7) | `0x800A37B8`-`0x800A3EC4` (states 10-11) |
| Yes or no | `0x800A1CBC`-`0x800A1FE4` | `0x800A3EC8`-`0x800A4370` |
| Done | `0x800A1FE8`-`0x800A20C0` | `0x800A4374`-`0x800A4598` |

The differences:

- VM has three refusal tests in the list, where TM has one.
- TM has a stat panel (state 4). VM state 3 is empty in its place.
- VM adds the wager menu and the two item picks
  (`0x800A2280`-`0x800A37B4`). The two picks are near copies.
- VM's money entry first tests that the player has 100, and has a
  lowest amount of 100.
- The yes-or-no toggle uses other buttons. "No" goes to the amount in TM
  and to the wager menu in VM. "Done" is state 10 in TM and 100 in VM.
- TM keeps the cursors in its state record, and VM keeps them in a
  separate array.

TM step 3 (`0x800A20F8`) and VM step 3 (`0x800A45D0`) are different code
with one skeleton: a start block, a switch with fade-and-wait cases, a
2-item menu that both pads work, and an exit to step 2 or step 4. Both
cap money at 99,999,999. The menu code of TM at `0x800A2B9C`-`0x800A2D44`
is the same as the VM menu.

The species and type drawing in the dragon list is the inlined body of
TM `0x800A58EC` and VM `0x800A8014`.

## TM and VM: load and save

Read in the matched C (2026-12-21). In each step, one panel runs for each
player.

- Step 1, the load panel (TM `0x8009E1E8`, VM `0x8009E290`): the player
  selects a save of their own card. The code reads the copy at file offset
  `0x1000` first. When that copy has a wrong sum or a read error, it reads
  the copy at offset 0 ([`save.md`](save.md)).
- VM only: a save is refused when none of its 17 dragon slots has a dragon
  that can fight (the tests of step 2). It is also refused when the player
  has less than 100 money and no weapon and no reflector.
- Step 4, the save panel (TM `0x800A35E8`, VM `0x800A5FB4`): it writes the
  save block at file offset 0, then the same block at `0x1000`.

## New record facts

These add to [`breeding.md`](breeding.md). Each is from the code above.

| Offset | Meaning | Status |
|---|---|---|
| `+0x00` | Not 0 when the slot holds a dragon | measured (TM and VM lists) |
| `+0x03` | VM refuses a dragon when it is 0. The message says the dragon is a cocoon | inferred |
| `+0x2C`-`+0x34` | Battle counters (table above) | measured, but the name of `+0x2C` is inferred |
| `+0x6F` | The equipped weapon. 100 or more means none | inferred: VM refuses at 100, and the weapon names are 100 rows |
| `+0x75` | The equipped reflector. 78 or more means none | inferred: VM refuses at 78, and the reflector names are 78 rows |

Save block `+0x239` (100 bytes) and `+0x29D` (78 bytes) are counts of
each weapon and reflector that the player owns. **inferred**: VM adds and
removes 1, with a cap of 200 when it adds.

## Not done

- CM: the meaning of the card statuses, of `+0x2C` of the card record, of
  `0x800A81FC` and of record `+0x28` and `+0x29` as the roster sets them.
  The 32 numbers of `0x800A3728` are data and are not listed.
- TM: the exe model functions of the exchange (`0x8001B06C`,
  `0x8001B034`, `0x800199AC`, `0x80019F28`, `0x80019B74`, `0x8001AFEC`,
  `0x80019E44`).
- TM and VM step 1 (the load) and step 4 (the save) are described only in
  short, in "TM and VM: load and save".
- VM: the colour of odd item numbers in the item lists. The decoded
  names come in pairs (**guess**: a base item and a better one).
- JP is not checked. The JP twins in the region maps: CM `0x8009DF18` is
  JP `0x8009C37C`, TM `0x800A0E18` is JP `0x8009F1AC`, VM `0x800A195C`
  is JP `0x8009FE04`. The JP record is `0x72` bytes and the JP save
  block is `0xD80` bytes ([`breeding.md`](breeding.md) and
  `src/job/vm/800A0D88.c`).

## For a matching try

| Function | Instr. | Frame | Saved | Jump tables | Start from |
|---|---|---|---|---|---|
| CM `0x8009DF18` | 1078 | `0x70` | `ra`, `fp`, `s7`-`s0` | `0x8009D750` (6, the sub-state only) | `src/job/cm/8009D950.c`, `800A09E0.c` |
| CM `0x8009F830` | 746 | `0x90` | `ra`, `fp`, `s7`-`s0` | `0x8009D780` (10) | matched in round 14: `src/job/cm/8009F830.c` |
| CM `0x800A03D8` | 386 | `0x70` | `ra`, `fp`, `s7`-`s0` | none | the state-1 code of `0x8009DF18`, the menu of `8009D950.c` |
| CM `0x800A0D18` | 560 | `0x60` | `ra`, `fp`, `s7`-`s0` | `0x8009D7A8` (6) | `src/job/cm/8009D950.c` (its case 8 has the same 4 stores) |
| TM `0x800A0E18` | 1208 | `0x78` | `ra`, `fp`, `s7`-`s0` | `0x8009D898` (10) | `src/job/tm/800A09C8.c`, `800A58EC.c` |
| TM `0x800A20F8` | 922 | `0xE8` | `ra`, `s7`-`s0` | `0x8009D8C0` (19) | matched in round 14: `src/job/tm/800A20F8.c` |
| VM `0x800A195C` | 2845 | `0x100` | `ra`, `fp`, `s7`-`s0` | `0x8009D898` (14) | TM `0x800A0E18` once matched; `src/job/vm/800A0D88.c`, `800A8014.c` |
| VM `0x800A45D0` | 1131 | `0x58` | `ra`, `s6`-`s0` | `0x8009D8D0` (8), `0x8009D8F0` (6) | `src/job/vm/800A0D88.c`, `src/job/tm/800A2F60.c` |

Odd points:

- CM `0x8009DF18` and `0x800A03D8` keep arg0 in its home slot and load it
  again at each use. The return value and a draw-flag word are on the
  stack.
- CM `0x8009F830` uses one address-taken local at `sp+0x60` for every
  table value, for the `&n` of exe `0x8001B324`, and as a loop counter.
  Write it as one `s32 n` whose address is taken, as in
  `src/job/cm/800A15D8.c`.
- The matched `src/job/cm/8009D950.c` types `0x80091DB8 + 0x18` as s16.
  Every reader uses `lbu`, so it is a u8. That C does not touch the
  field, so it still matches.
- TM `0x800A0E18` and VM `0x800A195C` form `p * 9 * 4` and `p * 5 * 8`
  again at each use, with no common subexpression. Both use `sllv` with
  the constant 3 in a register. Both return through a stack slot.
- VM `0x800A195C` has a local `u8 list[100]` at `sp+0x38`.
- TM `0x800A20F8` copies 3 records of `0x82` bytes by value (16-byte
  unrolled loops with an unaligned path and a last halfword). So the
  record is a 2-aligned struct, and the copy is a struct assignment.
  Each copy follows a clear of the destination (exe `0x8001AF98`).
- VM `0x800A45D0` reloads the slot and forms the record address again
  for each counter (once for `++`, once for the cap). A macro of the
  form `R(p).x++; if (R(p).x >= 10000) R(p).x = 9999;` fits. The `++`
  uses `lhu` and the test uses `lh`, so the counters are s16.

# The start of a game: load a game, and the first scenes of a new game

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`JOB/DM.X` (`asm/us/job/dm/`, splat output, not in git), read with the
matched C of its siblings. Lines marked **inferred** or **guess** are not
measured. The subject of each message is from the decoded text
(`build/us/text/DM.txt`, [`text.md`](text.md)). This doc does not quote
it. All addresses are US, in `JOB/DM.X` unless a line says "exe".

How the title reaches these functions is in [`modes.md`](modes.md):
title item 0 runs DM state 8 (`0x800A1624`). Title item 1 runs DM state
9 (`0x800A0F84`, the card check), then mode 3, whose state 1 is
`0x800A35B4`.

## Shared DM words

| Address | Proposed name | Use |
|---|---|---|
| `0x800C25A0` | `gDmSteps` | An array of s32 (applied name). Word 0 is the state of the running DM function. Word 1 (`0x800C25A4`, `gDmStep`) and word 2 (`0x800C25A8`, `gDmSubStep`) are the state words of other functions, for example `0x800A0F84` |
| `0x800C2708` | `gDmVars` | 15 words, cleared when a function starts. Their meaning changes for each function |
| `0x800C2548` | | A counter from 0 to 13, advanced each frame (a blink) |
| `0x800C2558` | `gLoadGameMessage` | 4 words: message number, show flag, two more flags |
| `0x8008A952` | | The start flag of DM states (`0x8008A950 + 2`) |
| `0x8008A962` | | The start flag of story states (`0x8008A960 + 2`) |

The memory-card words are in the exe. `0x8008D770` is a status record
for each card slot (stride `0x48`): `+0x00` status, `+0x04` a second
status, `+0x08` the result of the last request (0 done, 8 busy), `+0x18`
the count of files, `+0x1C` the request kind, `+0x20` done, `+0x28`
busy. `0x8008D800` is a request block of 11 words. The code passes it
by value to exe `0x80018218`, which works on the request each frame.
`0x80093250` is the card directory, 15 entries of 40 bytes for each
card.

## Load a game (0x800A1624)

State word `0x800C25A0`. Jump table `0x8009DA50`, 102 entries. Used
entries are 0 to 17, 20 to 22, 100 and 101. Any other value takes the
default at `0x800A2700`.

On its start flag it clears `gDmVars`, starts a fade-in, clears the
whole save block (`0x80084350`, two times `0x1000` bytes, with exe
`0x8001AF98`), and sets the request kind of both cards to 8.

| State | Code | What it does | Next |
|---|---|---|---|
| 0 | `0x800A1714` | Fade in. Clears the message | 1 |
| 1 | `0x800A1750` | Waits until exe `0x8001A624` returns -1 (the card code is free) | 2 |
| 2 | `0x800A1798` | Runs the card request until slot 0 is done | 3 |
| 3 | `0x800A1814` | Clears the retry counters `0x800C2570` and `0x800C256C` | 4 |
| 4 | `0x800A1834` | Polls card 1 (see "Messages") | 5, or 20 on a button |
| 5 | `0x800A19F4` | Makes the list of saves of this game (see "The save list") | 6 |
| 6 | `0x800A1A98` | When the list is empty: polls the card again, up to 4 times (state 4, request kind 5). Then message 3 | 7, 4, or 20 |
| 7 | `0x800A1BC4` | Asks for `0x80` bytes from offset `0x200` of one save, into `0x800922F0 + index * 0x80` | 8 |
| 8 | `0x800A1C78` | Runs the request. Done: next save (7), or 9 after the last one. On an error: one retry (4), then 17 | 7, 9, 4, 17 |
| 9 | `0x800A1D80` | Clears the list cursor | 10 |
| 10 | `0x800A1DB0` | The list of saves. Exe `0x80019540(6, gPadRepeat, count, &cursor, ...)` moves the cursor, 6 rows at a time. Confirm (`0x40`): 11. Cancel (`0x10`): 20 | 11 or 20 |
| 11 | `0x800A1ED8` | Clears `0x800C2564` | 12 |
| 12 | `0x800A1EF0` | Asks to load the chosen save. Confirm: 13. Cancel: back to the list (10) | 13 or 10 |
| 13 | `0x800A1FD0` | Asks for `0x1000` bytes from offset `0x1000` of the save, into the save block `0x80084350` | 14 |
| 14 | `0x800A2074` | Runs the request. When it is done, checks the sum (below). Good: 100. Bad or error: 15 | 100 or 15 |
| 15 | `0x800A22B8` | Asks for `0x1000` bytes from offset 0 of the same save | 16 |
| 16 | `0x800A235C` | Runs the request and checks the sum. Good: 100. Bad or error: 17 | 100 or 17 |
| 17 | `0x800A25A8` | Message 4 (loading failed). A button (`0x50`): 20 | 20 |
| 20, 21 | `0x800A25FC` | Fade out, then wait | 22 |
| 22 | `0x800A2668` | DM state 7: back to the title menu | |
| 100 | `0x800A267C` | Fade out to white (`0x50000000`) | 101 |
| 101 | `0x800A26CC` | Waits for the fade, sets `0x800884C0 = 1` | 102 |
| default | `0x800A2700` | Copies 8 bytes from save block `+0xFE7` to `0x80088690` and 4 bytes from `+0xFE3` to `0x8008A718`. Then mode 3 (`0x800AFCA4`) | |

In states 4 to 17, when a card is pulled out or busy (status 3 or 1 in
some states), the code goes back to state 3 and polls again.

### The save list

State 5 compares the first 12 characters of each file name on card 1 with the
string at `0x8009D964` (`strncmp`, exe `0x80049FE0`). The string is the
product code of the US disc with the standard prefix of a US memory-card file
name. The index of each match goes into `0x800920A0[card * 15 + n]`, and the
count into `0x800C2714`. So the list shows only the saves of this game on the
US disc.

### The checksum

A save holds two copies of the save block: one at offset `0x1000` of the
file and one at offset 0. The code reads the copy at `0x1000` first.

The check (states 14 and 16): the sum of all bytes of the block but the
last, modulo 256, must equal the last byte. The size is the request
length (`0x8008D828`, `0x1000`). If the first copy fails, the code reads
the second copy. If both fail, it shows the message of a failed load.

Before the check, the code makes a string in `0x8008A858`: the template at
`0x8009D9BC` (23 bytes), with 20 bytes from save block `+0x1E` over its
start. This is the player's name as two-byte characters. It is the second
part of the save title, which the next save uses again ([`save.md`](save.md)).
It is not a file name (read in the matched C, 2026-12-21).

### Messages

`gLoadGameMessage` word 0 selects a message from the load tables
(`0x800B04A8`, `0x800B088E`). The subject of each is from the decoded
text.

| Number | Set in | Subject |
|---|---|---|
| 0 | states 0, 1, 4 | Checking the card |
| 1 | state 4, status 1 and no files | No card |
| 2 | state 4, status 2 | Reading failed |
| 3 | states 4 and 6 | No save of this game |
| 4 | state 17 | Loading failed |
| 5 | state 10 | Select a save |
| 6 | state 12 | Load this save? |
| 7 | states 14 and 16 | Loading, do not remove the card |

The draw code (`0x800A275C` on) calls DM `0x800A32A4`, which uses the
month names. **inferred**: the list shows a date for each save. The draw
code is not read in detail.

### Rules (measured)

- The game loads from memory card slot 1 only. Every request uses card
  0 (`0x8008D800[0] = 0`).
- Only files whose name starts with this disc's code are listed.
- The game keeps two copies of a save in one file and checks each one
  with an 8-bit sum. A bad first copy falls back to the second.
- When the card has no save of this game, the code polls it up to 4
  more times before it shows the message.
- A failed load goes back to the title menu, not to the list.
- A good load goes to mode 3 with the title item 0, so story state 0
  sends the player to the town map.

## The first scenes of a new game (0x800A35B4)

Story state 1. State word `0x800C25A0`. Jump table `0x8009DBF0`, 41
entries (states 0 to 40). Any value of 41 or more takes the default at
`0x800A554C`, which prints a debug line and sets story state 2 (load
`VS.X`).

On its start flag it:

- calls exe `0x80018BBC(4)`, `0x800187F4(0)` and DM `0x800A55F8`;
- clears `gDmVars` and the state;
- sets up four screen rectangles (exe `0x8001AF50`) and six sprites
  (exe `0x8001AE4C`);
- clears the whole save block (`0x80084350`, two times `0x1000` bytes).
  So a new game starts with an empty save;
- calls exe `0x8001A7B8(0)` and sets `0x800863A0 = 1`.

A line of dialogue is shown with DM `0x800A574C(table, ...)`. The line
is done when `0x800C2670 == -1`. **inferred** from the states that wait
for it.

| States | What they do |
|---|---|
| 0 | Unpacks three pictures from the file at `0x80160000` (exe `0x80016AE0` to `0x80120000`, then exe `0x8001AC08` to VRAM). Fade in |
| 1 | Draws the first picture. Goes on when a timer in `gDmVars` ends |
| 2 to 5 | A second picture fades in and moves (`rsin`, exe `0x800340D0`) |
| 6, 7 | Shows the first line table (`0x800B0B1C`, about the town). Waits for the line |
| 8 to 11 | Fade out, load portrait 0 (exe `Portrait_Load` `0x80019130`, in state 10), fade in to white. `Portrait_Load` unpacks four picture parts to VRAM. It does not change the music |
| 12 to 16 | A new picture moves in |
| 17 | Shows the greeting lines (`0x800B0B7C`) |
| 18 to 20 | Loads the picture of the name entry |
| 21 | The name entry, DM `0x800A5D00(1, 0x98, 0x18, 0x26, 0xA8)` (see below) |
| 22 to 24 | The picture moves out, a new one moves in |
| 25 | Shows the lines at `0x800B0CD8` |
| 26 | Fade out, also of the music (exe `Snd_FadeBgm` `0x8001A840`) |
| 27 | Waits for the fade |
| 28 | Loads portrait 4 (`Portrait_Load`) and starts new music (exe `Snd_LoadBgm` `0x800187F4(1)`, `Snd_PlayBgm` `0x8001A7B8(0)`). Loads the model of a dragon in slot 0 (below) |
| 29 to 31 | Shows the dragon (exe `0x80019E44`) |
| 32, 33 | Shows the lines at `0x800B0E20` |
| 34, 35 | A picture moves in |
| 36, 37 | The question before the battle (below) |
| 38 | Writes the two dragons of the first battle (below). Fade out |
| 39 | Last line. Waits for the fade, calls exe `Snd_StopBgm` (`0x8001A7F0`) |
| 40 | Sets up the battle (below) |

### The name entry (state 21)

`0x800A5D00` returns non-zero when the name is complete. Then the code:

1. Clears 10 s16 at save block `+0x200`, and copies the 10 codes of the
   name (`0x800C26B8`) there. **inferred**: the player's name. The
   dragon name of a record is at record `+0x04` ([`breeding.md`](breeding.md)),
   so `+0x200` is not a dragon record.
2. Copies the template `0x8009D9BC` to `0x8008A858`, then copies the string
   `gPlayerNameString` (`0x800C2698`) into it (`strcpy`, exe `0x80049ED0`).
3. Copies the two words at `gPlayerNameSums` (`0x800C2690`) to
   `0x80086360 + 0x44` and `+0x48`.

Step 2 makes the second part of the save title: the player's name as
two-byte characters. Step 3 gives the four hexadecimal characters of the
save file name ([`save.md`](save.md)). `NameEntry_Run` (`0x800A5D00`) writes
both. The two sums are of the name codes at the even and at the odd places,
and each keeps its low byte (read in the matched C, 2026-12-21).

### The dragon of the scene (state 28)

The code loads the model of slot 0 with exe `0x8001B06C(0, 0, 1)`: species
0, form 1. It then gives it weapon 2 and reflector 2 (exe
`0x800199AC(0, 2, 2)`). Species 0 is the first row of the species name
table. [`breeding.md`](breeding.md) calls it Saurian.

### The question before the battle (states 36 and 37)

`0x800C26D8` is a sub-state and `0x800C26DC` is the number of the
question.

1. Sub-state 0 resets the choice box (exe `0x8001ACAC`) and the cursor
   `0x800C254C`.
2. Sub-state 1 shows the line `0x800B12C4[question]` and a choice box
   (exe `0x8001A1E4`). The box label row is `0x800B1308[question]`. For
   questions 0 to 3 the box has 2 rows and up or down moves the cursor.
   From question 4 on, it has 1 row.
3. Confirm on row 0: sub-state 2 shows the answer line
   `0x800B12B0[question]`, and then the state goes on.
4. Confirm on row 1, or cancel (`0x10`) on questions 0 to 3: the
   question number goes up by 1, and the code asks again.

So the player can say "no" 4 times, and then has one answer only. The
battle always happens. The subject of the lines (from the decoded text):
the host offers to stop the fight, and at the end tells the player that
there is no choice.

### The first battle (states 38 and 40)

State 38 copies 8 bytes from `0x80086490` (`gOptionSets`, option set 0) to
`0x80088690` (`gOptions`). It then
writes fixed values into dragon record slot 0 of save block 0
(`0x80084350 + 0x320`, the player) and of save block 1 (`+0x1320`, the
opponent). The record offsets written are `0x02`, `0x3A`, `0x46`,
`0x60`, `0x62`, `0x64`, `0x6F`-`0x7A`, `0x7C` and `0x7E`. Other fields
stay 0 from the clear at the start, so the species byte `0x01` is 0.

Some values, in our own words (offsets from [`breeding.md`](breeding.md)):

| Field | Player | Opponent |
|---|---|---|
| HP (`0x3A`) | 160 | 420 |
| SPECIAL (`0x46`) | 184 | 440 |
| ATTACKS (`0x60`) | 4 | 99 |
| Type (`0x02`) | 1 (Aqua) | 0 (Fire) |
| Weapon (`0x6F`) | 2 | 56 |
| Reflector (`0x75`) | 2 | 36 |

**inferred**: the opponent is much stronger, so the first battle is a
scripted one. The battle result is not read by this function. The story
goes on to the `O1` scene after the battle whatever the result
([`modes.md`](modes.md), story state 3).

State 40 writes the battle block:

- `0x80084340`: `+0x00 = 1`, `+0x02 = 0`, `+0x04 = 0`, byte `+0x06 = 1`,
  `+0x08 = 0`, `+0x0A = 0`. CM writes a random stage number to `+0x06`,
  so **inferred**: stage 1. The 0 at `+0x02` is the battle mode: 0 is this
  first battle only ([`battle-systems.md`](battle-systems.md)).
- `0x8008A998`: words `+0x00`, `+0x04`, `+0x14` and `+0x18` to `+0x30`
  are 0. Words `+0x08` and `+0x0C` are 4.
- `0x800884C0 = 1`.

Then the default case sets story state 2, and the battle starts.

### Rules (measured)

- A new game clears the whole save block before the name entry.
- The player enters a name of 10 codes, which goes to save block
  `+0x200`.
- The first battle always happens. The player and opponent dragons have
  fixed values.

## Not done

- `0x800A0F84` (the card check before a new game) is matched and is not
  described here. Its rules: when the card has no room for a save, the
  player is asked whether to go on without one.
- The meaning of card statuses 1, 2, 3 and `+0x04 == 4`. The messages give the
  subjects only. The first word is the result of `MemCardExist`, and `+0x04`
  is the result of `MemCardAccept` (**inferred** from the order of the calls
  in `src/main/80018218.c`). The result codes of the library would give the
  meaning.
- The DM dialogue and picture helpers are named, but not described here:
  `NewGame_LoadPictures` `0x800A55F8`, `Dlg_DrawPages` `0x800A574C`,
  `NameEntry_Reset` `0x800A5B1C`, `Dlg_Reset` `0x800A6FA8`,
  `Dlg_DrawPageIcon` `0x800A6FD8` and `Dlg_AnimateFace` `0x800A7070`.
- The pictures and the timers of states 0 to 35, in detail.
- JP. The JP twins of these two functions are not in the JP map.

## For a matching try

### 0x800A1624 (load a game)

- 1587 instructions. Frame `0x68`. Saves `ra`, `fp`, `s7`-`s0`.
- Jump table `0x8009DA50` (DM `.rodata`), 102 entries. The switch is on
  `gDmSteps[0]` with `sltiu 0x66`.
- Callees: exe `0x80014A68` (fade) ×4, `0x8001AF98` (clear) ×2, `0x8001A624`,
  `0x80018218` ×8, `Snd_PlaySe` ×7, `strncmp`, `printf` (`0x8004A140`, debug
  print) ×9, `strcpy` ×5, `0x80019540` (list cursor), `Text_SetGlyphStyle` ×2,
  `Text_DrawGlyph` ×5, `0x8001AE4C` ×4, `GsSortSprite` (`0x80035610`) ×5,
  `0x8001AF50` ×2, `GsSortBoxFill` (`0x80035360`) ×2; DM `0x8009F30C`,
  `0x800A32A4`.
- The request block `0x8008D800` (11 words) is passed by value 8 times.
  Each call copies words 4 to 10 to the stack. Declare it as a struct of
  11 `s32` and pass it by value, as `src/job/dm/800A0F84.c` does.
- The 23-byte template copy is a struct copy with `lwl`/`lwr`
  (unaligned). It appears twice (states 14 and 16).
- The checksum loop and the request set-up appear twice (states 13-14
  and 15-16). They are probably one macro or two copies in the source.
- `$s7` is 0 for the whole function. It is the card number 0.
- Start from `src/job/dm/800A0F84.c` (the same card words, message words
  and draw tail) and `src/job/dm/800A32A4.c`.

### 0x800A35B4 (first scenes)

- 2065 instructions. Frame `0x60`. Saves `ra`, `fp`, `s7`-`s0`.
- Jump table `0x8009DBF0` (DM `.rodata`), 41 entries.
- Callees: DM `0x800A55F8`, `0x800A574C` ×7, `0x800A5B1C` ×2, `0x800A5D00` ×3,
  `0x800A6FA8` ×8, `0x800A6FD8` ×6, `0x800A7070` ×9; exe `0x80016AE0` (unpack)
  ×4, `0x8001AC08` ×4, `DrawSync` (`0x80046C6C`) ×4, `rsin` ×6, `0x800193DC`
  ×9, `0x80019E44` ×6, `0x8001A1E4`, `0x80014A68` ×6, `0x8001AE4C` ×17,
  `GsSortSprite` ×18, and the model set-up calls of state 28 (`0x800139F8`,
  `0x8001B06C`, `0x8001B034`, `0x800199AC`, `0x80019F28`, `0x80019B74`,
  `0x8001AFEC`).
- The record writes of state 38 use offsets from `0x80084350` directly
  (`0x35A`, `0x1366` and so on). Write them as fields of
  `gSave[p].rec[0]`, as `src/job/dm/8009DF50.c` does.
- State 40 has the same `0x8008A998` stores as `src/job/dm/8009DF50.c`.
- Start from `src/job/dm/8009DF50.c` and `src/job/o1/8009D748.c`
  (another scene function with a long switch).

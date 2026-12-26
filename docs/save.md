# Saving: the save file and its checksum

Status: **measured** 2026-12-20 on the US disc, from the disassembly of
`Save_Run` (`JOB/SM.X`, scene 8, US `0x800A82FC`-`0x800AACAF`,
`asm/us/job/sm/sm_text_ABE4.s`) and the matched C of the TM trade load
(`src/job/tm/8009E1E8.c`). Lines marked **inferred** or **guess** are not
measured. All addresses are US. The state-by-state flow is traced only in part
(see "Not done"). The names of the library functions are measured (2026-12-22,
PsyQ object signatures, [`sdk.md`](sdk.md)).

## Summary

- The save block `gSave` (`0x1000` bytes on US) is the memory card
  file itself. `Save_Run` fills its first `0x200` bytes with the card
  header and the icon, puts a checksum in the last byte, and writes all
  `0x1000` bytes from file offset 0. Then it writes the same block a second
  time, from file offset `0x1000`. So the file holds two copies. Measured on both discs
  with a card that the game wrote in PCSX-Redux (2026-12-23, `tools/native/card_record.lua`):
  each copy is the same as the save block, and its checksum is correct. The JP block has
  `0xD80` bytes, and its second copy also starts at `0x1000`.
- The checksum is the 8-bit sum of bytes `0x000` to `0xFFE`. It is in byte
  `0xFFF`. The TM and VM load code tests the same sum.
- A new file name is `BASLUS-00734` and five more characters. Four come
  from two sums of the player's name. The last is the first free one of
  `0` to `E`.

## The save block as a file

`0x800A8F4C`-`0x800A90D8` write the first `0x200` bytes:

| Offset | Size | Value | Source |
|---|---|---|---|
| `0x000` | 4 | the bytes `0x53`, `0x43`, `0x13`, `0x01` | constants |
| `0x004` | 27 | a Shift-JIS title prefix (the bytes are `0x82xx` pairs) | `0x8009D9F8` |
| after the prefix | | a title string, added with `strcat` (`0x80049DB0`) | `gSaveTitleName` (`0x8008A858`) |
| `0x044` | `0x1C` | zero (`bzero`, `0x80049C60`) | |
| `0x060` | `0x20` | 32 bytes | `0x800DD97C` |
| `0x080` | `0x80` | 128 bytes | `0x800DD9A8` (`0x800DD97C + 0x2C`) |
| `0x100` | `0x80` | 128 bytes | `0x800DDA68` |
| `0x180` | `0x80` | 128 bytes | `0x800DDB28` |
| `0x200`-`0xFFE` | | the game data | |
| `0xFFF` | 1 | the checksum | |

**inferred** from the standard PS1 memory card file format, which this
project has not measured: `0x53 0x43` is the "SC" magic, `0x13` says that
the icon has 3 frames, and `0x01` is the size in blocks. Then `0x060` is
the icon palette (16 colours of 2 bytes) and `0x080`, `0x100` and `0x180`
are the three icon frames (16 by 16 pixels, 4 bits each). The sizes agree
with this.

TM reads the title back from the save block for its debug print
(`src/job/tm/8009E1E8.c`, `gSaveTitleName` and `TM_TITLE_OFF`).

The setup of `Save_Run` (`0x800A84C0`-`0x800A8508`) also copies 8 bytes
from `0x80088690` to save offset `0xFE7` and 4 bytes from `0x8008A718` to
offset `0xFE3`. These 12 bytes are the options (read in the matched C,
2026-12-21). `LoadGame_Run` (DM `0x800A1624`) copies them back:

| Offset | Exe | Meaning |
|---|---|---|
| `0xFE3` | `gSoundOptions` `0x8008A718` | 4 bytes. Byte 1 is the music volume, byte 2 the sound volume and byte 3 the mono switch. No code that reads byte 0 was found |
| `0xFE7` | `gOptions` `0x80088690` | 8 bytes. Bytes 0 to 3 are the battle page of the option menu, and bytes 4 and 5 the button layout |

## The checksum

The code at `0x800A9418`-`0x800A9470` (and the same code at
`0x800A96BC`):

1. `gSaveSum` (one byte) = 0.
2. For each byte from offset 0 to `size - 2`, add it to `gSaveSum`. The
   size is the request size at `D_8008D828` (`gCardRequest + 0x28`), which is
   `0x1000`.
3. Store the sum at offset `size - 1`.
4. A debug print shows the sum two times (`"SUM:%d:%d\n"`, `0x8009DA3C`).

The sum is computed after the header is written, so it covers the header
too. The TM load (`src/job/tm/8009E1E8.c`, case 24) makes the same sum over
the first `size - 1` bytes and compares it with the last byte. JP uses a
block of `0xD80` bytes, and the JP checksum is at `0xD7F`. Measured on
JP: the matched C of `Save_Run` (JP `0x800A68EC`, round 15).

## The card request

`Save_Run` does not call the SDK card functions (`MemCard...`). It fills the
request struct `gCardRequest` and calls the exe card code `Card_Update` each
frame, as TM does:

| Field | Offset | Value for a save |
|---|---|---|
| port | `0x00` | `gSavePort` |
| file name | `0x04` | 28 bytes |
| buffer | `0x20` | `0x80084350` |
| file offset | `0x24` | 0, then `0x1000` for the second copy |
| size | `0x28` | `0x1000` |

Then it sets the command in `gCardPort[port].unk1C` (the port record is
`0x48` bytes). TM uses command 3 to read. `Save_Run` uses:

| Case | Name | Command | `unk24` | Debug print |
|---|---|---|---|---|
| The session record `0x80086360 + 0x40` is 0 | the name at `0x80086360 + 0x4C` | 2 | 0 | |
| `gSaveNeedsName` is 0 | the name at `0x80086360 + 0x4C` | 1 | 8 | `"NEW CONT\n"` |
| other | a new name (below) | 1 | 8 | `"NEW NEW\n"` |

The last-but-one column, `unk24`, is the start value of the result word of the
create and delete steps (8 is busy, 0 is done). `Card_Update` (`0x80018218`)
runs the commands (read in the matched C, 2026-12-21). It tests the card
first. Then its state is the command times 16. The test is `MemCardExist`
(`0x8004B86C`) for each command. The names of the calls are measured. What
each call does is **inferred** from its name:

| Command | What it does | Library call after the test |
|---|---|---|
| 1 | Make a new file, then write it (it goes on into command 2) | `MemCardCreateFile` |
| 2 | Write an existing file | `MemCardWriteFile`, then `MemCardAccept` if there was no error |
| 3 | Read | `MemCardReadFile` |
| 4 | Format the card | `MemCardFormat`, then `MemCardAccept` if the result is 0 |
| 5 | Accept the card | `MemCardAccept` |
| 7 | Delete a file | `MemCardDeleteFile`, then `MemCardAccept` if the result is 0 |
| 8 | Test the card | `MemCardAccept` |

The save messages (`0x800E4F44`-`0x800E5B64`) have
lines for both: overwrite the data, or save new data, and a line for a
missing load file. `0x80086360 + 0x4C` is the name of the file that was
loaded (TM reads it as `D_800863AC`, 0x68 bytes for each port).

## The new file name

`0x800A91DC`-`0x800A9408`:

1. Copy `"BASLUS-00734"` (`0x8009D9E8`) to a stack buffer.
2. Add four 1-character strings from `0x800E4884`, a table of 16 pointers
   to `"0"`-`"F"`: the high and low half of the byte at session offset
   `0x44`, then of the byte at offset `0x48`. So the name has the two bytes
   in hexadecimal.
3. For `k` from 0 to 14, add the character `k` (`"0"` to `"E"`). Compare the
   17 characters with the name of each file in the card directory (`gCardDir`,
   `strncmp` `0x80049FE0` with 17). Use the first name that no file has.

Session offsets `0x44` and `0x48` come from the player's name
(`gPlayerNameSums` `0x800C2690`). `NameEntry_Run` (DM `0x800A5D00`) adds the
name codes at the even places and at the odd places, and keeps the low byte
of each sum. DM `0x800A35B4` copies the sums in its state 21. Session offset
`0x40` (`D_800863A0`) is 1 while the game has no file. A new game sets it to
1. A load and a good save set it to 0.

The title suffix `gSaveTitleName` is the player's name as two-byte characters
(`gPlayerNameString` `0x800C2698`).

## The state machine

The state word is `gSaveStep`. The jump table `jtbl_8009DA58` has 101
entries. 30 of them are states: 0-13, 20, 21, 30-42 and 100. The others go
to `0x800AA360`. A second word `gSaveCardDone` holds the result of a card
step. `gSavePort` is the port.

Read so far:

| State | Address | What it does |
|---|---|---|
| setup | `0x800A8334` | Clear `D_8010D230[0..14]`, set the sprites, copy the 12 bytes to `0xFE3`, set both `gCardPort[n].unk1C` to 8, copy `D_800863A0` to `gSaveNeedsName` |
| 0 | `0x800A856C` | Put `gSaveNeedsName` back in `D_800863A0`, clear the request port |
| 5, 7, 9, 11, 13, 21, 35, 37, 39, 41 | | Call `Card_Update` and wait for the card |
| 7 | `0x800A8794` | Compare the names in the directory with the loaded file name (`D_800863AC`) and with `"BASLUS-00734"`. It has nine stores to the state word, and five of them store 0 |
| 10 | `0x800A8F4C` | Build the header, select the name and command, compute the checksum, and start the write |
| 11 | | Wait for the first write. No error goes to state 12. An error goes to state 30 |
| 12, 13 | `0x800A964C` | Write the same block again, with command 2 and file offset `0x1000`, and wait. No error goes to state 100. An error goes to state 30 |
| 20, 21 | | Format the card (command 4) and wait |
| 30 | `0x800A9AA4` | Show an error message |
| 31-39 | | List the files of this game (`gCardFileDirIndex` (`0x800920A0`)) by name, and select one |
| 40, 41 | | Delete the selected file (command 7). Then state 8 writes a new file |
| 42 | | Show a message after a file list that could not be read |
| 100 | `0x800AA32C` | Leave |

## What this means for a player

- One save is one card block.
- The game data starts at file offset `0x200`. Any tool that edits a save
  must also fix the byte at `0xFFF`: the sum of all other bytes, modulo
  256. The second copy at file offset `0x1000` needs the same edit, and its
  sum is at `0x1FFF`.
- A new save gets a new file. The game does not reuse a name that the card
  already has.

## The save block layout

This table collects what other docs and this trace have measured about the
`0x1000`-byte block at `0x80084350`. Offsets are US.

| Offset | Size | Meaning | Source |
|---|---|---|---|
| `0x000`-`0x1FF` | `0x200` | card header and icon | this doc |
| `0x224` | 4 | money | [`breeding.md`](breeding.md) |
| `0x228`, `0x22C`, `0x230`, `0x234` | | year, month, day, hour | [`breeding.md`](breeding.md) |
| `0x239` | 100 | weapon counts | [`names.md`](names.md), scene 3 |
| `0x29D` | 78 | reflector counts | [`names.md`](names.md), scene 4 |
| `0x320` | 18 × `0x82` | dragon records: slot 0 current, 1-16 the Biobank cells, 17 the Nursery | [`biobank.md`](biobank.md), [`breeding.md`](breeding.md) |
| `0xC4A` | 2 | flags: bit 0 the forest was visited, bit 4 the forest farewell was seen | [`forest.md`](forest.md), `src/job/sm/800B88F8.c` |
| `0xC4E` | 2 | flags: bits 0, 2, 4, 5 and 6 set by `Tournament_Run`, bit 3 opens the forest catch | [`forest.md`](forest.md) |
| `0xC54` | | the list of 16 champions | [`names.md`](names.md), scene 5 |
| `0xFD4` | 15 | trophy flags | [`names.md`](names.md), scene 5 |
| `0xFE3`-`0xFEE` | 12 | the options, copied in by `Save_Run` | this doc |
| `0xFFF` | 1 | checksum | this doc |

## A full card and a removed card

**Measured** 2026-12-26 on both discs, in PCSX-Redux and in the native program
(`native/tests/full-card-*.txt`, `full-saves-*.txt` and `card-out-*.txt`,
[`native-plan.md`](native-plan.md), "A full card, a removed card and the
refusals of the tournament"):

- **A full card with no save of this game.** The game tells that the card has
  no space, and goes back to the question. It does not change the card.
- **A full card with saves of this game.** The game shows a list of them, by
  the name of the player. The player selects one, and the game asks before it
  writes over it. The list shows 6 names at a time, and it moves.
- **No card at the start of a save.** The game tells that there is no card, and
  the player can try again.
- **A card that goes out during a save.** The game tells that the save failed,
  and the player can try again. A save after the card is back is a success.
- **After such a removal, one copy of the file is still good.** A removal in the
  first copy leaves the old save in the second copy. A removal in the second
  copy leaves the new save in the first copy. The game loads the file in the two
  cases. The checksum of the cut copy is wrong.

## Not done

- The per-state flow of `Save_Run`: which message each state shows, and
  the yes/no choices. The message tables
  are `0x800E4F44`-`0x800E5B64` ([`text.md`](text.md)).
- A JP section in this doc. The matched C of `Save_Run` shows the JP
  differences, and `drafts/notes/r15-jp-save.md` lists them: the pad
  masks, the exit, the file list, the options bytes and the card file
  name.

## For a matching try

| Item | Value |
|---|---|
| Size | `0x29B4` bytes, 2669 instructions (`nonmatching Save_Run, 0x29B4`) |
| Frame | `0xA0` bytes. Saves `$ra`, `$fp`, `$s7`-`$s0` at `0x9C` down to `0x78`. A 0x20-byte name buffer at `0x38` and a second at `0x58` |
| Jump table | `jtbl_8009DA58`, 101 entries, `sm_rodata_2D0.rodata.s` |
| Strings | `0x8009D9E8` `"BASLUS-00734"`, `0x8009D9F8` the title prefix (7 words), `0x8009DA1C`, `0x8009DA28`, `0x8009DA2C`, `0x8009DA30`, `0x8009DA3C`, `0x8009DA48` (debug formats) |

Callees: `Card_Update` (10), `printf` (`0x8004A140`, 11, the debug print),
`strcpy` (`0x80049ED0`, 8), `strncmp` (5), `strcat` (5), `strncat`
(`0x80049F60`), `bzero`, `Card_Sync` (`0x8001A624`), `Card_CountBlocks`
(`0x8001A654`), `Sprite_Set` (`0x8001AE4C`), `Menu_ResetChoiceBox`,
`Box_Set` (`0x8001AF50`), `Menu_DrawChoiceBox`, `GsSortSprite`
(`0x80035610`), `GsSortBoxFill` (`0x80035360`), `Text_DrawGlyph`,
`Text_SetGlyphStyle`, `Snd_PlaySe`, `Dlg_ResetText` (`0x800BF980`),
`Save_DrawFileInfo` (`0x800AACB0`), `Menu_MoveListCursor` (`0x80019540`).

Globals, with proposed C types: `gSaveStep` and `gSaveCardDone` (`s32`),
`gSavePort` (`s32`, port), `gSaveMessages` (`s32[4]`), `gSaveSum` (`u8`,
the sum), `gCardRequest` (the request struct `D_8008D800_t` of
`src/job/tm/8009E1E8.c`), `gCardPort` (`D_8008D770_t[2]` of the same file),
`gCardDir` (`Entry28[2][15]`), `gCardFileDirIndex` (a list of file indexes for
each port), `gSave` (the save block).

Siblings to start from: the TM load `src/job/tm/8009E1E8.c` has the same
request struct, the same command idiom and the same checksum loop. Its
comment explains why one `sum` variable serves both blocks. The VM twin is
`src/job/vm/8009E290.c`.

Odd things:

- The checksum is kept in a global byte (`gSaveSum`), not in a register.
  The loop loads and stores it on each byte. The C must add to the global.
- The header copies use `lwl`/`lwr` for the 4- and 8-byte copies to
  `0xFE3` and `0xFE7`: struct copies to unaligned offsets.

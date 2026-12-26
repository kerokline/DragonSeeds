# The text codec

Status: **measured** 2026-12-25 on both discs (US `SLUS_007.34`, JP
`SLPS_015.14`). A line that says **inferred** is not a measurement.

`tools/native/textcodec.py` changes the glyph codes of the game to text, and
changes the text back to the same codes. The data files of the native build
hold the text ([`native-data.md`](native-data.md), "Decisions"). For the
tables and their addresses, see [`text.md`](text.md).

```
python3 tools/native/textcodec.py selftest
python3 tools/native/textcodec.py check --version us
python3 tools/native/textcodec.py check --version jp
```

`selftest` needs no disc. `check` needs the builds of both discs, because a JP
text object is found from its US twin. If a build is missing, `check` prints
SKIPPED and the reason. Both commands exit with 1 if a test fails. They print
no text of the game.

## The contract

- `encode(decode(codes)) == codes`, for every sequence of 16-bit codes.
- `encode_bytes(decode_bytes(data)) == data`, for every sequence of bytes.
- `decode` accepts each 16-bit value, signed or not signed. There is no code
  that it cannot write.
- `encode` stops with `TextError` if the text is not correct. The error gives
  the position in the text.

The other direction is not a contract. A person can write a known code as an
escape, and `encode` accepts it. The next `decode` then writes the character.

## The syntax

| Text | Codes |
|---|---|
| One character of the map | The one code that has this character |
| `{1A2F}` | The code `0x1A2F`: always 4 digits, `0` to `9` and `A` to `F` |
| `{0}` | One code `0x0000` |
| `{0*12}` | 12 codes `0x0000` |
| `{nl}` | `0x2000` |
| `{nl:16}` | `0x5010`: `0x5000` plus the count |
| `{page}` | `0x4000` |
| `{page:16}` | `0x6010`: `0x6000` plus the count |
| `{wait-end}` | `0x1000` |
| `{end}` | `0x7000` |
| `{byte:2F}` | One last byte with no pair |

The full grammar:

```
text   = { item } [ "{byte:" HEX HEX "}" ]
item   = character | "{" HEX HEX HEX HEX "}"
       | "{0}" | "{0*" number "}"
       | "{nl}" | "{page}" | "{wait-end}" | "{end}"
       | "{nl:" count "}" | "{page:" count "}"
HEX    = "0".."9" | "A".."F"
number = 1 to 2097152, with no zero at the start
count  = 0 to 4095, with no zero at the start of a larger number
```

An example, which is not text of the game: `Red boat.{nl}Go!{04D5}{end}{0*3}`.
It gives 18 codes.

### Why no code is lost

1. Each code has one form only. All 65,536 forms are different.
2. A form is one character, or it starts with `{` and stops at the first `}`.
   No map has a brace. So the text divides into items in one way only.
3. A character can have one code only on a disc. The font has some characters
   two times. The second code stays an escape. For example, US `0x5DC` is `(`,
   and US `0x5A9` is `{05A9}`.
4. The end of the text has no special rule. The codes after `{end}` and the
   zeros at the end of an object are items too.

The module tests rules 2 and 3 when Python loads it. `selftest` tests rule 1
and random sequences, also after a JSON write and read.

### Odd lengths

A text object always has an even number of bytes on the two discs. For other
data, `decode_bytes` writes a last single byte as `{byte:2F}`. `encode` does
not accept this item, because a byte is not a code. A caller that has an array
asks `is_codec_shaped(size)` first. It is true for an integer element of 2
bytes. It does not tell that the array is text. The caller must know that from
the description of the object.

## The control codes

Bits 12 to 15 of a code are a control number. This is the function of each
number in the matched C:

| Codes | Text | `Dlg_DrawPages` (US `JOB/O1.X` `0x8009DF04`, `JOB/DM.X` `0x800A574C`) | `Text_DrawLines` (US `JOB/SM.X` `0x800BF9AC`) |
|---|---|---|---|
| `0x1000` | `{wait-end}` | The page ends. A button ends the text | The text ends |
| `0x2000` | `{nl}` | New line | New line |
| `0x4000` | `{page}` | The page ends. A button starts the next page | New line |
| `0x5000`-`0x5FFF` | `{nl:N}` | New line, with a pause count of N | New line |
| `0x6000`-`0x6FFF` | `{page:N}` | The page ends, with a pause count of N. A button starts the next page | New line |
| `0x7000` | `{end}` | The text ends with no button | The text ends |

- The pause count goes down by 1 in each frame. The function can load the
  count two times, because it reads the code again in an even frame. So the
  pause is not always N frames.
- The functions use bits 0 to 11 of the other control codes for no visible
  effect. So `0x2001` stays an escape, `{2001}`. No text object has such a code.
- `0x3000` is also a new line in the C. No text object has it, and it stays an
  escape.
- `0x6000`-`0x6FFF` are in the C only. No text object has one.

`Dlg_DrawText` (US `JOB/SM.X` `0x800BC434`) uses another convention. It has
rows of 19 codes on US and 13 on JP, and 3 rows make a page. Code 0 ends a
row, and the control numbers have no function. The names in the text do not
have codes: the caller gives the position of the player name and of a dragon
name. The other tables are records of a fixed width, and code 0 fills them.

**The text has one form for each code value, in all tables.** So `{0}` can be
the end of a row, the fill of a record or an empty glyph. The codec does not
say which one it is.

Code `0x2710` is the one conflict. `Dlg_DrawText` on JP draws a blank for it,
so its character is the wide space U+3000. `Dlg_DrawPages` reads the same value
as a new line. On JP all 57 of these codes are in `JOB/SM.X`, which does not
have `Dlg_DrawPages`.

## The code maps

The maps are the tables `US` and `JP` at the start of the module.

**The game names its characters.** The name entry has a grid of glyph codes and
a table of Shift-JIS strings for the same keys. The game copies the string when
it copies the code (`NameEntry_Run`, US `0x800A5D00`). So the disc itself gives
the character of each code in the grid.

| | US | JP |
|---|---|---|
| Grid pages, `JOB/DM.X` | `0x800AAF58` | `0x800A8C68` |
| Strings, `JOB/DM.X` | `0x800AAF64` | `0x800A8C74` |
| Grid pages, `JOB/SM.X` | `0x800DF5B4` | `0x800DC170` |
| Strings, `JOB/SM.X` | `0x800DF5C0` | `0x800DC17C` |
| Codes that agree with the map | 78 of 78 | 238 of 238 |

`check` compares the maps with these tables each time. It fails if it cannot
find them. Until 2026-12-25 it skipped them on a new build, because the grid
had a new name (`gNameGridPages`).

- **US** has 82 characters: the 78 codes of the grid, `:` `,` `%`, and the
  space. The font picture shows `:` (`0x5AD`), `,` (`0x5AF`) and `%` (`0x5FE`).
- **JP** has 1,263 characters: the 238 codes of the grid, the wide space, and
  1,024 characters from the font picture. Those are 994 kanji, 24 marks and 6
  narrow marks.

**The Unicode form.** US text uses ASCII letters, digits and marks, because
each glyph is 8 pixels wide. The Shift-JIS table gives wide forms, and `check`
changes them to narrow forms before it compares. JP text uses real kana, and
the wide forms of letters, digits and marks (`U+FF01` to `U+FFE5`). A JP
glyph below `0x500` has the width of a kana, and the wide form is the one in
the table of the game. The six marks `0x5A7`-`0x5AC` are 8 pixels wide, so
they have the ASCII form. No character changes in Unicode form NFC. Do not use NFKC or NFKD
on a data file: they change the wide forms, and then `encode` stops.

### Add a code to a map

1. Find the evidence: the table above, the font picture, or the C.
2. Add one row to `US` or `JP`: the first code, then the characters in order.
3. Run `selftest`, then `check` for the disc.

A new row cannot break the contract. The module stops when Python loads it if
the code or the character is there already. It also stops for a brace, a
control character or a character that is not stable in NFC.

A new row changes the text that `decode` writes. Old text with the escape stays
correct.

## The measured coverage

A unit is one 16-bit code. "Known" is a character or a named control code.
Code 0 is known. The last column does not count code 0, so it tells more.

| US | Text objects | Units | Zeros | Known | Escapes | Known, no zeros | Failures |
|---|---|---|---|---|---|---|---|
| CM | 13 | 7,414 | 2,747 | 100.00% | 0.00% | 100.00% | 0 |
| DM | 32 | 9,094 | 3,062 | 99.93% | 0.07% | 99.90% | 0 |
| O1 | 1 | 294 | 1 | 100.00% | 0.00% | 100.00% | 0 |
| SM | 614 | 85,800 | 43,886 | 99.95% | 0.05% | 99.90% | 0 |
| TM | 30 | 3,608 | 1,279 | 99.92% | 0.08% | 99.87% | 0 |
| VM | 36 | 3,756 | 1,333 | 99.92% | 0.08% | 99.88% | 0 |
| **Total** | **726** | **109,966** | **52,308** | **99.95%** | **0.05%** | **99.91%** | **0** |

| JP | Text objects | Units | Zeros | Known | Escapes | Known, no zeros | Failures |
|---|---|---|---|---|---|---|---|
| CM | 13 | 4,588 | 937 | 100.00% | 0.00% | 100.00% | 0 |
| DM | 31 | 5,854 | 1,136 | 99.83% | 0.17% | 99.79% | 0 |
| O1 | 1 | 236 | 1 | 100.00% | 0.00% | 100.00% | 0 |
| SM | 617 | 56,838 | 25,999 | 99.96% | 0.04% | 99.93% | 0 |
| TM | 30 | 2,280 | 529 | 100.00% | 0.00% | 100.00% | 0 |
| VM | 36 | 2,398 | 580 | 100.00% | 0.00% | 100.00% | 0 |
| **Total** | **728** | **72,194** | **29,182** | **99.96%** | **0.04%** | **99.93%** | **0** |

Before the font picture was read, 92.69% of the JP units were known, and
87.74% with no zeros.

The exe and `JOB/VS.X` have no text object.

**All data, text or not.** `check` also tests each object of `.data` and
`.rodata` in all eight images, with the library data. US has 2,509 objects
(644,485 bytes) and JP has 2,490 (568,826 bytes). 15 objects on US and 14 on JP
have an odd length. There are no failures.

**How the tool finds text.** On US it uses the content of the object, and the
runs of codes that `glyphtext.py` finds. On JP it uses the US twin: the same
name, or the same place in a table of pointers. A JP object with no twin is
tested by its content. The library data is not text. The count of objects can
have an error of a few, but the test of all data does not use it.

The lists of `datamap.py` were compared with this. Each US text object of
`datamap.py` is in the count. The count has 16 more on US, most with control
codes, which `datamap.py` does not know. On JP, `datamap.py` marks some objects
as text whose US twins are numbers. They are not in the count, but they are in
the test of all data.

## The kanji of JP

The JP text has 848 different codes, without code 0. Before 2026-12-25, 604 of
them were escapes, 5,274 times. Now 10 are, 32 times:

| Codes | Different codes | Times | What they are |
|---|---|---|---|
| `0x4D5`, `0x4D6` | 2 | 14 | The arrow keys of the name entry |
| `0x50C`-`0x5A6` | 8 | 18 | Narrow kana. The wide kana have the characters |

`0x001` is the Japanese comma, and `0x015` is the three dots. These two were 481
of the escapes.

**The font picture** is entries 0 to 2 of `DT/D0.DAT` on each disc
([`dt-files.md`](dt-files.md)). `Title_Load` (US `JOB/DM.X` `0x8009DD84`)
unpacks them, and `Text_LoadFont` (US `0x8001B710`) sends them to VRAM. Each
picture has two pages of glyphs in the same bits, and a palette for each page.
The first two pictures have 512 glyphs each, and they are the same on both discs.
The third picture has `0x400`-`0x4FF`, and the narrow glyphs from `0x500`. It is
different: US has more narrow glyphs from `0x5AD`.

`python tools/dt_files.py font DISC --out build/dt/font-jp` writes the glyphs, 64
codes in one sheet.

**How the map was made and checked:**

1. A reader looked at each glyph in the sheets, and wrote the character (**read**).
2. A script compared each kanji glyph with the MS Gothic font of Windows, at five
   sizes. For 721 of the 994 kanji, the character of the map was the best of 6,381
   characters. The other glyphs were looked at again at a larger size. The font of
   the game has 11 by 11 pixels, so many kanji have a simpler form.
3. The JP text was decoded. For each of the 594 new codes that the text uses, one
   or two places were read. Each kanji makes a Japanese word there.

Point 3 is the strongest. The other 430 codes are not in the text, so only points 1
and 2 support them. For 92 of those kanji, only point 1 does. If a word looks wrong
in new text, look at these first.

**Codes that stay escapes on purpose:**

| Code | Why |
|---|---|
| `0x016` | A second circle. The text uses `0x46F` |
| `0x220` | A second form of the kanji at `0x494`. The text uses `0x494` |
| `0x2E9` | The same glyph, pixel for pixel, as `0x3AE` |
| `0x020`, `0x471` | A drop, and a triangle in a circle. No sure character |
| `0x0AE` | An empty glyph |
| `0x0AC`, `0x0AF`, `0x0F1`, `0x100`, `0x102`, `0x103`, `0x443`-`0x446`, `0x4FB`-`0x4FF` | A box with a line: no glyph |
| `0x4D5`, `0x4D6` | The arrow keys. US has the same two escapes |
| `0x500`-`0x5A6` | Narrow kana, and boxes |

**The order of the kanji.** The kanji are in the order of a Japanese school list
(**inferred** from the readings, not compared with a published list):

| Codes | Glyphs |
|---|---|
| `0x106`-`0x1AF` | Some of grade 1, then grade 2 |
| `0x1B0`-`0x272` | Grade 3 |
| `0x273`-`0x335` | Grade 4 |
| `0x336`-`0x3E9` | Grade 5 |
| `0x3EA`-`0x427` | Some of grade 6 |
| `0x429`-`0x45F` | The other kanji of grade 1, with the numbers |
| `0x460`-`0x4FA` | Kanji and symbols in no order |

In this order, `0x2E9` is at the place of another kanji (`U+5074`) that looks almost
the same. So the font probably has an error there (**guess**). No text uses the code.

## What is not known

- **The meaning of some of the 14 US codes that stay escapes** (53 times). Codes
  `0x5A8`-`0x5AA` are a second `.`, `(` and `)` in the font picture. `0x5FF` is
  an empty glyph, and `glyphtext.py` prints it as a space. `0x4D5` and `0x4D6`
  are the arrow keys of the name entry. Some of the others are numbers, or a
  half of an address, in an object that also has text.
- **Glyph codes in the C.** Many functions give a constant code to
  `Text_DrawGlyph`. These codes are not in the data, and the codec does not
  see them.
- **Text in pictures.** The codec does not see it. Many labels, the prologue and
  the ending are pictures ([`dt-files.md`](dt-files.md)). `Text_DrawNumber` draws
  digits as sprites.
- **ASCII and Shift-JIS strings.** The codec is not for them.
- **Other fonts.** The five files of `DT/` that hold the font have the same one
  ([`dt-files.md`](dt-files.md)). The other files were not searched for a
  different font.

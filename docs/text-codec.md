# The text codec

Status: **measured** 2026-12-22 on both discs (US `SLUS_007.34`, JP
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

`check` compares the maps with these tables each time.

- **US** has 82 characters: the 78 codes of the grid, `:` `,` `%`, and the
  space. The font picture shows `:` (`0x5AD`), `,` (`0x5AF`) and `%` (`0x5FE`).
- **JP** has 239 characters: the 238 codes of the grid and the wide space. They
  are 160 kana, 62 letters and digits, and 16 marks. All other JP codes are escapes.

**The Unicode form.** US text uses ASCII letters, digits and marks, because
each glyph is 8 pixels wide. The Shift-JIS table gives wide forms, and `check`
changes them to narrow forms before it compares. JP text uses real kana, and
the wide forms of letters, digits and marks (`U+FF01` to `U+FFE5`). Each JP
glyph has the width of a kana, and the wide form is the one in the table of
the game. No character changes in Unicode form NFC. Do not use NFKC or NFKD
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
| CM | 11 | 7,414 | 2,747 | 100.00% | 0.00% | 100.00% | 0 |
| DM | 30 | 9,094 | 3,062 | 99.93% | 0.07% | 99.90% | 0 |
| O1 | 1 | 294 | 1 | 100.00% | 0.00% | 100.00% | 0 |
| SM | 614 | 85,812 | 43,888 | 99.94% | 0.06% | 99.88% | 0 |
| TM | 29 | 2,684 | 1,015 | 99.66% | 0.34% | 99.46% | 0 |
| VM | 36 | 3,766 | 1,337 | 99.76% | 0.24% | 99.63% | 0 |
| **Total** | **721** | **109,064** | **52,050** | **99.93%** | **0.07%** | **99.87%** | **0** |

| JP | Text objects | Units | Zeros | Known | Escapes | Known, no zeros | Failures |
|---|---|---|---|---|---|---|---|
| CM | 11 | 4,588 | 937 | 98.76% | 1.24% | 98.44% | 0 |
| DM | 31 | 5,854 | 1,136 | 97.10% | 2.90% | 96.40% | 0 |
| O1 | 1 | 236 | 1 | 85.59% | 14.41% | 85.53% | 0 |
| SM | 615 | 56,532 | 25,793 | 91.49% | 8.51% | 84.36% | 0 |
| TM | 29 | 1,666 | 465 | 95.02% | 4.98% | 93.09% | 0 |
| VM | 36 | 2,408 | 584 | 96.18% | 3.82% | 94.96% | 0 |
| **Total** | **723** | **71,284** | **28,916** | **92.64%** | **7.36%** | **87.62%** | **0** |

The exe and `JOB/VS.X` have no text object.

**All data, text or not.** `check` also tests each object of `.data` and
`.rodata` in all eight images, with the library data. US has 2,482 objects
(644,637 bytes) and JP has 2,479 (568,939 bytes). 3 objects on each disc have
an odd length. There are no failures.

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

## The other JP codes

The JP text has 853 different codes, without code 0. The map or the control
codes know 244 of them. The other 609 come 5,245 times:

| Codes | Different codes | Times |
|---|---|---|
| `0x001`-`0x020`, marks | 6 | 506 |
| `0x106`-`0x4FA`, most are kanji | 586 | 4,701 |
| Others | 17 | 38 |

**The font picture is found.** It is entries 0 to 2 of `DT/D0.DAT` on each
disc. `Title_Load` (US `JOB/DM.X` `0x8009DD84`) unpacks them, and
`Text_LoadFont` (US `0x8001B710`) sends them to VRAM. Each of the first two
pictures has 512 glyphs in two colour planes. These two are the same on both
discs. The third picture has `0x400`-`0x4FF`, and the narrow glyphs from
`0x500`. It is different: US has more narrow glyphs from `0x5AD`.

**The kanji are in the order of the Japanese school list** (**inferred**, read
by eye in the picture, not compared with a published list):

| Codes | Glyphs |
|---|---|
| `0x106`-`0x1AF` | Some of grade 1, then grade 2 |
| `0x1B0`-`0x272` | Grade 3 |
| `0x273`-`0x335` | Grade 4 |
| `0x336`-`0x3E9` | Grade 5 |
| `0x3EA`-`0x427` | Some of grade 6 |
| `0x429`-`0x45F` | The other kanji of grade 1, with the numbers |
| `0x460`-`0x4FA` | Kanji and symbols in no order |

This is not the order of Shift-JIS or Unicode, so no formula gives the map. The
fastest way to more coverage is to read the font picture, with the school list
as a second source. Two codes, `0x001` and `0x015`, are 481 of the 5,245
escapes. At least one kanji has two codes, so one of them must stay an escape.

## What is not known

- **The meaning of 25 US codes that stay escapes** (75 times). Codes
  `0x5A8`-`0x5AA` are a second `.`, `(` and `)` in the font picture. `0x5FF` is
  an empty glyph, and `glyphtext.py` prints it as a space. `0x4D5` and `0x4D6`
  are the arrow keys of the name entry. Some of the others are numbers, or a
  half of an address, in an object that also has text.
- **Glyph codes in the C.** Many functions give a constant code to
  `Text_DrawGlyph`. These codes are not in the data, and the codec does not
  see them.
- **Text in pictures.** Some words can be in pictures and not in codes. This
  work did not look for them. `Text_DrawNumber` draws digits as sprites.
- **ASCII and Shift-JIS strings.** The codec is not for them.
- **The font in the other files.** Other modes load a font too. Only the font
  in `DT/D0.DAT` was read.

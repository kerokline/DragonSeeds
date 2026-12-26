# Text tables and what they tell us

The code maps that the tools use are in `tools/native/textcodec.py`
([`text-codec.md`](text-codec.md), 2026-12-22). The name-entry grid of the
game has a Shift-JIS table beside it, and the maps agree with it for all 78
US codes and 238 JP codes. Where this doc and the codec disagree, the codec
is newer.

Status: **measured** 2026-12-20, US disc, unless a line says otherwise.
Commands, after `make` has made `build/us/`:

```
python tools/glyphtext.py --all build/us/baserom/JOB --out build/us/text
python tools/textxref.py sm
```

The first command writes game text. Its output stays in `build/`. This doc
gives addresses and says what a table is about. It does not quote a table.

## Format

- The text is 16-bit glyph codes in the overlays ([`discs.md`](discs.md)).
  Most tables are in `.data`. `JOB/SM.X` also has three in `.rodata`.
- `0x0000` fills a record to its fixed width. `0x0FA0` is a space: the
  draw routines (exe `0x8001B490`, `0x8001B7A4`) draw nothing for it.
- Dialogue is a set of lines. Each line is one record, and a table of
  pointers in `.data` after the lines gives the start of each line.
- The exe routine `0x8001B5A4` makes the sprite for a code. For a code
  from `0x500` the glyph is 8 pixels wide, 32 glyphs in a row, on texture
  page `0x0E`.

## The US code map

| Codes | Glyphs | How we know |
|---|---|---|
| `0x5B6`-`0x5BF` | `0` to `9` | measured: the name-entry grid, and numbered names |
| `0x5C0`-`0x5D9` | `A` to `Z` | measured: the name-entry grid (DM `0x800AAEA4`, SM `0x800DF500`) holds 26 codes in order, and the decoded tables read as English |
| `0x5E0`-`0x5F9` | `a` to `z` | measured: the same |
| `0x5AD` `0x5AE` `0x5AF` `0x5B0` `0x5B1` `0x5B2` | `:` `'` `,` `.` `!` `?` | inferred from the words around each code |
| `0x5B4` `0x5DF` `0x5FE` `0x5FF` | `"` `-` `%` and a space | inferred from the words around each code |
| `0x5B3` `0x5B5` `0x5DB`-`0x5DE` `0x5FA`-`0x5FD` | not known | in the name-entry grid only, or in a few places |
| `0x5A8`-`0x5AA` | `.` `(` `)`, second glyphs of these characters | read from the font picture (2026-12-22, [`text-codec.md`](text-codec.md)). The codec keeps them as escapes, because one character has one code |
| `0x564`, `0x568` | not known | in stat panels only |

To check the inferred rows, find the font picture that the game loads to
texture page `0x0E`, and look at the glyphs. `tools/dt_files.py font` writes them
([`dt-files.md`](dt-files.md)).

## The JP code map

Status: **measured** 2026-12-21, JP disc. The source is the name-entry
grid of `JOB/DM.X`, at file offset `0xCF14` (`0x800A8A4C`). It holds the
codes of each page in the order of the kana table, then `A` to `Z`, `a`
to `z` and `0` to `9`. `glyphtext.py` knows the US codes
only, and `native/textcodec.py` decodes the text of both discs.

| Codes | Glyphs | Rule |
|---|---|---|
| `0x00F` | The long-vowel mark | It is the last key of each kana page |
| `0x021`-`0x02A` | `0` to `9` | In order |
| `0x02B`-`0x044` | `A` to `Z` | In order |
| `0x045`-`0x05E` | `a` to `z` | In order |
| `0x05F`-`0x0B1` | Hiragana, 83 codes | The order of Unicode from `U+3041`: `code - 0x05F + 0x3041` |
| `0x0B2`-`0x0F0` | Katakana, first part | `code - 0x0B2 + 0x30A1` |
| `0x0F1` | an empty box glyph | read from the font picture (2026-12-22, [`text-codec.md`](text-codec.md)). The grid does not have it. It is between the codes of MI and MU |
| `0x0F2`-`0x105` | Katakana, second part | `code - 0x0B3 + 0x30A1`. So `0x105` is the N kana |

The check: the words of the first name list of the name check
([`breeding.md`](breeding.md), "The eight name lists") come two times,
one time in each kana set. Each pair decodes to the same word with this
map.

The other JP codes (`0x001`-`0x020`, `0x106`-`0x4FA`) are marks and kanji.
They were read from the font picture (2026-12-25). The map and its proof are
in [`text-codec.md`](text-codec.md), "The kanji of JP". `0x4D5` and `0x4D6`
are the arrow keys at the end of each kana page.

## What each overlay is

Status: **inferred** from the subject of each overlay's text tables. The
mode that loads each file is now measured on US ([`modes.md`](modes.md)),
and it agrees with this table.

| File | Text tables | Subject of the text | So the overlay is probably |
|---|---|---|---|
| `DM.X` | 72 | Memory-card check and load, the name-entry grid, and the lines of the first scenes of a new game | Start of game: load, new game, intro |
| `O1.X` | 21 | The lines of one story scene | A story scene |
| `SM.X` | 78 | The lines of each place in the town, the save messages, and all name tables | The town: all single-player places |
| `CM.X` | 6 | Memory cards, "select a dragon", "ready" | A two-player team battle setup |
| `TM.X` | 8 | Two memory cards, a trade amount, save | Two-player trade |
| `VM.X` | 8 | Two memory cards, a wager, weapon checks, rematch, save | Two-player battle setup, with a wager |
| `VS.X` | 0 | None | The 3D battle (measured: [`battle.md`](battle.md)) |

## Name tables that many overlays share

Each overlay has its own copy. The same data is at these addresses:

| Table | Codes | CM | DM | SM | TM | VM |
|---|---|---|---|---|---|---|
| Attribute names, then weapon and reflector names | 2159 | `0x800A1B00` | `0x800A954C` | `0x800DDBA8`, `0x800F6DF4`, `0x800FB54C` | `0x800A6214` | `0x800A86FC` |
| Species names, each with an A form and a B form | 354 | `0x800A3458` | | `0x800DF9F8` | `0x800A7B6C` | `0x800AA054` |
| Names of the 464 dragons of the fixed list: the wild dragons of the forest in SM ([`forest.md`](forest.md)) and the team roster in CM ([`two-player.md`](two-player.md)). The DM copy is read only by the dragon viewer `Debug_ViewDragons` (DM `0x800A06CC`) | 4635 | `0x800A37A8` | `0x800AB424` | `0x800DFD50` | | |
| Month names | 107 | | `0x800B0A14` | `0x800E4CD8` | `0x800A807C` | `0x800AA58C` |

SM has three copies of the gear names. This fits three source files that
each include one header.

## SM: tables and the functions that use them

`textxref.py sm` gives the functions. "Use" means that the function forms
an address in the table, or in the pointer table of its lines. The
subject is from reading the decoded table. A table can hold the lines of
two places, so a row is a lead, not a proof.

| Table (US) | Subject | Functions (US) |
|---|---|---|
| `0x8009E13C` (.rodata) | The words for breeding phrases | `0x800CD6C4` |
| `0x8009F248` (.rodata) | A list of words that the name check knows: rude words, names of people, companies and heroes | none found by the scan |
| `0x8009FBA8` (.rodata) | Three attribute names | `0x800D1F18` |
| `0x800E45D0` | Growth-stage names | `0x800A18AC` |
| `0x800E472C`, `0x800E4DC8` | Labels of the dragon status panel and the rank panel | `0x800A1E58`, `0x800A24F4`, `0x800A32D4`, `0x800A6804`, `0x800B816C` |
| `0x800E4CD8` | Month names: the calendar | `0x800A0040`, `0x800A6804`, `0x800A7800`, `0x800AACB0` |
| `0x800E4F44`-`0x800E5B64` | Save and memory-card messages | `0x800A82FC` |
| `0x800E5BCC`-`0x800EA2EC` | The wager-battle place: owner and opponent lines | `0x800AAFC0`, `0x800ADDCC` |
| `0x800EA8F4`-`0x800F0044` | The tournament: host, divisions and ranks, champion lines | `0x800ADF18` |
| `0x800F1390`-`0x800F35A0` | The forest: release a dragon, get a wild dragon | `0x800B5EDC`, `0x800B88F8` |
| `0x800F37BC`-`0x800F6668` | The Training Center: host, three programs, results | `0x800B8EF0` |
| `0x800F6DF4`-`0x800F88F4` | Gear names and the labels of the gear panel | `0x800C4228`, `0x800C490C` |
| `0x800F89D4`-`0x800FAFD8` | The weapon shop | `0x800BFF48`, `0x800C0E80`, `0x800C1160`, `0x800C1448`, `0x800C1744`, `0x800C19D4`, `0x800C1D68`, `0x800C2A50`, `0x800C3144`, `0x800C37BC` |
| `0x800FB54C`, `0x800FCEA8` | Gear names and item names | `0x800CA994`, `0x800CAC94` |
| `0x800FCFC4`-`0x80100984` | The junk shop: items, trophies, item effects | `0x800C566C`, `0x800C6390`, `0x800C6A84`, `0x800C70E0`, `0x800C73E8`, `0x800C78C8`, `0x800C7AFC`, `0x800C7BFC`, `0x800C8AEC`, `0x800C8E8C`, `0x800C9444`, `0x800C9A44`, `0x800CA080`, `0x800CA510` |
| `0x80100CE0`, `0x801014F0` | The Clone Lab: host and explanation | `0x800CB2AC`, `0x800CBDB8`, `0x800CC11C`, `0x800CC338`, `0x800CC870`, `0x800CCA68`, `0x800CCD78`, `0x800CD150` |
| `0x80103484` | Breeding: make a phrase from the words | `0x800CD6C4`, `0x800CE514` |
| `0x80104050` | Name a dragon: the host's opinion of the name | `0x800CE924` |
| `0x80106604`-`0x80108E18` | The Nursery | `0x800D1228`, `0x800D1584`, `0x800D189C`, `0x800D1F18`, `0x800D3F18` |
| `0x80109658`, `0x8010AD20` | The Biobank (dragon storage) | `0x800CF620`, `0x800CF904`, `0x800CFCA4` |
| `0x8010AE68` | Instructions for the training minigames | `0x800D6690`, `0x800D71EC`, `0x800DB6F4` |

The SM functions are in the order of the tables. So the source files of
SM are probably in this order too: status panels, calendar, save, wager
battles, tournament, forest, training, weapon shop, junk shop, Clone Lab,
breeding, naming, Biobank, Nursery, minigames.

## Other overlays

| File | Table (US) | Subject | Functions (US) |
|---|---|---|---|
| DM | `0x800AAEA4` | Name-entry grid | `0x800A5D00` (confirms the round-3 lead) |
| DM | `0x800B0128` | Memory-card check at the start | `0x800A0F84` |
| DM | `0x800B04A8`-`0x800B0A14` | Load a game | `0x800A1624`, `0x800A32A4` |
| DM | `0x800B0B1C`-`0x800B12A0` | Lines of the first scenes | `0x800A35B4` |
| O1 | `0x8009E460`-`0x8009E68E` | Lines of one story scene | `0x8009D748` |
| CM | `0x800A8038`-`0x800A8304` | Team-battle setup | `0x8009D950`, `0x8009DF18`, `0x8009F830`, `0x800A03D8`, `0x800A0D18` |
| TM | `0x800A8308`-`0x800A8A84` | Trade | `0x8009DB38`, `0x8009E1E8`, `0x800A09C8`, `0x800A0E18`, `0x800A20F8`, `0x800A2F60`, `0x800A35E8`, `0x800A55A0`, `0x800A58EC`, `0x800A5B94` |
| VM | `0x800AA820`-`0x800AAF4C` | Battle setup with a wager | `0x8009DB30`, `0x8009E290`, `0x800A0D88`, `0x800A195C`, `0x800A45D0`, `0x800A577C`, `0x800A595C`, `0x800A5FB4`, `0x800A7CC8`, `0x800A8014` |

## Limits

- The scan pairs `lui` with a later instruction in one function. It
  misses an address that comes from a register argument or from `$gp`.
- A function that only draws a line it gets from its caller has no
  table address. Follow the callers to find it.
- The JP tables are not done. The JP code map above covers kana, letters
  and digits only. The JP twin of each function is in the region maps, so
  a name that is found on US serves JP too.

## Next

1. Name the functions and tables above. Put each name in the US symbol
   file and its JP twin in the region map, and run `make` for both discs.
2. Read the breeding code (`0x800CD6C4`, `0x800CE514`) and the name check
   (`0x800CE924`): they index the two word lists, so they give the layout
   of the dragon record.
3. Done: [`modes.md`](modes.md) has the mode that loads each overlay.

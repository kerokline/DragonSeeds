# The files of DT/

Status: **measured** 2026-12-25 on both discs (US `SLUS_007.34`, JP `SLPS_015.14`) with
`tools/dt_files.py`. What a picture shows is **read** by eye from the unpacked pictures.

The 26 files of `DT/` hold the pictures of the menus, the scenes and the font. They hold no text as
codes or strings: each entry is a TIM picture or a TMD model. But many pictures have words in them.

```
python tools/dt_files.py ls      "inputs/discs/Dragon Seeds (USA).cue"
python tools/dt_files.py compare "inputs/discs/Dragon Seeds (USA).cue" "inputs/discs/<JP name>.cue"
python tools/dt_files.py unpack  "inputs/discs/Dragon Seeds (USA).cue" --out build/dt/us
python tools/dt_files.py font    "inputs/discs/<JP name>.cue" --out build/dt/font-jp
python3 tools/dt_files.py prove  "inputs/discs/Dragon Seeds (USA).cue" --cc gcc
```

The pictures are game data. Write them to `build/` only.

## The format

Each of the 26 files is an archive. All numbers are 4-byte words.

1. The count of the entries.
2. One offset for each entry, from the start of the file.
3. One more offset: the size of the file.
4. The entries. Each entry is the size of its packed bytes, then the LZSS stream. Zero bytes fill
   it to a limit of 4 bytes.

`ls` stops at a byte that this list does not explain. It finishes on both discs: US has 547 entries
and JP has 543. Each entry is a TIM or a TMD of the correct size
([`battle-files.md`](battle-files.md) has the rules).

**The proof of the decoder.** `prove` compiles the matched C of the game (`Lzss_Decode` US `0x80016AE0`
and `Lzss_DecodeAll` US `0x80016E48`) for the host. It unpacks each entry of `CD/` and `DT/` with that C,
and compares the bytes with the Python decoder. There are no differences in the 3,045 blocks of US
(48,084,264 bytes) and the 3,041 blocks of JP (48,018,984 bytes).

## The 11 files that are different

The other 15 files are the same on both discs. In the 11 files, only the entries below are different.
All of them are TIM pictures. Many entries are in more than one file, so there are 26 different
pictures here. A size is the unpacked size in bytes. A hash is the first 10 digits of the SHA-1 of
the unpacked entry: `compare` prints all of it.

| File and entry | US | JP | What it shows |
|---|---|---|---|
| `AK` 0 | 32960, 256 x 256, `85313b621d` | 32960, 256 x 256, `f5a362fea8` | The muscle game: numbers and units. **Words** |
| `C0` 2, `D0` 2, `G0` 2, `S2` 2, `V0` 2 | 32736, 256 x 255, `486136e68c` | 32736, 256 x 255, `8624a36ec7` | The third picture of the font. **Glyphs** |
| `C0` 3, `V0` 3 | 26112, 240 x 216, `3b77512fa5` | 26112, 240 x 216, `46c1bd5100` | The buttons of the two-player modes. **Words** |
| `C0` 5, `D0` 5, `V0` 5 | 18208, 184 x 192, `327ddbde0d` | 14528, 184 x 152, `4163d264c3` | The buttons of the title menu. **Words** |
| `C0` 6, `D0` 6, `G0` 3, `S2` 3, `V0` 6 | 30816, 256 x 240, `41cdc54803` | 30816, 256 x 240, `17deb2e7c9` | The labels of the panels. **Words** |
| `D0` 3 | 10784, 256 x 40, `6c2f47cb2a` | 21024, 256 x 80, `231a6f038a` | The logo. JP has a subtitle. **Words** |
| `D0` 15 | 30784, 256 x 240, `4602256f20` | 30784, 256 x 240, `53e8a49491` | The prologue, part 1. **Words** |
| `D0` 16 | 30784, 256 x 240, `3dd2bba340` | 30784, 256 x 240, `e4a88de148` | The prologue, part 2. **Words** |
| `D0` 17 | 30784, 256 x 240, `6bda14d16c` | 30784, 256 x 240, `cb9cca98aa` | The prologue, part 3. **Words** |
| `D0` 18 | 15424, 256 x 120, `1402ccc1bb` | 18496, 256 x 144, `66162c72b9` | The prologue, part 4. **Words** |
| `D0` 20, `S100` 2 | 30944, 256 x 240, `c0d46b7d28` | 24800, 256 x 192, `8b95794bc6` | The labels of the options and of the battle. **Words** |
| `D0` 21, `S100` 3 | 11328, 176 x 128, `13fe9d0300` | none | The controller, button types 1 and 2. **Words** |
| `D0` 22, `S100` 4 | 11328, 176 x 128, `f8b02d9af9` | none | The controller, button types 3 and 4. **Words** |
| `END` 2 | 21568, 256 x 168, `749e6336d9` | 21568, 256 x 168, `8e86f6fc06` | The ending, part 1. **Words** |
| `END` 3 | 21568, 256 x 168, `700e2e9dae` | 21568, 256 x 168, `518985e4b0` | The ending, part 2. **Words** |
| `END` 4 | 21568, 256 x 168, `a54a12e9a7` | 21568, 256 x 168, `6b46501148` | The ending, part 3. **Words** |
| `END` 5 | 18976, 144 x 128, `1b0831f803` | 18976, 144 x 128, `f6f96095d1` | The champion poster. **Words** |
| `G0` 4 | 30784, 256 x 240, `ab8a626f0b` | 30784, 256 x 240, `fa516de12a` | The labels of the tournament and of the species. **Words** |
| `G0` 5 | 30816, 256 x 240, `1fe17bbf4d` | 30816, 256 x 240, `92cb398b2e` | The signs of the town and the labels of the dragon data. **Words** |
| `G0` 7 | 4096, 168 x 48, `5641f391e8` | 3904, 160 x 48, `9c24fa4c5e` | A sheet of old paper with no words. US is 8 pixels wider |
| `G0` 8 | 6272, 256 x 48, `3f5ffdb3de` | 6272, 256 x 48, `c8a6d6d443` | Three empty boxes and the labels of the rest. **Words** |
| `L0` 1 | 8256, 256 x 64, `21667724a0` | none | The messages for the pause and for a lost controller. **Words** |
| `S2` 8 | none | 1088, 128 x 16, `c910989720` | The loading sign. It is the same as entry 0 of `L0` on both discs. **Words** |
| `S102` 6 | 10784, 80 x 128, `fddbb280ad` | 10784, 80 x 128, `cb0177e95e` | A portrait of a woman. US has other art |
| `S107` 0 | 39968, 176 x 224, `daff89307b` | 39968, 176 x 224, `c4ec29048d` | The woman of the Clone Lab. US has other art |
| `S107` 1 to 3 | 4640 each, 128 x 32, `ba1f117de9`, `63e8e90ad5`, `0ac86ee8a8` | 4640 each, 128 x 32, `69f4536b48`, `21c3a01f9b`, `9f17a8d0c0` | Her mouth and her eyes, for the animation |

So the differences are of three kinds:

- **Words in pictures.** This is most of the table. The prologue and the ending are pictures on both
  discs, and the text tables do not have them.
- **New pictures in US**, for the functions that only US has: the controller types, and the messages for
  the pause and for a lost controller.
- **Two persons with other art** (`S102` and `S107`).

Three US pictures still have a few Japanese words of the JP version: entry 5 of `C0`, entry 6 of `D0`
and entry 5 of `G0`.

**What this means for other work.** A change of the text tables does not change these words. A native
build with other words needs new pictures, or it must draw the words with the font.

## The font

Entries 0 to 2 of `C0`, `D0`, `G0`, `S2` and `V0` are the font. On one disc, the five files have the same
font. So a glyph code has the same glyph in each mode that loads one of these files.

`font` writes the glyphs with their codes in the order of the sheets. The code maps that come from it are in
[`text-codec.md`](text-codec.md).

## What is not known

- **The palette that the game uses for a picture.** `unpack` writes one PNG for each row of the
  palette. Some words are visible with one row only.
- **Words in the 15 files that are the same on both discs.** Nobody looked for them.
- **The use of each picture.** The table tells what a picture shows. It does not prove that the game draws
  each part of it.

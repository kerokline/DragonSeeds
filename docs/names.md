# Names

Status: **measured** 2026-12-20 where a row says "read", and **inferred**
where it says so. Addresses are US. After the renames, `make` and
`make VERSION=jp` rebuild all 16 images to their retail SHA-1.

## How to name

- A function is `Module_VerbNoun` (`Text_DrawGlyph`). A global object is
  `g` and a name (`gRngSeed`).
- A name needs evidence: the code that was read, a text table that the
  function uses ([`text.md`](text.md)), or an SDK call. Put the evidence
  in the table below. A name without evidence stays `func_` or `D_`.
- A name says what the code does. It is not the game's own text.
- `tools/rename.py LIST` applies a list of names to the US symbol file,
  the JP region map and the C. Then run `make` for both discs.
- The C file of a function keeps its address as its file name.
- An overlay name is valid in its own overlay only, because all overlays
  load at one address.

## Exe

| Name | US address | Evidence |
|---|---|---|
| `Text_DrawGlyph` | `0x8001B490` | read: makes the sprite of one glyph code and sorts it into one of four ordering tables |
| `Text_DrawGlyphOt2` | `0x8001B7A4` | read: the same with a second sprite, always into the table at `0x8008A7B0` |
| `Text_SetGlyphSprite` | `0x8001B5A4` | read: sets position, texture page and size from a glyph code |
| `Text_SetGlyphStyle` | `0x8001B834` | read: stores colour, scale and rotation in `gTextSprite` |
| `gTextSprite`, `gTextSpriteOt2` | `0x800937F8`, `0x800937C8` | read: the sprites of the two draw functions |
| `Snd_PlaySe` | `0x8001A6DC` | read: takes an index into a table of pairs and calls two library functions with a volume. Menus call it with 0 on a move, 1 on confirm and 4 on cancel. The two library functions are not identified, so "sound effect" is inferred |
| `Rng_Range` | `0x800149F4` | read: returns the seed modulo the argument, then changes the seed |
| `Rng_Step` | `0x80014B58` | read: changes the seed only |
| `gRngSeed` | `0x8008A74C` | read: the two functions above |
| `gPadPressed` | `0x8008A938` | inferred: the menus test it with the confirm and cancel masks. The code that fills it is not read |
| `gPadRepeat` | `0x8008A940` | inferred: the menus test it with the four direction bits (`0x1000`, `0x2000`, `0x4000`, `0x8000`) to move a cursor |

## JOB/SM.X

| Name | US address | Evidence |
|---|---|---|
| `Breed_PhraseSelect` | `0x800CD6C4` | read: draws one word from each of two tables with a link word between, and the pad changes the two word indexes |
| `gBreedWordsFirst`, `gBreedWordLink`, `gBreedWordsSecond` | `0x8009E13C`, `0x8009E2BC`, `0x8009E2C0` | read: the tables that `Breed_PhraseSelect` draws. Records are 12 and 10 codes wide |
| `gBreedPhrase` | `0x80100BE6` | read: the first word index is in bits 8-11 and the second in bits 0-3 |
| `gBreedPhraseCursor` | `0x80100BD9` | read: 0 or 2, the word that the pad changes |
| `Breed_PhraseConfirm` | `0x800CE514` | read: shows a random line of the phrase table `0x80103484`, then a choice that keeps the phrase or clears `gBreedPhrase` |
| `Breed_NameDragon` | `0x800CE924` | read: runs the name entry, compares the name with eight word lists, picks a line of the table `0x80104050`, and copies the name to the save record |
| `NameEntry_Update` | `0x800BCF50` | read at its caller: returns non-zero when the name is complete. It uses the name-entry grid `0x800DF500` |
| `gNameEntryText` | `0x8010D1C0` | read: the codes of the name that `Breed_NameDragon` compares and copies |
| `Menu_DrawChoices` | `0x800D39C8` | read: draws `count` choice buttons with an opening animation |
| `Dlg_DrawNextIcon` | `0x800D6E60` | read: draws one small sprite that changes with the frame counter. Callers draw it when a dialogue line is complete, so "next icon" is inferred |
| `gDlgText` | `0x8010DAF0` | read: 42 functions store the address of a dialogue line in it |
| `Save_Run` | `0x800A82FC` | inferred: the only function that uses the save message tables |
| `Wager_Run` | `0x800AAFC0` | inferred: uses all dialogue tables of the wager-battle place |
| `Tournament_Run` | `0x800ADF18` | inferred: uses all dialogue tables of the tournament |
| `Forest_Run` | `0x800B5EDC` | inferred: uses the dialogue tables of the forest |
| `Training_Run` | `0x800B8EF0` | inferred: uses all dialogue tables of the Training Center |

The five `_Run` functions are not matched yet, so their names are in the
US symbol file only. Add the JP twin to the JP region map when a twin is
found.

## Seen but not named yet

- `0x80084350` + `0xBC6` is the dragon name in the save record
  (`Breed_NameDragon` writes it).
- `0x80100BE4` gets the sum of the name's codes modulo 6. What reads it is
  not known.
- `0x8010DAAC` is a state number for the Clone Lab steps. Bit 31 is set
  when a step starts.
- `0x8008A774` is probably a frame counter (the next icon and the random
  numbers use it).
- `0x8009FB58` is the table of the eight word lists of the name check.

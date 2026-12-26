# Game data in C, with the values from the disc

Status: **measured** 2026-12-22 on `JOB/O1.X`, US (`SLUS_007.34`) and JP
(`SLPS_015.14`). All eight images use this method in the tree. The
library data and the library BSS of the exe are still asm. The first pointer
tests used the exe (US and JP) and `JOB/SM.X` (US) in a scratch copy. A line that says
**inferred** or **estimate** is not a measurement.

## The design

One tracked C file for each image defines the objects: type, name and length.
It holds no value. Git never holds a value (CLAUDE.md, rule 1). Two builds
take the values from the disc in two forms.

| | PS1 matching build | Native build |
|---|---|---|
| `DISC_INIT(name, TAG)` becomes | An initializer | Nothing: the object has memory only |
| The values come from | C macros in `build/<version>/gen/` | JSON files, one for each group, that a loader reads at start |
| Written by | `gendata.py values`, from `make` | `nativedata.py json`, at install |
| Game data in the program | Yes: it is the retail image | **No** |
| Proof | The image has the retail SHA-1 | Each loaded field equals the disc |

```c
#define DISC_DATA "job/o1/data.h"
#include "disc_data.h"

Rect16 gPictureRects[11] DISC_INIT(gPictureRects, SPRITE);
```

| File | Holds |
|---|---|
| `src/job/o1/data.c` | The definitions, in the order of the image |
| `src/job/o1/o1.h` | The types, the layout checks, and one declaration for each object and function of O1 |
| `include/disc_data.h` | The seam: the two forms of `DISC_INIT` |
| `include/disc_tags.h` | The list of the purpose tags |
| `include/disc_types.h` | The marks: `DISC_CONST`, `DISC_RODATA`, `Glyph`, `GlyphS`, `PS1_FIXED` and `IN_IMAGE` |
| `include/ps1_addr.h` | The seam for a fixed PS1 address: `PS1_ADDR` |
| `include/layout.h` | The seam: size and offset checks at compile time |
| `tools/native/gendata.py` | The generator |
| `tools/native/gendata_table.h` | The C types of the loader table |
| `tools/native/textcodec.py` | The change between glyph codes and text ([`text-codec.md`](text-codec.md)) |

### The C is the only description

`gendata.py` runs the preprocessor on the data file and parses the types.
There is no second table, so nothing can drift from the C. These guards hold
the outputs together:

- `make` proves each type, length and order against the retail bytes.
- `gendata.py` calculates the address of each object from the C. It must be
  equal to the address in the symbol map.
- `gendata.py check --data FOLDER/*.json` changes the JSON back to PS1 bytes and
  compares them with the image.
- The JSON and the loader table have a short hash of each type. The loader
  must stop if they are different: the program and the file are then from
  different versions.
- The loader table asserts the host size of each object with no pointer.

A schema that writes the C header was not selected. The game C needs the types
in C, and the PS1 build proves only the C. A schema adds a second language and
one more place for an error.

### Tags

Each `DISC_INIT(name, TAG)` has one tag: the assumed purpose of the object.
The JSON file and the loader table have it. The PS1 build does not see it.

- The list is in `include/disc_tags.h`, one line for each tag. A tag that is
  not in the list is an error, and an object with no tag is an error.
- `UNKNOWN` is a correct tag. Use it when no evidence gives the purpose.
- A lane can add a tag. Add it for a group of objects, not for one object.
- The tags at the start: `UNKNOWN`, `TEXT`, `NAMES`, `STRING`, `FILES`,
  `SPRITE`, `LAYOUT`, `ANIMATION`, `COLOR`, `MODEL`, `STATS`, `AI`, `SOUND`,
  `INPUT`, `FUNCTIONS`, `MEMORY` and `STATE`. The VS lane added `MODE` and
  `FLAGS`. They come from the kinds in
  [`data-map.md`](data-map.md) and the trace docs (**inferred**).
- **The tag is the group.** `nativedata.py json` writes one file for each tag:
  `text.json`, `stats.json` and so on ("The file format"). It has the objects
  with that tag of all eight images. To move an object to another group, change
  its tag in the C and make the data files again.

### Marks

A mark is one word in a declaration. It changes no byte of the PS1 build. Put
the same mark in the header and in the data file.

| Mark | Use it for | PS1 | Host |
|---|---|---|---|
| `DISC_CONST u8 gTable[12]` | An object of `.rodata` | `const` | Nothing |
| `s16 *DISC_CONST gLines[4]` | The same, for a table of pointers | `const` | Nothing |
| `DISC_RODATA u16 gTops[4]` | An object of `.rodata` whose type is not `const` | A section attribute | Nothing |
| `Glyph gText[293]`, `GlyphS gLine[72]` | Glyph text | `u16`, `s16` | The same |
| `u8 *PS1_FIXED gBuffers[4]` | A pointer that holds a fixed address | Nothing | Nothing |
| `void Title_Run(void) IN_IMAGE(dm);` | A target in another image | Nothing | Nothing |

An object with `DISC_INIT` and a bare `const` is an error in each command. A
`const` target of a pointer (`const u8 *gFiles[3]`) is correct.

### Local tables

The start values of a local array or struct are game data too, but the compiler
puts them in the `.rodata` of the C file. `Fx_DrawFighterEffects` (`JOB/VS.X`
`0x8009FCE0`) has two such tables. This is how they work:

- A data file defines each table as an object with `DISC_INIT`, in an
  `#if !defined(PSX) || defined(GENDATA_SCAN)` block. The PS1 build does not
  compile the object, so the bytes are not in the image two times.
- The splat config gives the bytes to the C file and names the data file in a
  mark: `- [0x0, .rodata, 8009FCE0]  # objects: data_files`. `gendata.py` reads
  the mark, and it joins the line with the next line of the same data file.
- The C file has the values as the initializer on PS1 (`NAME_VALUE` from
  `build/<version>/gen/`). On a host, the initializer is a copy of the object.

### Pointers

The C type decides. A pointer member becomes a reference, and never a number.

| The word goes to | JSON | C for PS1 |
|---|---|---|
| An object | `"gLines[0]"` | `&gLines[0]` |
| A part of an object with no label | `"gList[1624]"`, `"gBox[2].w"` | `&gList[1624]` |
| A function | `"Load_Dm"` | `Load_Dm` |
| Another image | `"dm:Title_Run"`, `"exe:gMode"` | `Title_Run`, `&gMode` |
| A fixed PS1 address | `"PS1_ADDR(0x80193000)"` | `PS1_ADDR(0x80193000)` |
| Nothing | `null` | `0` |

- **A part with no label.** The type of the target gives the path. The place
  must be the start of an element or a member of the pointer's type. If not,
  the tool stops and gives the nearest part. It does not round.
- **A pointer to a number** can go to a number of the same size with the other
  sign. The PS1 form then has a cast. A pointer to a byte or to `void` can go
  to the start of any part.
- **A fixed address** must have the mark `PS1_FIXED`. The value alone does not
  prove it: `0x8010B000` in the exe is a file buffer, and `JOB/SM.X` also has
  that address. The tool stops at a mark on an address in the exe or in the
  image of the file.
- **An exe pointer to an overlay** must have a target with `IN_IMAGE`. All
  overlays load at one address, so an address does not tell the image. If two
  declared functions are at one address, the tool stops. The name must be in
  the symbol map of that overlay.
- **An overlay pointer to the exe** needs only the usual declaration. An
  overlay cannot point to a different overlay.

**Numbers that look like addresses.** `check` and `json` print a warning, and
they do not stop. The other disc is the evidence, if its image is there:

| The other disc | The warning says | What to do |
|---|---|---|
| Has the same place at its own address | "It is an address" | Give the word a pointer type |
| Has the same value | "a number or a fixed address" | Look at the C that uses it |
| Has its overlay load address, as this disc has | "the load address of the overlays" | Keep the number, and report it |
| Has a different value, or is not there | "It looks like an address" | Look at the C that uses it |

The tool looks at each aligned word of the object, so it also finds an address
in a `u8` array. For `u8` and `u16` it needs the proof of the first row.

### Fixed addresses

`PS1_ADDR(0x80160000)` is the one macro for a PS1 address (PLAN, section 4).
On PS1 it is the constant, as a `void *`. On a host it is the call
`Ps1_MapAddress(0x80160000)`, and the platform layer defines that function. It
must stop for an address that it does not map. No game code uses the macro
yet.

### Floats and bit fields

| | JSON | C for PS1 | Loader table |
|---|---|---|---|
| `float` | `0.1` | `0.1f` | `DATA_FLOAT` |
| `u32 addr : 24` | `"addr": 5` | `0x5U` | `DATA_UINT_BITS`, 24 bits, and a set function |

**Float.**

- The number is the shortest decimal that gives the same 32 bits. The reader
  makes a `double` from the text, and then a `float`.
- The number always has a decimal point or an exponent. JSON has `-0.0`, but
  the integer `-0` has no sign. So the tool refuses an integer in a `float`.
- The number is never larger than the largest `float`. The nearest short
  decimal for the largest `float` is larger, so the tool does not use it.
- The tool stops at an infinity and at a NaN.
- Both PS1 compilers gave the same 32 bits for 60,546 invented values. The test
  had each exponent, denormal numbers and `-0.0`.

**Bit field.**

- A bit field is one member with its name and an integer. The type hash has the
  width, the sign and the declared type.
- `check --data` tests the range from the width and the sign.
- **The two compilers do not have the same layout.** A bit field can be too
  long for the rest of its unit. GCC 2.8.0 (US) then starts a new unit. The
  Cygnus compiler (JP) continues at the next bit. `gendata.py` uses the rule of
  the disc.
- In a test, 6,000 invented structs had the same bytes from the tool and from
  each compiler.
- A bit field has no address. A reference to it stops the tool.
- A bit that no member has must be zero. If not, the tool stops.
- A bit field of 24 bits or more can hold the low bits of an address. `check`
  and `json` then print the same kinds of warning as for a word. The tool cannot
  change such a number to a reference.
- The four objects of SM that have these types are all zero on both discs.
  So the tests with other values use invented values.

### Glyph text

The mark is the element type, `Glyph` or `GlyphS`. The tag alone is not
sufficient, because a structure can hold text and numbers. An object with the
tag `TEXT` must have a glyph element, or a pointer to one.

- An array of glyphs is one string in the JSON file. An array of rows is an
  array of strings.
- `textcodec.py` makes the string. The tool changes it back and compares the
  codes each time. `check --data` compares them with the disc.
- If the codec is missing, or it does not give the codes again, the tool stops
  and names the module.
- `--text raw` writes the codes as numbers. The file then has `"text": "raw"`,
  and `check` accepts it only with the same option.
- An index in a reference counts codes in the memory of the game. It does not
  count characters of the string.
- A length does not include the padding. `docs/text-codec.md` counts from label
  to label, so it gives one code more for `gStoryText`: 294 on US, 236 on JP.

### What the native loader needs

`gendata.py table` writes a C file with the name, address and type of each
object. It needs no disc and it holds no value. The host compiler gives each
size and offset, so a larger pointer is correct. The table file includes the
data file. Do not compile the data file a second time.

Data linked into the program is filled member by member, so a struct with a
pointer can have another size on a 64-bit host. Data that the game reads as raw
bytes from the disc is a different case: its struct must have the disc size on
both targets. Use `LAYOUT_SIZE` and `LAYOUT_OFFSET` for it. A raw struct with a
pointer needs a change of the reader, and this method does not solve it. O1 has
only linked data. Its archive `DT\S2.DAT` is read with casts, not a struct.

### The contract of the loader

**What the table has.** `gendata_table.h` has the C types.

- For each C file: the format version, the disc, the image, the SHA-1 of the
  image, and the name of the C file.
- For the game of a disc: the list of its groups.
- For each object: the image, the name, the tag, the hash of the type, the host
  address, the type, and `fill`.
- A bit field has the kind `DATA_INT_BITS` or `DATA_UINT_BITS`. `count` is
  its width, and `size` and `offset` are 0. Its member row has a function,
  `set`. The host compiler compiles `set`, so the layout of the host is
  always correct. The table does not check the host size of an object with a
  bit field.
- An object with `fill` 0 is only the target of a reference. Another table
  fills it, or it has no value from the disc.
- For each function that a reference can go to: the image, the name and the
  address.

**What the loader must do.**

1. Read all group files at start, and check them before the game starts. Keep
   them in memory: a load of an overlay reads no file.
2. Compare `format`, `format_version`, `disc` and `group` with the program, and
   the `image_sha1` of each image with the table.
3. Find each object with `fill` 1 in the file of its tag, below its image.
   Compare its `layout`. Each object of a file must be in the program, and in
   the group of its tag.
4. Check the range of each number, the length of each array, and the names of
   the members. Do not use the order of the members.
   - For a `float`, accept only a number with a decimal point or an exponent.
     Check that it is finite and not larger than `FLT_MAX`. Then change the
     `double` to a `float`.
   - For a bit field, check the range from `count` before the fill. In the
     fill, call `set` with the address of the structure. If the result is 0,
     stop.
5. Fill the objects.

**When it must stop** (CLAUDE.md, rule 4). Any check that is not true stops the
program with a message. An object with no value stops it. So does an object
that the program does not have, a reference that goes to nothing, and a fixed
address with no map. The loader never leaves zeros in place of a value.

**When it fills.** It fills the exe tables at start only (owner, 2026-12-23:
the US soft reset does not load the exe again, so a fill there would differ
from the retail game. [`native-plan.md`](native-plan.md), "Decisions"). It fills the
tables of one overlay at each load of that overlay. The image selects the
tables. A fill writes all members, so the first values come back.

**References to another image.** The host address of each object and function
is fixed when the program is linked. So the loader resolves `dm:Title_Run` when
it fills the exe table, also when DM is not loaded. The name must be in the
table with that image. If it is not there, the loader stops. The contents of an
overlay object are correct only after the fill of that overlay, as on PS1.

## O1

| | US | JP |
|---|---|---|
| Section | `0x8009E460`-`0x8009E774` | `0x8009C824`-`0x8009CAC4` |
| Bytes | 788 | 672 |
| Objects | 8 | 8 |
| Codes in `gStoryText` | 293 | 235 |
| Objects with a pointer | 0 | 0 |
| Objects with a type that is not known | 3 | 3 |

- The tags: `gStoryText` is `TEXT`, and `gPictureRects` is `SPRITE`. `gDlgWork`,
  `gStorySceneStep` and `gStoryVars` are `STATE`. The three objects that no C
  reads are `UNKNOWN`.
- The three unknown objects are 4 bytes each, and no C reads them: US
  `0x8009E704`, `0x8009E72C` and `0x8009E734`. They are `u8 [4]`.
- `gDlgTextDone` and `gDlgPageWait` are not objects. They are the members
  `unk18` and `unk1C` of `gDlgWork`. The C and the symbol maps now say so.
- `Dlg_AnimateFace` read `gStoryVars` as a struct, and
  `Story_RunAfterBattle` read it as an array of 15 words. Both now use the
  array.
- After `gStoryText` there are 2 bytes of padding. GCC makes them.
- O1 has no BSS. Its work variables are in `.data` with stored values. The BSS
  objects that O1 uses belong to the exe, and `o1.h` does not declare them.

## DM

| | US | JP |
|---|---|---|
| Strings (`.rodata`) | `0x8009D718`-`0x8009DD34` | `0x8009BB38`-`0x8009C394` |
| Tables (`data.c`) | `0x800A954C`-`0x800B13C8` | `0x800A76AC`-`0x800ADBDC` |
| Work variables (`data_work.c`) | `0x800C2548`-`0x800C2934` | `0x800BED5C`-`0x800BF08C` |
| Bytes | 34,000 | 27,905 |
| Objects | 159 | 152 |
| Data files | 8 | 8 |
| Objects with a pointer | 7 | 6 |
| Pointers | 297 | 293 |
| Objects with the tag `UNKNOWN` | 16 | 17 |

- **The library data stays asm.** LIBPRESS has its strings at US
  `0x8009DD34`-`0x8009DD84` and JP `0x8009C394`-`0x8009C3E4`. The data of
  LIBPRESS and VLC is at US `0x800B13C8`-`0x800C2548` and JP
  `0x800ADBDC`-`0x800BED5C`. Only the `Mdec_` functions read these objects. The
  two ranges have the same length and the same bytes on both discs.
- The `Mdec_` files declare the library data themselves. `dm.h` does not.
- The tables from `gTypeNames` to `gReflectorStats` are those of VM, and the tables
  from `gRosterProductIds` to `gRosterStats` are the roster of CM. Three of the VM and CM
  tables had no label in DM, because no C of DM reads them.
- `gNameCellChars` has 270 pointers, one for each cell of the name entry: 3 pages of
  9 rows of 10. Each one goes to the start of a string in `gNameChars` or
  `gNameCharsBlank`. The strings are Shift-JIS: 2 bytes, in cells of 4. The grids of
  `gNameGrids` have the glyph codes for the same cells.
- US has one grid, and its three page pointers go to it. JP has three.
- `gDmStep`, `gDmSubStep`, `gDlgCurCode`, `gDlgPageDone`, `D_800C255C`,
  `D_800C2560`, `D_800C2564`, `D_800C2710`, `D_800C2714` and `D_800C28A8` are
  not objects. They are members now.
- No float, bit field or union stopped an object. `gendata.py` gives no
  warning for DM.
- One form is new: `NameEntry_Reset` clears `gNameEntryCursor` as an array
  (`REFACTOR(view)`).

## VS

| | US | JP |
|---|---|---|
| Files, menus, digits, vibration (`.rodata`) | `0x8009D718`-`0x8009E698`, 4 pieces | `0x8009BB38`-`0x8009CAA0`, 4 pieces |
| Tables of the effects (`data.c`) | `0x800C474C`-`0x800C790C` | `0x800C2874`-`0x800C5A24` |
| Tables of the battle (`data_battle.c`) | `0x800C790C`-`0x800C9230` | `0x800C5A24`-`0x800C72E8` |
| Meshes and primitives (`data_effects.c`) | `0x800C9230`-`0x800EB870` | `0x800C72E8`-`0x800E9928` |
| Work variables (`data_work.c`) | `0x800EB870`-`0x800FBA34` | `0x800E9928`-`0x800F9AF0` |
| Bytes | 229,753 | 229,622 |
| Objects | 543 | 542 |
| Objects that are all zero | 371 | 373 |
| Data files | 8 | 8 |
| Objects with a pointer | 13 | 13 |
| Pointers, with 10 fixed addresses | 312 | 311 |
| Objects with the tag `UNKNOWN` | 66 | 73 |

- All data of VS is in C. No float, bit field or union stopped an object.
  `gendata.py` gives no warning for VS.
- VS has no glyph text and no library data.
- `gBattleDragonFiles` has 220 pointers: 20 rows of 11. `gArenaFiles` has 4. Each one
  goes to the start of a string in `gModelFileNames`. The strings are the names of
  model files, and the exe has the same list in `gDragonFileNames`.
- `gShotLargeMeshes` has 6 meshes. Their pointers go to the points, the faces and the
  counts. A mesh with no faces of one type has a null pointer.
- 10 words are fixed PS1 addresses: `gFighterMotionData`, `gWeaponModelData`,
  `gReflectorModelData` and `gFighterModelData`.
- US has one more phase in `gBattlePhaseFuncs`: `Battle_PadPause`.
- `gFighterModels` (`0x800EEE50`) is `GsDOBJ2 [2][20]`: the model parts of the two fighters. Seven
  labels were in the middle of it.
- The order of the work variables is different on the two discs. `data_work.c`
  has one full list for each disc.

## SM

| | US | JP |
|---|---|---|
| Names, scenes, growth, breeding words (`.rodata`) | `0x8009D718`-`0x8009FD7C`, 17 pieces | `0x8009BB38`-`0x8009EB68`, 17 pieces |
| Names, gear, town (`data.c`) | `0x800DD968`-`0x800E4F44` | `0x800DA974`-`0x800E093C` |
| Save (`data_save.c`) | `0x800E4F44`-`0x800E5BCC` | `0x800E093C`-`0x800E1250` |
| Wager (`data_wager.c`) | `0x800E5BCC`-`0x800EA8EC` | `0x800E1250`-`0x800E49E0` |
| Tournament (`data_tournament.c`) | `0x800EA8EC`-`0x800F1390` | `0x800E49E0`-`0x800EA604` |
| Forest (`data_forest.c`) | `0x800F1390`-`0x800F37BC` | `0x800EA604`-`0x800EC0F4` |
| Training (`data_training.c`) | `0x800F37BC`-`0x800F6DF4` | `0x800EC0F4`-`0x800EE1AC` |
| Weapon shop (`data_shop.c`) | `0x800F6DF4`-`0x800FB584` | `0x800EE1AC`-`0x800F0EB4` |
| Junk shop (`data_junk.c`) | `0x800FB584`-`0x80100BD0` | `0x800F0EB4`-`0x800F4A50` |
| Lab (`data_lab.c`) | `0x80100BD0`-`0x80101FD0` | `0x800F4A50`-`0x800F5544` |
| Breeding (`data_breed.c`) | `0x80101FD0`-`0x801067A8` | `0x800F5544`-`0x800F7A38` |
| Nursery (`data_nursery.c`) | `0x801067A8`-`0x801098E0` | `0x800F7A38`-`0x800F9234` |
| Bio bank (`data_biobank.c`) | `0x801098E0`-`0x8010AE40` | `0x800F9234`-`0x800F9FB0` |
| Training games (`data_training_games.c`) | `0x8010AE40`-`0x8010D0C0` | `0x800F9FB0`-`0x800FB8A8` |
| Work variables (`data_work.c`) | `0x8010D0C0`-`0x8010DFF0` | `0x800FB8A8`-`0x800FC7B0` |
| Bytes in objects | 205,547 | 148,624 |
| Objects | 1,070 | 1,067 |
| Objects that are all zero | 218 | 206 |
| Data files | 20 | 20 |
| Objects of glyph text | 621 | 626 |
| Objects with a pointer | 65 | 65 |
| Pointers, with no fixed address | 798 | 798 |
| Objects with the tag `UNKNOWN` | 33 | 33 |

- No object of SM is asm. Four objects came last, when `gendata.py` got
  floats and bit fields: `D_8010D0C0` and `D_8010D0E0` are two `Prim0C` each,
  one draw area for each frame buffer, and `gWeaponBuyRate` and `gWeaponEquipRate` are
  the price factors of the weapon shop. `D_8010D0D8` is 8 bytes between the
  first two, and no C reads it.
- A dialogue text is `GlyphS name[rows][DLG_COLS]`. `DLG_COLS` is 19 on US and
  13 on JP. Each text is one object, because the C or a pointer table reads
  each one from its start.
- A pointer table of texts is `GlyphS *name[N]` with the tag `TEXT`. Three
  tables have pointers to rows, and their tag is `LAYOUT`.
- The JP text objects have the names of the US objects. The place in the
  pointer table gives the pair.
- The order of `.data` is the same on the two discs. The order of the work
  variables is not: `data_work.c` has one list for each disc.
- `gDlgTextState` is the state of the text box: 10 words. `gSceneState`
  has 12 words, and its second word is the step of the scene.
- `gNurseryBoosts` is two `u8` objects, `gNurseryBoost1` and `gNurseryBoost2`.
  A macro in `sm.h` reads them as one array (`REFACTOR(view)`).
- `gSceneStep`, `gDlgTextDone` and `gDlgTextHasMore` are macros in `sm.h` for
  members. Many other labels became members.
- `gendata.py` gives no warning for SM.
- A generator in the ignored `build/lane-sm/` wrote `sm.h`, the data files and
  the configs of this lane. The tracked files are the record. Do not run the
  generator again: it writes over a later edit.

## The exe

| | US | JP |
|---|---|---|
| Game `.rodata` in C | 51 objects, 6,478 bytes | 44 objects, 6,070 bytes |
| Game `.data` in C | `0x8005186C`-`0x800523A0`, 36 objects, 2,863 bytes | `0x8004FD88`-`0x8005083C`, 34 objects, 2,735 bytes |
| Objects | 87 | 78 |
| Bytes, without the padding | 9,341 | 8,805 |
| Objects with a pointer | 20 | 20 |
| Pointers to a place in a name list | 340 | 340 |
| Pointers to a function of the exe | 33 | 31 |
| Pointers to a function of an overlay | 18 | 18 |
| Fixed addresses | 20 | 20 |
| Null pointers | 1 | 1 |
| Objects with the tag `UNKNOWN` | 0 | 0 |

- The data files are `data.c`, `data_load.c`, `data_files.c`, `data_menu.c`,
  `data_pages.c` and `data_config.c` in `src/main/`. The declarations are in
  `include/exe.h`.
- On US, C jump tables are between the `.rodata` parts. On JP, some of the parts
  are together, and the same six files are correct.
- The compiler wrote the strings of each name table together. So each table has
  one object for all its names: `gSeBankFileNames`, `gBgmFileNames`, `gXaFileNames` and
  `gDragonFileNames`. Each of their 298 strings is the target of a pointer.
- `gDragonFiles` is a table of 20 by 11 pointers to file names. `Model_LoadDragon`
  gives a word of it to `File_Load`.
- `gOverlayBase` (`0x80010140`) is the load address of the overlays. It stays an `s32`, and
  `gendata.py` prints its warning.
- `gCdReadMode` is a parameter of 4 bytes. The two pointers after it are another
  object, `D_8005194C`. No C reads that object.
- The names of the overlay functions are in
  `config/overlay_funcs.symbol_addrs.<version>.txt`. Only the exe config lists
  that file. `src/main/overlay_funcs.h` declares them, and only `data.c`
  includes it.
- The 8 bytes at US `0x800523A0` (JP `0x8005083C`) are a stamp of the PsyQ
  library (**inferred** from the form). The library data starts there, and not 8 bytes later. The `.data` of
  each exe has 12 blocks of this form.
- The game BSS is in C on both discs. See "The BSS of the exe".

## The BSS of the exe

The game BSS is in C on both discs (2026-12-22). US is first here, and JP is
at the end of this section.

| | US |
|---|---|
| `src/main/bss.c` | `0x8005AC38`-`0x800938B8`, 201 objects and 21 filler objects, 232,576 bytes |
| `src/main/bss_shot.c` | `0x8009D650`-`0x8009D718`, 10 objects, 200 bytes |
| Library BSS, asm | 8 bytes at `0x8005AC30`, and `0x800938B8`-`0x8009D650` |

- The second block is after the library BSS. It holds the objects of the
  seven `Shot_` functions, which are also after the library in the text.
- **The rule of the retail linker.** An object of 8 bytes or more starts at a
  multiple of 8. A smaller object has its natural alignment. With the lengths
  of `exe.h`, the rule holds for each declared game object on both discs.
  The work of the LZSS file is one struct, `gLzssWork` (`0x8008AA98`) (`LzssWork`, 2026-12-23),
  and it starts at a multiple of 8 on both discs. Before that change its ring
  was an object of its own at `4n`, the one exception to the rule.
- **The marks.** `include/bss.h` has `BSS` (the section) and `BSS8` (the
  section and an alignment of 8). They are empty on a host.
- **The compiler flag.** The `Makefile` gives `-fno-common` to each
  `src/main/bss*.c`. Measured with GCC 2.8.0:

  | Form | Result |
  |---|---|
  | No mark | `.comm`. maspsx aligns each object to 4 bytes. `aligned(8)` has no effect. |
  | Section and `aligned(8)`, no flag | Correct only when the file has no `extern` for the object. With one, GCC writes `.comm` again. |
  | `-fno-common`, no section | `aligned(8)` has effect, but the object goes to `.data`. |
  | `-fno-common`, section and `aligned(8)` | Correct section and alignment. |

- **The order.** GCC 2.8.0 writes these objects in the order of their first
  declaration, not of their definition. So a BSS file includes
  `include/exe_types.h` first and `exe.h` last. The compiler still compares
  each definition with its declaration. The types of `exe.h` moved to
  `exe_types.h` for this.
- **Arrays.** GCC aligns each array and struct to 4 bytes or more.
  `gShopStockAge` is a `u8[2]` at `4n + 2`. On PS1, `bss.c` defines a `u16` with
  the assembly name `gShopStockAge`. On a host it is the `u8[2]`.
- **Filler objects.** 21 objects with the name `gUnused_<US address>` hold
  2,171 bytes that no code uses (`grep -c gUnused_ src/main/bss.c`). Each is a
  guess: it can be more than one object, or the end of the object before it.
  A native program does not need them.
- **The config.** The US config has five BSS parts. The last one,
  `main_bss_end` at `0x8009D718`, has the end label that the start-up code
  uses and the overlay functions of the exe tables.
- **Second names.** `D_80084670` is a place in `gSave`. On PS1 it has the assembly name
  `gSave+0x320`. On a host it is a macro for the member. Only `WeaponShop_Greet`
  uses it ([`refactor-targets.md`](refactor-targets.md)).
- `gPacketAreas` and `D_8006FB18` are one object now, `gPacketAreas[2][0x14820]`:
  one packet area for each frame buffer. `Game_Main` and `Gfx_InitOts`
  changed, and they match.
- The proof is the address of each object: `nm` of the US ELF against
  `exe.h`, 214 objects and 20 filler objects, and the retail SHA-1 of both
  exes. The SHA-1 does not prove a filler or an end. It proves only the
  addresses that code refers to.
- GCC 15.2 and clang 21.1 for x86-64 compile the two files with
  `-Wall -Wextra` and no warning.
- The assembler prints "ignoring incorrect section type for .bss" one time for
  each BSS file. The build is correct.

**Weak evidence, to check by a person (US addresses):**

- `gCdFileTable[0x2004]`: the length is the distance to the next object. The C
  loads `DRATOC.TBL` there (4,920 bytes on US, 4,930 on JP).
- `gModelObjCounts[4]`: the C uses `[0]` and `[1]`. The distance is `0x10` on both
  discs.
- `gXaCdMode[4]`: on JP a library label is 4 bytes after it. On US the length
  could be 8, without `gUnused_8005AC44`.
- `gShotObjs[SHOT_OBJS]`: the model file gives the count, and the loop has no
  limit check. The next object permits 2 on US. JP has space for 100.
- `gTextures[20]`: from the distance on US only. On JP the next object is
  `0x20` bytes after its end.
- `gReflectorShopStock[7]`: from the use only. `gWeaponShopStock[6]` is at `4n` on JP, so it
  has less than 8 bytes.
- `gPoseMatrices[60]`: no C gives 60. The distance is `0x780` on both discs, and
  three tables near it have 60.
- `gShotSteps`, `gShotEnd` and `gShotStart` are `s16[4]`, and the C uses
  three elements. `gShotEnd` is at a multiple of 8 on both discs, where an
  object of 6 bytes would start 4 bytes earlier. The other two follow by
  analogy.

**JP.** The JP game BSS is in C (2026-12-22).

| | JP |
|---|---|
| `src/main/bss_text_jp.c` | `0x80058F90`-`0x80058FF0`, the 2 text sprites and 2 filler objects, 96 bytes |
| `src/main/bss_jp.c` | `0x800600D8`-`0x8009BB30`, 198 game objects, 20 filler objects and 62 library blocks, 244,312 bytes |
| Library BSS, asm | `0x80058F88` (8 bytes), `0x80058FF0`-`0x800600D8`, and `0x8009BB30` (8 bytes) |

- Each disc has its own BSS files, because the order is different. The config
  of a disc selects them. The `Makefile` needs no new line.
- From `0x800600D8`, game and library objects are mixed: 62 library blocks are
  between game objects. So `bss_jp.c` also defines the 166 library labels
  there, for the PS1 only. `LIB_BSS` and `LIB_BSS8` (`include/bss.h`) define
  the bytes between two game objects (11,616 bytes). `LIB_LABEL` gives one more
  label in such a block, as an assembler equate, because C puts each array at
  `4n`. On a host the three macros define nothing.
- `psyq.h` declares five of these labels with their C type. So the C name of a
  block is `lib_<label>`, and only the assembly name is the label.
- A library block ends at the next game object. So it can also hold bytes that
  no code uses. The distance to the next label is larger on JP than on US for
  `D_80060428`, `D_8009AF78`, `D_80097E18` and `D_800958C2` (JP addresses).
- The 22 filler objects hold 2,035 bytes. Their names have the JP address and
  the end `_jp`: `gUnused_80060328_jp`. Fillers of `0x640`, `0x90`, `0x50` and
  `0x20` bytes are on both discs, so they are possibly real objects that no
  code uses (**inferred**).
- The library label `D_80091F58` (JP) is not an object. It is
  `D_800920E0 - 0x188`: `_SpuSetAnyVoice` adds two times an index from `0xCA`
  to `0xCD`. US has the same pair, `D_80094058` and `D_800941E0`.
- The label `D_8009728E` (JP `0x800931AE`) is gone. No JP asm names it, and the
  link is correct without it.
- The Cygnus compiler gives the same symbols with `-fno-common` and without it.
- The proof is the address of each object: `nm` of the JP ELF against `exe.h`,
  200 objects and 22 filler objects. The 166 library labels have the same
  addresses as in the asm build. The images have the retail SHA-1 on both
  discs.
- GCC 15.2 and clang 21.1 for x86-64 compile the two files with
  `-DVERSION_JP -Wall -Wextra` and no warning. They define the 200 objects one
  time each, and no library label. A link of a full native JP set is not
  tested.
- The 8 JP objects that had no owner in [`data-map.md`](data-map.md) are
  explained. Seven are places inside `gPacketAreas`, `gLzssWork`, `gCdFileTable`
  and `gSeqIds` (`0x800922E8`). The last, JP `0x8005AC58`, is in the library range and
  stays asm. No JP asm refers to it.

## How to do the next image

1. **Measure.** List the labels in `asm/<version>/job/<name>/data/` and the
   address words. Find how each C file declares each object. The end of an
   object is not always at the next label. Compare the bytes with the images
   that are done: an equal table shows an object that has no label.
2. **Write the header.** Make `src/job/<name>/<name>.h` with the types and one
   declaration for each object. Include `exe.h`, `disc_types.h` and
   `layout.h`. Remove the `extern` lines from the C files. Make inner objects
   into members.
3. **Write `data.c`** (or `data_<part>.c`). Put the objects in address order.
   Give each length. Where the discs differ, use `VERSION_JP`. Define bytes
   that no C reads as `u8 name[N]`, with a comment. A data file has one
   `.data` line and one `.rodata` line at most. If a C jump table is between
   two parts of the `.rodata`, each part needs its own data file. TM has three
   files: `data.c`, `data_load.c` and `data_save.c`.
4. **Give each object a tag.** Use the evidence: the C that reads it, the trace
   docs, and the kind in the data map. With no evidence, use `UNKNOWN`.
5. **Mark the text.** Use `Glyph` where the C has `u16`, and `GlyphS` where it
   has `s16`. A `u8` or `s32` object is not glyph text.
6. **Mark `.rodata`.** Use `DISC_CONST` in the header and in the data file.
7. **Describe a pointer with its C type.** Declare the target in the header.
   `s16 *gTable[18]` gives `&gText[0]`, and `void (*gFuncs[20])(void)` gives
   function names. Use `IN_IMAGE` and `PS1_FIXED` where "Pointers" says so.
   Change an `s32` that holds an address to a pointer, and check that each
   function still matches.
8. **Change the config.** `[0xD48, data, o1_data]` becomes
   `[0xD48, .data, data]`. A `DISC_CONST` object needs a `.rodata` line. The
   objects between two asm parts can have a data file of their own. A C jump
   table has an 8-byte alignment. If 2 or more zero bytes are between the last
   string and the table, add a line for them at the exact end of the string:
   `- [0xA, pad]`. The offset can be odd. An asm part that holds only zero
   bytes becomes a `pad` line too.
9. **Add the JP address of each object** to the JP map of the image. A new
   object with a US name `D_XXXXXXXX` needs no line in the US map, but it needs
   one in the JP map. Remove the names that are now members.
10. **Check the functions:** `try.py -q` and `reloc.py -q` must print 0 on both
    discs.
11. **Check the data** on both discs, then build:

    ```sh
    python3 tools/native/gendata.py check src/job/o1/data.c --version us
    python3 tools/native/gendata.py check src/job/o1/data.c --version jp
    make
    make VERSION=jp
    ```

    Read each warning. Correct the type, or write in the report why the word is
    a number.
12. **Write the native files** and check them, on both discs:

    ```sh
    python3 tools/native/gendata.py json  src/job/o1/data.c --version us --out build/us/native/o1
    python3 tools/native/gendata.py table src/job/o1/data.c --version us --out build/us/native/o1_table.c
    python3 tools/native/gendata.py check src/job/o1/data.c --version us --data build/us/native/o1/*.json
    gcc -std=gnu89 -DVERSION_US -Iinclude -Itools/native -I. -c build/us/native/o1_table.c -o build/us/native/o1_table.o
    ```

### When the tool stops

| Message | What to do |
|---|---|
| "no object that the file declares is there" | Declare the target with its length. The message gives the nearest name. |
| "no part of the type ... starts there" | The type of the target or of the pointer is wrong. Do not change the pointer to a number. |
| The first bad word is in the middle of a table | The table ends there. Define the bytes after it as another object. |
| "... is not supported yet" | See the next list. Leave that object and its part of the section as asm, and report it. |

**Types that are not supported.** A header can have a union, an enum, a
`double` or a bit field with no name. An object with `DISC_INIT` cannot. No
object that has a value from the disc needs one of these types. `gSave`,
`gStoryState` and `gCmStep` have a union, and they are BSS. BSS objects need
no value, and `DISC_INIT` is not for them.

### An exe table that points to an overlay

The linker of the exe needs the address of each overlay function. Do not add
these names to `config/symbol_addrs.<version>.txt`: each overlay reads that
file too. In a scratch copy, `Demo_SetupBattle` (DM, US `0x8009DF50`) in that
file made the link of SM fail, because SM has data at that address. Put the
names in a map of their own, and give that map only to the exe config.

The tree has this map since the exe lane:
`config/overlay_funcs.symbol_addrs.<version>.txt`, with 18 functions of DM,
O1, SM, VM, CM and TM. Each line repeats a line of the map of its overlay.
No two of the 18 functions have the same address on a disc.

`make` finds each file named `data*.c`, so the `Makefile` needs no new line.

### With no disc

- The five functions and the loader table compile for x86-64.
- `gendata.py table` runs.
- The PS1 form of `data.c` stops with a message that tells you to run `make`.
- `data.c` with no selected form also stops. It never gives zeros without a
  message.
- CI did not change for this pilot. Since 2026-12-25 it builds the native program, but it does not run `make`.

## What was measured

| Check | Result |
|---|---|
| `make` and `make VERSION=jp` | OK for all 16 images |
| The same from clean objects, in a copy of the tree (US with the SM test objects below) | OK for all 16 images |
| The five O1 functions, both discs | 0 in `try.py` and in `reloc.py` |
| Loader table, GCC 15 and clang 21, both discs | Compiles with `-Wall -Wextra` and no warning |
| O1 loaded on x86-64, US | 374 of 374 numbers equal the disc |
| O1 loaded on x86-64, JP | 316 of 316 numbers equal the disc |
| 25 objects of SM, with a table of 18 data pointers (US, scratch) | SM has the retail SHA-1. 1,568 numbers and 18 pointers are correct on the host. |
| `gSmSceneFuncs`, 20 function pointers (US, scratch) | The same. 20 pointers are correct. |
| One `DISC_CONST` object of SM (US, scratch) | SM has the retail SHA-1. 12 numbers are correct on the host. |
| 24 text objects of the same SM test, as decoded text | Each code equals the disc after the change to text and back |

**The second test (2026-12-22, scratch, US and JP).** All game `.data` of the
exe before the library (US `0x8005186C`-`0x800523A8`) and two pieces of its
`.rodata` moved to three data files.

| | US | JP |
|---|---|---|
| Objects | 55 | 53 |
| `DISC_CONST` objects in `.rodata` | 19 (4,968 bytes) | 19 (4,968 bytes) |
| Pointers that are correct on the host | 391 | 389 |
| Of these, to a part with no label | 339 | 339 |
| Of these, in a struct | 104 | 104 |
| Of these, to a function of an overlay | 18 | 18 |
| Fixed addresses | 20 | 20 |
| Numbers that are correct on the host | 5,369 | 5,309 |
| `make` | OK for all 8 images | OK for all 8 images |

The pointers go from one data file to objects in another, and the test linked
the three tables. Each load ran two times, for one file and for one file for
each tag. GCC 15 used `-fsanitize=address,undefined`. Clang 21 gave the same
result.

- With `s32` in place of the pointers of `gDragonFiles`, the tool gave the warning
  "It is an address" for all 220 words, on both discs. It also found the two
  addresses in the `u8` array `gCdReadMode`.
- A pointer from an overlay to the exe has no real example. A test with a
  declaration that the game does not have gave the correct names on both discs.
- The tool reads `include/exe.h` and `include/psyq.h` of the exe lane. The sizes
  that it calculated for 232 objects (US) and 221 (JP) are the sizes of the PS1
  compilers.

The first host test was a program in `build/native-data-pilot/` with a small
JSON reader. The second is in `build/native-data-gen/` and uses json-c 0.18.
This text describes the first. It is not in the tree and it is not the loader
of the game. It filled each object with `0xA5` first, loaded the file two
times, and compared each field with the image. It took the PS1 addresses from
the linked ELF, not from `gendata.py`. GCC used `-fsanitize=address,undefined`.

The test program stopped with a message for each of these files: an object is
missing, a type hash is different, and a number is too large for its type.
`gendata.py` stopped for each of these: a missing object at the start, in the
middle or at the end, a wrong length, two types for one name, a wrong image
hash, and an output path in the repo that is not in `build/`.

## The file format

**JSON, one file for each group of objects** (`format_version` 4, 2026-12-24). A
group has the objects with one tag, of all images of one disc:

```
{
  "format": "dragon-seeds-data", "format_version": 4, "disc": "us",
  "group": "STATS", "text": "decoded",
  "images": {
    "cm": { "image_sha1": "...", "objects": { NAME: { "type", "layout", "value" } } },
    "dm": ...
  }
}
```

An image with no object in the group is not in the file. An object name is unique
in one image only: CM and VM both have `gWeaponStats`, for example. So a file keeps
the images apart. No member names a C file, so a move of an object to
another C file does not change the format. The alternative to JSON was a binary file: name, type hash and
packed values.

The numbers are for all 639,780 bytes of US asm data, cut into 1,612 objects of
equal size. The real types are not known yet, so each row uses one type for all
objects. Time is the best of 10 runs, with the file in memory cache: WSL, GCC
`-O2`, and the test reader.

| Element type | JSON | Load | JSON, gzip | Binary | Load |
|---|---|---|---|---|---|
| `u8` | 2.54 MB | 9.9 ms | 200 KB | 0.67 MB | 0.1 ms |
| `u16` | 1.59 MB | 6.2 ms | 177 KB | 0.67 MB | 0.1 ms |
| Struct of 4 `s16` | 3.68 MB | 8.3 ms | 226 KB | 0.67 MB | 0.1 ms |
| `s32` | 1.21 MB | 4.7 ms | 190 KB | 0.67 MB | 0.1 ms |

- **Speed and size** do not decide: 10 ms at start and less than 4 MB.
- **Reading and diffs** are for JSON. An array of structs has one element on
  each line, and each member has its name. A binary file needs a tool.
- **Pointers.** JSON has a name (see "Pointers"). The test of the binary form
  had no pointers. It needs a table of names.
- **Dependency.** json-c (see "Decisions").
- **Standard JSON.** The file is UTF-8 with no byte order mark. Each number is an
  integer from -2,147,483,648 to 4,294,967,295, or a `float` with a decimal
  point or an exponent. No meaning is in the order of
  the members or in the white space. A file with sorted members and other white
  space passed `check` and the loader.
- **A name that is there two times.** json-c keeps the last one with no message.
  `gendata.py check` stops at it.
- **US and JP** have the same object names. Lengths and values differ, so each
  disc has its own files. A file has the disc and the SHA-1 of each image.

## The data files from the program

The native program makes the data files itself (2026-12-24, `native/platform/data_make.c`). A
player needs the program and the disc, and no Python, repo or `make extract`:

```
dragon-seeds --prepare --disc=<cue> --home=<folder>
dragon-seeds --home=<folder> --window
```

- **The disc check.** `--prepare` compares the SHA-1 of the whole dump with
  [`discs.md`](discs.md). A dump that is not the same stops the program, also if only one byte
  differs. The game files come from it too ("The game files"), so an error there would show later,
  in the middle of a game. `--check-dump <cue>` does the check and makes nothing.
- **The values.** The loader tables give the PS1 address and the PS1 layout of each object. So
  the program reads the bytes of the eight images, and it never uses the memory of the game.
  Each pointer type in a table has the id of its target type, because the text of a reference
  depends on it (`Resolver.find` in `gendata.py`).
- **The proof.** The 20 files of each disc are the same, byte for byte, as those of
  `nativedata.py json` (measured 2026-12-24, 1,921,027 bytes on US and 1,997,799 on JP). The
  tests `us-prepare` and `jp-prepare` compare them again. So `nativedata.py` stays: it is the
  check of the program, and the PS1 build uses the same code.
- **A limit of the proof.** No `float` and no bit field of the two discs has a value that is not
  zero, so the code for these values was not compared with real data.
- **The time.** 0.8 seconds for all, and 0.6 of them are the disc check (Debug build, clang on
  Windows). `sha1.c` is compiled with `-O2` for this: without it, the check takes 4.5 seconds.

### The game files

Decided (owner, 2026-12-25): the program has its own cache of the disc, in the form of the shared
cache of the BoF3 PC port. After the preparation, the game does not need the disc file.

**What the C does not have.** The disc has more than pictures, music and text that the C cannot give.
Counted 2026-12-25 on US, after LZSS (JP has the same kinds):

| Files | What is there |
|---|---|
| `DT/` (26) | 544 TIM pictures and 3 TMD models |
| `CD/` (158) | The files of the battles: the models, the motions and the effects of the dragons, the weapons, the reflectors, and the TIM pictures. [`battle-files.md`](battle-files.md) has each kind of block. |
| `SND/` (114) | 12 songs (sequence and samples), and 51 sound banks |
| `XA/` (4) | The streamed music and voices |
| `AV/` (1) | The logo movie |

The tables of the exe and the overlays (numbers, layouts, text) stay in the JSON files above. The C has
only their types (CLAUDE.md, rule 1), so those files are necessary too. They are in `cache/<disc>/data/`:
`stats.json` has the numbers of the game, and `layout.json` has the places on the screen. Each object and each member has
its name from the C. Since 2026-12-25 the tables of these two files have real names, for example
`gWeaponStats` with `price` and `power` ([`names.md`](names.md), "Names of the data pass").

| Path | What it is |
|---|---|
| `cache/shared/files/` | The 287 files that are the same on the two discs, and `FONT.BIN` |
| `cache/<disc>/files/` | The 18 files of this disc: 11 of `DT/`, 2 of `XA/`, 2 of `SND/SE/`, `EC.DAT`, and 2 small tables |
| `cache/<disc>/files.txt` | The index: the sector, the size, the kind, the folder, the SHA-1 and the path of each file |

- **The bytes do not change.** Each file has the bytes of the disc, still packed. The two discs have the
  same path for the same file, so a later step can put another file in its place.
- **A stream** (`XA/`, `AV/`) has 2,336 bytes for each sector, because the sound decoder needs the
  subheader.
- **No code.** The exe and the seven overlays have only a line in the index. A read of an overlay gives
  zeros to a buffer that the game does not use. The preparation checked the SHA-1 of the overlay.
- **The letters of LIBGPU** are a part of the exe. The preparation copies those 2,560 bytes to `FONT.BIN`.
- **The filler file** `DUMMY.DAT` is not in the cache, and no code names it. A read of a sector that the
  cache does not have stops the program with a message.
- **The same sectors.** `disc_image.c` finds the file of each sector from the index. So the CD functions,
  their times and the game C did not change.
- **The two discs together.** The second preparation writes only the files of its own disc. It compares
  each shared file, and it writes a file again only if the file is not correct.
- **At each start,** the program checks that each file is there with its size. The preparation also
  checks the SHA-1 of each file that it wrote.
- **`--game us|jp`** selects the game. Without it, it is the last disc that you prepared. `--disc` still
  reads the disc file: the compares with the emulator use it.

**The size and the time** (2026-12-25, Debug build, clang on Windows): 214 MB for the two discs, with
their data files. The first preparation takes 3.4 seconds, and the second disc takes 2.1.

**The proof** (2026-12-25, US `SLUS_007.34` and JP `SLPS_015.14`). `prepare_test.py` compares each file
with the disc, through `tools/disc.py`. `tools/native/cache_run.py` plays the runs of `native/tests/`
two times, from the disc and from the cache, and compares the GPU words, the pictures, the sound, the
objects and the cards. All 54 runs are the same (27 US, 27 JP). In five of them (`breeding-*`, `training-*`, `lab-us`),
some words of the state differ, and the same words also differ between two runs from the disc
([`HANDOFF.md`](HANDOFF.md), "Traps"). A run with no memory card got an empty one for this compare.

### The home folder

All that the program writes for the player goes in one folder, `--home`. Its form follows the
guide of RecompLauncher (`recomplauncher-agent.md` in
[RecompLauncher-SDK](https://github.com/elripalda/RecompLauncher-SDK), read 2026-12-24), and the
notes of the owner's BoF3 PC port. With no `--home` and no `--data`, the program uses the first of
these folders that it finds a variable for (owner, 2026-12-24):

1. The folder in `RECOMPLAUNCHER_DATA`, which that launcher sets.
2. On Windows, `%APPDATA%\DragonSeeds`. On Linux, `$XDG_DATA_HOME/dragon-seeds`, or
   `~/.local/share/dragon-seeds`.

| Path | What it is |
|---|---|
| `cache/<disc>/data/*.json` | The data files of `us` or `jp`. The two discs can be there together. |
| `cache/shared/files/`, `cache/<disc>/files/`, `cache/<disc>/files.txt` | The game files ("The game files", above). |
| `cache/<disc>/ready.txt` | The build number of these files. |
| `cache/ready.txt` | The last disc that is ready. It has one name for the two discs, so a launcher can look for it. |
| `saves/*.sav` | The saves of the player, one file for each ("The saves", below). |
| `settings.txt` | The selected game, the disc files, the screen and the controls of the player ([`launcher.md`](launcher.md)). |
| The logs | Not made yet. They must not go in `cache/`: that launcher does not back it up. |

- **The build number** is a SHA-1 of all that the files get from the program: the objects, their
  types and addresses, and the code map. A new version of the program with other tables makes the
  files again. Nobody has to change a number by hand, except `MAKE_VERSION` for a new form of the
  files with the same tables.
- **A preparation that stops in the middle** is not ready. The program removes the two
  `ready.txt` files first, and writes them last. Before that, the loader reads all files again.
- **Lines on the standard output:** `progress 0.4 <text>`. The last line is
  `progress 1 Already built` if there was no work. For a wrong disc it is
  `wrong-input game <cause>`.
- **Exit codes:** 0 is ready, 2 is a wrong option, 20 is a wrong disc file, and 24 is another
  stop of the preparation. A start of the game gives 23 if the data is not ready. 20 and 24 have the same meaning in the BoF3 PC port.

For a release, the parts of `recomplauncher.json` that this supports are below. We do not have
this file yet, and nobody tried the program with that launcher:

```
"inputs": [{ "id": "game", "label": "Your Dragon Seeds disc (.cue)", ...,
             "check": { "ids": ["SLUS-00734", "SLPS-01514"] } }],
"prepare": { "args": ["--prepare", "--disc={input:game}", "--home={data}"], "done": ["{data}/cache/ready.txt"] },
"start": { "args": ["--home={data}", "--window"] }
```

`start` does not need the disc: the game files are in the cache. The file also needs `saves`, with `{data}/saves/*.sav`.

### The saves

Decided (owner, 2026-12-24): the saves of the player are plain files in `saves/`, and not the image
of a memory card. The owner's BoF3 PC port has one file for each save too.

- **A file is one save.** It has the bytes that the game writes: 8,192 bytes, with the two copies
  of the save block and their checksums ([`save.md`](save.md)). It has no directory and no other
  part of a card. Its name is the name that the game gives, for example `BASLUS-00734` and five
  more characters, with `.sav` after it.
- **The game sees one card, in slot 1.** At the start, the program makes a card in memory from the
  files, in the order of their names. After each command of the game, it writes the files that
  changed, and removes the file of a save that the game deleted. The library and the BIOS model
  are the same as for a card file, and the game C did not change.
- **The two discs use the same folder.** The game shows only the files with its own product code.
- **The limits of a card stay:** 15 saves. With more, the program stops at the start with a
  message. A window that selects between more saves is a later step.
- **The safe write is the same as for a card file:** a second file, then the change of its name. If
  another program changed a save during the game, the program stops and does not write over it.
- **Slot 2 is empty** without `--card2`. So the trade, the two-player battles with two cards and
  the forest with a second card still need that option.
- **`--card1`** uses a card file and not the folder. The compare with PCSX-Redux needs this form.
  With `--data`, nothing changed: a slot is empty without its option.

**The proof** (2026-12-24, US `SLUS_007.34` and JP `SLPS_015.14`). `native/tests/save_test.py` plays
three runs two times with the same buttons, with a card file and with the folder: a save over an
old one (`trophy`), the first save of a new game (`new-save`), and a new start of the program that
continues with that save and saves again (`reload`). After each run, all saves are the same, byte
for byte. The card file has a compare with PCSX-Redux for these runs ([`native-plan.md`](native-plan.md)).

**Different from the BoF3 PC port.** Its files have one copy of the block, with no card header. Ours
keep the header and the second copy, because the checksum includes the header and the game reads
the file in this form. **Different from a card:** a card has its files in the order of their
creation. After a new start, the folder has them in the order of their names
([`DIVERGENCE.md`](DIVERGENCE.md)).

## json-c

The pin is the release tag `json-c-0.19-20260627`, with one patch of ours
(2026-12-22). `tools/setup.sh` has the URL and the SHA-256. It builds a static
library for the host in `$DS_TOOLS/json-c`. The setup needs the host tools
`cmake` and `cc` for this.

- **Not 0.18.** In strict mode, 0.18 refuses each byte above `0x7F`. Measured:
  it refuses 26 of the 206 JP data files and 3 of the 205 US files.
- **0.19 reads all of them.** Measured on both discs, with the flags
  `JSON_TOKENER_STRICT` and `JSON_TOKENER_VALIDATE_UTF8`: 0 files refused. For
  each file, the tree that json-c writes again is equal to the tree that Python
  reads from the input. The JP files have 94,353 strings, and 5,934 of them
  have a character above U+007F. The US files have 95,112 and 3.
- **The patch.** In 0.19, `json_object_put` has its call to free a child inside
  `assert()`. A release build defines `NDEBUG`, so it frees no array and no
  object that has a member. The loader fills the objects at each overlay load,
  so this leak grows. Measured with the leak check of GCC and clang: a release
  build of 0.19 leaks about 14 MB for the files of one disc, a debug build
  leaks nothing, and a release build with the patch leaks nothing.
  `tools/patches/json-c-put.patch` moves the call out of `assert()`. Upstream
  knows the error (issue 1041) and has a fix on its main branch, after 0.19.
  Remove the patch when a release has the fix.
- **Windows.** The patched 0.19 builds as a static library with CMake, Ninja
  and clang 22.1.8 (target `x86_64-w64-windows-gnu`) on the owner's machine,
  and the test below passes there on both discs. MSVC is not tested.
- **The test.** `tools/native/jsonc_check.py --version jp --prefix <folder of
  json-c>` writes the JSON file of each data file to `build/`, reads each one
  with `tools/native/jsonc_check.c` in strict mode, and compares the result.
  `--sanitize` adds the leak check. The test needs a disc, so CI does not run
  it.
- Not tested: a file that json-c must refuse (wrong UTF-8, a control
  character), and the loader of the pilot with 0.19.

## Alternatives for the PS1 build

| Form | Result |
|---|---|
| One header of macros for each data file | **Selected.** One line for each object, and one missing-file message |
| `#include` of one fragment inside each initializer | It gives the same bytes. It needs four lines and one file for each object |
| A generated C file in `build/` from a tracked description | Not built. It needs a second description of the types |
| Values compiled into the native program | Rejected (owner): the program must hold no game data |

The first two forms were compiled with an array of 100,000 values. GCC 2.8.0
and the Cygnus compiler gave the same 200,000 bytes for both, in less than
0.1 s. The long line that a macro makes is not a problem.

## Traps

- GCC aligns each array and struct to 4 bytes, also `u8 [4]` and `u16 [293]`.
  Both compilers do this. A `u8` object alone has no alignment.
- An object can end before the next label. In SM, a table of 18 pointers has
  text after it and no label between them. The tool stopped at the first word
  that is not an address.
- Each name that a C file uses must be an object or become a member. A name in
  the middle of an array makes the link fail.
- A flag of one word that the C reads as `gFlag[0]` must stay an array of one.
  With `s32 gFlag`, two functions of TM did not match (`gCardBothReady`).
- With a `[2][4]` table, a US function can need a flat index from row 0. See
  the five rows of TM, VM and CM in [`refactor-targets.md`](refactor-targets.md).
- A label can be in the middle of a picture. The three icons of TM and VM have
  labels at the CLUT and the pixels only. The first icon starts before the first
  label, in the bytes that looked like the end of the table before it.
- Bytes after the end of a string are not always zero. The last string of CM
  has two such bytes on both discs, so its array is 2 longer than the string.
  Zero bytes of 4 or more after an object are an object or a `pad` line.
- Two images can have the same table at different places and with different
  names. CM and VM have the same weapon and reflector names. No C of CM reads
  them.
- The symbol maps can still have a name that is no longer an object. Remove it,
  or a reader can think that the object exists.
- An unmatched prototype in one file is an error after the change to one
  header. `Dlg_AnimateFace` had an argument at the call and none at the
  definition. The unused argument changes no code.
- After a change to a config, delete the `.split-job_<name>` stamp only.
- A gap of 2 bytes or more after the last object of a data file needs a `pad`
  line. The linker aligns each file to 2 bytes only (`subalign: 2`), and the
  assembler adds no bytes at the end of a section. DM has pads of 2, 3, 4, 6
  and 7 bytes. A gap of 1 byte needs none. A pad can be necessary before a
  file with no jump table: the exe has one after `data_load.c`.
- Zero bytes at the start of `.data` can be the end of a library object in
  `.text`. In DM the 12 bytes before the first table are the end of `VLC`:
  its start plus its size in [`sdk.md`](sdk.md) gives the exact address. Use
  a `pad` line. Do not make an object.
- A second name for a member can often become the member with no difference.
  In DM, 10 names became members, and all functions match on both discs. Try
  the member before you keep the name.
- Try the shared type before you write a view. A `u8` that reads one byte of
  an `s16` member needs no cast, because the result goes to a `u8`.
- If `table[i][0]` changes the code of a table of rows, try `*table[i]`. It
  matched `Debug_ViewDragons` on both discs.
- `gendata.py` refuses the tag `TEXT` for a pointer to a row of glyphs
  (`GlyphS (*name[3])[10]`). DM gives this object the tag `LAYOUT`.
- The tag `MODE` is for a word that selects a mode or its first step. DM has
  5 such words. The tag `FLAGS` is for masks that select bits (5 objects of
  VS).
- The order of the work variables can be different on the two discs. Then the
  data file needs one full list for each disc (DM `data_work.c`).
- A work area can have words that are not zero and that no C reads. JP DM has
  two, and US does not have these objects.
- A structure copy from a string needs an object with a struct type
  (`NameString` in DM). A `char` array needs a cast.
- An `extern` array with rows of a fixed length can be wrong on one disc.
  `gOptMainRects` of the exe has 1 row of 10 on US and 2 rows of 6 on JP.
- A `.rodata` object of the map can hold two strings. `gBootPicturesFile` was one
  object of `0x18` bytes, and on US it is two strings.
- `gendata.py` reads the address of an `IN_IMAGE` function from the map of
  its overlay. The function must be in that map on both discs.
- Do not declare a function with `IN_IMAGE` in `exe.h`. A data file of an
  overlay includes `exe.h`, and `gendata.py` stops there. The exe has
  `src/main/overlay_funcs.h` for this, and only its `data.c` includes it.
- `tools/rename.py` does not change
  `config/overlay_funcs.symbol_addrs.<version>.txt` (read from its code, not
  run). After you rename a function that an exe table points to, change that
  file too.
- A pointer table of rows can be flat in the C. In VS, a cast of the table to
  `Prim ***` changed JP code. `p = (Prim *)&table[row][k][j]` did not.
- `const` can change the order of a load and a store. In VS JP `0x800C0264`,
  the plain read of a `const` table moved the load. A cast without `const`
  keeps it (`REFACTOR(view)`). US does not need the cast.
- A local for a member address can keep the base register. VS `0x800B7C54`
  needs `obj = gFighterModels[1]` when the label in the middle is removed.
- `reloc.py` compares with the names of the last link. After a label becomes
  a member, it can give a difference until `make` links the image again.
- An object can be on one disc only. Four count tables of the US pause code
  of VS are not on JP. Put the definition and the declaration in
  `#ifndef VERSION_JP`.
- `gendata.py` reports a function that the header does not declare. Declare
  in the image header each function that a table points to.
- No C reads a count table when only a mesh pointer goes to it. Look at the
  pointer targets before you give the tag `UNKNOWN`.
- GCC aligns each array and struct of `.data` to 4 bytes. An array of two
  `u8` that starts at `4n + 2` must be two `u8` objects. In SM the two boosts
  of the Nursery have a macro that reads them as one array. A cast to a
  struct of two `u8` gives the same code as an array.
- One text can have two JP labels: one from the code and one from a pointer
  table. The link stops with a duplicate symbol. Remove one label from the
  map.
- A gap between two work variables can be part of the first one. If the gap
  has the same size on both discs, make the object longer. If not, use a
  filler with the tag `UNKNOWN`.
- A function can read past the end of a table. `Tournament_Run` of SM reads
  row 5 of `gTournamentStatSpread`, which has 4 rows. Do not make the table
  longer.
- The PS1 compilers do not agree on bit fields. Measure a new bit-field
  struct on each disc. Do not use the US offsets for JP.
- The loader table describes the ordering tables of the exe (`gOt0` and
  others) as structures since the bit-field support. Before, they were
  opaque.
- json-c 0.18 with the flag `JSON_TOKENER_STRICT` refuses each byte above
  `0x7F`, so it refuses all JP text (measured). The
  [change log](https://github.com/json-c/json-c/blob/master/ChangeLog) of 0.19
  has the correction, issue 875. Without the flag, 0.18 reads the text, and it
  also accepts a comma after the last member.
- `LAYOUT_OFFSET` cannot use the same form on all compilers. The old compilers
  have no `offsetof`. The null-pointer form gives a warning on a modern one.

## What the tests do not prove

- **An image with thousands of objects.** O1 has 8. The label list of SM (US)
  has 1,041. The time to find types and ends is the large part (**inferred**).
- **Data that overlays share with the exe.** The exe reads one object of an
  overlay (`native-spike.md`, section 4).
- **Layouts that differ between the discs.** O1 differs in one length only.
- **Unions, enums and `double`.** The tool stops at an object that has one.
- **Real floats and bit fields that are not zero.** The four objects of SM
  are zero on both discs.
- **A host with big-endian numbers or 32-bit pointers.** The tests ran on
  x86-64, with two bit-field layouts (`-mms-bitfields`).
- **The loader with json-c 0.19.** The loader tests used 0.18, the version of
  Ubuntu. 0.19 is tested only as a reader ("json-c").
- **A pointer to the end of an array.** The tool stops.
- **String literals.** Text that a function uses as a literal is compiled into
  its object, so it is also in a native program. O1 has one: a file name.
- **Windows.** The host tests ran on Linux x86-64.
- **The game.** No game code ran with the loaded data.

## Decisions

**Decided (owner, 2026-12-22).** The pilot does not do all of these yet. The
list after the table gives the work that each decision adds.

| Point | Decision |
|---|---|
| File format | JSON. The native program reads it with the library [json-c](https://github.com/json-c/json-c). Its `COPYING` file is the MIT license text (read 2026-12-22), so rule 7 permits it. |
| Files | One file for each group of objects, not one for each image. |
| Glyph text | The decoded text is the record. The loader changes it back to codes. |
| Programs | One native program for the two discs. |
| Data that the game changes | The loader fills the objects of an overlay at each load of that overlay, as the PS1 does. It fills the exe objects at start. It does not fill them at a soft reset (changed 2026-12-23, [`native-plan.md`](native-plan.md)). |
| `const` data | A seam macro: `const` on PS1, nothing on a host. |
| Exe declarations | One shared header for the exe objects. It comes before the data lanes of DM, VS and SM. |
| The launcher cache | One home folder in the form of RecompLauncher (owner, 2026-12-24): "The home folder". With no option, it is a folder for the user, and the saves are plain files in it: "The saves" (owner, 2026-12-24). |

Work that the decisions add:

1. **json-c.** Done (2026-12-22, "json-c"): release 0.19 and one patch. The
   first text of this item was: pin a release and its hash, as `tools/setup.sh` does for the
   other tools. Check that it builds for Windows x64 with the compiler of the
   native build: its README gives CMake and vcpkg for Windows and does not
   name MSVC. The test reader of the pilot stays a test tool.
2. **Groups.** The order of the objects in a C data file is the order in the
   image, because the PS1 build must match. So a group cannot be a C file. Done
   2026-12-24: the purpose tag of each definition is its group ("Tags"), and
   the 20 tags give 20 files for each disc.
3. **Text.** Done for the codec (2026-12-22, [`text-codec.md`](text-codec.md)):
   `tools/native/textcodec.py` writes each known code as its character and
   each other code as an escape, so text to codes gives the bytes of the
   disc for each object. No text object waits for a complete map. 99.93 % of
   the US text units and 92.64 % of the JP units decode to a character or a
   named control code. 431 US objects with no C declaration are reached only
   through other data, and most are text lines of SM
   ([`data-map.md`](data-map.md)).
4. **One program.** 219 C files have a `VERSION_JP` conditional, and array
   lengths differ between the discs. The matching C does not change for this
   (PLAN, section 4). Done 2026-12-24 ([`native-plan.md`](native-plan.md), "7. One
   program for the two discs"): compile the game C two times,
   one time for each disc, with a prefix on each name, and select one set at
   start from the boot file of the disc. The overlays need the same method,
   because 56 names collide between them ([`native-spike.md`](native-spike.md)).
5. **`const`.** Add the macro to the seam header. `gendata.py table` stops
   for a `const` object until then.
6. **Exe header.** 250 objects that two or more files share have
   declarations that disagree ([`data-map.md`](data-map.md)). Each function
   must still match after it takes the shared declaration.

**What the tool does now (2026-12-24).** Items 1 to 5 are done. The text of item 3
has its test in `check --data`, and the macro of item 5 is `DISC_CONST`. For
item 6, the exe has one shared header. [`HANDOFF.md`](HANDOFF.md) counts the
declarations that still disagree.

## The order of work

**Decided (owner, 2026-12-22).** The decisions above are the end state. The
work goes in this order, so that each step has a check against the retail
game before the next step starts.

1. **The shared exe header.** The check is `make` on both discs.
2. **The data lanes of the images.** The check is the round trip:
   `gendata.py check --data` changes the JSON back to PS1 bytes.
   - Each definition gets a tag that names its assumed purpose. Step 5
     makes the groups from the tags.
   - Text is decoded text, with an escape form for each code that the map
     does not know, for example `{1A2F}`. So the text codec is reversible
     from the start, and the JP text becomes more readable as the JP map
     grows. No text object waits for a complete map.
3. **One native program for each disc that runs.** The two programs become
   one later. The method for that is to compile the game C one time for each
   disc and select a set at start. The matching C does not get run-time
   conditionals for the disc.
4. **A compare with the emulator.** Done 2026-12-24 for the menus, a battle
   and the Lab ([`native-plan.md`](native-plan.md), "The compare of the game
   objects"). The retail game in the emulator and the
   native program get the same inputs, and a tool compares the game objects
   one by one. The names, addresses and types of the data definitions are
   the schema of this compare. Until this step, nothing checks that the
   native program does what the retail game does.
5. **The groups and the one program for the two discs.** Done 2026-12-24
   ([`native-plan.md`](native-plan.md), "7. One program for the two discs" and
   "8. The groups of objects").

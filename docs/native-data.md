# Game data in C, with the values from the disc

Status: **measured** 2026-12-22 on `JOB/O1.X`, US (`SLUS_007.34`) and JP
(`SLPS_015.14`). Only O1 uses this method in the tree. The pointer tests used
`JOB/SM.X` (US) in a scratch copy. A line that says **inferred** or
**estimate** is not a measurement.

## The design

One tracked C file for each image defines the objects: type, name and length.
It holds no value. Git never holds a value (CLAUDE.md, rule 1). Two builds
take the values from the disc in two forms.

| | PS1 matching build | Native build |
|---|---|---|
| `DISC_INIT(name)` becomes | An initializer | Nothing: the object has memory only |
| The values come from | C macros in `build/<version>/gen/` | A JSON file that a loader reads at start |
| Written by | `gendata.py values`, from `make` | `gendata.py json`, at install |
| Game data in the program | Yes: it is the retail image | **No** |
| Proof | The image has the retail SHA-1 | Each loaded field equals the disc |

```c
#define DISC_DATA "job/o1/data.h"
#include "disc_data.h"

Rect16 D_8009E6AC[11] DISC_INIT(D_8009E6AC);
```

| File | Holds |
|---|---|
| `src/job/o1/data.c` | The definitions, in the order of the image |
| `src/job/o1/o1.h` | The types, the layout checks, and one declaration for each object and function of O1 |
| `include/disc_data.h` | The seam: the two forms of `DISC_INIT` |
| `include/layout.h` | The seam: size and offset checks at compile time |
| `tools/native/gendata.py` | The generator |
| `tools/native/gendata_table.h` | The C types of the loader table |

### The C is the only description

`gendata.py` runs the preprocessor on the data file and parses the types.
There is no second table, so nothing can drift from the C. These guards hold
the outputs together:

- `make` proves each type, length and order against the retail bytes.
- `gendata.py` calculates the address of each object from the C. It must be
  equal to the address in the symbol map.
- `gendata.py check --data FILE.json` changes the JSON back to PS1 bytes and
  compares them with the image.
- The JSON and the loader table have a short hash of each type. The loader
  must stop if they are different: the program and the file are then from
  different versions.
- The loader table asserts the host size of each object with no pointer.

A schema that writes the C header was not selected. The game C needs the types
in C, and the PS1 build proves only the C. A schema adds a second language and
one more place for an error.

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

## O1

| | US | JP |
|---|---|---|
| Section | `0x8009E460`-`0x8009E774` | `0x8009C824`-`0x8009CAC4` |
| Bytes | 788 | 672 |
| Objects | 8 | 8 |
| Codes in `gStoryText` | 293 | 235 |
| Objects with a pointer | 0 | 0 |
| Objects with a type that is not known | 3 | 3 |

- The three unknown objects are 4 bytes each, and no C reads them: US
  `0x8009E704`, `0x8009E72C` and `0x8009E734`. They are `u8 [4]`.
- `gDlgTextDone` and `gDlgPageWait` are not objects. They are the members
  `unk18` and `unk1C` of `gDlgWork`. The C and the symbol maps now say so.
- `Dlg_AnimateFace` read `D_8009E738` as a struct, and
  `Story_RunAfterBattle` read it as an array of 15 words. Both now use the
  array.
- After `gStoryText` there are 2 bytes of padding. GCC makes them.
- O1 has no BSS. Its work variables are in `.data` with stored values. The BSS
  objects that O1 uses belong to the exe, and `o1.h` does not declare them.

## How to do the next image

1. **Measure.** List the labels in `asm/<version>/job/<name>/data/` and the
   address words. Find how each C file declares each object. The end of an
   object is not always at the next label.
2. **Write the header.** Make `src/job/<name>/<name>.h` with the types and one
   declaration for each object. Remove the `extern` lines from the C files.
   Make inner objects into members.
3. **Write `data.c`** (or `data_<part>.c`). Put the objects in address order.
   Give each length. Where the discs differ, use `VERSION_JP`. Define bytes
   that no C reads as `u8 name[N]`, with a comment.
4. **Describe a pointer with its C type.** Declare the target in the header.
   `s16 *gTable[18]` gives `&gText[0]`, and `void (*gFuncs[20])(void)` gives
   function names. Null gives `0`. The tool stops if an address goes to no
   declared name, or to a part with another type.
5. **Change the config.** `[0xD48, data, o1_data]` becomes
   `[0xD48, .data, data]`. A `const` object needs a `.rodata` line. The objects
   between two asm parts can have a data file of their own.
6. **Add the JP address of each object** to the JP map of the image.
7. **Check the functions:** `try.py -q` and `reloc.py -q` must print 0 on both
   discs.
8. **Check the data,** then build:

   ```sh
   python3 tools/native/gendata.py check src/job/o1/data.c --version us
   make
   make VERSION=jp
   ```

9. **Write the native files** and check them:

   ```sh
   python3 tools/native/gendata.py json  src/job/o1/data.c --version us --out build/us/native/o1.json
   python3 tools/native/gendata.py table src/job/o1/data.c --version us --out build/us/native/o1_table.c
   python3 tools/native/gendata.py check src/job/o1/data.c --version us --data build/us/native/o1.json
   gcc -std=gnu89 -DVERSION_US -Iinclude -Itools/native -I. -c build/us/native/o1_table.c -o build/us/native/o1_table.o
   ```

`make` finds each file named `data*.c`, so the `Makefile` needs no new line.

### With no disc

- The five functions and the loader table compile for x86-64.
- `gendata.py table` runs.
- The PS1 form of `data.c` stops with a message that tells you to run `make`.
- `data.c` with no selected form also stops. It never gives zeros without a
  message.
- CI does not change. It runs no `make` and no compiler.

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
| One `const` object of SM (US, scratch) | SM has the retail SHA-1. No native form (see "Open") |

The host test was a program in `build/native-data-pilot/` with a small JSON
reader. It is not in the tree and it is not the loader of the game. It filled
each object with `0xA5` first, loaded the file two times, and compared each
field with the image. It took the PS1 addresses from the linked ELF, not from
`gendata.py`. GCC used `-fsanitize=address,undefined`.

The test program stopped with a message for each of these files: an object is
missing, a type hash is different, and a number is too large for its type.
`gendata.py` stopped for each of these: a missing object at the start, in the
middle or at the end, a wrong length, two types for one name, a wrong image
hash, and an output path in the repo that is not in `build/`.

## The file format

**Recommendation: JSON, one file for each image.** The alternative was a binary
file: name, type hash and packed values.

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
- **Pointers.** JSON has a name: `"D_800E4F44[0]"`, `"nodes[1].next"`,
  `"Town_Load"` or `null`. The test of the binary form had no pointers. It needs
  a table of names.
- **Dependency.** The test reader is about 60 lines of C. It reads only the JSON
  that `gendata.py` writes: numbers, names with no escapes, and members in the
  order of the type. A reader for files that people edit must accept more.
  A permissive library is the other choice.
- **US and JP** have the same object names. Lengths and values differ, so each
  disc has its own file. The file has the disc and the SHA-1 of its image.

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
- The symbol maps can still have a name that is no longer an object. Remove it,
  or a reader can think that the object exists.
- An unmatched prototype in one file is an error after the change to one
  header. `Dlg_AnimateFace` had an argument at the call and none at the
  definition. The unused argument changes no code.
- After a change to a config, delete the `.split-job_<name>` stamp only.
- The tool prints a note for a 32-bit number in the RAM range. The type can be
  a pointer that no one found. It does not look at 16-bit numbers.
- `LAYOUT_OFFSET` cannot use the same form on all compilers. The old compilers
  have no `offsetof`. The null-pointer form gives a warning on a modern one.

## What the pilot does not prove

- **An image with thousands of objects.** O1 has 8. The label list of SM (US)
  has 1,041. The time to find types and ends is the large part (**inferred**).
- **Pointers inside structs on real data.** A synthetic struct passed, with both
  PS1 compilers and the change to JSON names and back. It was not loaded on the
  host.
- **Pointers in the JP build.** The pointer tests used US only.
- **Data that overlays share with the exe.** The exe reads one object of an
  overlay (`native-spike.md`, section 4).
- **A pointer from one data file to an object in another.** The table has the
  external objects, but no test linked two tables.
- **Layouts that differ between the discs.** O1 differs in one length only.
- **Unions, bit fields, enums, `float` and `double`.** The tool stops at them.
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
| Data that the game changes | The loader fills the objects of an overlay at each load of that overlay, as the PS1 does. It fills the exe objects at start and at a reset. |
| `const` data | A seam macro: `const` on PS1, nothing on a host. |
| Exe declarations | One shared header for the exe objects. It comes before the data lanes of DM, VS and SM. |
| The launcher cache | Not decided. It is a decision of the launcher phase. The build writes to `build/` until then. |

Work that the decisions add:

1. **json-c.** Pin a release and its hash, as `tools/setup.sh` does for the
   other tools. Check that it builds for Windows x64 with the compiler of the
   native build: its README gives CMake and vcpkg for Windows and does not
   name MSVC. The test reader of the pilot stays a test tool.
2. **Groups.** The order of the objects in a C data file is the order in the
   image, because the PS1 build must match. So a group cannot be a C file. Each
   definition needs a group name that `gendata.py` reads, and the tool writes
   one JSON file for each group. The list of groups is not designed yet. At
   each load of an overlay, the loader must find the objects of that overlay
   in the group files.
3. **Text.** A text object can move only when its code map is complete and
   reversible on its disc: text to codes must give the bytes of the disc. The
   US codes for letters and digits are decoded. The JP codes are decoded only
   in part ([`text.md`](text.md)). So the JP code map and a round-trip test on
   each text table of both discs come before the text objects. `gendata.py
   check --data` must do that test. 431 US objects with no C declaration are
   reached only through other data, and most are text lines of SM
   ([`data-map.md`](data-map.md)).
4. **One program.** 219 C files have a `VERSION_JP` conditional, and array
   lengths differ between the discs. The matching C does not change for this
   (PLAN, section 4). A proposal, not decided: compile the game C two times,
   one time for each disc, with a prefix on each name, and select one set at
   start from the SHA-1 of the disc. The overlays need the same method,
   because 56 names collide between them ([`native-spike.md`](native-spike.md)).
5. **`const`.** Add the macro to the seam header. `gendata.py table` stops
   for a `const` object until then.
6. **Exe header.** 250 objects that two or more files share have
   declarations that disagree ([`data-map.md`](data-map.md)). Each function
   must still match after it takes the shared declaration.

## The order of work

**Decided (owner, 2026-12-22).** The decisions above are the end state. The
work goes in this order, so that each step has a check against the retail
game before the next step starts.

1. **The shared exe header.** The check is `make` on both discs.
2. **The data lanes of the images.** The check is the round trip:
   `gendata.py check --data` changes the JSON back to PS1 bytes.
   - Each definition gets a tag that names its assumed purpose. The files stay
     one for each image for now. The groups are made from the tags later.
   - Text is decoded text, with an escape form for each code that the map
     does not know, for example `{1A2F}`. So the text codec is reversible
     from the start, and the JP text becomes more readable as the JP map
     grows. No text object waits for a complete map.
3. **One native program for each disc that runs.** The two programs become
   one later. The method for that is to compile the game C one time for each
   disc and select a set at start. The matching C does not get run-time
   conditionals for the disc.
4. **A compare with the emulator.** The retail game in the emulator and the
   native program get the same inputs, and a tool compares the game objects
   one by one. The names, addresses and types of the data definitions are
   the schema of this compare. Until this step, nothing checks that the
   native program does what the retail game does.
5. **The groups and the one program for the two discs.**

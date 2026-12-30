# The plan for the first native program

Status: milestones 1 to 4 are **done and measured** on both discs
(2026-12-23). Milestone 5 is done (2026-12-24), and its compare has a tool. Each number comes from the doc that
the line names. A line that says **guess** has no measurement.

This is step 3 of "The order of work" in [`native-data.md`](native-data.md):
one native program for each disc that runs. Since 2026-12-24 the two are one
program ("7. One program for the two discs"), and the commands here are for it.

## What "runs" means

The program is the matching C, compiled for x86-64, with a platform layer in
place of the PsyQ library (PLAN, section 4). Step 3 is done when the program
shows the title, starts a game, plays a battle and saves, with picture, input
and sound.

Step 3 does not prove that the program does what the retail game does. Step 4
proves that, with a compare against the emulator. So step 3 must leave the
program ready for that compare (milestone 5).

## The milestones

Each milestone has a check of its own. Do them in this order. The lane counts
are a **guess**.

### 1. The link

Build the US game C as one x86-64 program with CMake.

- Each PsyQ library function is complete, or it stops the program and prints
  its name (CLAUDE.md, rule 4).
- The PsyQ names get a prefix on a host. The game calls `open`, `read`, `rand`
  and `printf` as PsyQ functions, and these names must not go to the C
  library of the host.
- A generated header gives each image a prefix for its names. 56 names are in
  two or more overlays ([`native-spike.md`](native-spike.md)). The same
  method later gives each disc a prefix, for one program for the two discs.
- The GTE macros and the asm statements of six VS files get a host form
  behind seam macros. The PS1 form must keep the match.
- The four objects at fixed file addresses use `PS1_ADDR`.

**Check:** the link has no undefined symbol with GCC and with clang. The
program stops at the first library call that is not complete. `make` and
`make VERSION=jp` print `OK` for all eight images.

**Size:** 1 to 2 lanes.

**Done for US (measured 2026-12-23, US `SLUS_007.34`).** One lane, 30
minutes.

```
cmake -S native -B build/native/gcc -G Ninja -DCMAKE_C_COMPILER=gcc
cmake --build build/native/gcc
build/native/gcc/dragon-seeds
```

- The program links with GCC 15.2 and clang 21.1.8 in WSL, and with clang
  22.1.8 on Windows (target `x86_64-w64-windows-gnu`). No symbol is undefined
  and no symbol has two definitions.
- It stops at `EnterCriticalSection`, the first library call of `Game_Main`
  (`src/main/80012F08.c`). The exit code is 3.
- 579 C files are in the program: exe 154, CM 18, DM 59, O1 6, SM 185, TM 21,
  VM 22 and VS 114. 3 files are for JP only. 17 files are LIBPRESS (see
  below).
- `native/platform/` is the platform layer. It has 177 library functions:
  the 171 of [`sdk.md`](sdk.md), `memcpy`, and 5 of LIBPRESS. 14 are complete
  and 163 stop. The 16 GTE operations stop too.
- The 14 complete functions are `__main`, `atoi`, `bcopy`, `bzero`, `memcpy`,
  `memset`, `strcat`, `strcmp`, `strcpy`, `strncat`, `strncmp`, `strncpy`,
  `printf` and `sprintf`. They do not call the C library of the host, because
  the PsyQ functions give other results: `atoi` reads `0x`, `0b` and octal,
  and the string functions accept a null pointer. The lane read these rules
  from the US library asm. No PS1 run checked them.
- `tools/native/names.py` writes one rename header for each image, from the C
  through the preprocessor. Each name that an overlay defines gets the prefix
  of its image. `--prefix` adds one more prefix for the disc: 2,843 names get
  `us_`, and that program links too.
- `native/platform/psyq_api.h` gives each PsyQ name the prefix `Psx_`. No
  name that the program defines is also a name of glibc (`nm` compare).
- The exe names an overlay thing with the mark `IN_IMAGE`. New marks: the VS
  function `Battle_RunFrame` (`0x800B9644`) and the VS object `gFighterStats` (`0x800EE5B8`).
- `include/gte.h` has the 7 GTE macros that six VS files had as their own asm
  statements. All six files kept their match.
- Two SM objects had no definition: `gShopGearKind` (US `0x800F874D`) and
  `gEndingStep` (US `0x800F8926`). They are in `src/job/sm/data_shop.c` now.
- No seam at the overlay loader was necessary for the link.

Warnings of the host compilers (GCC): 147 casts of a pointer to an integer,
48 of an integer to a pointer, 84 variables with no use, and 17 others.

**Left out, and why.**

- **LIBPRESS.** The 17 C files of LIBPRESS in `JOB/DM.X` are library code that
  writes to the MDEC registers. The program does not have them. The 5
  functions that the game calls stop, with their PsyQ names. Decided: the
  platform layer gets these 5 functions. See "Decisions".

**JP links too (measured 2026-12-23, JP `SLPS_015.14`).** 571 C files: exe 148, CM
19, DM 59, O1 6, SM 184, TM 21, VM 22 and VS 112. The program links with the
same three compilers, and it stops at `EnterCriticalSection` with exit code
3. The cause of the first stop of `names.py` was a JP name for the VS object
`gFighterStats` in `src/main/80017104.c`. The exe gets the address of that
object from `config/overlay_funcs.symbol_addrs.jp.txt` now, with the VS
function `Battle_RunFrame`.

**Found for the next milestones.**

- **Objects with no value.** The data objects and the library sine table
  `rcossin_tbl` are zero now, and nothing tells it. Milestone 2 must fill
  them or stop. `gendata.py` does not write the sine table, because it is
  library data.
- **Declarations that disagree.** A link with `-flto` reports 202 names: 142
  library functions, 59 game functions, and the object `gFighterStats`.
- **Reads and writes past the end of an object.** They depend on the next
  object in PS1 memory, and a host does not keep that order. Examples:
  `src/job/sm/800A24F4.c:57`, `src/job/sm/800AAFC0.c:496` and
  `src/job/vs/800C0508.c:156`. GCC at `-O3` can change two of these loops.
  Use the Debug build until they are corrected.
- **`GsOT_TAG` on Windows.** The trap of
  [`native-spike.md`](native-spike.md) is gone: both fields have one base
  type, and the size check compiles on Windows.
- The table files of `gendata.py table` for the 51 US data files compile with
  the rename headers. They are not linked yet.

### 2. The data load

Put the loader of the contract ([`native-data.md`](native-data.md), "The
contract of the loader") in the program. Start from the test program of the
O1 pilot. Use the pinned json-c. The loader fills the exe objects at start,
and the objects of an overlay at each load of that overlay. This milestone
adds the seam at the overlay loader ([`modes.md`](modes.md), "The loaders").

**Check:** the program writes each object back as JSON, and the result
agrees with the input for all 52 data files.

**Size:** 1 lane.

**Done for US and JP (measured 2026-12-23, US `SLUS_007.34`, JP
`SLPS_015.14`).** One lane, 40 minutes.

```
python3 tools/native/nativedata.py json --version us
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue>
python3 tools/native/nativedata.py check --version us --program build/native/gcc/dragon-seeds
```

- `native/platform/data_load.c` is the loader of the contract. It reads all
  files and checks them before it writes to an object. (Until 2026-12-24 it read
  the files of one image at each fill: "8. The groups of objects".) It uses
  json-c in strict mode with the UTF-8 check.
- CMake writes the tables with `gendata.py table` and links them in place of
  the data files. A data file with no table stops the compiler.
- The program fills the exe objects at start. With no `--data` option it
  stops, and the message tells how to make the data files.
- `native/platform/text_codes.c` changes decoded text back to glyph codes.
  `nativedata.py` writes its code map from the maps of `textcodec.py`, so the
  maps have one record.
- **The check.** The check mode fills each object with `0xA5`, fills all
  eight images, does both again, and then writes each object back from host
  memory through the tables. `nativedata.py check` compares the result with
  the input.

| Disc | Files | Objects | Numbers | Texts | References | Fixed addresses | Differences |
|---|---|---|---|---|---|---|---|
| US | 52 | 2,084 | 245,499 | 7,085 | 1,810 | 30 | 0 |
| JP | 53 | 2,064 | 246,358 | 6,998 | 1,803 | 30 | 0 |

- The result is the same with GCC and clang in WSL, with clang on Windows,
  and with the address and undefined-behavior checks of GCC and clang. Those
  checks report nothing.
- `gendata.py check --data` changes the files that the program wrote back
  to PS1 bytes. All 105 files give the bytes of the disc.
- No bit field and no `float` of the discs has a value that is not zero. So
  the lane also tested invented values, with 0 differences.
- 43 wrong inputs each stop the program with exit code 3 and a message. In
  41 of them the program had written to no object. The other 2 stop before
  an image starts. Examples: a number out of range, an object removed, a
  member with another name, a reference to nothing, another `image_sha1`, a
  character that the code map does not have.
- **Fixed addresses.** `native/platform/ps1_addr.c` has host memory for PS1
  `0x8010B000`-`0x801FFFFF` and for the scratchpad, `0x1F800000`-`0x1F8003FF`.
  Each other address stops the program. `0x8010B000` is the lowest fixed
  address in the data of both discs (`gModelMeshes[1]`). US `JOB/SM.X` ends at
  `0x8010DFF0`, above that start. On PS1 the two uses share that RAM. On a
  host they do not, because the SM objects are host objects.
- **The sine table.** `rcossin_tbl` (US `0x8005509C`, JP `0x800533F8`) is
  library data that `src/job/vs/8009FCE0.c` reads. It is a data definition
  now, `src/main/data_trig.c`, with the tag `LIBRARY`. Its values come from
  the disc as for game data. The library data before it and after it stays
  asm. So the exe has 88 data objects on US and 79 on JP.
- The normal run fills the exe and stops at `EnterCriticalSection`, as
  before.

**Not done, and why.**

- **The fill at an overlay load.** Done later (2026-12-23, milestone 4, "The
  overlay load"). The text of that time: the overlay fills ran only in the check
  mode, because the CD functions are not ready. Proposal: the CD read of the
  platform layer fills the image when the file is a `JOB/*.X`. All seven
  loaders go through `File_Load`, `File_StartLoad` and `CdRead`, so no
  matching C changes. A seam macro would change seven matched functions on
  each disc.
- **The fill at a reset.** Decided: no fill there. See "Decisions".
- CMake does not check the version of json-c or our patch.
- Only the Debug build was tested.

### 3. Pointer size and addresses

- Put the 245 PS1 address constants (50 files) behind `PS1_ADDR`.
- Add one macro for the 24-bit link of a GPU packet. It corrects 43 casts.
- Correct the other casts that cut a pointer to 32 bits (101 in total), and
  the 36 integers that the C uses as pointers.
- Check the 17 struct types that have another size on x86-64. Correct
  `GsOT_TAG` for the Windows layout.

The numbers are from [`native-spike.md`](native-spike.md), section 3.

**Check:** each changed function still matches on both discs. The host build
has no warning about a cast between a pointer and an integer.

**Size:** 2 to 3 lanes. Each change is matching work.

**Done for US and JP (measured 2026-12-23, US `SLUS_007.34`, JP
`SLPS_015.14`).** Four lanes at the same time, 9 to 18 minutes each: the
exe, the five small overlays, SM and VS. Two of them ran again for the two
objects below.

```
python3 tools/native/spike.py --version us --cc clang
cmake -S native -B build/native/gcc -G Ninja -DCMAKE_C_COMPILER=gcc
cmake --build build/native/gcc
```

- `make` and `make VERSION=jp` print `OK` for all eight images. 82 C files
  changed.
- The host build has no warning about a cast between a pointer and an
  integer: GCC 15.2 and clang 21.1 in WSL, US and JP. The Windows target
  was a compile check of the changed files of three lanes, not a link.
- The counts of `spike.py`, from the syntax tree of clang:

| Form | US before | US after | JP before | JP after |
|---|---|---|---|---|
| Integer to pointer | 219 | 3 | 221 | 5 |
| Pointer to integer | 148 | 3 | 153 | 6 |
| Address constant, not behind `PS1_ADDR` | 81 | 0 | 81 | 0 |
| Address constant, behind `PS1_ADDR` | 0 | 254 | 0 | 250 |

- **What is left.** Each row that is left has the type `sptr` or is library
  code. `src/job/dm/800A8ECC.c:12` is LIBPRESS, which is not in the native
  program. The others are the two functions below.
- **`PS1_ADDR`.** Each PS1 address constant is behind the macro. The
  addresses are the file buffers in `0x8010B008`-`0x801FC000`, the
  scratchpad, and two addresses above 2 MB.
- **`PS1_LINK`** (`include/ps1_addr.h`) is the macro for the 24-bit link of a
  GPU packet. On PS1 it is the address as an integer. On a host,
  `native/platform/ps1_addr.c` gives each place a number of 24 bits, and
  `Ps1_LinkTarget` gives the place back. The game copies a link from one tag
  to another, and no game code uses a link as an address. A test with 20,000
  places and the sanitizers agrees.
- **Pointer types.** Variables, parameters and local prototypes have pointer
  types. The sums are on pointers. Three places need the form
  `base + (offset + 4) - 4`, tagged `REFACTOR(order)`
  ([`refactor-targets.md`](refactor-targets.md)).
- **`sptr`** (`include/common.h`) is an integer with the size of a pointer.
  Decided (owner, 2026-12-23): use it where no pointer form matches. Two
  functions use it: the US arm of `src/job/sm/800ADDCC.c` and the JP arm of
  `src/job/sm/800B4E2C.c`. Retail adds an address as the second operand
  there, and GCC puts a pointer first. The PS1 bytes are the same, so the
  proof against the retail game does not change. The cost: these two
  functions keep an address in an integer, against the seam rule.
- **The movie state.** `MovieWork` (`src/job/dm/dm.h`) holds its four buffers
  as pointers. Seven DM files had their own copies of the struct, and they
  use the one type now.
- **The work of the LZSS file.** The code got the ring as the address of
  another object plus 3. On a host that write goes outside the object. The
  work is one struct now, `LzssWork` at `gLzssWork` (US `0x8008AA98`, JP
  `0x80092160`). A host test decoded 200 invented streams with the
  sanitizers, with 0 differences.
- **`gZeroTransMatrix`** (VS, US `0x800C4750`, JP `0x800C2878`) is one `MATRIX` of
  0x20 bytes. It was a `VECTOR` and an object of unknown type.
  `SetTransMatrix` reads offsets 0x14 to 0x1C of it (US library asm,
  `psyq/libgte/mtx_12.s`).
- The data load check agrees after these changes: 2,083 US objects and
  2,063 JP objects, 0 differences.
- `spike.py` counts an address behind `PS1_ADDR` apart.

**Found for the next milestones.**

- **Two addresses with no host memory.** `0x80600000` is the buffer of the
  screenshot function (`src/main/80017F34.c`). `0x80700000` is the buffer for
  reads from a development host (4 exe files). `ps1_addr.c` stops the
  program there. The second is reached only when `Host_IsPresent` finds a
  host, so the `open` of the platform layer must fail there.
- **The file buffers must be one block.** The game adds offsets to
  `0x80120000` and `0x80160000`, and the movie area overlaps the archive at
  `0x80160000`. `ps1_addr.c` has one block for `0x8010B000`-`0x801FFFFF`.
- **`GsIMAGE`** has 28 bytes on PS1 and 40 on a host. `GsGetTimInfo` of the
  platform layer fills it, so it must use the host layout.
- **`GsMapModelingData` and `GsLinkObject4`** get model files in the file
  buffers. On PS1 the first one changes file offsets to addresses in place.
  A host pointer does not fit there. This is from knowledge of PsyQ, not
  measured.
- **Declarations that disagree** are still there. Examples from the lanes:
  `AddPrim` with three arguments in `src/job/sm/800D189C.c:106`,
  `Movie_Start` in `src/job/dm/800A6DF0.c:10`, and `Shot_Start` in
  `src/job/sm/800DB6F4.c`.
- **A retail defect with no caller.** `Lzss_DecodeChunk`
  (`src/main/80016B78.c`) does not end when `gLzssClearPending` is 1 and a stop flag
  is set: its clear loop saves the wrong counter. No C calls the function.
  Read from the C, not measured.
- **A second one.** The backward copy of `Mem_Move` (`src/main/800158AC.c`) does
  not end, because its counter is unsigned and the test is `i >= 0`. No C calls
  the function, so it has no host form. Read from the C, not measured.
- Not done: the check of the 17 struct types that have another size on
  x86-64. The lanes found no struct with a pointer that the game reads from
  file data.

### 4. The platform layer

Write the library functions in the order that the boot reaches them
([`modes.md`](modes.md): mode 0, mode 1, then mode 2 with the title in
`JOB/DM.X`). [`sdk.md`](sdk.md) has the list: 171 functions without the float
helpers.

| Part | Libraries | Check |
|---|---|---|
| Base | LIBC2, LIBAPI, LIBETC: strings, `rand`, `VSync`, callbacks | `rand` gives the sequence of the PS1 library, from a run of the emulator |
| Picture, 2D | LIBGPU (23 functions), the 2D functions of LIBGS, a GPU model with the full VRAM | The VRAM of one fixed frame of the title agrees with the VRAM of the emulator |
| Files | LIBCD, LIBDS: file reads from the disc of the player | The SHA-1 of each file that the program reads |
| Input | LIBPAD (done, see below) | A recorded input gives the same menu states |
| 3D | LIBGTE (17 functions), the GTE operations, the model functions of LIBGS | Vectors from PCSX-Redux for each GTE operation. The VRAM of one battle frame |
| Memory card | LIBMCRD (done, see below) | A save file that the emulator loads, and the reverse |
| Overlay load | The CD read fills the data of a `JOB/*.X` (done, see below) | The first overlay function runs with its data |
| Sound | LIBSND (28 functions): a sequence player and an SPU model (done, see below) | Each write to the sound chip agrees with a record of the emulator |
| Streams | The XA streams, and the movies of `JOB/DM.X` (MDEC) | The pictures of the movie agree with the emulator. The sound agrees with a recording of the emulator (done, see below) |

The files for a compare (VRAM, vectors, saves) come from the disc of the
player or from a run of the game. They stay in `build/` (CLAUDE.md, rule 1).

**Size:** the largest part of step 3. No estimate before milestone 1 shows
the first results.

**The Base part is done for US and JP (measured 2026-12-23, US
`SLUS_007.34`, JP `SLPS_015.14`).** One lane, 36 minutes.

```
cmake -S native -B build/native/gcc -G Ninja -DCMAKE_C_COMPILER=gcc -DRECORDS=$PWD/build/native
cmake --build build/native/gcc
ctest --test-dir build/native/gcc
```

- The program runs past `EnterCriticalSection` and `ResetCallback`. It stops
  at `SsInit` of LIBSND, which `Snd_Init` calls (`src/main/80017F34.c:396`).
  The exit code is 3. So the audio backend with no device is the next part.
- 20 library functions are complete and 157 stop. The new ones are `rand`,
  `EnterCriticalSection`, `ExitCriticalSection`, `ResetCallback`,
  `DMACallback` and `VSync`. The game does not call `srand`. The BIOS file
  functions stay for the memory card part.
- **The evidence.** The lane read each function in the library asm of both
  discs (`psyq/libc2/rand.s`, `psyq/libapi/a36.s` and `a37.s`,
  `psyq/libetc/intr.s`, `intr_dma.s`, `vsync.s` and `intr_vb.s`). It
  measured the US behavior in PCSX-Redux with the bundled OpenBIOS, not with
  a retail BIOS. The first `ResetCallback` turns interrupts on, so it ends
  the critical section of `Game_Main`. One vertical blank has 263 lines.
- **`rand`.** `tools/native/rand_record.lua` records each call of `rand` in
  the demo battle, with no input. The function agrees with the record:

| Disc | Calls in one chain from state 0 | Results compared | Differences |
|---|---|---|---|
| US | 4,000 | 3,980 | 0 |
| JP | 4,000 | 3,984 | 0 |

- The records stay in `build/` (CLAUDE.md, rule 1). Give their folder to CMake with
  `-DRECORDS=<folder>`. Without it, CTest does not have the `rand` test.
- **The frame clock** (`native/platform/frame_clock.c`). Time passes only in
  `Clock_Step`, which is one vertical blank. The clock never reads the time
  of the host. `VSync` calls it until the frame that the game waits for. One
  step calls the host function, then the pad handler of the BIOS, then it
  adds 1 to the count, then it calls callback slots 0 to 7. With interrupts
  off, the last three wait.
- **What the later parts call.** The window: `Clock_SetHostFrame`, to show
  the picture and to wait. A mode with no window: nothing. The input:
  `Interrupt_SetBiosVBlankHandler`, with `Clock_StepCount` as the index of a
  recorded input. The CD, the MDEC and the SPU: `Interrupt_SetHandler`,
  `Interrupt_Raise`, `Interrupt_SetDmaHandler` and `Interrupt_EndDma`. A
  library function that waits for hardware calls `Clock_Step`.
- **Stops.** `VSync` with interrupts off, before `ResetCallback` or in a
  handler stops the program. The PS1 has a timeout there.
  `EnterCriticalSection` in a handler stops too: the PS1 behavior is not
  measured.
- **The test.** The target `base-test` has 6 tests: the order of the clock
  and the callbacks, four stops, and `rand`. All pass with GCC and clang in
  WSL for both discs, also with the address and undefined-behavior checks.
  On Windows with clang the lane ran the test program directly.
- **Not checked.** `VSync` and the callbacks in a JP run. `DMACallback`
  against a run: its callers are LIBPRESS files. The wait for an interlace
  field. A retail BIOS. A frame of the native main loop: the program stops
  before it.

**Found for the next parts.**

- `Movie_PlayLogo` (`src/job/dm/800A6DF0.c`) loops on `VSync(1)`, which does
  not wait. Time passes in that loop only if a CD or movie function calls
  `Clock_Step`.
- `Movie_WaitFrame` (`src/job/dm/800A8904.c`) counts down from `0x800000` for
  a flag, with no library call. The callback of `DecDCTout` must run before
  it, or the game takes its timeout path.
- There is no option for a number of frames in a mode with no window yet.
- JP starts the line counter of the vertical blank in another mode. `VSync`
  gives only differences of counts, so no `VERSION_JP` code was necessary.
  This is from the asm, not from a JP run.

**The audio backend with no device is done for US and JP (measured
2026-12-23, US `SLUS_007.34`, JP `SLPS_015.14`).** The sound part replaced it
on the same day ("The sound" below): `libsnd.c` has its state of the VABs now.

```
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --sound-log sound.txt
ctest --test-dir build/native/gcc
```

- `native/platform/sound_no_device.c` has the 28 functions of LIBSND that the
  game calls. The program runs past `SsInit` and stops at `PadInitDirect` of
  LIBPAD, which `Game_Main` calls next. 129 library functions stop now.
- **Seven functions have a state or a result that the game can see**, and they
  do what the library does: `SsInit`, `SsSetTableSize`, `SsVabOpenHead`,
  `SsVabTransCompleted`, `SsVabClose`, `SsSeqOpen` and `SsSeqClose`. The game
  prints an error and loads no music when one of them gives the wrong number.
  `SsVabOpenHead` also gives each VAB its place in the sound memory, and it
  writes the same values to the VAB header as the library.
- **21 functions had no effect** until the sound part.
- **The log.** Each call is one line with the frame number of the frame clock,
  and a call that does nothing has the words "no effect". The log goes to
  stderr, or to the file of `--sound-log`.
- **The evidence.** The functions were read in the library asm of both discs
  (`psyq/libsnd/` and `psyq/libspu/`). `tools/native/sound_record.lua` records
  six of the functions in PCSX-Redux with no input. The record has each VAB
  header before and after the call. `sound-test record` makes the same calls
  and compares each result and each byte of the headers:

| Disc | Frames | Calls compared | VAB headers | Sequences | Differences |
|---|---|---|---|---|---|
| US | 14,000 | 18 | 5 | 1 | 0 |
| JP | 14,000 | 18 | 5 | 1 | 0 |

- The run goes from the boot to the load of the demo battle. The game closes
  the music there, and it loads three VABs after that. So the record also
  checks the use of sound memory that became free.
- The records stay in `build/` (CLAUDE.md, rule 1). Give their folder to CMake with
  `-DRECORDS=<folder>`. Without it, CTest does not have the test
  `sound-record`.
- **A missing argument in the matched C.** `SsVabTransBody` has two parameters:
  the body and the number of the VAB. `Snd_LoadBgm` (`src/main/80017F34.c`) and
  `Snd_LoadSeBank` (`src/main/80017F34.c`) gave one. On PS1 the number was in
  `$a1` from the line before, so the bytes matched. On a host the second
  parameter has no defined value. The C gives both now. The prototypes of
  `SsSeqSetVol`, `SsSeqSetCrescendo` and `SsSeqSetDecrescendo` are those of the
  library too. All six changed files match on both discs.
- **Tests.** `sound-test` has the state of the VABs and of the sequences, with
  invented headers, and two stops. All pass with GCC and clang in WSL and with
  clang on Windows, for both discs. The address and undefined-behavior checks
  of GCC and clang report nothing.
- **Stops.** A sequence number outside the table stops the program. The PS1
  library uses such a number with no check.
- **Not checked.** The time of a transfer to the sound memory: here it takes no
  frame. The native calls after the boot: the program stops before it loads a
  sound file, so only the test makes these calls.
- `gSeqTable`, the table that the game gives to `SsSetTableSize`, stays zero.
  The library keeps PS1 addresses in it. A compare of memory with the emulator
  (milestone 5) must leave it out.

**The start of the picture part is done for US and JP (measured 2026-12-23,
US `SLUS_007.34`, JP `SLPS_015.14`).**

```
ctest --test-dir build/native/gcc -R picture
```

- The program runs through the start of the pads, the cards and the display. It
  stops at `DsInit` of LIBDS, which `Cd_Init` calls. 37 more library functions
  are complete, and 92 stop now. No window shows the picture yet.
- **The model of the GPU** (`native/platform/gpu.c`) has the full VRAM and the
  two ports of the PS1 GPU. `libgpu.c` writes the same words to them as the
  library does. The model has the fill, the copies, the flat rectangle, the
  settings and the display. Each other draw command stops the program with its
  number: the polygons, the lines and the sprites are next.
- `Gpu_SetListener` gives each word to a function before the model gets it. The
  test uses it, and a second renderer can use it later.
- **LIBGS and LIBGTE** (`libgs.c`, `libgte.c`): the start, the two frame buffers,
  the ordering tables, the camera, the lights and the fog. `libgte.c` holds the
  32 control registers of the GTE. The library has a sine table and a root
  table. Formulas give the same numbers here.
- **LIBPAD and the cards** (`libpad.c`): each port has no controller, because no
  input device is ready. `MemCardInit`, `MemCardStart` and `_bu_init` have empty
  bodies. They start a driver that works only after a command, and each function
  that gives a command stops the program. (Later on the same day the pads and the
  empty card slots came: "The input, and the menus" below. The full library came with "The
  memory card".)
- **The evidence.** The functions were read in the library asm of the US disc, and
  the JP objects of LIBGS, LIBGPU and LIBGTE are the same.
  `tools/native/picture_record.lua` records the boot in PCSX-Redux, up to the
  first pass of the main loop. It also calls `GsSetRefView2` and
  `GsSetFlatLight` 2,000 times with invented numbers. `picture-test record` makes
  the same calls:

| Disc | Cameras | Lights | Words in lists | Words to the control port | Images | Differences |
|---|---|---|---|---|---|---|
| US | 2,001 | 2,003 | 47 | 5 | 4 | 0 |
| JP | 2,001 | 2,003 | 47 | 5 | 2 | 0 |

- The compare also has 21 objects of LIBGS, the GTE control registers, and each
  pixel of the VRAM at the end. The records stay in `build/` (CLAUDE.md, rule 1).
  Give their folder to CMake with
  `-DRECORDS=<folder>`.
- **An object that was too small.** `GsDISPENV` had the type `RECT` (8 bytes), and
  `PutDispEnv` reads and writes 0x14 bytes there. On a host that write goes into
  the next object. The type is `DISPENV` now, and `src/main/80015388.c` still
  matches on both discs.
- **Tests.** `picture-test` also has a check with invented values and three stops.
  All pass with GCC and clang in WSL and with clang on Windows, for both discs.
  The address and undefined-behavior checks report nothing.
- **Stops.** A camera with a parent object (`super`): only `src/job/vs/800C0D84.c`
  uses it, and it needs `GsGetLw`. `SquareRoot0` with a negative number: the
  library reads outside its table then. A camera more than 46,340 units from the
  place that it looks at can cause this, if both are far from the center.
- **Not checked.** These were read in the asm only: `GsInitGraph2`,
  `GsSwapDispBuff`, `GsSortOt`, `ClearImage`, `StoreImage`, `MoveImage`, and a
  display other than 320 x 240. A copy in the VRAM that overlaps its source. The
  text that `ResetGraph` prints on a PS1 is left out.

**Found for the next parts.**

- `GsGetTimInfo` writes pointers into a `GsIMAGE`. Check the layout of that type on
  a 64-bit host before you write the function.
- In PCSX-Redux, a breakpoint does not stop at an address that Lua just wrote to
  the PC. A script that repeats a call must prepare the next call itself.
- A random formula in Lua must stay below 2^53. A larger product loses bits, and
  the numbers repeat after a short time. Count the different lines of a record.

**The Files part is done for US and JP (measured 2026-12-23, US `SLUS_007.34`,
JP `SLPS_015.14`).**

```
python tools/disc.py ls --hash <cue> > build/native/disc-us.txt
cmake -S native -B build/native/gcc -G Ninja -DCMAKE_C_COMPILER=gcc -DDISC_US=<cue> -DRECORDS=$PWD/build/native
cmake --build build/native/gcc
ctest --test-dir build/native/gcc -R files
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue>
```

- The program reads the disc of the player: `--disc` names the `.cue` file or the
  `.bin` file. The program looks for the boot file, and stops if the disc is the
  other one. A fault in the dump stops the program with a message.
- It runs through `Cd_Init`, and through the first `File_Load` and `Lzss_Decode` of
  `Game_Main`. It stops at `GsGetTimInfo` of LIBGS, which `Tim_LoadAt` calls. 18 more
  library functions are complete, and 74 stop now.
- **The files.** `disc_image.c` reads the sectors and finds a file by name. `libcd.c`
  has LIBCD and LIBDS. `libapi.c` has `open`: it gives -1 for a device that a retail
  PS1 does not have, so `Host_IsPresent` finds no host.
- **The time.** A read gives 150 sectors in one second, and `Clock_Step` counts it. The
  movement of the head takes no time here. In the emulator it takes about 66 vertical
  blanks. A command is also complete at once. All game code that uses `CdRead` waits
  for the end of the read, so this changes only the length of a load.
- **The evidence.** The functions were read in the library asm of the two discs.
  `tools/native/files_record.lua` records each call from the game to LIBCD and LIBDS in
  PCSX-Redux, with no input, for 3,000 vertical blanks. `files-test record` makes the
  same calls and compares the results. `files-test disc` reads each file of the disc
  with `CdRead` and compares its SHA-1 with `tools/disc.py`, which is a separate reader:

| Disc | Calls in the record | Reads with the same checksum | Calls left out | Files with the same SHA-1 | Bytes | Differences |
|---|---|---|---|---|---|---|
| US | 66 | 8 | 1 | 314 of 314 | 223,685,775 | 0 |
| JP | 66 | 8 | 1 | 314 of 314 | 223,705,681 | 0 |

- The call left out is for the stream of the movie: `CdRead2`.
- One bit is not compared. On JP the status after the first read has bit `0x20`
  (the drive reads), because the PS1 needs time to stop. The game tests only bit `0x10`.
- **A pointer that was cut.** `File_Load` had its target in an `s32`, and seven load
  functions called it in that form. A host pointer has 64 bits. The target is a pointer
  now, and so are the null arguments of the CD functions. 12 C files changed, and all
  eight images still match on both discs.
- **The overlay address.** The seven load functions give `PS1_ADDR(gOverlayBase)` to
  `File_Load`. The platform layer has no memory there, so the program stops at the first
  load of an overlay. The overlay part must take its place.
- **`CdReadSync` gives -1** when the last read started more than 1,200 vertical blanks
  ago, also when that read is complete. The library does this, so the native function
  does it too. The game does not see it: `File_ReadSync` calls `CdReadSync` only while a
  read waits (`gCdReadPending`).
- **Stops.** A command or a second read before the end of a read, a read with another
  sector size, a command that is not in the list of `libcd.c`, and a wait with the
  interrupts off.
- **Tests.** `files-test` also has a check with an invented disc and nine stops. All pass
  with GCC and clang in WSL and with clang on Windows, for both discs. The address and
  undefined-behavior checks report nothing.
- **Not checked.** A read at normal speed, and a program that reads while the picture
  runs: neither occurs in the game code. The time of a load on a real PS1.

**Found for the next parts.**

- `DsCommand`, `DsPacket` and `DsMix` need the queue of LIBDS. The CD audio part below has
  it, so `DsFlush` and `DsSystemStatus` use it too.
- `CdSearchFile` finds only the first 64 files of a folder, as in the library. `CD` and
  `SND` have more. The game uses it only for `DRATOC.TBL`, and its own table for all
  other files.

**The main loop up to the first overlay load is done for US and JP (measured
2026-12-23, US `SLUS_007.34`, JP `SLPS_015.14`).**

```
DS_DISC=us DS_END=overlay DS_OUT=build/native/loop-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/picture_record.lua
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --gpu-log build/native/gpu-us.log
python3 tools/native/gpulog.py build/native/loop-us.txt build/native/gpu-us.log
```

- The program runs through the rest of the start of `Game_Main`, and through modes 0
  and 1. In mode 2 it stops at the first load of an overlay: `Load_Dm` uses the PS1
  address of `JOB/DM.X`, and the platform layer has no memory there. 4 more library
  functions are complete, and 70 stop now.
- **The functions.** `GsGetTimInfo` finds the picture and the CLUT of a TIM. `FntFlush`
  has no window to draw, because `FntOpen` is not ready. `PadGetState` tells that the
  port has no controller, and `PadSetAct` has no motor to turn. They were read in the
  library asm of the US disc. The JP code of all four is the same.
- **The evidence.** `picture_record.lua` with `DS_END=overlay` records the words to the
  GPU from the boot to the load of the overlay, with no input. The new option
  `--gpu-log` writes the words of the native program, and `gpulog.py` compares the two.
  This is the first compare of the full program with the emulator:

| Disc | Words to the control port | Words in lists | Images | Differences |
|---|---|---|---|---|
| US | 12 | 93 | 4 | 0 |
| JP | 12 | 93 | 2 | 0 |

- **A buffer that was too small.** `Title_Options` (`src/job/dm/8009F658.c`) gave
  `GsGetTimInfo` a buffer of 32 bytes. `GsIMAGE` has 28 bytes on PS1, but 40 on a host. So
  the function wrote past the end of the buffer there. The buffer is a `GsIMAGE` now, and
  the type is in `include/psyq.h`. The other callers have a buffer of the correct size.
- **Not checked.** The game objects at the overlay load, for example `gRngSeed`. The
  compare has only the words to the GPU.

**The overlay load is done for US and JP (measured 2026-12-23, US `SLUS_007.34`, JP
`SLPS_015.14`).**

```
DS_DISC=us DS_END=movie DS_OUT=build/native/movie-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/picture_record.lua
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --gpu-log build/native/gpu-us.log
python3 tools/native/gpulog.py build/native/movie-us.txt build/native/gpu-us.log
```

- The program loads `JOB/DM.X`, and runs `Title_Load` and the start of `Movie_PlayLogo`.
  It stops at `DecDCTReset`, which `Movie_InitStream` calls.
- **How it works** (`native/platform/overlay.c`). The address of the overlays has a buffer
  of its own. `CdRead` tells the overlay part when a read to that buffer starts and ends.
  The sector gives the name of the overlay. At the end of the read, the objects of that
  overlay get their values from the data files. No game C changed for this.
- **The disc must have the same overlay.** The program compares the SHA-1 of the bytes
  with `image_sha1` of the tables, and stops if it is different. The values come from the
  data files, so a changed disc must not go on with the data of another one.
- No C file of an overlay defines an object that has no table (`nm` of all objects, both
  discs). So the fill gives each object of the overlay its first value.
- **The evidence.** The new end `DS_END=movie` of `picture_record.lua` stops at the first
  instruction of `Movie_Start`. The words to the GPU, from the boot to that place:

| Disc | Words to the control port | Words in lists | Images | Differences |
|---|---|---|---|---|
| US | 22 | 139 | 4 | 0 |
| JP | 22 | 139 | 2 | 0 |

- `Movie_Start` finds its file by a name in the data of DM (`gMovieFile`). The program
  comes to `DecDCTReset` only if that name is correct. So DM runs with its data.
- `image_sha1` agrees with the SHA-1 of the file on the disc for the seven overlays of each
  disc.
- **Tests.** `files-test` also loads an invented overlay two times, and has four stops: a
  wrong sector, a part of an overlay, a changed overlay, and an address after the start.
  All 31 tests pass with GCC in WSL, with the sanitizers of clang, and with clang on
  Windows, for both discs. `nativedata.py check` has 0 differences.
- **Not checked.** The real load of the six other overlays: the program does not come to
  them yet. The second load of DM, which comes after the logo movie. The game objects at
  that time against the emulator.

**The logo movie is done for US and JP (its sound came later) (measured 2026-12-23, US
`SLUS_007.34`, JP `SLPS_015.14`).**

```
DS_DISC=us DS_END=loading DS_OUT=build/native/loading-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/picture_record.lua
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --gpu-log build/native/gpu-us.log
python3 tools/native/gpulog.py build/native/loading-us.txt build/native/gpu-us.log
build/native/gcc/movie-test us frames <folder> <cue>
```

- The program plays the movie to its end. It stops at `GetTPage`, which
  `Load_DrawNowLoading` calls (`src/main/80012F08.c`). 13 more library functions are
  complete, and 57 stop now. On JP no button ends the movie, so the program cannot come to
  the title without it.
- **The file.** `AV/J_BF.STR` is the only movie file, with the same SHA-1 on both discs. It
  has 70 frames of 320 x 240, version 2.
- **The game shows 59 of the 70 frames.** It stops when frame 60 comes. Frames 59 to 70 are
  all black, so the game hides no picture (`movie-test frames`, US).
- **The stream** (`native/platform/cd_stream.c`): the ring of `StSetRing` and the frames
  in it. `StGetNext` lets one vertical blank go by when no frame is ready, because the
  game calls it in a loop with no `VSync`.
- **The decoder** (`native/platform/libpress.c`): `DecDCTvlc` makes the codes, and
  `DecDCTin` and `DecDCTout` make the pixels. The tables come from the MPEG-1 standard and
  from formulas. A script compared them with the tables on the JP disc: 131,072 of 131,072
  bit patterns, 128 step sizes and 64 cosines are the same.
- **The callback of `DecDCTout`** asks for the next part before it draws this one. The
  interrupt part keeps the next handler until this one ends, so the two buffers stay
  correct.
- **The evidence.** The new end `DS_END=loading` stops at the first `Load_DrawNowLoading`
  after the movie:

| Disc | Frames with the same codes | Words to the control port | Words in lists | Images | Differences |
|---|---|---|---|---|---|
| US | 59 of 59 | 322 | 627 | 1,184 | 0 |
| JP | 59 of 59 | 322 | 622 | 1,182 | 0 |

- For the parts of the movie, "Images" has the places and the sizes. **The pixels are not
  the same as in the emulator.** Of 13,593,600 bytes, 92.3 % are the same, 99.6 % differ by
  2 at most, and the largest difference is 11.
- The emulator uses a fast approximation. A compare of 10 frames with a decoder in
  floating point shows which one is nearer. The native decoder differs by 3 at most, and the
  emulator by 10 at most. The two are equal to it in 93.6 % and 93.7 % of the bytes.
- **Not a proof against a PS1.** The rounding of the MDEC is not fully known (psx-spx,
  "MDEC Decompression"). A record of the pixels from a PS1 can settle it.
- **Tests.** `movie-test` has invented frames, five stops, and the compare of the codes
  (`-DRECORDS=<folder>`). All 38 tests pass with GCC in WSL, with the sanitizers of
  clang, and with clang on Windows, for both discs.
- **Stops.** Frames of version 3, pixels of 15 bits, a block with the scale 0, and a stream
  with no movie. No code of the two discs uses them in the movie.
- **Not checked.** A button that ends the movie on US. The time of
  each frame against the emulator.

**The sprites and the polygons are done for US and JP (measured 2026-12-23, US
`SLUS_007.34`, JP `SLPS_015.14`).**

```
DS_DISC=us DS_END=title DS_PASSES=100 DS_OUT=build/native/title-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/picture_record.lua
DS_DISC=us DS_SEED=1 DS_OUT=build/native/gpu-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/gpu_record.lua
DS_DISC=us DS_OUT=build/native/sort-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/sort_record.lua
build/native/gcc/picture-test us replay build/native/title-us.txt
build/native/gcc/picture-test us draw build/native/gpu-us.txt
build/native/gcc/picture-test us sort build/native/sort-us.txt
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --frames 361 --picture build/native/screen.bmp
```

- The program draws "now loading", loads `JOB/DM.X` again, and does all of `Title_Load`. It
  stops at `DsMix`, in the first frame of the prologue (`Snd_PlayXa`). 22 more library
  functions are complete, and 35 stop now.
- **The prologue comes before the title.** After the movie, `Title_Load` sets the DM state
  2 (`Prologue_Run`). The title (`Title_Run`) comes at the end of the prologue, or when the
  player presses a button ([`modes.md`](modes.md), "Mode 2").
- **The GPU model** (`native/platform/gpu.c`) draws all polygons, rectangles and single
  lines, with textures of 4, 8 and 15 bits, the texture window, the four ways to mix, the
  mask and the dither.
- **The functions.** `libgs_2d.c` has the five functions that put a sprite, a line, a box or
  a polygon in an ordering table. `libgpu_font.c` has the debug font. Its picture comes from
  the exe on the disc of the player, with a check of its SHA-1.
- **`--frames COUNT`** ends the program after that number of frames. **`--picture FILE`**
  then writes the screen to a BMP file.
- **The replay.** `picture-test replay` gives all words of a record to the GPU model, from
  the boot to the end of the record. Then it compares the full VRAM:

| Disc | End | Lists | Images | Pixels with a difference |
|---|---|---|---|---|
| US | call 300 of `Prologue_Run` | 1,286 | 1,214 | 0 |
| US | call 100 of `Title_Run` | 890 | 1,214 | 0 |
| JP | call 300 of `Prologue_Run` | 1,285 | 1,212 | 0 |
| JP | call 100 of `Title_Run` | 889 | 1,212 | 0 |

- **The run.** All words that the native program sends before it stops are the same as in
  the emulator: 337 to the control port on each disc, 713 (US) and 708 (JP) in lists, and
  1,200 (US) and 1,198 (JP) images.
- **The packets of LIBGS.** `sort_record.lua` calls the five functions of the game with
  4,000 invented objects on each disc. The packets have 0 differences.
- **Invented commands.** `gpu_record.lua` gives the GPU of the emulator 384 invented
  commands, one for each cell of 32 x 32 pixels. The two discs used two different seeds:

| Kind | Commands (US + JP) | Pixels with a difference |
|---|---|---|
| Polygons of one color, rectangles, sprites, lines, and textured polygons with right angles | 328 | 0 |
| `near-*`: polygons with slopes that are not exact numbers | 224 | 66 of 229,376 |
| `open-*`: the kinds with a known difference (below) | 216 | 7,684 of 221,184 |

- **Known differences from the emulator.** In each case the native model uses the rule from
  psx-spx, or the measurement that the comments of PCSX-Redux name. PCSX-Redux does not do
  the same in all of its code:
  - It does not dither lines, or textured polygons of one color.
  - With no dither, it mixes a texture with a color before it drops the low bits. With
    dither, it drops them first, and its comment names a measurement for that.
  - With no dither, a shaded and textured polygon uses the color of one pixel for two
    pixels. Its comment calls this an approximation.
  - It makes the change for one pixel with fewer bits (`near-*`). The test fails if more
    than 2 of 1,000 pixels have a difference.
- **The limits of the kinds `open-*`** (2026-12-24, records of US with seed 1 and JP with seed
  2). The test draws each command again with no dither, and again with no mix. Then it finds a
  cause for each pixel that is still different. `CountNoCause` in `picture_test.c` has the rules:

| Kind | Different pixels, US and JP | With no known cause, US and JP | Limit for each disc | What the test permits |
|---|---|---|---|---|
| `open-line` | 101, 137 | 0, 0 | 0 | The dither of the native model |
| `open-mix` | 74, 387 | 0, 0 | 0 | In a pixel that mixes, the later limit and loss of bits of the emulator |
| `open-dither` | 1,757, 2,347 | 14, 24 | 55 (2 of 1,000) | The two causes above, and slopes as in `near-*` |
| `open-both` | 1,290, 1,591 | 24, 5 | 55 (2 of 1,000) | The color of the pixel before it, and slopes as in `near-*` |

  The dither can change a color by one step for each time that the pixel mixes, and it must
  change some pixels. Ten wrong rules in a copy of `gpu.c` show that the limits work: nine
  fail now. Before, three of these nine passed.
- **What these limits do not show.** The emulator has no dither in `open-line` and `open-dither`,
  so no record shows the pattern there. The tenth wrong rule used the color of the step before, only
  in lines with a dither. It passes. The kinds `near-shaded` and `near-both` compare the
  same pattern with the emulator.
- **Not a proof against a PS1.** The records come from an emulator. A record from a PS1 can
  settle the known differences.
- **Tests.** All 42 tests pass with GCC in WSL, with the sanitizers of clang, and with clang
  on Windows, for both discs.
- **Stops.** Lists of lines (0x48 and 0x58), sprites that the GPU reverses (0xE1, bits 12
  and 13), places below -1024, a priority outside the ordering table, and a font window with
  a background.
- **Not checked.** The time that the GPU needs for a command: the model needs no time. The
  texture cache: the model has none.

**Found for the next parts.**

- The prologue plays an XA track. The CD audio part below has its functions.
- A button is the short way to the title, so the input is useful before the window.
- The display is in the mode of 24 bits in the movie. The window must read the VRAM in
  that form then. `display.c` does this for `--picture`.

#### The CD audio, and the prologue (done 2026-12-23, US and JP)

```sh
DS_DISC=us DS_OUT=build/native/audio-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/audio_record.lua
DS_DISC=us DS_END=title DS_START=no DS_FRAMES=12000 DS_PASSES=100 DS_OUT=build/native/full-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/picture_record.lua
python3 tools/native/gpulog.py build/native/full-us.txt <the file of --gpu-log>
```

- The native program plays the full prologue and shows the title with no input. After the
  wait of the title, it loads `JOB/VS.X` for the demo battle. It stops there, at
  `GsInitCoordinate2`. 32 library functions stop now.
- **The queue.** `libcd.c` has the queue of LIBDS with 8 commands, from the library asm of
  the two discs. `DsCommand` and `DsPacket` put commands there. A command is complete at the
  next vertical blank, and then its callback comes. The queue code of the two discs differs
  only in the number of a packet after the number 2^32 - 1.
- **The position.** The drive goes through the sectors of the sound with the frame clock. The
  game reads the position each 32 passes and finds the end of the track. The sound
  itself came later ("The sound" below).
- **The speed.** The PS1 shows 59.826 frames in one second, not 60. The emulator gives 2.507
  sectors for each frame (103 intervals, US and JP), and the native drive does the same now.
  With 60 frames, the timer of the prologue ended it before the sound.
- **The compare.** The record has the full prologue and 100 passes of the title. The control
  words (17,602) and the images (1,264 US, 1,262 JP) have 0 differences. The words in lists:

| Disc | Words from the boot to the end of the prologue | Differences | Words of the title | Differences |
|---|---|---|---|---|
| US | 219,448 | 0 | 4,470 | 99, all colors of the glow |
| JP | 220,212 | 0 | 4,965 | 99, all colors of the glow |

- **A known difference in time.** The native prologue has 32 more passes, which is one
  interval of the check for the end. The game code and the loads take less time than on the
  PS1, so more passes fit in the same track. The track takes 6,769 frames in the native
  program and 6,788 in the emulator. The glow of the title uses the frame count, so its
  phase is different. `gpulog.py` counts all words after that place as different, because it
  does not move the lists.
- **The replay.** `picture-test replay` draws these two records (13,902 and 13,901 lists)
  with 0 different pixels in the VRAM.
- **Three changes in the game C.** All eight images still match on the two discs.
  - `Snd_XaPositionCallback` had the pointer to the answer in an `s32`. It is an `sptr` now.
  - `Title_Run` cleared the second save block through a field of the first one. It uses
    `gSave[1]` now.
  - `Battle_RunFrame` (VS) uses a phase with bit 31 set as an index. The PS1
    address drops that bit. The product has a cast to 32 bits now, so a
    64-bit host drops it too.
- **Tests.** `files-test` has checks of the queue and of the sound, and three more stops. All
  45 tests pass with GCC in WSL, with the sanitizers of clang, and with clang on Windows, for
  the two discs.
- **Stops.** `DsPacket` with a command that is not a seek or `ReadS`, `ReadS` with a mode that
  has no sound, and a wait for the queue with the interrupts off.
- **Not checked.** The time of a seek: the native drive needs none, and the emulator started
  the sound 19 frames after the packet. A track that repeats (`gXaLoop`): the prologue
  does not use it. The result of an error of the drive: the native drive gives no error.

**Found for the next parts.**

- The demo battle needs the 3D functions of LIBGS, LIBGTE and the GTE. This is a large part.
- Other code can use a number with bit 31 set as an index. The sanitizers of clang find it.

#### The input, and the menus (done 2026-12-23, US and JP)

```sh
DS_DISC=us DS_INPUT=native/tests/menus-us.txt DS_OUT=build/native/pad-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -portable <settings folder> -iso <cue> -dofile tools/native/pad_record.lua
DS_DISC=us DS_END=input DS_FRAMES=12000 DS_INPUT=native/tests/menus-us.txt DS_OUT=build/native/input-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -portable <settings folder> -iso <cue> -dofile tools/native/picture_record.lua
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --input native/tests/menus-us.txt --gpu-log build/native/gpu-us.log
python3 tools/native/gpulog.py build/native/input-us.txt build/native/gpu-us.log
```

- The settings folder has a `pcsx.json` of its own, so the settings of the player do not
  change. It has a controller in port 1 (`DeviceType` 0 is digital, 1 is a DualShock), no
  controller in port 2, and no memory cards.
- **The input file.** The option `--input` reads the buttons from a text file.
  `native/platform/input_file.h` tells the format. The file counts the passes of the main
  loop, not the frames. The loads need a different time on the PS1, but the passes are the
  same. So one file gives the same run in the emulator (`tools/native/input_file.lua`).
- **The controllers** (`controller.c`): a model of a digital controller and of a DualShock
  in its digital mode. It answers each command that LIBPAD sends. A controller of the host
  can set the same buttons later, and `Controller_GetMotors` gives it the motors.
- **LIBPAD** (`libpad.c`) is complete for the functions that the game calls. It has the
  steps of the library, one command for each vertical blank. The two discs differ in two
  places, which the code shows.
- **The empty card slots** (`libmcrd.c`): the start button of the title makes the game look
  for a memory card. So the menus also need `MemCardExist`, `MemCardAccept` and
  `MemCardSync`. They are complete for a slot with no card. The functions that read or write
  a card stop the program. 27 library functions stop now. (Later on the same day the full
  library came: "The memory card" below.)
- **The compare of the pads.** `input-test record` does the calls of a record again. In each
  vertical blank it compares the buffer of the game and 14 fields of each port. The DualShock
  records also have invented numbers for the motors.

| Disc | Controller | Vertical blanks | Calls | Differences |
|---|---|---|---|---|
| US | digital | 4,110 | 3,485 | 0 |
| US | DualShock | 4,109 | 3,486 | 0 |
| JP | digital | 3,846 | 2,975 | 0 |
| JP | DualShock | 3,846 | 2,976 | 0 |

- **The compare of the menus.** The two files in `native/tests/` go to the title, through the
  options, and into a new game with no memory card, to the first text. All words from the boot
  to that place:

| Disc | Passes | Words to the control port | Words in lists | Images | Differences |
|---|---|---|---|---|---|
| US | 1,150 | 5,747 | 203,321 | 1,184 | 0 |
| JP | 980 | 5,197 | 154,019 | 1,258 | 0 |

- As before, "Images" has only the places and the sizes for the parts of the logo movie.
  `picture-test replay` draws the two records with 0 different pixels in the VRAM.
- A second US run went on to the first person that speaks (1,320 passes, 240,389 words in
  lists, 0 differences). It shows that Square moves the text of the US game on, and that
  Cross does not.
- **The time of an empty slot.** `MemCardExist` needs 15 vertical blanks in the emulator, and
  `MemCardAccept` needs 17. Some commands need one more: 1 of the 4 in each digital record,
  and 3 of the 4 in each DualShock record. (The cause is known now: the driver goes to one
  slot and then to the other, one in each vertical blank. The new model of the card has this.
  The record does not show the slot of the first vertical blank, so the test tries the two
  slots and uses the correct one. After that it accepts no difference.)
- **How far the game goes.** A new game shows its first scenes and the entry of the name. Then
  it stops at `GsInitCoordinate2`, on the two discs. The options open. Continue, trade
  and the two VS modes open, and ask for a memory card.
- **Tests.** `input-test` has invented input, nine stops and the two records
  (`-DRECORDS=<folder>`). All 57 tests pass with GCC and clang
  in WSL. The 55 tests that ran with clang on Windows pass too. The new test and a run
  of the menus have no error with the sanitizers of clang. All of this is for the two discs.
- **After an update of `main`,** run `nativedata.py json` again if a function has a new name.
  The data files hold the names, and the program stops if it does not know one.
- **Not checked.** A real controller or a real PS1: the answers and the times come from
  PCSX-Redux. A controller in port 2 against the emulator. A controller that the player
  removes, against the emulator. The menus with a DualShock, against the emulator.

**Found for the next parts.**

- The window can give its buttons to `Controller_SetButtons`. The analog mode of a DualShock
  has no model yet: `Pad_Update` reads only the buttons.
- The 3D functions of LIBGS, LIBGTE and the GTE now stop a new game and the demo battle.
- A memory card opens the save, the load, the trade and the VS mode.

#### The window, and the controllers of the host (done 2026-12-23, US and JP)

```sh
build/native/gcc/dragon-seeds --window --data build/us/native/data --disc <cue>
```

- **The option `--window`** opens a window (`native/platform/window.c`, SDL3 3.4.22). Without
  it, the program has no window and runs as fast as it can, as before.
- **The speed.** The window waits for the time of each vertical blank: 263 lines of 3,413
  clocks at 53.693175 MHz (psx-spx), about 59.8 in one second. The game sees only the frame
  clock, so the time of the host changes no result.
- **The picture** has the shape of a television, 4 by 3. A smaller range of the display gives
  a smaller picture in the center. The position that the game gives the range has no effect.
- **The buttons.** The keyboard and the first controller of the host are port 1. The second
  controller is port 2. The game sees a DualShock in its digital mode, and its motors run
  the motors of the host. Port 1 always has a controller, because the keyboard is always
  there. With `--input`, only the file gives the buttons.
- **A stop** also shows its message in a dialog (`Platform_SetStopFunction`).
- **The check.** Clang on Windows, the two menu files of `native/tests/`. The run with a
  window and the run with no window give the same words to the GPU, the same sound log and the
  same last picture. The words have 0 differences from the records of PCSX-Redux.

| Disc | With no window | With a window |
|---|---|---|
| US | 4.3 s | 49.5 s |
| JP | 4.1 s | 45.9 s |

- A US run with no input file also went from the boot into a new game, with key messages to
  the window. The pictures of the window were looked at.
- **Tests.** `window-test` uses the drivers of SDL with no screen, and controllers that it
  makes itself: the picture, the keys, two controllers, the motors, and the time of 60 frames.
  All 48 tests that need no record pass with GCC and clang in WSL, for the two discs. On
  Windows, the window test and the state test of each other part pass.
- **A real controller.** The buttons work (the owner played with one, 2026-12-23).
- **Not checked.** The motors of a real controller, two real controllers, the full screen,
  and a window on Linux.

**Found for the next parts.**

- **The 3D, the memory card and the sound can go at the same time.** Read from the includes
  and the callers, not tried:

| Part | Its files | What it needs from the others |
|---|---|---|
| 3D | `libgte.c`, `libgs.c`, `gte_not_ready.c`. The GTE macros have users only in 13 files of `src/job/vs/`. | Nothing |
| Memory card | `libmcrd.c`. Three exe files call it. | Nothing for the functions. A save in the game can need the 3D, because a new game stops there. |
| Sound (done, next section) | `libsnd.c`, `sound.c`, `spu.c`, `xa.c`, the XA part of `libcd.c` and `cd_stream.c`, and the audio device of SDL | The sounds of a battle need the 3D for a check in the game. |

- All three change `psyq_not_ready.c` or `native/CMakeLists.txt`, `main.c` for a new option,
  and the docs. These are small changes. Give each part its own worktree, and let one person
  or one session join them.
- The BIOS functions `lseek`, `read`, `write` and `close` are not part of the memory card.
  Their users are the file reads from a development host (`src/main/800158AC.c`) and the screenshot (`80017F34.c`).

#### The 3D functions, and the battles (done 2026-12-23, US and JP)

```sh
DS_DISC=us DS_OUT=build/native/model-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/model_record.lua
build/native/gcc/model-test us record build/native/model-us.txt
DS_DISC=us DS_END=input DS_FRAMES=20000 DS_INPUT=native/tests/demo-us.txt DS_OUT=build/native/demo-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -portable <settings folder> -iso <cue> -dofile tools/native/picture_record.lua
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --input native/tests/demo-us.txt --gpu-log build/native/demo-us.gpu
python3 tools/native/gpulog.py build/native/demo-us.txt build/native/demo-us.gpu
```

- The demo battle runs, and a new game goes through the opening and the entry of the name to
  its first battle. 10 library functions stop now: 6 of the memory card, and 4 of the BIOS.
  (The memory card came on the same day: "The memory card" below.)
- **The GTE** (`native/platform/gte.c`) is a model of the registers and of 13 commands, with
  all flags. The 16 operations of `include/gte.h` and the library functions use it. A command
  that the model does not have stops the program.
- **The functions.** `libgte.c` has the 8 functions of the points, the angles and the fog.
  `libgs_3d.c` has the coordinate systems, the TMD models and their drawing. The camera can
  follow an object (`super` of `GsSetRefView2`), as in the battle.
- **The table of `ratan2`.** The program needs no table. The entry `i` is the angle of
  (i + 0.375) / 1024, rounded to the nearest number. This gives all 1,025 entries on the two discs.
- **The record.** `model_record.lua` calls the functions of the game with invented arguments,
  and does each command of the GTE with invented registers. Half of these registers go to the
  limits. The records of the two discs are the same file. The native code has 0 differences:

| Kind | Calls on each disc |
|---|---|
| Commands of the GTE, with FLAG | 5,200 (400 of each) |
| The 8 functions of LIBGTE, `GsSetLsMatrix` and `GsSetLightMatrix` | 4,000 |
| `GsGetLw`, `GsGetLs`, `GsGetLws` with trees of 1 to 6 systems | 1,025 |
| `GsSetRefView2` with a parent | 575 |
| Models, with 20 types of primitives | 800 |
| `GsSortObject4` | 2,400 |

- **An error of the library.** In a smooth quad with light, the library loads the normal of
  the first corner too late. The GTE then uses x and y of the normal of the last corner, and
  z of the first one. So the color of that corner is wrong on the PS1 too, and the native
  build gives the same color. PCSX-Redux has a table of these delays, and its comments name
  tests on a console.
- **The battles.** All words to the GPU are the same as in PCSX-Redux, from the boot to the
  last pass (GCC in WSL, or clang on Windows):

| Disc | Input file | Last pass | Words in lists | Differences |
|---|---|---|---|---|
| US | `demo-us.txt`: the demo battle | 2,900 | 12,570,903 | 0 |
| JP | `demo-jp.txt`: the demo battle | 2,400 | 9,604,335 | 0 |
| US | `story-us.txt`: a new game to the first battle | 5,400 | 14,494,555 | 0 |
| JP | `story-jp.txt`: a new game to the first battle | 5,400 | 10,512,457 | 0 |

- **Three places of the game C were not correct on a host.** The clang sanitizers found them.
  They are correct on a PS1. The owner permitted the change (2026-12-23), and `make` still
  gives the same 8 images on US and JP:
  - `Battle_ClipFloorToHorizon` (`src/job/vs/800C0264.c`) had a local type of 0x50 bytes for a
    `GsCOORDINATE2`, which has 96 bytes on a host. That type was a guess of the decomp. The
    function now uses `GsCOORDINATE2` and `MATRIX`.
  - `Battle_UpdateVibration` (`800C409C.c`) and `Battle_End` (`800BD118.c`) use a number with
    a flag in bit 31 as an index. The retail code does this too. A PS1 address has 32 bits,
    so the flag falls out of it. A host address has 64 bits, and the program crashed. The
    macro `PS1_INDEX` (`include/ps1_addr.h`) takes the flag away on a host. On the PS1 it is
    the plain index.
- **Six step tables of `JOB/SM.X` had the same index with bit 31**, and they use `PS1_INDEX`
  now (the owner permitted it, 2026-12-23): `gWeaponShopSteps`, `gLabRoomFuncs`,
  `gReceptionSteps`, `gBreedSteps`, `gBiobankSteps` and `gNurserySteps`. The 8 images are the
  same on US and JP. The program before the change crashed after the first battle. Runs with
  invented buttons used each table with the flag: the weapon shop on US, the Biobank and the
  Nursery on JP, and the other three on the two discs. `gJunkShopSteps` had a mask already.
- **Three more places in the Lab were not correct on a host** (the owner permitted the change,
  2026-12-23). They are behind `PSX`, and the 8 images are the same on US and JP:
  - `Reception_Menu` (`src/job/sm/800CC338.c`, US arm) read the local `k`, which had no value.
    With GCC the program crashed at the next room. With clang on Windows the room did not load
    its pictures. A host sets `k` first. (Since 2026-12-25 the C has the plain constant for
    all builds, and no seam: [`toolchain.md`](toolchain.md), section 9.)
  - `gNurseryBoosts` (`sm.h`) reads two objects as one array, and a host can put them apart.
    The loop in `Nursery_MakeDragon` (`800D1F18.c`) also reads the entry 2 before its test of
    the limit. GCC with `-O2` removed the test, and the loop did not end. A host has one array
    of three entries.
  - `Nursery_MakeDragon` writes nine values to `float v[8]`. A host has nine entries.
- **The Lab after the first battle.** `lab-us.txt` (to the pass 12,500) and `lab-jp.txt` (to the
  pass 12,000) go to the Nursery and use the two boosts and the nine values. The words in lists
  are the same as in PCSX-Redux with GCC and clang in WSL, and clang on Windows: 26,832,486 on US and 23,298,568 on
  JP. The control words and the images are the same too. One type of difference stays: the high
  halves of the last two texture words of some quads (some thousands of words, and the number
  changes with the compiler). The game never writes these halves, and the GPU does not use
  them. `gpulog.py` counts them as differences.
- **Ten functions had a declaration that is narrower than the function** (the owner permitted the
  change, 2026-12-23). `800D6EE4.c` declared `Breed_DrawNumber` with a `u8`, and the function
  takes an `s32`. A PS1 caller fills the register. Clang on Windows gives only the low 8 bits,
  so the Lab drew too many digits there. `PS1_PARAM` and `PS1_ARG` (`include/ps1_addr.h`) give
  the host the type of the function, and cut the value as the PS1 caller does. The 8 images are
  the same on US and JP. The others are `Shop_DrawGearStats`, `Text_DrawGlyphOt2`,
  `Text_SetGlyphSprite`, `Tim_LoadAt`, `Mdec_StartDmaIn`, `Fx_DrawChargeAqua10`,
  `Fx_DrawChargeFire10`, `Fx_DrawChargeStorm10` and `Fx_DrawCriticalArcs`. The prototypes that
  GCC writes with `-aux-info` show no other game function of this type on the two discs. Some
  library functions have it too, and the platform layer cuts these values itself.
- **`MoveImage` sent one word too many** (`0x01000000`). The library does not send it. This run
  is the first one that found it.
- **Other messages of the sanitizers, with no effect.** `8009FCE0.c` reads the entry -1 of a
  table for a point that it does not draw. `8009FCE0.c` and `800C0508.c` go from one row of a
  table to the next one.
- **Tests.** `model-test` has the check with invented values, eight stops, and the compare
  (`-DRECORDS=<folder>`). All 69 tests pass with GCC and clang in WSL, with the sanitizers
  of clang, and with clang on Windows, for the two discs.
- **Stops.** Divided primitives (bits 9 to 11 of an attribute), a depth outside the ordering
  table, a model outside the PS1 memory, a model with no `GsLinkObject4`, and more than 32
  systems above an object.
- **Not here.** `GsSortObject4` also writes numbers of its own to the scratchpad. The native
  function does not.
- **Not checked.** The time that the GTE needs: the model needs no time. A battle on a PS1. The
  town after the first battle.

**Found for the next parts.**

- The square button goes on through the opening. Cross, circle, triangle, start, down and R1 do not.

#### The memory card (done 2026-12-23, US and JP)

```sh
build/native/gcc/dragon-seeds --window --data build/us/native/data --disc <cue> --card1 <card file>
DS_DISC=us DS_CALLS=native/tests/card-calls-a.txt DS_OUT=build/native/card-us-a.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -portable <settings folder> -iso <cue> -dofile tools/native/card_record.lua
```

- **The options `--card1` and `--card2`** give the card file of each slot. With no option, a
  slot is empty, as before. If there is no such file, the program makes a new, empty card.
- **The file** (`card_file.c`) is the plain image of a card, 131,072 bytes. PCSX-Redux uses
  the same file. The program stops, and does not change the file, in these cases:
  - The file is not a card, or its size is not correct.
  - The two slots have the same file.
  - Another program changed or removed the file after the start.
- **A safe write.** The program puts the changes in the file at the end of each command. It
  writes a second file, and then gives it the name of the card. So the card file always has
  the state before a command or the state after it.
- **The BIOS part** (`card_bios.c`) is our own model of the driver and of the file system. It
  goes to one slot in each vertical blank. The model comes from OpenBIOS, the BIOS of
  PCSX-Redux.
- **LIBMCRD** (`libmcrd.c`) is complete for the functions that the game calls: the six new
  ones, and the four from before for a slot with a card. 4 library functions stop now, all
  of the BIOS.
- **The two discs differ.** The US library gives a full read or write to the BIOS in one
  call. The JP library gives it one sector at a time, so it is slower. On JP,
  `MemCardGetDirentry` tests the card again when it finds no file.
- **The compare of the calls.** The script calls the functions in the emulator, with invented
  names and data. `card-test record` does the same calls. It compares each result, the state
  of the library in each vertical blank, and the full card at the end. Case a has a card in
  slot 1 only. Case b has a card with no format in slot 1, and a card in slot 2.

| Disc | Case | Vertical blanks | Calls | Differences |
|---|---|---|---|---|
| US | a | 1,257 | 81 | 0 |
| US | b | 749 | 41 | 0 |
| JP | a | 1,667 | 81 | 0 |
| JP | b | 867 | 41 | 0 |

- The compare of the card does not include sector 63. The BIOS writes there only to test the
  card, and the native program does not.
- **The length of the commands** in vertical blanks, from these records:

| Command | US | JP |
|---|---|---|
| `MemCardInit` | 76 or 77 | 76 or 77 |
| `MemCardExist` | 4 | 4 |
| `MemCardAccept`, a new card | 79 or 80 | 78 to 80 |
| `MemCardFormat` | 71 or 72 | 71 or 72 |
| `MemCardReadFile`, `0x1000` bytes | 71 | 133 |
| `MemCardWriteFile`, `0x1000` bytes | 76 | 198 |

- **A save of the game, in the two directions.** `DS_SCENE` of the script starts the save
  scene of the game in the emulator, with invented data in the save block. The buttons then
  save on a new card. The game writes its two copies, and the checksum is correct.
  1. The native library loads the card of the emulator. `card-test game` does the calls of
     Continue again, and the data is the same as the save block.
  2. The native library writes a card. `card-test game` does the calls of the save scene
     again on a new card. That card is the same as the card of the emulator.
  3. The game in the emulator loads the card of step 2 with Continue. All `0x1000` bytes (US)
     and `0xD80` bytes (JP) are the same as the save block, and the game goes on with no error.
- `card-test game` accepts one vertical blank more or less for each command. The loads of the
  game change which slot is the next one, and the test does not know that.
- **The game itself loads and saves in the native program.** Continue loads the card of the
  emulator and comes to the town. In the apartment, the save item saves over that file. The
  same input file does the same in the emulator, with the same first card. The two cards at
  the end are the same in all 1,024 sectors, on the two discs. The game in the emulator then
  loads the card of the native game with Continue, and the data is the same.
- **One change in the game C was necessary.** `Card_Update` (`src/main/80017F34.c`) had the
  type `s32` for the address of the data, and a host cut it. Now its argument has the type
  `CardRequest`, as in its callers, and the prototypes have pointers. No statement changed.
  `make` gives the retail bytes for all 8 images of each disc. The library still stops the
  program with a message if it gets a cut address.
- **Tests.** `card-test` has the states of the library, twelve stops and the two records
  (`-DRECORDS=<folder>`). All 65 tests that need no record pass with GCC and clang in WSL.
  All 72 tests pass with clang on Windows. The replays have no error with the sanitizers of
  clang. The two menu files have 0 differences from the records, as before. All of this is for
  the two discs.
- **With the 3D part.** After the merge of the two parts, 74 tests pass with GCC and clang in
  WSL, and 81 with clang on Windows. The menus and the demo battle have 0 different words to
  the GPU, and the save of the game gives the same card as the emulator. All of this is for
  the two discs.
- **Not checked.** A real card or a real PS1: the answers and the times come from PCSX-Redux
  and OpenBIOS. A program that stops in the middle of a write was not tried. A save from a
  full play of the game: the data of the save block was invented. A new file that the game
  itself makes in the native program: it saved over a file.

**Found for the next parts.**

- A save opens the town and its scenes with no new game. The town, the apartment and the
  save scene do not stop the program.
- The forest reads the cards of other games ([`forest.md`](forest.md)). It uses the same
  functions, and it was not tried.

#### The sound (done 2026-12-23, US and JP)

```sh
build/native/gcc/dragon-seeds --window --data build/us/native/data --disc <cue>
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --input native/tests/menus-us.txt --wave build/native/us.wav
DS_DISC=us DS_INPUT=native/tests/menus-us.txt DS_OUT=build/native/spu-us.txt pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/spu_record.lua
build/native/gcc/sound-replay us build/native/spu-us.txt
```

- The window plays the sound effects, the music, the sound of the CD and the reverb. The
  option `--wave` writes the sound to a WAV file, also with no window.
- **The chip** (`native/platform/spu.c`) is a model of the SPU. It is a C port of the model
  of BreathOfFire3PCPort. The owner gave that model to this project under the MIT license
  (2026-12-23). A compare with the original, with random register writes, gave 6,582,408 equal
  samples and 0 differences.
- **The library** (`libsnd.c`) was written from the library asm of the two discs. It writes the
  registers of the chip in the order of the PS1 library. LIBSND 4.3 (US) and 4.2 (JP) differ
  in the pitch of a note, in the fades of the music, in the release with the damper, and in
  the clear of the reverb memory at the start.
- **The sound of the CD** (`xa.c`) is a new decoder, from psx-spx. All sound sectors of the two
  discs have one form: 37,800 samples a second and 4 bits, stereo or mono.
- **The time** (`sound.c`). In each step of the frame clock, the chip makes the samples of one
  vertical blank, 737 or 738. The time of the host changes no sample. The window changes the
  speed of the audio device by 0.5 % at most, so that the sound has no gaps.
- **The compare of the library.** `spu_record.lua` records each call, each envelope that the
  library reads, and each write to the chip. `sound-replay` makes the same calls and compares
  the register, the value and the order of each write:

| Record | Calls | Writes compared | Differences |
|---|---|---|---|
| US, the menus | 4,282 | 34,035 | 0 |
| US, 14,000 frames with no input | 13,599 | 108,959 | 0 |
| JP, the menus | 3,964 | 31,765 | 0 |
| JP, 14,000 frames with no input | 13,708 | 109,799 | 0 |
| US, the demo battle (`demo-us.txt`) | 8,218 | 65,717 | 0 |
| JP, the demo battle (`demo-jp.txt`) | 7,229 | 57,945 | 0 |
| US, a new game to the first battle (`story-us.txt`) | 14,661 | 121,955 | 0 |
| JP, a new game to the first battle (`story-jp.txt`) | 14,620 | 120,785 | 0 |

- These songs have no pitch bend, so the table did not show a defect that "The compare of the picture and the sound"
  below found and corrected.
- It does not compare the transfers to the sound memory. In two records, a tick came in the
  middle of a call (4 ticks). A call has no middle here, so for that tick and the next one the
  test compares only the last value of each register.
- **The sounds of the battles.** The native game ran the same four battle files. It makes the same
  calls as the game in the emulator, with the same numbers and in the same order: effects, music
  and volumes, 536 calls, 0 differences. The compare does not include the frame of each call.
  The demo battles still give 0 different words to the GPU.
- **The compare of the final sound**, with the WAV file of PCSX-Redux (`-wavdump`), for the menu
  files. A window is 0.5 seconds with sound, and 1.0 is an equal wave. Before the music, most
  windows give 0.999 or more: 60 of 71 on the two discs. The others give 0.979 or more, except
  the window with the end of the title sound (below). The music gives these numbers:

| Disc | Windows of music | Mean | Lowest |
|---|---|---|---|
| US | 18 | 0.994 | 0.979 |
| JP | 17 | 0.907 | 0.680 |

- After the merge with the memory card, the program starts 8 frames later, and the numbers are
  almost the same: a mean of 0.995 on US and 0.919 on JP.
- **The JP music in the emulator has almost no reverb.** The voices agree on the two discs, and
  the registers are equal. PCSX-Redux reads the reverb bit of a voice only when the note starts.
  LIBSND writes that bit after the key on. So the time of the two writes can decide if a note
  has reverb there. In psx-spx the bit has its effect at all times, and the model here does that.
  An experiment used the old bit at each key on. The mean of JP went up from 0.907 to 0.977, but
  that of US went down from 0.994 to 0.912. So the explanation is **inferred**: the experiment
  agrees with it on JP only, and nobody measured why US differs. A PS1 was not measured.
- **The end of a CD sound.** When the game sets the volume of the CD to 0, the native sound stops
  at once. The emulator plays 130 ms more. The behavior of a PS1 was not measured.
- **Tests.** After the merge with the 3D part and the memory card, all 79 tests that need no
  other record pass with GCC and clang in WSL, and with clang on Windows, for the two discs.
  They include `spu-test`, `sound-test`, and `sound-replay` with the first four records above
  (`-DRECORDS=<folder>`). The replays of the battles ran on Windows only. The address and undefined-behavior checks of clang
  report nothing for the three.
- **Stops.** A tick mode that is not 1, more than one part for each sequence, controllers that
  change a sound bank or call a function of the game, a CD sound in another form, and the interrupt
  of the chip. The game does not use them in the records.
- **By ear.** The owner played the US disc in the window on Windows, from the boot through the
  name of the player and the first dialogue. The sound was good (2026-12-23).
  The sounds of the battles are good too (US, 2026-12-30). The owner also played JP and heard no
  difference up to now, but did not do a full check.
- **Not checked.** A full check of the JP sound by ear.
  `SsSeqReplay`, `SsSeqSetCrescendo`, `SsSetMono`, `SsSetStereo`, `SsEnd` and `SsQuit` are
  not in the records: they come only from the asm. The sound of a window on Linux.

#### Corrections after the code review (2026-12-24, US and JP)

- **The music after a pause.** `Snd_ResumeXa` gives the mode `0xC8` as a position. The drive
  accepted it and went to the sector 575,850, after the end of the disc. Now the drive refuses a
  position that is not a time, and goes on with the next command, as LIBDS does with 0 retries.
  A start with no new position goes on from the place of the drive. PCSX-Redux does the same (US).
  With `story-us.txt` the music goes on at the sector 20,599, and it started from 17,967. A
  position that is not a time stops the program in each other command.
- **A busy card file.** A save tries again for about one second. Then the window asks the player:
  "Try again" or "Stop the game". With no window, the program stops. The start also checks that
  the program can make the second file of a save.
- **A lost graphics device.** The window makes its texture or its renderer again, and the game goes
  on. It stops only after 300 frames that it cannot draw. A run of `window.c` with a D3D12 device
  that a test removed went on with the correct colors.
- **The JP status labels.** See [`DIVERGENCE.md`](DIVERGENCE.md), section 2.
- **Checks.** All 88 tests pass with clang on Windows, for the two discs. All 83 pass in WSL with
  GCC (US and JP) and clang (JP). The words to the GPU of the two story files are the same as
  before the change. `make` gives the retail bytes for all 8 images of each disc.
- **Not checked.** The dialog for a busy card file on a screen. The JP labels on a
  screen. A pause in a JP battle has a run since 2026-12-25: `pause-jp.txt`.

The second part of the corrections (2026-12-24, US and JP):

- **Reads and writes past an array.** `gGearUnits` of SM is one table of 8 labels, not two of 4.
  Three other places have a seam ([`DIVERGENCE.md`](DIVERGENCE.md), section 2).
- **`Card_Sync`** returns the result of `MemCardSync`. **`--wave`** writes the size `0xFFFFFFFF`
  for a file that is too long for 32 bits. CMake gives a warning for a build that is not Debug.
- **The data files.** The table of labels has another form, so make the data files again
  (`nativedata.py json`).
- **Checks.** `make` gives the retail bytes for all 8 images of each disc. The menus, the demo and
  the Lab have 0 objects that differ from the emulator with no known cause, on the two discs. 93 of
  94 tests pass with clang on Windows, and 91 of 92 with GCC in WSL, for the two discs. The one
  that fails is `movie-record`, which also fails without these changes (HANDOFF). With GCC at
  `-O2` all 86 tests pass (US).
- **The three places with a seam** have a run now: `wdc-*.txt`, `bets-*.txt`, and the US team and
  wager battles ([`DIVERGENCE.md`](DIVERGENCE.md), section 2).

The third part, the picture and movie tests (2026-12-24, US and JP):

- **The kinds `open-*`** of `picture-test draw` have limits ("The sprites and the polygons"
  above).
- **`movie-record`** did not take the sound of the movie. The buffer of `xa.c` has 32,768
  samples, and it was full at the vertical blank 45. The test starts the sound chip now, as the
  program does. The 59 frames of the record have 0 errors on the two discs. `movie-test frames`
  had the same defect. It stopped after 11 pictures, and it writes all 70 now.
- **Checks.** With all records, all 98 tests pass with clang on Windows, and all 94 with GCC in WSL,
  for the two discs. These counts include `picture-draw` and `picture-sort`, which the counts
  above do not.
- **Not checked.** The pixels of a battle (HANDOFF).

The fourth part, the paths on Windows (2026-12-24, US and JP):

- **The defect.** Windows changed each path to the code page of the computer (1252 here). A letter
  that the page does not have became `?` or a similar letter. So `--disc Ω.cue` opened `O.cue`, and
  `--wave Ω.wav` wrote over `O.wav`.
- **The mechanism.** Each program of the native build has a manifest that sets its code page to
  UTF-8 (`native/platform/windows_utf8.rc`). Then `argv`, `fopen`, `remove`, `opendir`,
  `_fullpath` and `MoveFileExA` all use UTF-8, and the C code is the same as on Linux. A wrapper
  over the wide functions must be in each place that uses a path. A new `fopen` with no wrapper
  brings the defect back with no message.
- **The cost.** The manifest needs Windows 10 version 1903. An older Windows ignores it, so the
  program stops at its start there (`Platform_CheckHost`).
- **SDL3** does not change the arguments. The program has its own `main`, and
  `SDL_MAIN_HANDLED` keeps the `main` of SDL out. The message boxes of SDL use UTF-8, so they
  now show these paths correctly by design.
- **A `.cue` file** is UTF-8. If the name in it is not correct UTF-8, the program reads it in the
  code page of the computer, because an old program can write it so. This is only on Windows.
- **One card in two slots.** The compare of the two paths ignored only the case of A to Z. Now it
  ignores the case of all letters, as the file system does.
- **Checks.** The test `paths` needs no disc. It runs the program with Japanese, Greek and French
  names, and with names for which only a similar file exists. The program from before the change
  fails 29 of its 31 checks on Windows. The menus (`menus-us.txt`, `menus-jp.txt`) give the same
  picture, GPU words, sound calls, WAV file, state and card with these names as with plain names.
  With all records, all 99 tests pass with clang on Windows, and all 95 with GCC in WSL, for the two
  discs.
- **Not checked.** Windows before version 1903. A computer with another code page than 1252. A
  message box with such a path on a screen. The Windows console can show wrong letters for these
  paths in a message. A `.cue` file that starts with the UTF-8 mark (BOM) still stops the program,
  on each host.

### 5. Ready for the compare

Step 4 gives the same inputs to the retail game in the emulator and to the
native program. So the program needs these properties from the start of
milestone 4:

- One frame is one fixed step. The time of the host does not change a result.
- A mode with no window.
- Input from a file.
- The `rand` of the PS1 library.

The program has the four, and the tool for the compare is ready:

#### The compare of the game objects (done 2026-12-24, US and JP)

```sh
DS_DISC=us DS_INPUT=native/tests/demo-us.txt DS_OUT=build/native/demo-us.emu pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run -portable <settings folder> -iso <cue> -dofile tools/native/state_record.lua
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --input native/tests/demo-us.txt --state build/native/demo-us.nat
python3 tools/native/state.py build/native/demo-us.nat build/native/demo-us.emu
```

- **The place.** Each side writes its memory when the main loop calls `PadGetState` for port 0,
  after the buttons of that pass. `DS_PASSES` and `--state-passes` select the passes, as
  FIRST-LAST/STEP. The default is each 50th pass.
- **The native side** (`native/platform/state_file.c`) writes each object at its PS1 address with
  its PS1 layout. A pointer becomes the PS1 address of its target, also a pointer to a function,
  and so does the link of a GPU packet. The loader tables have the PS1 sizes, offsets and
  addresses for this. The BSS files and the functions of each image have tables too.
- **The schema is the C.** `state.py` reads the data files and the BSS files with the parser of
  `gendata.py`. It compares each member of the exe and of the loaded overlay, and names each one
  that differs. `--object NAME` prints the two values in each pass.
- **The known differences** are in `tools/native/state_expected.txt`, each with its cause. Three
  rules are in the tool: a link or a pointer to memory of the PsyQ library, the links in the
  packet areas, and the texture words that the game does not write ("The 3D functions, and
  the battles" above) in the four textured polygons.
- **The result.** Each run has 0 objects that differ with no known cause (clang on Windows):

| Input file | Disc | Passes compared | Last pass | Objects | Compares | Objects with a known cause |
|---|---|---|---|---|---|---|
| `menus-us.txt` | US | 23 | 1,101 | 479 | 10,858 | 2 |
| `menus-jp.txt` | JP | 20 | 951 | 453 | 8,908 | 3 |
| `demo-us.txt` | US | 58 | 2,851 | 1,022 | 41,063 | 8 |
| `demo-jp.txt` | JP | 48 | 2,351 | 995 | 32,122 | 9 |
| `story-us.txt` | US | 108 | 5,351 | 1,022 | 61,557 | 6 |
| `story-jp.txt` | JP | 108 | 5,351 | 995 | 56,572 | 10 |
| `lab-us.txt` | US | 250 | 12,451 | 2,101 | 239,473 | 8 |
| `lab-jp.txt` | JP | 240 | 11,951 | 2,071 | 215,092 | 12 |
| `demo-us.txt`, each pass from 1,000 to 1,600 | US | 601 | 1,600 | 1,022 | 474,887 | 5 |
| `demo-jp.txt`, each pass from 1,000 to 1,600 | JP | 601 | 1,600 | 995 | 493,383 | 6 |

- The two demo runs also have 0 such objects with GCC and with clang in WSL.
- **A difference that the GPU words do not show.** Effect 3 of `JOB/VS.X` `0x8009FCE0` reads the
  entry -1 of `gWaitPartSpeedScales` for a point that is dead. The PS1 and a host have different bytes
  there, so the dead points move differently. The game does not draw them.
  [`DIVERGENCE.md`](DIVERGENCE.md) has it.
- **The filler objects of the BSS** (`gUnused_*`) are in the compare. They agree in all runs.
- **The fixed RAM and the scratchpad** have no type, so the tool only counts their pages. The
  scratchpad agrees in each pass. The RAM differs in the stack of the PS1 (`0x801FF000`), and
  on US in the buffer of the movie stream (`0x80185200`), during the movie.
- **Tests.** `state-compare` makes invented state files and puts one difference in each. It needs
  no disc. All 81 tests pass with GCC and clang in WSL, and all 83 with clang on Windows, for the
  two discs. `make` gives the retail bytes for all 8 images of each disc.
- **O1 is in the compare.** The Lab runs load it (US passes 6,251 to 6,750, JP 6,301 to 6,900).
  An earlier version of this page said that no input file goes there.
- **Not checked.** The passes between
  two samples, except in the dense runs. The memory of the native library: LIBSND, LIBCD and the others have their own
  objects, and other tests compare them.

#### The two-player modes (done 2026-12-24, US and JP)

```sh
python3 tools/native/card_make.py --version us --player 1 build/native/card-us-1.mcd
python3 tools/native/card_make.py --version us --player 2 build/native/card-us-2.mcd
build/native/gcc/dragon-seeds --data build/us/native/data --disc <cue> --input native/tests/trade-us.txt --card1 <copy of card 1> --card2 <copy of card 2> --state build/native/trade-us.nat
```

- **The cards.** `card_make.py` makes a card with an invented save. The two sides write on their
  cards, so give each side its own copy.
- **The settings of the emulator** need a digital controller in the two ports, and the two cards
  as `memcard1.mcd` and `memcard2.mcd` in the settings folder.
- **The input files.** `team-*.txt` goes through a team battle (CM), `trade-*.txt` through a trade
  (TM), and `wager-*.txt` through a wager battle (VM). The trade and the wager battle save on
  the two cards.
- **A crash on a host.** The first US team battle stopped the native program at a null pointer.
  `MESH_QP` corrects it ([`DIVERGENCE.md`](DIVERGENCE.md), section 2). The PS1 build still matches.
- **The result.** The two cards at the end are the same as in PCSX-Redux in each run, in all
  sectors but 63 (the format test writes it). The objects, with clang on Windows:

| Input file | Disc | Passes compared | Last pass | Objects | Compares | Objects with a known cause | Objects that differ in time |
|---|---|---|---|---|---|---|---|
| `team-us.txt` | US | 79 | 3,901 | 1,072 | 53,768 | 9 | 15 |
| `team-jp.txt` | JP | 72 | 3,551 | 1,046 | 47,315 | 10 | 5 |
| `trade-us.txt` | US | 49 | 2,401 | 553 | 20,422 | 3 | 16 |
| `trade-jp.txt` | JP | 49 | 2,401 | 525 | 19,005 | 4 | 1 |
| `wager-us.txt` | US | 60 | 2,951 | 1,111 | 34,511 | 9 | 15 |
| `wager-jp.txt` | JP | 71 | 3,501 | 1,085 | 42,303 | 10 | 3 |

- **The last column is only time.** Dense runs and traces gave these causes. They are not in
  `state_expected.txt`, because a row there also hides a real error. So `state.py` gives exit
  code 1 for these runs.
  - A card command ends one vertical blank sooner or later. The menu that waits for it goes on
    at another pass (US from pass 346, JP from pass 388 of the team battle). The scenes, the
    fades and the counters move with it. The save of the trade and of the wager battle also
    ends one pass sooner. The last picture before it then keeps another color of an icon.
  - `gRngSeed` in the JP wager battle, from pass 2,393: one button of port 2 came one pass
    later in the emulator. A trace of the pad buffers shows the cause: port 2 is one vertical
    blank late, and the driver lost one vertical blank before pass 2,392. That occurred in 1 of
    2,406 passes. Only the seed and the repeat counter of port 2 differ after it.
  - Three words of `gPacketAreas` in the JP trade, passes 1,100 and 1,101: they are after the last
    packet. LIBGS writes three texture words before it rejects a polygon. An old packet was
    there, so the tool read too far.
- **The sanitizers** of clang (address and undefined) ran all six files to the end. They report
  the entry -1 of Effect 3, which is known. They also report an index past one row but inside
  the same table (CM, TM and VM, US), and `&gModelCoords[gCamMode] - 9`
  (`src/job/vs/800C0508.c:158`), which is inside the array after the subtraction.
- **Not checked.** The passes between two samples, except in the dense runs. The pixels. Another
  choice in these menus: a card that a player removes. A refused trade is in "The higher divisions"
  below, and a full card for a player alone is in the section after it.

#### The shops, the training and the breeding (done 2026-12-24, US and JP)

Each run needs one card of `card_make.py`, in slot 1, and one digital controller. The first lines
of each input file give the command.

| Input files | `--player` | What the run does |
|---|---|---|
| `shops-*.txt` | 3 | The status panel. The junk shop: the explanation, a gear offer, and an item. The weapon shop: the explanation, a weapon that replaces the old one, and a reflector that goes to the home. The home: the two storages and a save. |
| `training-*.txt` | 3 | The Training Center: the explanation and the rules, three rounds of the muscle game, three rounds of the special game (2 hits and 1 miss), and a virtual battle with its results. |
| `breeding-*.txt` | 4 | The Clone Lab: the Biobank, each step of the breeding, the new dragon, and the menu of the Nursery. |
| `nursery-*.txt` | 5 | The Clone Lab: the Nursery shows a dragon that is ready, and the player takes it. |

- **A crash on a host.** The program stopped each time that a player took a dragon from the
  Nursery: a division by the weight 0 of the empty slot. `WEIGHT_QUOTIENT` corrects it
  ([`DIVERGENCE.md`](DIVERGENCE.md), section 2). The PS1 build still matches.
- **The result.** The card at the end is the same as in PCSX-Redux in each run, in all sectors
  but 63. The objects, with clang on Windows:

| Input file | Disc | Passes compared | Last pass | Objects | Compares | Objects with a known cause | Objects that differ in time |
|---|---|---|---|---|---|---|---|
| `shops-us.txt` | US | 92 | 4,551 | 1,550 | 115,957 | 3 | 15 |
| `shops-jp.txt` | JP | 69 | 3,401 | 1,521 | 82,401 | 4 | 0 |
| `training-us.txt` | US | 131 | 6,501 | 2,093 | 162,286 | 9 | 15 |
| `training-jp.txt` | JP | 118 | 5,851 | 2,063 | 138,436 | 10 | 0 |
| `breeding-us.txt` | US | 81 | 4,001 | 1,550 | 100,656 | 5 | 15 |
| `breeding-jp.txt` | JP | 67 | 3,301 | 1,521 | 79,663 | 6 | 0 |
| `nursery-us.txt` | US | 28 | 1,351 | 1,550 | 26,933 | 4 | 15 |
| `nursery-jp.txt` | JP | 25 | 1,201 | 1,521 | 22,165 | 5 | 0 |

- **The 15 US objects are only time.** They are the same 15 as in the US team battle: the title
  menu waits for the card, and goes on one pass later here. The differences are at the passes 351
  to 601. After them only the counter `gPadPauseFrames` differs, by 1 in each pass.
- **Two new rules in `state.py`** for the packet areas. The words that the game does not write are
  now known for `POLY_FT3`, `POLY_GT3` and `POLY_GT4` too, and only at a real tag. The codes 0x44
  to 0x47 and 0x54 to 0x57 are not commands, so the tool does not read too far there. The runs of
  the table above, and all older runs, give the same results with the new rules.
- **The sanitizers** of clang ran the eight files to the end. In the shops (US) they report an index
  past one row but inside the same table (`800C4228.c`), and a read of one entry after a name of
  the full length (`800C490C.c:73`), whose value is not used. The virtual battle has the entry -1
  of Effect 3.
- **Not checked.** The passes between two samples. The pixels. The other choices are in "The
  choices in the shops, the Biobank and a new save" below.
- **A long emulator run** needs `DS_FRAMES=40000`. The default of 20,000 frames stops
  `training-us.txt` before its end.

#### The tournament, the forest and the other places (done 2026-12-24, US and JP)

Each run needs one card of `card_make.py`, in slot 1, and one digital controller. The forest also
needs the card of `--player 11` in slot 2. The first lines of each input file give the commands.

| Input files | `--player` | What the run does |
|---|---|---|
| `tournament-*.txt` | 6 | The Baby tournament: the greeting, the rules, three matches, and the champion. |
| `wdc-*.txt` | 7 | The WDC: a refusal and then a battle for each of the two events, and the ending of the game. |
| `final-*.txt` | 8 | The last match of the WDC: a refusal, the battle, and the short ending. |
| `defense-*.txt` | 12 | The champion of the WDC: visits with no challenger, and one title defense. US loses it, JP wins it. |
| `bets-*.txt` | 6 | The Wager Place: the rules, a refused bet, a battle that the player wins, and a later visit. |
| `forest-*.txt` | 8, 11 | The forest: the four topics, a dragon that the player refuses, a dragon that the player catches, and a release. |
| `home-*.txt` | 9 | The home: the records, the options, the rest, and the dragon that leaves. Then the tournament and the Wager Place with no dragon. |
| `lost-match-*.txt` | 10 | A dragon that dies in the tournament, and then the forest with no dragon. |
| `lost-bet-*.txt` | 10 | A dragon that loses at the Wager Place. |

- **The result.** The cards at the end are the same as in PCSX-Redux in each run, in all sectors
  but 63. The objects, with clang on Windows:

| Input file | Disc | Passes compared | Last pass | Objects | Compares | Objects with a known cause | Objects that differ in time |
|---|---|---|---|---|---|---|---|
| `tournament-us.txt` | US | 144 | 7,151 | 2,093 | 147,105 | 9 | 15 |
| `tournament-jp.txt` | JP | 158 | 7,851 | 2,063 | 149,538 | 10 | 0 |
| `wdc-us.txt` | US | 231 | 11,501 | 2,093 | 246,474 | 9 | 15 |
| `wdc-jp.txt` | JP | 227 | 11,301 | 2,063 | 239,791 | 10 | 0 |
| `final-us.txt` | US | 131 | 6,501 | 2,093 | 117,406 | 9 | 15 |
| `final-jp.txt` | JP | 144 | 7,151 | 2,063 | 126,690 | 10 | 0 |
| `defense-us.txt` | US | 135 | 6,701 | 2,093 | 126,138 | 9 | 15 |
| `defense-jp.txt` | JP | 146 | 7,251 | 2,063 | 128,902 | 10 | 0 |
| `bets-us.txt` | US | 123 | 6,101 | 2,093 | 117,894 | 9 | 15 |
| `bets-jp.txt` | JP | 136 | 6,751 | 2,063 | 127,310 | 10 | 0 |
| `forest-us.txt` | US | 81 | 4,001 | 1,550 | 100,656 | 4 | 0 |
| `forest-jp.txt` | JP | 72 | 3,551 | 1,521 | 86,508 | 5 | 10 |
| `home-us.txt` | US | 55 | 2,701 | 1,550 | 64,490 | 3 | 15 |
| `home-jp.txt` | JP | 62 | 3,051 | 1,521 | 72,818 | 4 | 0 |
| `lost-match-us.txt` | US | 59 | 2,901 | 2,093 | 58,438 | 6 | 15 |
| `lost-match-jp.txt` | JP | 59 | 2,901 | 2,063 | 57,139 | 7 | 0 |
| `lost-bet-us.txt` | US | 51 | 2,501 | 2,093 | 48,894 | 6 | 15 |
| `lost-bet-jp.txt` | JP | 52 | 2,551 | 2,063 | 49,134 | 7 | 0 |

- **The 15 US objects are only time.** They are the same 15 as in the shops.
- **The 10 objects of `forest-jp.txt` are only time too.** Three dense runs show the cause (passes
  185 to 230, 780 to 860 and 3,370 to 3,470). A card command ends one pass sooner or later, and the
  menu that waits for it goes on at another pass. The first difference of the two forest visits is
  in `gCardPort` (passes 804 and 3,401). The title is one pass apart from pass 185 or sooner.
  At the second visit, the scene selects its greeting at another pass, so `gRngSeed` differs from
  pass 3,402.
- **Two reads past the end of a table** can give another result on a host. The sanitizers found
  them: `DLG_NEXT_PAGE` (the forest, US) and `SHOT_LARGE_*` (a large shot of a battle).
  [`DIVERGENCE.md`](DIVERGENCE.md), section 2, has them. The PS1 build still matches.
- **One new rule in `state.py`.** The effect memory of VS (`gFxPrimPool`) can hold `POLY_GT3`
  packets, so the tool now knows their links. The test `state-compare` has cases for it.
- **One new row in `state_expected.txt`**: one more byte after the zero of a file name of 16
  letters, in the directory of the card in slot 2.
- **The other reports of the sanitizers** are known, or they stay inside the same table:
  `800B4E2C.c:224`, `800A6804.c:196`, and `8009FCE0.c` (`gShotTrailPaths`).
- **All older runs** give the same results with the new program. All 91 tests pass with GCC and
  clang in WSL, and all 95 on Windows, for the two discs. `make` gives the retail bytes for all 8
  images of each disc.
- **Not checked.** The passes between two samples, except in the dense runs. The
  higher divisions of the tournament have runs since 2026-12-25 (below).
- **A long emulator run** needs a high `DS_FRAMES`. These runs used 90,000.

#### The choices in the shops, the Biobank and a new save (done 2026-12-24, US and JP)

Each run needs one card in slot 1, and one digital controller. The first lines of each input file
give the command. `reload-*.txt` needs the card that the run `new-save-*.txt` wrote.

| Input files | `--player` | What the run does |
|---|---|---|
| `shops-poor-*.txt` | 13 | A player with 5 money. The junk shop and the weapon shop refuse each sale. The home sells weapons and reflectors, and refuses gear that the dragon cannot use. |
| `trophy-*.txt` | 14 | The junk shop wants the trophy. The player refuses five offers of money, and takes gear for it. |
| `trophy-sale-*.txt` | 14 | As above, but the player sells the trophy for money. |
| `biobank-*.txt` | 15 | A gift of the junk shop. The Biobank: an exchange, a store and a take-out. The dragon dies in the tournament, and the remake is a success. |
| `biobank-lost-*.txt` | 15 | The same choices at another time. The remake fails. |
| `new-save-*.txt` | 11 | A new game, up to the map. The game makes its first save file on the card. |
| `reload-*.txt` | none | "Continue" with that save file, a visit to the junk shop, and a new save. |

- **A crash on a host.** The remake stopped the native program: `Biobank_DrawRemake` sets the code
  of a local polygon only in its first call. [`DIVERGENCE.md`](DIVERGENCE.md), section 2, has the
  seam. The PS1 build still matches.
- **The save that the game makes is correct.** The card at the end is the same as in PCSX-Redux in
  each of the 14 runs, in all sectors but 63. For the compare of `reload-*.txt`, the two sides
  started from the card that the game wrote in PCSX-Redux.
- **The objects**, with clang on Windows:

| Input file | Disc | Passes compared | Last pass | Objects | Compares | Objects with a known cause | Objects that differ in time |
|---|---|---|---|---|---|---|---|
| `shops-poor-us.txt` | US | 85 | 4,201 | 1,550 | 106,220 | 3 | 15 |
| `shops-poor-jp.txt` | JP | 88 | 4,351 | 1,521 | 108,412 | 4 | 3 |
| `trophy-us.txt` | US | 52 | 2,551 | 1,550 | 60,317 | 3 | 15 |
| `trophy-jp.txt` | JP | 51 | 2,501 | 1,521 | 57,759 | 4 | 0 |
| `trophy-sale-us.txt` | US | 29 | 1,401 | 1,550 | 28,324 | 3 | 15 |
| `trophy-sale-jp.txt` | JP | 31 | 1,501 | 1,521 | 30,379 | 4 | 0 |
| `biobank-us.txt` | US | 153 | 7,601 | 2,093 | 188,664 | 6 | 16 |
| `biobank-jp.txt` | JP | 121 | 6,001 | 2,063 | 141,491 | 7 | 0 |
| `biobank-lost-us.txt` | US | 149 | 7,401 | 2,093 | 183,628 | 6 | 15 |
| `biobank-lost-jp.txt` | JP | 119 | 5,901 | 2,063 | 138,753 | 7 | 4 |
| `new-save-us.txt` | US | 132 | 6,551 | 2,101 | 83,783 | 7 | 6 |
| `new-save-jp.txt` | JP | 129 | 6,401 | 2,071 | 76,289 | 8 | 4 |
| `reload-us.txt` | US | 34 | 1,651 | 1,550 | 35,279 | 3 | 15 |
| `reload-jp.txt` | JP | 28 | 1,351 | 1,521 | 26,272 | 4 | 2 |
- **The last column is only time.** In the US runs that start from a card, 15 objects are the same 15 as in the shops.
  Dense runs show the cause of the others. Each difference starts when a card command ends one pass
  sooner or later: the title of `new-save-*.txt` (US pass 777, JP 607) and of `reload-*.txt` (US 346, JP 166),
  and a save (`biobank-lost-jp.txt` 5,750, `shops-poor-jp.txt` 4,100, `new-save-us.txt` 6,142).
- **One row of `state_expected.txt` is wider.** The byte after the zero of a file name of 16 letters
  is now known for the two slots. The card of `--player 11` is in slot 1 here.
- **The JP game stays at the end of a save.** The US game goes back to the home with a button. The
  JP game makes the screen dark after the message, and no code of `Save_Run` leaves that state
  (read in the C). Circle, cross and start did nothing there in the runs, in PCSX-Redux and in
  the native program. So each JP run with a save ends there.
- **The sanitizers** of clang ran all the choices to the end. The remake was the only new defect.
  The other reports are the known ones: `800C4228.c`, `800C490C.c:73`, `800B4E2C.c:224` and
  `8009FCE0.c`.
- **Checks.** All 95 tests pass with clang on Windows, and all 91 with GCC and clang in WSL, for the two
  discs. `make` gives the retail bytes for all 8 images of each disc.
- **Not checked.** The passes between two samples, except in the dense runs. A full card, and a card
  that a player removes. The next section has the higher divisions, a trade that a player refuses, and
  the JP pause menu.

#### The higher divisions, a refused trade and the JP pause (done 2026-12-25, US and JP)

Each run has a file for each disc. The runs with one player need one card in slot 1.
`trade-refused-*.txt` needs the two cards of `--player 1` and `--player 2`, and two digital
controllers.

| Input files | `--player` | What the run does |
|---|---|---|
| `junior-*.txt` | 16 | The Junior division, rank A. The player looks at the ranks, refuses one, and wins three matches. At 18:00 the tournament is closed. |
| `fighter-*.txt` | 17 | The Fighter division, rank A, and the junk shop then wants the trophy. The next day, the first match of the WDC (rank E): the player refuses it once, and then wins it. |
| `fighter-lost-*.txt` | 19 | The Fighter division, rank E. The dragon loses the first match and stays alive. |
| `wdc-lost-*.txt` | 18 | The WDC, rank C. The player refuses it once. Then the dragon loses it and dies. |
| `pause-*.txt` | 18 | The pause menu in a battle of the WDC. The player goes on, opens it again, and gives up. The JP run also changes the battle options and the sound options. |
| `trade-refused-*.txt` | 1 and 2 | Each player refuses an offer: one with the back button, and one with the second answer. Then they trade two times, and the game saves. |

- **The JP pause menu.** It opens only while the player gives commands, and only in a battle that is
  not the first battle of a new game. That time is short: 44 passes in the first turn of the US run.
  The older tries did not hit it, or they used the first battle (**inferred**).
- **The objects**, with clang on Windows:

| Input file | Disc | Passes compared | Last pass | Objects | Compares | Objects with a known cause | Objects that differ in time |
|---|---|---|---|---|---|---|---|
| `junior-us.txt` | US | 244 | 12,151 | 2,093 | 227,597 | 9 | 16 |
| `junior-jp.txt` | JP | 256 | 12,751 | 2,063 | 230,048 | 10 | 0 |
| `fighter-us.txt` | US | 336 | 16,751 | 2,093 | 310,689 | 9 | 15 |
| `fighter-jp.txt` | JP | 326 | 16,251 | 2,063 | 293,266 | 10 | 1 |
| `fighter-lost-us.txt` | US | 156 | 7,751 | 2,093 | 138,981 | 9 | 15 |
| `fighter-lost-jp.txt` | JP | 148 | 7,351 | 2,063 | 127,432 | 10 | 0 |
| `wdc-lost-us.txt` | US | 65 | 3,201 | 2,093 | 59,392 | 9 | 15 |
| `wdc-lost-jp.txt` | JP | 64 | 3,151 | 2,063 | 56,620 | 10 | 0 |
| `pause-us.txt` | US | 42 | 2,051 | 2,093 | 37,431 | 6 | 15 |
| `pause-jp.txt` | JP | 50 | 2,451 | 2,063 | 43,240 | 10 | 0 |
| `trade-refused-us.txt` | US | 46 | 2,251 | 553 | 18,815 | 3 | 16 |
| `trade-refused-jp.txt` | JP | 42 | 2,051 | 525 | 15,994 | 4 | 3 |

- **The last column.** The 15 US objects are the same 15 as in the shops, and they are only time.
  The card at the end is the same as in PCSX-Redux in each run, in all sectors but 63.
  - `trade-refused-us.txt` has `gCardPort` too. The three of `trade-refused-jp.txt` are the packet
    area, `gCardPort` and `gCardPanels`. A card command ends one pass sooner or later there, as in
    the first trade.
  - `junior-us.txt` has `gRngSeed` too, from pass 8,315. A dense run (passes 8,301 to 8,351) shows
    the cause. The input file releases circle at pass 8,313. In the emulator, the pad buffer still
    has the button at pass 8,314, so `gPadHeld` keeps it for one more pass. Probably the driver of
    the emulator lost a vertical blank, as in the wager battle of JP (**inferred**).
  - The seed then makes the only difference that a player can see. With a chance of 1 in 20,
    `Dlg_AnimateFace` closes the eyes of a face for 4 passes. After the battles, the eyes close at
    other times. So the words of 20 passes differ, in 5 groups of 4. A second dense run (11,664 to
    11,894) covers four of the groups, and `D_8010D230[2]` differs in just these passes.
  - `fighter-jp.txt` has three words of the packet area in one pass (9,101). The words to the GPU
    agree in that pass, so no drawn packet has them. Probably they are left from an older packet, as
    in the first trade (**inferred**).
- **The picture and the sound** of the 12 runs: 88,443 passes with 479,181,683 words, and only the
  20 passes of `junior-us.txt` differ. Of 8,849 pictures, 2,114 are equal and 6,735 are inside the
  limits of the GPU model. All 4,780 sound calls are equal. Of 8,319 sound windows, 29 are in short
  parts and 1 differs.
- **The one sound window that differs** is in `trade-refused-us.txt` (78.0 s). The music fades in
  for the second trade. The native music is 13 vertical blanks from the emulator there. The emulator
  lost 14 ticks of the music since the fade before it ("The causes of the short parts" below).
- **Checks.** 211 of 212 tests pass on Windows, for the two discs. `media-compare` did not run
  there, because that Python has no numpy. Its 17 cases pass with a Python that has it.
- **No new row** in `state_expected.txt`, and no new entry in `DIVERGENCE.md`. No file of `src/` or
  `native/platform/` changed.
- **Not checked.** The passes between two samples. The other ranks of the Junior and the Fighter
  division, and the ranks A, B and D of the WDC with these cards. The tournament with a dragon that
  has no gear, a wild dragon or a cocoon, a full card, and a card that a player removes are in the
  next section.

#### A full card, a removed card and the refusals of the tournament (done 2026-12-26, US and JP)

Each run has a file for each disc. It needs one card of `card_make.py`, in slot 1, and one digital
controller. The first lines of each input file give the command.

| Input files | `--player` | What the run does |
|---|---|---|
| `refused-gear-*.txt` | 20 | The tournament refuses a dragon with no weapon and no reflector. |
| `refused-wild-*.txt` | 21 | The tournament refuses a wild dragon. |
| `refused-cocoon-*.txt` | 22 | The tournament refuses a dragon in a cocoon. |
| `refused-none-*.txt` | 4 | The tournament refuses a player with no active dragon. |
| `card-out-*.txt` | 1 | The player removes the card six times: in the list of the saves, before the load, in the load, before the save, and in each of the two copies of the save. Then a save is a success. |
| `full-card-*.txt` | 23 | A new game up to the first save. The card has 15 files of other games, and the game does not save. |
| `full-saves-*.txt` | 24 | A new game up to the first save. The card is full, with 8 saves of this game. The player looks at the list, goes back, and then writes over the third save. |

- **A new line in the input files.** `PASS card1 out` removes the card of slot 1, and
  `PASS card1 in` puts it back (`card2` for slot 2). The buttons do not change.
  `native/platform/input_file.h` has the rules. `CardBios_SetOut` does it in the native program, and
  the setting `Mcd1Inserted` does it in PCSX-Redux. A card that comes back is a new card for the
  game. A window has no control for this: only an input file can remove a card.
- **A card that goes out in the middle of a save.** The sectors before that moment are new, and the
  others are old, on the two sides. Short runs that end just after the removal show it, for each of
  the two copies and each disc: the half-written cards are the same as in PCSX-Redux, in all sectors
  but 63.
- **The player keeps a save.** In each of these four cards, one copy has a wrong checksum and the
  other is good. After a removal in the first copy, the good one is the old save. After a removal in
  the second copy, it is the new save. The game loads all four cards, in PCSX-Redux and in the native
  program, and the objects differ only in time.
- **The result.** The card at the end is the same as in PCSX-Redux in each run, in all sectors
  but 63. The objects, with clang on Windows:

| Input file | Disc | Passes compared | Last pass | Objects | Compares | Objects with a known cause | Objects that differ in time |
|---|---|---|---|---|---|---|---|
| `refused-gear-us.txt` | US | 41 | 2,001 | 1,550 | 45,016 | 3 | 15 |
| `refused-gear-jp.txt` | JP | 39 | 1,901 | 1,521 | 41,331 | 4 | 0 |
| `refused-wild-us.txt` | US | 41 | 2,001 | 1,550 | 45,016 | 3 | 15 |
| `refused-wild-jp.txt` | JP | 39 | 1,901 | 1,521 | 41,331 | 4 | 0 |
| `refused-cocoon-us.txt` | US | 41 | 2,001 | 1,550 | 45,016 | 3 | 15 |
| `refused-cocoon-jp.txt` | JP | 34 | 1,651 | 1,521 | 34,486 | 4 | 0 |
| `refused-none-us.txt` | US | 41 | 2,001 | 1,550 | 45,016 | 3 | 15 |
| `refused-none-jp.txt` | JP | 34 | 1,651 | 1,521 | 34,486 | 4 | 0 |
| `card-out-us.txt` | US | 58 | 2,851 | 1,550 | 48,599 | 3 | 0 |
| `card-out-jp.txt` | JP | 60 | 2,951 | 1,521 | 49,928 | 4 | 5 |
| `full-card-us.txt` | US | 128 | 6,351 | 2,101 | 78,219 | 7 | 1 |
| `full-card-jp.txt` | JP | 146 | 7,251 | 2,071 | 88,534 | 8 | 1 |
| `full-saves-us.txt` | US | 146 | 7,251 | 2,101 | 103,257 | 7 | 2 |
| `full-saves-jp.txt` | JP | 163 | 8,101 | 2,071 | 111,807 | 8 | 1 |

- **The last column.** The 15 US objects are the same 15 as in the shops, and they are only time.
  - `card-out-jp.txt`: two dense runs (passes 100 to 210, and 2,080 to 2,130) show the cause. A card
    command ends one pass sooner here, at the passes 166 and 2,093. The title menu then starts one
    pass sooner, so its glow stays one step away.
  - `full-*.txt`: two words of the packet area in one pass after the title, and `gCardPort` in one
    pass of the save (US). Probably a card command is the cause here too (**inferred**). No dense
    run was made.
- **The JP battle can go another way with another card.** The buttons of `new-save-jp.txt` gave
  another first battle with the two full cards. Probably the check of the card at the title takes
  another time, and the random numbers then change (**inferred**). So the two JP files have their
  own buttons after that battle.
- **The picture and the sound** of the 14 runs: 50,318 passes with 72,345,006 words. 31 passes
  differ, 7 or 8 in each run with a new game, and each of them is at the title, where a card command
  ends. Of 5,039 pictures, 3,321 are equal and 1,718 are inside the limits of the GPU model. All
  2,696 sound calls are equal. Of 4,676 sound windows, 5 are in short parts and 6 differ.
- **The six sound windows that differ** are 1.5 seconds in `full-card-jp.txt` and the same 1.5
  seconds in `full-saves-jp.txt` (292.1 s, pass 6,805). It is the place of the difference in
  `new-save-jp.txt`: the end of the first battle's dialogue. So the cause is probably the same
  reverb (**inferred**). The run with a reverb depth of 0 was not made for these files.
- **The sanitizers** of clang ran the 14 files to the end. They report only known places:
  `8009FCE0.c` and `800C0508.c:158`.
- **Checks.** On Windows, 218 tests for the two discs: all pass (`media-compare` with a Python that has
  numpy). In WSL, 213 of 214 pass with GCC and with clang, and `media-compare` did not run, because
  that Python has no numpy.
- **No new row** in `state_expected.txt`, and no new entry in `DIVERGENCE.md`. No C file of the game
  changed its code.
- **Not checked.** The passes between two samples, except in the dense runs. A card that goes out in
  slot 2, in a trade or in a two-player battle. A card that goes out while the game formats it or
  deletes a file. A change to another card. The PS1 itself.

#### The compare of the picture and the sound (done 2026-12-24, US and JP)

```sh
python tools/native/media_run.py --all --jobs 6 --keep
python tools/native/media_run.py --all --jobs 6 --keep --reuse
python tools/native/media_run.py menus-us shops-jp
```

`--reuse` runs only the native program, against the emulator files of the last run with `--keep`.
The reports go to `build/native/media/`, with a picture of the largest differences for each run.

- **The method.** BreathOfFire3PCPort compares pictures and sound that it selects by time. Here the
  pass of the main loop is the clock of the two sides, as in the compare of the game objects. So
  the tool compares four things, and it can name the pass of each difference:
  - **The words.** A hash of all words and images for the GPU, in each pass.
  - **The pixels** of the screen, in each 50th pass (`--passes`).
  - **The calls** of the sound library: the name, the numbers, the order and the pass.
  - **The waves**, in windows of 0.5 seconds.
- **The time of a load.** The PS1 needs more time for a load, and the music goes on in that time.
  With `--media-times`, the native program waits until the time that the emulator has for each
  pass and each sound call. The music then has the same place on the two sides.
- **The time of a card command.** It ends at a vertical blank, so a menu can go on one pass sooner
  or later. For a run with a card, the tool tries up to six limits for the waits
  (`--media-late`). A pass that agrees with the emulator in one try is a difference of time. A
  defect differs in each try.
- **The result**, with clang on Windows, for all 54 input files:

| What | Compared | Result |
|---|---|---|
| Runs | 54 | 15 with no difference, 38 with only other times or short parts of the sound, 1 with a difference |
| Passes | 256,688 (672,780,977 words) | 357 at another time, 35 differ, and each of these agrees in another try |
| Pictures | 25,684 | 14,931 equal, 10,740 inside the limits of the GPU model, 13 at another time, 0 differ |
| Sound calls | 16,977 equal | 0 on one side only |
| Sound windows | 25,956 (9,219 silent) | 7,363 equal, 5,177 near, 4,110 with the same spectrum, 84 in short parts, 3 differ |

- **A defect in the music, now correct.** `ReadEvent` of `libsnd.c` read a pitch bend as an event
  with one byte. It has two: the PS1 library skips the first one and uses the second one (read in
  `_SsGetSeqData` and `_SsSetPitchBend`). The note had a wrong pitch, and the rest of the song went
  wrong, down to almost no sound. The songs of the older records have no pitch bend, so their
  replays had 0 differences. In the sweep before the correction, 1,034 windows differed.
  The test `sound-music` plays an invented song with two bends, and it fails with the old code.
- **The writes to the sound chip.** 17 new records of `spu_record.lua` have 300,090 calls and
  2,600,745 equal writes. 14 lines differ, 2 for each of 7 ticks that came inside `SsSeqPlay` on
  the PS1. A call has no middle here. For these 7 the record was changed: the tick comes after the
  call. With no such change, `sound-replay` reports more lines, because each later note is one tick
  away.
- **The one run with a difference** is `new-save-jp.txt`: 1.5 seconds of sound after `SsSeqPause`
  (pass 5,918). The calls have the same times, and the writes to the chip are equal. The
  notes stop there, and the reverb stays. The cause is the reverb (measured 2026-12-25): with a
  reverb depth of 0 on the two sides, these windows agree.
- **The short parts** are one or two windows alone, most at the end of a fade. On US, the emulator
  loses ticks of the music during a load: 524 ticks in 537 vertical blanks in one load of
  `trade-us.txt`. The JP game lost none in `trade-jp.txt`. So US music can be some vertical blanks
  later there. "The causes of the short parts" below has the rest.
- **The limits of the picture.** The emulator drops low bits sooner when it mixes a texture, and it
  does not dither a flat textured polygon. Layers of light add this up. Up to 6 % of the pixels then
  differ by more than 2 of 31 steps. A copy of the GPU model with the two rules of the emulator
  gave pictures inside the old limits. The model of the program keeps the rules of psx-spx. So the
  battles now have a compare of pixels, inside these limits.
- **The cards had no sound.** `card_make.py` left the volumes of the save at 0, so the older runs
  with a card were silent on the two sides. The cards now have the volumes of a new game.
- **Tests.** `media-compare` makes invented files with 17 cases, and most have one fault. It needs numpy,
  and CTest skips it if there is none. `state.py` gives the same numbers as before for the two demo runs.
  With GCC and clang in WSL, 94 of 95 tests pass, and CTest skipped `media-compare`. On Windows,
  96 of 97 pass, and `media-compare` did not run, because that Python has no numpy. Its 17 cases
  pass with a Python that has it. No file of `src/` changed.
- **Not checked.** The pixels between two samples: there, only the words. The sound by ear after the
  correction. The window (`--window`) with the new songs.

#### The causes of the short parts (2026-12-25, US and JP)

The 84 short parts are in 36 of the 54 runs. `media.py` gives the same 84 from the kept files. The
sound calls near each part give the groups. A part can have more than one cause.

| Group | Parts | US | JP |
|---|---|---|---|
| At a fade of the music (`SsSeqSetDecrescendo` up to 1.3 seconds before) | 59 | 39 | 20 |
| Music, with a sound effect or alone, and no fade | 18 | 5 | 13 |
| At the start or the end of a CD sound (`DsMix`) | 6 | 2 | 4 |
| After the game sets the volume of the CD to 0 (`final-jp.txt`, 302.6 s) | 1 | 0 | 1 |

No part has a cause in the C of the game or in `native/`, as far as this work examined them. So
nothing changed there. The three causes:

- **The reverb of the emulator.** PCSX-Redux reads the reverb bit of a voice only when a note starts
  (read in `src/spu/reverb.cc` and `src/spu/spu.cc`). LIBSND writes that bit after the start. So a
  note can have the bit of the note before it. The native sound chip reads the bit at all times, as
  in psx-spx. A PS1 was not measured.
  - **The proof** is a run with a reverb depth of 0 on the two sides. Eleven runs (`trophy-us`,
    `bets-jp`, `shops-poor-us`, `tournament-us`, `trade-us`, `home-us`, `lost-bet-us`,
    `breeding-jp`, `biobank-lost-us`, `home-jp` and `new-save-jp`) have 31 of the parts. 24 of the
    31 went away: 21 of 24 at a fade, and 3 of 7 of the others. New ones came: 2 in `trophy-us`, and
    4 windows in `new-save-jp`. Nobody examined these.
  - The rule of the emulator is not better for the compare. A test build with that rule had 216
    short parts in the 36 runs. Probably the emulator sometimes sees the bit in time, and sometimes
    not (**inferred**).
- **The lost ticks of the US music.** The US game waits for the CD drive in `CD_sync` with the
  interrupts off, so it loses vertical blanks. The sequencer of LIBSND runs in that interrupt.
  - **The proof** is a count of the calls of `SsSeqCalledTbyT` and of the vertical blanks in the
    emulator. `trophy-us` lost 185 ticks in 13,936 vertical blanks, 2 or 3 at a time in each load.
    At all 57 lost ones in the first 5,200 frames, the interrupts were off and the CPU was in
    `CD_sync` or in a function that it calls. `bets-jp` lost 0 in 13,478.
  - The native drive answers at once, so the music loses no tick. From the next load, the music is 1
    to 4 vertical blanks away. A fade, or a sound effect over the music, then falls on another part
    of a note. Examples: `trophy-us` 65.1 s (3 ticks) and 110.6 s (2 ticks), `home-us` 56.1 s, and
    `shops-poor-us` 205.1 s.
  - This is the time of a load ([`DIVERGENCE.md`](DIVERGENCE.md), section 1). A PS1 has another
    drive than the emulator, so its count of lost ticks can be different.
- **The time of a CD sound.** The drive of the emulator starts the sound at another time. In
  `breeding-jp`, the sound after the seek at 96.4 s comes 11,590 samples (0.26 seconds) later than
  in the native program. The windows at the two ends of that sound differ, and the windows between
  them agree. `tournament-jp` 349.6 s is the same (8,190 samples). The part of `final-jp` is the
  known 130 ms after the volume 0.

**Not checked.** The other 25 runs with short parts had no run without reverb. The first 0.2 seconds
of the CD sound in `tournament-jp` (127.6 s) and `wdc-jp` (103.6 s). The end of the CD sound in
`team-us` (154.0 s). The JP parts with music that is one vertical blank away: JP loses no tick, so
they have another cause.

### 6. JP

Milestones 1 to 5 are done for JP too (2026-12-24). The platform layer is the same.
The JP C has its own BSS files and its own text.

### 7. One program for the two discs

```sh
cmake -S native -B build/native/gcc -G Ninja -DCMAKE_C_COMPILER=gcc -DRECORDS=$PWD/build/native -DDISC_US=<cue> -DDISC_JP=<cue>
cmake --build build/native/gcc
build/native/gcc/dragon-seeds --window --data build/us/native/data --disc <US cue>
build/native/gcc/dragon-seeds --window --data build/jp/native/data --disc <JP cue>
```

This is the first half of step 5 of "The order of work" in [`native-data.md`](native-data.md)
(done 2026-12-24, US and JP). The second half is "8. The groups of objects".

- **The game C** is compiled one time for each disc. `names.py --prefix` gives each name `us_` or
  `jp_`. No file of `src/` changed, and the game C has no run-time test for the disc.
- **The choice.** The boot file on the disc selects the game (`main.c`). The data files must come
  from the same disc. If not, the program stops with a message.
- **The platform layer** is compiled one time. The two PsyQ versions differ in LIBSND, LIBPAD and
  LIBMCRD, and it asks `Version_IsJp` there (`disc_version.h`). It does not use `VERSION_JP`.
- **No shared state.** The US game has 588 object files with 4,619 global names, and the JP game has
  580 with 4,547 (`llvm-nm`, clang on Windows). No name is in the two games, and no game refers to
  the other one. The two games use the same seven library objects of `psyq_data.c`. Only one game
  runs in one start of the program.
- **The tests** have the name of the disc: `us-sound-state` and `jp-sound-state`. The first word
  of a test program is the disc.
- **The check.** The programs of before this change, one for each disc, ran the 54 input files of
  `native/tests/`, and so did the one program. These files are
  the same, byte for byte, in all 54 runs: the GPU words and pictures (`--media`), the sound calls,
  the sound (`--wave`), the last picture, and the memory cards at the end.
- **The state files** are the same in 32 runs. In the other 22, only one kind of word differs: the high
  half of a texture word in a GPU packet. The game does not write it and the GPU does not use it
  (`FREE_HALVES` in `tools/native/state.py`), so it holds an old value of the host memory. A check
  of each word that differs found no other place. So a compare of two programs byte for byte must
  permit these halves.
- **What this check proves.** The one program does the same as the two programs before it. So the
  compares with the emulator (milestone 5) are true for it too, with the same known differences.
  `media_run.py` ran again for three of them. `menus-us` and
  `demo-jp` have no difference. `new-save-jp` has the same 1.5 seconds of reverb as before.
- **Tests.** On Windows (clang), all 186 tests pass. `media-compare` needs a Python with numpy, so
  it ran by itself. With GCC in WSL, 181 of 182 pass, and CTest skipped `media-compare`. With the
  sanitizers of clang, the same 181 pass with no leak check. With it, the four `sound-replay` tests
  report memory that the test program itself does not free. The menus have no message of
  the sanitizers on the two discs. The demo battle stops them at the known read of the entry -1
  ([`DIVERGENCE.md`](DIVERGENCE.md)), so they did not check the rest of it. `nativedata.py check` has
  0 differences on the two discs. `make` gives the retail bytes for all 8 images of each disc.
- **Not checked.** The window by a person. A record of the card functions, the 3D functions
  and the invented GPU commands: those records are not on the disk now, so CMake
  left out 8 tests.

### 8. The groups of objects

This is the second half of step 5 of "The order of work" in [`native-data.md`](native-data.md)
(done 2026-12-24, US `SLUS_007.34` and JP `SLPS_015.14`).

- **The group is the purpose tag** of the C (`include/disc_tags.h`). `nativedata.py json` writes 20
  files for each disc, `text.json`, `stats.json` and so on, in place of 52 (US) and 53 (JP). Each
  file has the objects of all images. [`native-data.md`](native-data.md), "The file format", has
  the form. The format version is 4, so make the data files again after this change.
- **The program reads the files one time,** at start, and checks each value of all images there.
  Before, it read the folder at each load of an overlay. So a wrong file now stops the program
  before the game starts, and a change of the folder has no effect on a game that runs.
- **The cost** (Debug build, clang on Windows, US): the start of the program takes 170 ms and not
  55 ms. The peak of the memory is 50 MB and not 19 MB, because the files stay in memory.
- **The check of the values.** The 2,082 US and 2,062 JP objects in the new files have the same
  tag, type, image and value as in the files before. `nativedata.py check` has 0 differences on the
  two discs.
- **The check of the messages.** 31 wrong folders each stop the program with exit code 3 and a
  message, before a write to an object. Examples: a missing group, a file of the other disc, an
  object in two groups, an image with another SHA-1. This ran with the sanitizers of clang.
- **The check of the game.** The program before this change and the program after it ran the 54
  input files of `native/tests/`. These files are the same, byte for byte, in all 54 runs: the GPU
  words and pictures, the sound calls, the sound, the last picture, and the memory cards. The state
  files are the same in 32 runs. In the other 22, only the high half of a texture word in a GPU
  packet differs, as in section 7.
- **Tests.** On Windows (clang), all 186 tests pass. `media-compare` needs a Python with numpy, so
  it ran by itself. With GCC in WSL, 181 of 182 pass, and CTest skipped `media-compare`. With the
  sanitizers, the four `sound-replay` tests pass only with no leak check, as before. The menus have
  no message of the sanitizers on the two discs. The demo battle stops them at the known read of the
  entry -1, as before. `make` gives the retail bytes for all 8 images of each disc.
- **Not checked.** The window by a person, and the 8 tests with no record (section 7).

### 9. The data files from the disc

This is the first step of the launcher (PLAN, phase 6; done 2026-12-24, US `SLUS_007.34` and JP
`SLPS_015.14`). The program checks the disc and makes the data files itself.
[`native-data.md`](native-data.md), "The data files from the program", has the method, the home
folder, the proof and the times.

- **Tests.** Four new tests: `us-prepare`, `jp-prepare` and the two `prepare-stop`. They test the
  same files as `nativedata.py`, a dump with one changed byte, a missing data file, files of another
  version, a folder that cannot be made, and wrong options. The game shows the same picture after 600
  frames with `--home`, with `RECOMPLAUNCHER_DATA` and with `--data`.
- **Results.** On Windows (clang), 189 of 190 tests pass, and with GCC in WSL, 185 of 186. CTest
  skipped `media-compare` on both, because it needs a Python with numpy. It ran by itself and passed.
  The preparation with the sanitizers of clang has no message on the two discs. `nativedata.py check`
  has 0 differences, and `make` gives the retail bytes for all 8 images of each disc.
- **Not checked.** RecompLauncher itself. A disc that is not one of the two known dumps, but is
  correct in another way. The compare of the 54 saved runs was not run again: no game C and no
  library function changed.

## Decisions

**Decided (owner, 2026-12-23).**

| Point | Decision | Cost and effect |
|---|---|---|
| Host compiler | clang for Windows x64 first. GCC and clang on Linux as compile checks. | MSVC is not tested. It rejects a statement expression in one JP file ([`native-spike.md`](native-spike.md)). No effect on the check. |
| Renderer | A software model of the PS1 GPU with the full VRAM. SDL3 for the window, the input and the audio device. | More work than a quick hardware renderer. In return, a VRAM compare with the emulator is direct. A hardware renderer can come later, checked against this one. |
| Rule 4 and sound | Permit an audio backend with no device until the sound part. It logs each call, and a tracked list names each function that has no effect yet. | The boot calls the sound setup in mode 1, before the title. With no such backend, sound must come first. The backend bends rule 4, so the owner decides. The list keeps the gap visible. |
| Sound | A full model of the sound chip, and our own LIBSND that writes its registers. The model is the one of BreathOfFire3PCPort. The owner gives it to this project under the MIT license. | A simple mixer is less work, but its sound cannot be compared with the PS1. With the chip, each register write has a check. |
| Pointer casts | Do the correct fix (milestone 3). Do not keep the process below 2 GB as a shortcut. | The shortcut moves the same work to a later time, and it hides errors until step 4. |
| The fill at a reset | Do not fill the exe objects at a soft reset. Change that line of the contract in [`native-data.md`](native-data.md). | The US soft reset (`gSoftReset`, `src/main/80012F08.c`) does not load the exe again. It sets named variables only, and JP has no soft reset. So exe data that the game changed keeps its value on PS1, and a fill there would differ from the retail game. This was read from the C, not measured in the emulator. |
| LIBPRESS | The platform layer has the 5 functions of LIBPRESS that the game calls, as for each other PsyQ library. The 17 LIBPRESS files of `JOB/DM.X` are not in the native program. | The other way was to compile the 17 files with a model of the MDEC registers. That way adds a hardware model and matching work. The 17 files are library code, so a run of them proves nothing about the game. Both ways need our own movie decoder, and both have the same check: the picture against the emulator. |

The audio backend with no device was an exception to rule 4 of CLAUDE.md for a
limited time. It ended on 2026-12-23 with the sound part of milestone 4. No
sound function is without effect now.

**The renderer later.** Built for the fine pictures (2026-12-27, [`frame-rate.md`](frame-rate.md), "The renderer on the
graphics card"). The picture of the game itself still comes from the software model. The text below is the plan as it was. A renderer for the graphics card (Vulkan or DX12) can
come after the software model. The game gives the platform layer a list of
draw commands for each frame, and a second renderer reads the same list. The
game C does not change. The software model stays as the reference: its VRAM
is the check for the second renderer. SDL3 has a GPU interface for Vulkan,
DX12 and Metal, so one renderer can serve the three. This is **inferred** from
how the PS1 GPU works. It is not measured on this game.

## What this plan does not have

- The launcher and its cache (PLAN, phase 6).

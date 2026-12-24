# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Add a CI job that builds from a disc.** The overlays are split and
   `make` checks all eight US images. CI has no disc, so it checks only
   tools and docs. A disc job needs a runner that holds a disc.
   Decided (owner, 2026-12-22): the owner's machine holds the discs, so
   each job that needs a disc runs there, on a self-hosted runner. The
   runner is not set up yet.
2. **Keep JP complete.** Each game function is C on both discs since
   round 15 (2026-12-22, [`matching.md`](matching.md), "JP round 15").
   Keep the rule: a US match is done when its JP twin builds too, or
   when it has no JP twin. Check each twin by what it calls and what it
   writes. Six pairs in the round-1 pairing table were wrong
   ([`discs.md`](discs.md)).
   - The name `Battle_RunFrame = 0x800B7810` in
     `config/overlay_funcs.symbol_addrs.jp.txt` is correct: it is the JP
     address of the VS function that the exe calls each frame of a battle.
     The same address is inside `Training_Run` when SM is loaded.
   - How round 14 ran its matching lanes, for the next matching work
     (`drafts/notes/r14-round.md`, and [`matching.md`](matching.md),
     round 14):
     - One Opus lane on the draft of each open function. 38 of 39 US
       lanes matched. Most lanes did not write the function again.
     - For a very large function (VS `0x8009FCE0`, 12,386 instructions):
       one lane on the frame and the function-wide variables first, a
       fixed-window compare for each block, then lanes on groups of like
       blocks, each on its own copy. Each lane that ends takes the newest
       copy as its base, so the last one ends on the merged file.
     - Each lane confirms the cause from the rows and the dumps first.
       The cause in an old note was wrong many times when the place was
       right.
     - Each lane checks the callee declarations and the table types
       before a register search, and resolves the relocations of its
       object against the retail words at the end.
     - The lanes share one checkout. A lane does not run `make` and does
       not commit. It has a scratch folder of its own and deletes only
       there. The orchestrator lands the matches and runs one full
       build.
     - Send each new form to the lanes on sibling functions while they
       work.
     - When no C form moves a compiler choice, test the other compiler
       versions. That is how round 14 found GCC 2.8.0
       ([`toolchain.md`](toolchain.md), section 7). The GCC source on
       the owner's machine (WSL `~/gcc-src/`) is 2.8.1: get the 2.8.0
       source before you trust a `combine.c` rule.
3. **Remove rows from [`refactor-targets.md`](refactor-targets.md).**
   With the game code matched, each tagged form is the next question:
   find the real source form for a weight block or a dead statement.
   Round 14 added rows for 14 US functions and 4 JP twins. The rows for
   VS `0x8009FCE0` include the two local tables that the C reads through
   `extern` names, and four macros that select a variable for a register
   choice on each disc. Also move the GTE macros that
   `src/job/vs/8009FCE0.c` and the other VS effect files define for
   themselves (`gte_ldv1`, `gte_ldv2`, `gte_stsxy0`, `gte_stsxy3_ft4`,
   `gte_stsxy3_gt3`, `gte_stszotz`) into `include/gte.h`, and run `make`
   for both discs. Start with the forms whose
   source statement is not known (the dead statements), and with
   `JOB/SM.X` `0x800CC338`, which reads a local with no value in its US
   arm: find the real form, or plan a seam for the native build.
4. **Start the native build (phase 5).** The compile spike
   ([`native-spike.md`](native-spike.md), 2026-12-22) gives the kinds of
   work and their size. Its order is an estimate. No decision is made
   yet: the owner decides the order and the first step.
   - **Move the game data from asm to C** (owner's choice of first
     step, 2026-12-22). The method is in [`native-data.md`](native-data.md)
     and the pilot is `JOB/O1.X`. The owner's direction: an install step
     writes the disc data in a normalized form, and the native program
     loads it. The owner decided the open points (2026-12-22,
     [`native-data.md`](native-data.md), "Decisions"): JSON read with
     json-c, one file for each group of objects, decoded text as the
     record, one program for the two discs, a refill at each overlay
     load, a seam macro for `const`, and one shared exe header first.
     - The things that the data lanes of the images need are done
       (2026-12-22): `include/exe.h`, the purpose tags, `DISC_CONST`,
       the text codec, and the pointer cases in `gendata.py`. Step 2 of
       "The order of work" is the data lanes of the images.
       [`native-data.md`](native-data.md), "How to do the next image",
       is the procedure.
     - Step 2 is done for the initialized game data (2026-12-22): all
       eight images have their data in C on both discs. Measured sizes
       of the lanes, one Opus lane-run each: DM 20 minutes, the exe 13,
       VS 30, and SM 55 (1,065 definitions). The SM lane wrote a
       generator for its header, data files and configs.
     - Left from step 2: the groups of objects over all images
       ([`native-data.md`](native-data.md), "Decisions").
     - `tools/native/datamap.py` reads the BSS files (2026-12-23):
       `config/data-map.txt` has a row for each BSS object again
       ([`data-map.md`](data-map.md), section 8). 13 US and 2 JP game
       BSS objects have no pair there. To check by a person.
     - `gendata.py` supports floats and bit fields (2026-12-22), and
       the last four objects of SM are in C. No game object with a
       value is asm now. The two PS1 compilers lay out a bit field in
       different ways, and the tool uses the rule of each disc
       ([`native-data.md`](native-data.md), "Floats and bit fields").
       The format version of the JSON files is 3: write older files
       again.
     - Then step 3 of "The order of work": one native program for each
       disc that runs. It needs the platform layer, the address macro
       and the GTE work of the list below.
       [`native-plan.md`](native-plan.md) has the milestones, the check
       of each one, and the decisions of the owner.
     - Milestone 1, the link, is done for US and JP (2026-12-23): `native/`
       has the CMake project and the platform layer, and
       `tools/native/names.py` writes the rename headers. Milestone
       2, the data load, is done for both discs too:
       `tools/native/nativedata.py json` makes the data files, and
       `nativedata.py check` runs the write-back check. Milestone 3,
       pointer size and addresses, is done for both discs (2026-12-23),
       and so are eleven parts of milestone 4: the Base part, the audio
       backend with no device, the start of the picture, the Files
       part, the main loop up to the first overlay load, the overlay
       load, the logo movie with no sound, the sprites and polygons,
       the CD audio with no sound, the input, and the window. The program reads the
       disc of the player (`--disc`). It loads `JOB/DM.X`, plays the
       movie, the full prologue and the title, and loads `JOB/VS.X` for
       the demo battle. It stops there at `GsInitCoordinate2`. With an
       input file (`--input`) it opens the menus and starts a new game,
       to the same stop. With `--window` a person can play it, with
       the keyboard or a controller. The functions of the memory card
       are complete (`--card1`, `--card2`). The game needs one change of
       types in `Card_Update` (`src/main/80018218.c`) before it can load
       or save. That change waits for the owner ("The memory card").
       Two parts are left, and they can go at the same time ("Found
       for the next parts" of the window): the 3D functions of LIBGS
       and the GTE (the large one, and it stops a new game), and the
       sound, which needs a design first.
       Read the "Found for the next" lists in
       [`native-plan.md`](native-plan.md) first. Use the Debug build.
     - Milestone 3 used four lanes at the same time, one for each set of
       images. Each lane changed only its own files and the headers of
       its images, ran no `make`, and reported each change that it
       needed in a shared file. The orchestrator made those changes
       after the lanes stopped, and then ran `make` for both discs.
     - A match with an integer sum of an address and an offset can need
       the form `base + (offset + 4) - 4`, tagged `REFACTOR(order)`.
       Where retail has the address as the second operand and no pointer
       form matches, use the type `sptr` and add a row in
       [`refactor-targets.md`](refactor-targets.md).
     - `ps1_addr.c` has no memory for `0x80600000` (screenshot) and
       `0x80700000` (reads from a development host). The `open` of the
       platform layer fails in `Host_IsPresent`, so the game does not
       use the second one.
     - The pre-commit hook prints "unable to stream" for
       `src/job/vs/8009FCE0.c` and then `ok`. The check passes: a pipe
       closes before git writes all of that large file.
     - In a PCSX-Redux script, keep each event listener in a Lua global.
       If not, the frame events can stop after a time (seen by the Base
       lane; the likely cause is the garbage collection of Lua).
     - Trap: a prototype with `s32` for a pointer cuts the pointer on a
       host, and no compiler gives a warning when the callee is in
       another file. The Files part found this in `File_Load`. Compare
       the prototypes with the definition before a new call path runs.
     - The Windows toolchain of the owner's machine has no `ctest`. Run
       the test programs directly there.
     - PCSX-Redux writes the folder `.sentry-native/` where it starts. It
       is the crash reporter of the emulator, and it can hold memory of
       the game. Do not commit it.
     - The sine table of LIBGTE, `D_8005509C`, is a data definition in
       `src/main/data_trig.c`, because game C reads it. With a disc
       prefix it gets the prefix too, so a `RotMatrix` of the platform
       layer must use the name through the header.
     - A new library function goes in `native/platform/`: write it
       complete, and remove its line from `psyq_not_ready.c`. A new
       GTE macro goes in `include/gte.h` with both forms, and in
       `tools/native/shim.h`.
     - Trap: splat writes `include/include_asm.h` again at each split,
       so a change there does not stay. The host guard for it is in
       `include/common.h`. Check a native change with `make clean` and a
       new CMake folder.
     - The 17 LIBPRESS files of DM are not in the native program
       (decided). The platform layer gets their 5 entry functions.
     - A name of an overlay that exe code uses goes in
       `config/overlay_funcs.symbol_addrs.<version>.txt`, also when it
       is an object. Do not give it a second name in the C for one disc.
     - To check by a person in SM: the JP text objects have the names
       of the US objects by their place in the pointer tables, which
       shows the same role and not the same content. 32 objects have
       the tag `UNKNOWN`. The lengths of `D_8010D230` and `gSceneState`
       come from gaps of equal size on both discs. `Shop_DrawGearStats`
       has a `u8` prototype in one file and `s32` in the others.
     - How the DM and exe lanes ran at the same time: the DM lane
       worked in the checkout and ran `make` there. The exe lane worked
       in a copy on the WSL file system and gave a patch, because it
       changed `include/exe.h` and the exe config. The orchestrator
       applied the patch, deleted all objects and stamps, and built both
       discs. VS and SM each ran as one lane in the checkout.
     - To check by a person in VS: 67 objects on US and 74 on JP have
       the tag `UNKNOWN`, most of them bytes that no C reads between
       work variables. The ends of `D_800EB8F8`, `D_800C689C`,
       `D_800C4ACC`, `D_800C8E1C` and `D_800C9108` have weak evidence.
       The purpose tags come from the C, not from a run of the game.
     - The US game BSS is in C (2026-12-22): `src/main/bss.c` and
       `src/main/bss_shot.c` ([`native-data.md`](native-data.md), "The
       BSS of the exe"). A native link of the US set has a definition
       for each BSS object. The JP game BSS is in C too:
       `src/main/bss_jp.c` and `src/main/bss_text_jp.c`. `bss_jp.c` also
       defines 166 library labels for the PS1 only, because game and
       library objects are mixed on JP. The same section has the list
       of ends with weak evidence. A link of a full native set is not
       tested on either disc. The comment "There are no C segments
       yet" in `config/slps_015.14.yaml` is out of date. A
       new BSS file must have a name that starts with `bss`, so that
       the `Makefile` gives it `-fno-common`, and it must include
       `exe.h` last.
     - To check by a person: the 8 bytes at US `0x800523A0` (JP
       `0x8005083C`) are counted as library data from their form only.
       The tags of `D_80051948` and `D_8005228C`, and the ends of
       `D_80051910`, `D_80051954` and `D_80051E94` (exe) and of
       `D_800B00EC` and `D_800B011C` (DM) have weak evidence. 16 DM
       objects on US and 17 on JP have the tag `UNKNOWN`. Some DM C
       files keep a local struct type that `dm.h` does not have.
     - From the first lane: on US, 5 functions read a `[2][4]` table
       with a flat index from row 0, tagged `REFACTOR(view)`. A host
       must use `[p][n]` there. `gendata.py` exits 1 for a data file
       that has no object on one disc (CM `data_slot.c` is JP only).
       `make` does not run it for that disc. `D_800A8B98_jp` in the TM
       JP map has no user, and its address is not in the JP image. Some
       older rows of [`refactor-targets.md`](refactor-targets.md) for
       TM, VM and CM have line numbers that moved.
     - For each lane: include `exe.h` in the overlay header, and do not
       repeat its type names. Mark a fixed address with `PS1_FIXED`,
       because the value alone does not tell a fixed address from a
       place in an overlay. The name of an overlay object must not go in the exe map
       `config/symbol_addrs.<version>.txt`: another overlay can have
       data at that address.
     - json-c is pinned (2026-12-22, [`native-data.md`](native-data.md),
       "json-c"): release 0.19 with one patch of ours, because a release
       build of 0.19 frees no tree. It reads all data files of both
       discs in strict mode. Run `make setup` again after a pull that
       adds the pin: the setup needs `cmake` and `cc` now. Remove the
       patch when a json-c release has the fix (upstream issue 1041).
       The O1 proof ran with the 0.18 library of the system: run the
       loader with the pinned library before step 3. MSVC is not
       tested.
     - Second names stay for 8 places inside exe objects, where the
       member access does not match or an overlay link has no symbol
       for the parent (`include/exe.h`, "overlaps"). 16 functions read
       a shared object through a local view, tagged `REFACTOR(view)`
       ([`refactor-targets.md`](refactor-targets.md)).
     - Do not trust the symbols of splat for pointers. On US, splat
       marks 770 of 1,811 address words. The JP twin shows the others.
       20 objects hold addresses with no pointer in a C declaration, and
       address words point to 653 places with no label, most in lists
       of strings. 30 words are fixed RAM addresses and need the address
       macro. 19 exe words point into overlay memory.
     - Not proven by the pilot: pointers on JP, pointers in structs on
       the host, references between two data files, unions and enums
       (`gendata.py` stops on them), and Windows.
     - Run `tools/native/datamap.py --write` after each image moves.
     - Possible ninth library data symbol that the game writes: US
       `D_8009728E` (`src/main/8001365C.c`), inferred to be a member of
       the library structure at `D_80097278`. On JP, LIBGS reads
       `0x8009AEEC` where the region map has `D_800972FC` at
       `0x8009B958`. Neither is examined.
   - Give each symbol one declaration in shared headers. 134 of 440
     shared functions and 269 of 695 shared objects have declarations
     that disagree between files. Start with the 34 that mix a pointer
     and an integer. Each change must keep the PS1 match.
   - Write the platform layer. [`sdk.md`](sdk.md), "What the game code
     calls (US)", is the list: 185 functions, or 171 without the 14
     float helpers. The game also reads 8 library data symbols.
   - Replace the GTE assembly: 249 macro uses and 11 asm statements, in
     13 files.
   - Separate the 56 names that two or more overlays use.
   - Defects that the spike saw in the matched C. Each needs a seam or a
     `DIVERGENCE.md` entry, not a change of the matching form:
     `src/main/80016A44.c:12` (`Mem_Move` counts down with an unsigned
     `i >= 0`; no caller found), `src/job/sm/800D1F18.c:577` (9 values
     into an array of 8), `src/job/sm/800CC338.c:65` (US arm, a local
     read with no value), `src/job/sm/800B4E2C.c:101` (JP, no defined
     order), `src/job/sm/800ADF18.c` (a read of row 5 of a table of 4
     rows), and `src/job/sm/800C2A50.c:116` and `800C6A84.c` (a compare
     of an array address: the type of `gSave.unk344` is possibly wrong).
   - Open from the library split ([`sdk.md`](sdk.md)): decide how to
     count the library code in `JOB/DM.X` (the `Mdec_` functions are
     LIBPRESS, and the two hand-written functions are the 4.2 `VLC`
     object). `tools/progress.py` counts the `Mdec_` functions as game
     code. `tools/match/pairs.py` can pair 19 more library functions by
     name. The library rodata, data and BSS are not split by object.
     One comment is out of date: `src/job/vs/8009FCE0.c:15`
     (`RotMatrix`, the calls are `RotMatrixZYX`).
   - 153 US and 146 JP static functions of the library have no name
     ([`sdk.md`](sdk.md), "What has no name"). They are the only functions
     with no name. Decide the form of the names before a pass on them.
   - `WeaponShop_RunStep`, `JunkShop_RunStep` and `Lab_RunRoom` call `ResetGraph(1)`: no doc says why.
5. **Prove the file edges in `0x80018218`-`0x8001BF7C`** (US,
   [`exe-files.md`](exe-files.md)). All 75 functions of that range are C
   now, so the edges can be tested with `-O3` builds of joined files.
6. **Name more of the functions that [`text.md`](text.md) lists.**
   The first 116 names and the rules are in [`names.md`](names.md).
   All 20 entries of the scene table of SM (`gSmSceneFuncs`) have a
   name. Ten of the 11 JP twins that `names.md` lists have their name
   in the JP region map, and round 15 added `Save_Run` (JP `0x800A68EC`). The text
   tables tell what each overlay is and which SM functions belong to
   which place in the town. Give each function and table a name in the
   US symbol file and the JP region map, and run `make` for both discs.
   Start with breeding (SM `0x800CD6C4`, `0x800CE514`) and the name check
   (SM `0x800CE924`), because they lead to the layout of the dragon
   record. Then measure which mode loads each `JOB/*.X`: read the loader
   (`0x8001501C`-`0x80015348` on the US disc) and its callers, or put a
   breakpoint on it in an emulator.
   - The owner's account of the game (not measured): three large systems
     and some small ones. Combat is a 3D arena with rock-paper-scissors
     rules. Breeding makes dragons from words and phrases. Training is a
     set of minigames that raise stats. The small systems are shops,
     storage, and the "memory forest", which makes random dragons or reads
     the memory card and makes specific dragons for the saves of some
     other games.
   - More evidence to use: the SDK functions that an overlay calls
     (memory card, GTE, sound) and the `DT/*.DAT` files that it loads.
   - `JOB/VS.X` has no text. Find its systems from the SDK calls.
   - Leads from round 3 (US, not confirmed): CM, DM, O1, TM and VM share
     one archive load loop, and TM and VM share draw and state-machine
     code. The round-3 lead for exe `0x80051090`-`0x8005186C` (a camera
     and model module) was wrong: the matched C shows the seven `Shot_`
     functions ([`exe-files.md`](exe-files.md)).
   - Breeding is traced in [`breeding.md`](breeding.md), and
     `Nursery_MakeDragon` and `Dragon_ApplyGrowth` are matched. Its "Not
     done" list has the next steps: `Training_Run` (SM `0x800B8EF0`) makes
     the three gains, and the two item tables are not identified.
   - The trace pass (2026-12-20) answered the mode question
     ([`modes.md`](modes.md)) and added 86 names for the exe and SM
     ([`names.md`](names.md)). Next steps from it:
     - The second naming pass (2026-12-21) applied names for the exe
       and all seven overlays ([`names.md`](names.md)). The notes of
       its lanes are `drafts/notes/names2-*.md`. Each has a "Notes"
       list of errors in the trace docs, which are corrected
       (2026-12-21), and an "Unclear" list of questions for the owner.
     - The battle phases are settled: phase 7 is the START menu
       (`Battle_PauseMenu`) and phase 8 is the pause when a pad is
       disconnected (`Battle_PadPause`).
     - Check this finding in an emulator: a wild dragon does not grow
       ([`forest.md`](forest.md)). The other finding, SPEED and SPECIAL
       in the row of the other on the result screen, was an error of the
       trace: the matched C of `Training_Run` shows the correct rows
       ([`training.md`](training.md)).
     - Each trace doc has a "Not done" list. No trace doc compares JP.
7. **Use and extend the matching tools.** `tools/match/` has the tools of
   the lanes as one set: compile and compare (`try.py`), a relocation
   check (`reloc.py`), the pair table (`pairs.py`), RTL dumps,
   register priorities, a line permuter, a source-variant runner, a twin
   search, the JP port helpers and an m2c wrapper
   ([`tools/match/README.md`](../tools/match/README.md)). [`drafts/`](../drafts/README.md)
   holds no draft now. It has the notes of the lanes of rounds 5 to 15. Tell each lane to use these tools, to start from the
   draft, and to save its best draft there when it stops. Still open:
   - Tell each lane to run `reloc.py` when `try.py` prints 0, and to use
     `try.py --blocks` for a very large function.
   - `reloc.py` stops when a function does not have the retail length.
     It has no aligned mode.
   - `loosekey()` in `tools/match/common.py` does not mask the stored or
     loaded register of a word with base `$sp`. So `try.py --loose` is a
     little high (686 against 602 rows on one old draft of VS US
     `0x8009FCE0`). The `loose` count of `--counts`, `--window` and
     `--blocks` is correct. A fix changes the numbers of `--loose`.
   - `compile_c` in `common.py` writes to `build/match/<version>/<file>/`
     with no image name. Two lanes that compile files with the same name
     at the same time can overwrite each other's object (read from the
     code, not seen in a run).
   - `reloc.py` has its own ELF reader, symbol maps and link-map reader.
     Move them to `common.py` when a second tool needs them.
   - `jpport.py syms` can propose a wrong JP address while the body does
     not match (`matching.md`, traps of JP round 7).
   - The drafts of rounds 3 and 4 for functions that have a newer draft,
     and the variant files of a lane (`_n4`, `_i1`, `_h1`), are in the WSL
     scratch folders of the owner's machine only.
8. **Check `gSndActive` (`0x800884DC`, US) in an emulator.**
   From the matched C, bit 0 is set while the CD stream plays and bit 1
   while the music sequence plays. The JP code does not have it.
9. **Decompress the `DT/*.DAT` files.** 13 of them differ between the
    discs, and they can hold text. The decompressor is probably the LZSS
    file at US `0x80016AE0` ([`exe-files.md`](exe-files.md)). Entries 0
    to 2 of `DT/D0.DAT` are LZSS-packed TIM pictures of the font
    (unpacked in a scratch folder, 2026-12-22, [`text-codec.md`](text-codec.md)).
    To raise the JP text that people can read, write the kanji of the
    font picture into the JP map of `tools/native/textcodec.py`. By
    eye, they are in the order of the Japanese school grades (not
    confirmed). Two marks, JP `0x001` and `0x015`, are 481 of the 5,245
    escapes.
10. **When C files get more than one function, compile with `-O3`.**
   One-function files are the same at `-O2` and `-O3`. A file with several
   functions is not ([`toolchain.md`](toolchain.md)).
11. **Decide whether to report the maspsx error to its project.** Our
    patch makes maspsx keep a `nop` after a `lui` between `mflo`/`mfhi`
    and `mult`/`div` ([`toolchain.md`](toolchain.md), section 8).
    Upstream has no fix. The owner decides whether to send the patch
    there. When upstream has it, pin that commit and remove the patch
    step from `tools/setup.sh`.

## Traps

- **`try.py` and `reloc.py` can give 0 when the link fails.** An overlay
  link has only the symbols that its retail code refers to. A C file that
  names the parent of such a symbol (`D_80092148` for `D_80092150` in DM,
  US) compiles and compares, but the overlay does not link. Only `make`
  shows this.
- **A change to a header in `include/` builds all of `src/` again.** Each
  C object depends on the shared headers since the exe header.
- **A lane must delete only its own scratch files.** In round 14 a lane
  ran `rm` with a wide pattern in `build/match/` and deleted a script of
  another lane. Give each lane a folder of its own. Tell it to keep work
  copies out of `drafts/`: one went into a commit.
- **An edit of `config/symbol_addrs.<disc>.txt` or of the exe config
  makes the next `make` split the exe again.** That deletes `asm/<disc>/`,
  and the overlay stamps stay. An overlay build of another lane then
  stops with a missing `.s` file. Delete
  `build/<disc>/.split-job_<name>` and build again. For parallel lanes,
  give the exe map to one lane, tell it not to run `make`, and let the
  other lanes report the exe names that they need.
- Zero words after the last C function of a block need a `pad` line.
  Without it, splat gives them a function label and `tools/progress.py`
  counts one function too many (`JOB/DM.X` `[0xBA8C, pad]`, round 14).
- A jump table of a C file can end before the 4-byte boundary that the
  next file needs. Then the config needs a `pad` line, as `JOB/TM.X` has
  at `0x164` and `0x1F4`. Without it the image is 4 bytes short and the
  check fails.
- An asm segment can hold more than one function. Before you change a
  segment to `c`, count its `glabel` lines. `JOB/VS.X` `0x14440` held
  four, so round 14 added `[0x15074, asm, vs_text_15074]` after the C
  file.
- **Never `make -k`, and run `make` with a time limit in scripts.** If a
  split fails, the linker script is empty, and `link-objects-%` calls
  `make` with no target. That runs the default target again, without end.
- **A region-map name must be in one file only, once.** splat stops on a
  repeated line, even an identical one. A name of an overlay object goes
  in that overlay's file, because all overlays load at one address.
- **Never delete `build/<version>/job_<name>.ld` alone.** `make` then
  calls itself without end, as in the trap above. To split an overlay
  again, delete its `.split-job_<name>` stamp and its objects.
- `tools/match/jpport.py rodata` refuses after `seg` has added the name
  of the file, and `seg` refuses after `rodata` has added it (round 15).
  Run one of them, and add the other lines by hand.
- **Never `make -j`.** The exe split deletes `asm/us/`, which also holds
  the overlay asm, so parallel splits race and the link fails.
- In a git worktree on `/mnt/c`, run git from Windows, not from WSL. The
  worktree's `.git` file holds a Windows path.
- `tools/disc.py` run by Windows Python cannot follow an `inputs/discs`
  link that WSL made. Give it the real path.
- One block of US `JOB/DM.X` (`0x800A8C74`-`0x800A91DC`) uses three
  other build settings: `CDK_FILES`, `NOSPLIT_FILES` and `REORDER_FILES`
  ([`toolchain.md`](toolchain.md), section 6). All its C functions are
  matched. A new file there needs its line in the correct list.
- Frost's guide has the sections that `matching.md` names only at commit
  `73f88f8b`. Read it with `git show 73f88f8b:docs/matching.md`.
- A compare script can hide an offset: `tools/match/try.py` masks the
  relocated fields. Only `make` proves a match.
- A `wsl -e bash -lc '...'` command with C text in an inline heredoc can
  break the quotes. Bash then expands `/*` as a file pattern. Write the C
  to a file first, and run a script on it.
- A `sed` that adds a local declaration can also change a struct member
  with the same text (`u32 *tmd;`). The offsets then move with no
  message.
- The JP split prints "Unable to determine a segment" for `Lzss_IsActive`
  (`0x80017054`) and `D_8008AA99`. The US split of an overlay prints it for
  exe names such as `Text_DrawGlyph`. The build still prints `OK`.
- A stale object can hide a broken file list in the `Makefile`. JP round
  4 had this: a port commit cut the US `REORDER_FILES` list, and `make`
  printed OK until the objects were removed. After a change to a file
  list, remove the objects of that folder and run `make` again.
- Splat does not export a symbol that is inside a C rodata subsegment.
  The C file must define it (`JOB/SM.X` `0x800C7BFC` on JP).
- `make` runs in WSL or Linux. The pinned `cpp` reads the C and writes to
  `cc1` on a pipe, so the 32-bit `cc1` never opens a file. This is why the
  build works from a checkout on `/mnt/c`.
- splat aligns each section end to 16 bytes by default. This exe has no
  padding between sections, so the config turns that off. If the text
  moves by a few bytes after a config change, look there first.
- maspsx reads stdin and writes stdout. With a file name and no
  `--run-assembler` it waits for stdin.
- maspsx has one patch of ours (`tools/patches/maspsx-lui.patch`,
  [`toolchain.md`](toolchain.md), section 8). `tools/setup.sh` applies
  it. Run `make setup` again on each machine after a pull that adds the
  patch. Without it, `JOB/VS.X` does not match on either disc. The
  setup needs the host tool `patch`.
- The dumps are in the ignored `inputs/discs/`. `tools/disc.py` reads
  `.cue`/`.bin`. Convert a `.chd` with `chdman extractcd`, or unzip the
  Redump `.zip`, into `inputs/discs/` or a scratch folder. Never put the
  result in a tracked path.
- A string literal in a C file makes rodata in that object, and the text
  after it moves. Keep a string in the asm rodata and declare it `extern`
  ([`matching.md`](matching.md), round 3).
- The 32-bit GCC 2.8+ builds cannot open a file on `/mnt/c` in WSL
  (`cpp: Value too large for defined data type`). The `Makefile` avoids
  this with the pipe above. If you run `cc1` by hand, use a pipe too.
- The US exe file is 250 KB bigger than the JP one only because of stored
  BSS zeros. Do not read the size difference as content.

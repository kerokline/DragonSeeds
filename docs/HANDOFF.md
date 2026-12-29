# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Turn on the disc build.** The script, the workflow and the guard are
   done (2026-12-25, [`disc-runner.md`](disc-runner.md)). `tools/disc-build.sh`
   builds both discs and fails unless all 16 images print `OK`. No runner is
   registered, so the workflow has not run. The owner does the steps of
   `disc-runner.md`, "Set up the runner". Step 1 is first: change the approval
   setting for fork pull requests. Then test the guard on the real runner, and
   set the variable `DISC_RUNNER` to `on`.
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
3. **Remove rows from [`refactor-targets.md`](refactor-targets.md).** Round 17
   (2026-12-26) removed 4 tag lines, the join of the exe files removed one more, and the exe pass added
   4 for second names that had a row but no tag. Round 19 removed 3, and round 20 removed 27. 70 remain.
   [`matching.md`](matching.md), rounds 16 to 20, has the real forms: try them first on each row that is left. Next:
   - Round 20 compiled the plain form of each row again on both discs, and the counts are in the rows.
     Do not measure them again before a type or a neighbor form changes.
   - A function with two or more tags needs a joint search: change all the odd forms in one step
     (round 20, `Title_Menu`). TM and VM `Card_RunSavePanel` had one with 32 forms each, and no form gave 0.
   - The rows with 1 to 9 differences are the nearest: JP SM `0x800C1D68` (1), VS `0x800C0508` order (1),
     the two LZSS functions (2), JP VM `0x8009E290` (3), exe `0x800187F4` `off` (4), SM `0x800C490C` (4), SM `0x800BE048` (5),
     JP VS `0x8009FCE0` (6), exe `0x80017104` (7), VS `0x800C4680` (7), SM `0x800ADDCC` (8), JP SM `0x800D1F18` (8).
   - The dead statements in SM `0x800CCD78` and `0x800D6158` stay after two tries: read their rows first.
   - VS `0x8009FCE0` had its pass in round 18 (2026-12-26). The two local tables
     are initializers now. Two tags, three untagged forms and the four macros stay:
     read their rows first, because each has the forms that did not work.
4. **Compare more of the game with the emulator.** This is step 4 of "The
   order of work" in [`native-data.md`](native-data.md). Milestones 1 to 5
   of [`native-plan.md`](native-plan.md) are done on both discs.
   - `tools/native/state.py` compares the game objects one by one
     (`native-plan.md`, "The compare of the game objects"). The menus, the
     demo battle, a new game, the Lab (with O1), the three two-player modes,
     the shops, the training, the breeding, a save at home, the tournament,
     the WDC with its ending, the wager place, the forest and the rest of
     the home have no difference with no known cause. So do a sale of gear, the
     trophy, a player with no money, the Biobank with its remake, a new save
     file that the game itself makes, the Junior and the Fighter tournament, a defeat with and
     without a death, a refused trade, and the pause menu of a battle. Each place of the town
     has a run. A full card, a card that a player removes, and the tournament refusals have runs since
     2026-12-26. Next: a card that goes out in a trade, in a two-player battle or in slot 2, and a
     change to another card.
     `tools/native/card_make.py` makes a card with a save to start from.
   - The two-player runs, and each US run with a memory card, differ in time
     from the emulator, so `state.py` gives exit code 1 for them. Compare with the list in `native-plan.md`, "The
     two-player modes".
   - `tools/native/media_run.py` compares the picture and the sound of each run
     (`native-plan.md`, "The compare of the picture and the sound"). Five runs have a
     difference with a known cause: `new-save-jp`, `full-card-jp` and `full-saves-jp` (reverb, for the last two inferred), and `junior-us` and `trade-refused-us` (time). Run it after each change
     of the GPU, the sound or the clock. The short parts of the sound have
     three causes: the reverb bit in PCSX-Redux, the ticks that the US music loses in `CD_sync`, and
     the time of the CD drive (`native-plan.md`, "The causes of the short parts"). Open: 25 runs with
     no test without reverb, and JP music that is one vertical blank away.
   - A new row in `tools/native/state_expected.txt` hides an object, so it
     needs a cause that was measured or read in the code.
   - Not checked by ear: the JP sound, the sounds of a battle, and the songs with a
     pitch bend after the correction of 2026-12-24.
   - `pause-us.txt` and `pause-jp.txt` open the pause menu of a battle. The drive test runs for both discs.
   - Read the "Found for the next" and "Not checked" lists in
     `native-plan.md` first. Use the Debug build.
   - A difference from the retail game needs an entry in
     [`DIVERGENCE.md`](DIVERGENCE.md).
   - One program has the two discs since 2026-12-24 (`native-plan.md`, "7. One
     program for the two discs"), and one data file for each group of objects ("8. The
     groups of objects"). The program also checks the
     disc and makes the data files (`--prepare`, [`native-data.md`](native-data.md), "The home folder").
     The home folder has a default place, and the saves are plain files in its folder `saves/`
     ("The saves"). The launcher selects the language since 2026-12-26. Next:
     - `recomplauncher.json`, and a try with that launcher. The settings file and the window of our own
       launcher are done (2026-12-24, [`launcher.md`](launcher.md)). Its "Not checked" list needs a
       person: the file dialog and a real controller.
     Later: a page for the saves (more than 15, or more than one set), and slot 2 for the trade and
     the two-player battles. Slot 2 is empty without `--card2`.
   - **The wide picture** ([`widescreen.md`](widescreen.md)): the battles have 16:10, 16:9 and 21:9, and the
     launcher selects the ratio and whole multiples. Next: a person plays some battles with each ratio, also in
     arena 2. The health bars and the clock stay in the center (owner, 2026-12-26).
     A drag of the window keeps the shape of the picture, or goes in whole multiples. The owner tries it by hand.
     In the scenes of the town, the persons, menus and texts go to the edges. The owner looked at them (2026-12-26).
     An idea for later: longer rows for the JP dialogue, with marks that a tokenizer makes offline.
   - Declarations still disagree between files: 91 of 532 shared functions
     and 3 of 2,310 shared objects. 7 functions mix a pointer and an integer
     (`tools/native/spike.py --version us --cc clang`, 2026-12-26). Each
     change must keep the PS1 match.
   - 64 names are used by two or more overlays for their own thing (same
     run). The native build renames them (`tools/native/names.py`).
   - Not done from milestone 3: the check of the 17 struct types that have
     another size on x86-64.
   - Remove the json-c patch when a release has the fix (upstream issue
     1041, [`native-data.md`](native-data.md), "json-c").
   - To check by a person:
     - 13 US and 2 JP game BSS objects have no pair
       ([`data-map.md`](data-map.md), section 8).
     - Tag `UNKNOWN`: 67 US and 74 JP objects in VS, 32 in SM, 16 US and 17
       JP in DM.
     - Ends with weak evidence: VS `gFxVerts`, `gShotTrailSizes`, `gShotTrailDepths`,
       `gEvadeStartFrames`, `gFormSoundClasses`; exe `gScreenSizes`, `gSeTones`,
       `gSeBankVabIds`; DM `gDebugStatLabels`, `gDebugStatUnits`; SM `D_8010D230` and
       `gSceneState`. The tags of exe `gCdReadMode` and `gChoiceTextUv` are weak
       too.
     - The JP text objects of SM have the names of the US objects by their
       place in the pointer tables. That shows the same role, not the same
       content.
     - `D_800A8B98_jp` in the TM JP map has no user, and its address is not in
       the JP image. On JP, LIBGS reads `0x8009AEEC` where the region map has
       `gActiveBuffer` (`0x800972FC`) at `0x8009B958`. Neither is examined.
   - Open from the library split ([`sdk.md`](sdk.md)): decide how to count
     the library code in `JOB/DM.X`. `tools/progress.py` counts the `Mdec_`
     functions, which are LIBPRESS, as game code. `tools/match/pairs.py` can
     pair 19 more library functions by name. The library rodata, data and BSS
     are not split by object.
   - 153 US and 146 JP static functions of the library have no name
     ([`sdk.md`](sdk.md), "What has no name"). They are the only functions
     with no name. Decide the form of the names before a pass on them.
   - `WeaponShop_RunStep`, `JunkShop_RunStep` and `Lab_RunRoom` call
     `ResetGraph(1)`: no doc says why.
   - **Give the Windows build to players.** The `.zip` file is ready and not published
     ([`windows-build.md`](windows-build.md)). The owner decides where, and in what form. Before that,
     a person tries it on a computer with no tools. Its "Not checked" list has the rest.
5. **Find evidence for the last two source files of the exe**
   ([`exe-files.md`](exe-files.md)). All other game files of the exe are joined
   (2026-12-26). The LZSS file (US `0x80016AE0`-`0x80017104`) and the option menu
   (`0x8001BF7C`-`0x8001E2E0`) are still in parts. The function order is the same with
   one file or more, so it cannot prove a join. Join them only with other evidence.
6. **Name the objects that remain.** Every game function has a name
   ([`names.md`](names.md)). The main members of `DragonRec` have names too.
   - VM (11), TM (7), O1 (3), VS (132), DM (31), CM (6) and SM (491) are
     done: the objects that remain have no clear role, are the first address
     of VM and TM ([`names-vm-tm-o1.md`](names-vm-tm-o1.md)), or are one of
     the 409 single text lines of SM that a named pointer table reads
     ([`names.md`](names.md), "Names of the VS and DM pass" and "Names of the
     CM and SM pass").
   - The exe is done since 2026-12-26 ([`names-exe.md`](names-exe.md)). The 172 names
     that remain are objects with no clear role, second names and labels of the JP
     library.
   - The members of `DragonRec` with evidence but no name: the battle counts
     (`unk2C`), the values (`unk36` to `unk48`) and the growth rates
     ([`breeding.md`](breeding.md), "The dragon record").
   - Check in an emulator that a wild dragon does not grow
     ([`forest.md`](forest.md)).
7. **Try a sharper picture, smooth slides and a separate renderer** (owner, 2026-12-27, for later sessions).
   [`picture-pilots.md`](picture-pilots.md) has the plans and the traps. Pilots A, B and D
   are built, and the points below are what is left. Pilot D is built for the battles (2026-12-27): the renderer draws from records, on its
   own thread. The smooth scenes (the prologue, the two training games and the scenes of the town) use the same
   renderer. The option menu has no marks (`include/smooth.h`). Pilot A is built too, from 1x to 9x, on the CPU and on the graphics card.
   - The renderer on the graphics card is built (2026-12-27, [`frame-rate.md`](frame-rate.md), "The renderer on the graphics
     card"). To do: the owner plays with it, also with the CRT filter. A test on an AMD or an Intel card, and on Linux with
     a card, is not done. Then the owner can select the default resolution.
   - Smooth slides (pilot B) are built for all scenes of the town, the new game and the card panels (2026-12-28). The owner
     looked at the forest and at the other scenes, and they are good. [`smooth-catalog.md`](smooth-catalog.md) is the checklist. Its
     sections 1 to 3 are done (2026-12-28), and the owner did not look at them yet: the title, the
     saves and the two-player menus. Section 4 is decided: the highlights, the names on the town map and the
     cursors of the option menu keep their jump (owner, 2026-12-28 and 2026-12-29).
   - Each trace doc has a "Not done" list. No trace doc compares JP.
   - The owner's account of the game (not measured): three large systems
     and some small ones. Combat is a 3D arena with rock-paper-scissors
     rules. Breeding makes dragons from words and phrases. Training is a
     set of minigames that raise stats. The small systems are shops,
     storage, and the "memory forest", which makes random dragons or reads
     the memory card and makes specific dragons for the saves of some
     other games.
8. **Use and extend the matching tools.** `tools/match/` has the tools of
   the lanes as one set: compile and compare (`try.py`), a relocation
   check (`reloc.py`), the pair table (`pairs.py`), RTL dumps,
   register priorities, a line permuter, a source-variant runner, a twin
   search, the JP port helpers and an m2c wrapper
   ([`tools/match/README.md`](../tools/match/README.md)). [`drafts/`](../drafts/README.md)
   holds no draft now. It has the notes of the lanes of rounds 5 to 15. Tell each lane to use these tools, to start from the
   draft, and to save its best draft there when it stops. Still open:
   - Tell each lane to run `reloc.py` when `try.py` prints 0, to use
     `reloc.py --aligned` for a draft with another length, and to use
     `try.py --blocks` for a very large function. After a change to a tool,
     run `tools/match/match_test.py`. CI runs it on each pull request.
   - The drafts of rounds 3 and 4 for functions that have a newer draft,
     and the variant files of a lane (`_n4`, `_i1`, `_h1`), are in the WSL
     scratch folders of the owner's machine only.
9. **Words in the pictures of `DT/`.** The archives are read
   (`tools/dt_files.py`, [`dt-files.md`](dt-files.md)), and the JP kanji are in
   the code map ([`text-codec.md`](text-codec.md)). The prologue, the ending and
   many labels are pictures, so a change of the text tables does not change
   them. New pictures are on hold (owner, 2026-12-25, [`ideas.md`](ideas.md)).
   Open: look for words in the 15 files that are the same on both discs. 92
   kanji that no text uses have only a reading by eye.
10. **Decide whether to report two errors to other projects.**
    - maspsx: our patch keeps a `nop` after a `lui` between `mflo`/`mfhi` and
      `mult`/`div` ([`toolchain.md`](toolchain.md), section 8). When upstream has
      it, pin that commit and remove the patch step from `tools/setup.sh`.
    - old-gcc: the `cc1` files of GCC 2.8.0 and 2.8.1 have one wrong test.
      `tools/fix_cc1.py` corrects it (section 9).
11. **One game from two discs.** The rules of [`regions.md`](regions.md)
    ("One set of rules") bring single things of one disc to the other. The
    owner named two larger steps (2026-12-25). The new source for the forest dragons is done: with no save of
    another game, the dragons are random (2026-12-26, [`forest.md`](forest.md), "Random dragons in the native
    build"). One step is left:
    - **One set of names.** A name with an effect on breeding is in the list
      of only one disc ([`breeding.md`](breeding.md)). The owner prefers
      one list of names, each with an English form and a Japanese form, so
      that a name has the same effect in the two games. One set of glyphs
      for the two games is possible too, but it is probably too difficult.
      The names that the US game shows are done (2026-12-26): the recommended rule `dragon-names` gives
      names to the 432 `WDC` dragons, and changes the capitals of the other 32. The effect on breeding is
      only a design ([`shared-names.md`](shared-names.md)): `Breed_NameDragon` still reads only the lists
      of the player's disc, with each rule setting. Next: the records with the two forms of each name, and their check.

## Traps

### Native build

- A step number with a flag in bit 31 crashes as an index on a host. Use
  `PS1_INDEX`.
- A prototype with `s32` for a pointer cuts the pointer on a host. No
  compiler gives a warning when the callee is in another file. Compare the
  prototypes with the definition before a new call path runs.
- Look for locals with no value and for reads past an array: the sanitizers
  of clang find them ([`native-plan.md`](native-plan.md), "The 3D functions,
  and the battles").
- Do not trust the symbols of splat for pointers. It marks 770 of 1,811
  address words on US ([`data-map.md`](data-map.md)). Mark a fixed address
  with `PS1_FIXED`.
- An address sum can need the form `base + (offset + 4) - 4`, tagged
  `REFACTOR(order)`. Where no pointer form matches, use the type `sptr` and
  add a row in [`refactor-targets.md`](refactor-targets.md).
- A new library function goes in `native/platform/`: write it complete, and
  remove its line from `psyq_not_ready.c`. A new GTE macro goes in
  `include/gte.h` with both forms, and in `tools/native/shim.h`.
- `rcossin_tbl`, the sine table of LIBGTE, is in `src/main/data_trig.c`. With a
  disc prefix it gets the prefix too, so the platform layer must use the name
  through the header.
- splat writes `include/include_asm.h` again at each split. Its host guard is
  in `include/common.h`. Check a native change with `make clean` and a new
  CMake folder.
- `ps1_addr.c` has no memory for `0x80600000` (screenshot) and `0x80700000`
  (reads from a development host). The `open` of the platform layer fails in
  `Host_IsPresent`, so the game does not use the second one.
- A name of an overlay that exe code uses goes in
  `config/overlay_funcs.symbol_addrs.<version>.txt`, also when it is an
  object. It must not go in the exe map: another overlay can have data at
  that address.
- A new BSS file must have a name that starts with `bss`, so that the
  `Makefile` gives it `-fno-common`. It must include `exe.h` last.
- `gendata.py` exits 1 for a data file that has no object on one disc (CM
  `data_slot.c` is JP only). `make` does not run it for that disc.
- Run `tools/native/datamap.py --write` after a data object moves.
- `state.py` hides nothing here, but two runs of `breeding-*`, `training-*` or `lab-us` with the same buttons
  give other words. In the breeding and the training (US), they are in the GPU packets: the unused half word after the third texture place of a
  textured polygon. The game copies it from a local variable that it never set. The GPU does not use it
  (measured 2026-12-25). The 35 words of `lab-us` were not examined.
- The clang on the PATH of the owner's machine comes with no `ctest`. Use `tools/native-tests.sh`
  in Git Bash: it uses the pinned tools ([`windows-build.md`](windows-build.md)).
- `state.py` finds the end of the packets of a frame from their tags and commands. If it
  reports a difference in `gPacketAreas` after the last real packet, the walk went too far.
- In a PCSX-Redux script, keep each event listener in a Lua global. If not,
  the frame events can stop after a time (the likely cause is the garbage
  collection of Lua).
- PCSX-Redux writes the folder `.sentry-native/` where it starts. It can hold
  memory of the game. Do not commit it.
- The game-data check reads the full history in CI. A file with game data in one
  commit fails the pull request, also when a later commit removes it. Remove the
  commit itself, and do not push the branch before that.

### Matching build

- **`try.py` and `reloc.py` can give 0 when the link fails.** An overlay
  link has only the symbols that its retail code refers to. The two tools print
  `warning: ... is not in the last link` for such a symbol. Read the warnings,
  also with `-q`. Only `make` proves the link.
- **Do not sort the functions or the prototypes of a joined file**
  (`src/main/80017F34.c`, `80012F08.c` and the others in
  [`exe-files.md`](exe-files.md)). The two orders make the US text order.
- **Run `make setup` again after a pull that changes `tools/setup.sh`.** With an
  old `cc1`, `make` stops and says so (2026-12-25).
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
- **Never `make -j`.** The exe split deletes `asm/us/`, which also holds
  the overlay asm, so parallel splits race and the link fails.
- CTest deletes the output folder of a Python test that passes (`native/tests/run_test.py`). One full run
  with the discs needs tens of gigabytes. To look at the pictures of a test that passes, set
  `DS_KEEP_TEST_OUTPUT=1`, or run its script with no CTest. `python tools/clean_worktrees.py --remove`
  removes the worktrees whose pull request is merged.
- The tests that play the game from the disc read one home folder, `test-home` in the build folder. The
  tests `us-test-home` and `jp-test-home` make it, and CTest starts them first. A new test that only reads
  the data files uses it with `--home` and `use_test_home` (`native/CMakeLists.txt`). A test that writes to
  its home folder makes its own.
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

# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Add a CI job that builds from a disc.** The overlays are split and
   `make` checks all eight US images. CI has no disc, so it checks only
   tools and docs. A disc job needs a runner that holds a disc, such as a
   self-hosted runner. The owner decides where that runner is.
2. **Match `JOB/VS.X` `0x8009FCE0` (US).** It is the last US game
   function that is not C: 12,386 instructions, 27 effect blocks
   ([`vs-split.md`](vs-split.md)). Round 14 took its draft
   (`drafts/us/vs/8009FCE0.c`) from 6,247 to 1,281 differences. Read
   `drafts/notes/r14-v0.md` first. What is known:
   - Retail uses a few variables for the whole function. One variable is
     in the same saved register in many blocks. The older note, that no
     saved register crosses blocks, is wrong.
   - The frame is `0x2F8` in the draft and `0x310` in retail. It follows
     from the register choices, so it closes as the blocks close. Do not
     force it with a dummy local.
   - Use a fixed-window compare for one block (`blk.py`, described in the
     note). The whole-function count of a far draft is not stable. Add
     the option to `tools/match/try.py`.
   - Effect 8 is at 0. Effects 1, 4 and 5 have the same shapes and hold
     almost half of the rows left.
   - About ten of the variable merges have only the count as evidence.
   - The third pass of round 14 has four lanes on groups of blocks, each
     on its own copy, and then a merge lane.
     Third pass: to complete. Record the result here and in
     `drafts/notes/r14-round.md`.
   - When the function lands in `src/`, move the new GTE macros of the
     draft into `include/gte.h`, and check each symbol against the asm:
     `try.py` masks relocations.
3. **Finish JP.** Three JP functions are not C
   ([`matching.md`](matching.md), "Open JP ports after round 14"):
   - The twin of VS `0x8009FCE0`. Port it when the US function matches.
   - SM `Save_Run` (JP `0x800A68EC`). It is an older screen on JP, and
     the US C has 1,009 differences at the JP address. It needs a JP
     body of its own: give it a draft stage, as for a new function. It
     has no draft and no JP name in the region map.
   - VS `0x800C276C` (JP `0x800C0BA8`), at 33 differences after 289. All
     code outside the strip loop matches, and the frame is correct. The
     draft is `drafts/jp/vs/800C276C.c`, and the cause and a lead are in
     `drafts/notes/r14-jp-vs.md`.
   Keep the rule: a US match is done when its JP twin builds too, or
   when it has no JP twin. Check each twin by what it calls and what it
   writes. Six pairs in the round-1 pairing table were wrong
   ([`discs.md`](discs.md)).
   - Also open on JP: the exe name `func_800B9644 = 0x800B7810` in
     `config/symbol_addrs.jp.txt` is an address inside the JP
     `Training_Run`. Find what the name must point at
     (`drafts/notes/r12-jp.md`).
   - How round 14 ran its matching lanes, for the next matching work
     (`drafts/notes/r14-round.md`, and [`matching.md`](matching.md),
     round 14):
     - One Opus lane on the draft of each open function. 38 of 39 US
       lanes matched. Most lanes did not write the function again.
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
4. **Remove rows from [`refactor-targets.md`](refactor-targets.md).**
   With the game code matched, each tagged form is the next question:
   find the real source form for a weight block or a dead statement.
   Round 14 added rows for 13 US functions and 3 JP twins. Start with the forms whose
   source statement is not known (the dead statements), and with
   `JOB/SM.X` `0x800CC338`, which reads a local with no value in its US
   arm: find the real form, or plan a seam for the native build.
5. **Decide the SDK question.** The US exe has 0 of 934 SDK functions
   as C (927 after the count fix of item 7). They are PsyQ 4.3 library
   code (US) and 4.2 (JP). The owner decides: match them from the PsyQ
   objects, leave them as asm, or replace them in the native build
   ([`PLAN.md`](PLAN.md)). Split the library at `0x8001E2E0` into PsyQ
   objects first.
6. **Prove the file edges in `0x80018218`-`0x8001BF7C`** (US,
   [`exe-files.md`](exe-files.md)). All 75 functions of that range are C
   now, so the edges can be tested with `-O3` builds of joined files.
7. **Fix the SDK count in `tools/progress.py`.** It now skips symbols of
   size 0, and counts the two hand-written functions of `JOB/DM.X` apart.
   It still counts the 8 false splits and misses the BIOS stub, as STATUS
   says. List the 8 addresses first: no doc has them.
8. **Name more of the functions that [`text.md`](text.md) lists.**
   The first 116 names and the rules are in [`names.md`](names.md).
   All 20 entries of the scene table of SM (`gSmSceneFuncs`) have a
   name. Ten of the 11 JP twins that `names.md` lists have their name
   in the JP region map. `Save_Run` (JP `0x800A68EC`) is not ported. The text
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
   - Leads from round 3 (US, not confirmed): exe
     `0x80051090`-`0x800517A0` is a camera and model module (`GsRVIEW2`,
     `GsDOBJ2`). CM, DM, O1, TM and VM share one archive load loop, and
     TM and VM share draw and state-machine code.
   - Breeding is traced in [`breeding.md`](breeding.md), and
     `Nursery_MakeDragon` and `Dragon_ApplyGrowth` are matched. Its "Not
     done" list has the next steps: `Training_Run` (SM `0x800B8EF0`) makes
     the three gains, and the two item tables are not identified.
   - The trace pass (2026-12-20) answered the mode question
     ([`modes.md`](modes.md)) and added 86 names for the exe and SM
     ([`names.md`](names.md)). Next steps from it:
     - Names for CM, DM, TM, VM and VS are proposed in the trace docs and
       not applied. Make `config/job/<name>.symbol_addrs.us.txt` for each
       overlay, add it to the overlay's config, and apply the names with
       `tools/rename.py`.
     - Two lanes did not agree on the names of the battle phases 7 and 8.
       [`battle.md`](battle.md) and
       [`battle-systems.md`](battle-systems.md) now say the same thing.
       Read `func_800C46F4` to confirm it.
     - Check this finding in an emulator: a wild dragon does not grow
       ([`forest.md`](forest.md)). The other finding, SPEED and SPECIAL
       in the row of the other on the result screen, was an error of the
       trace: the matched C of `Training_Run` shows the correct rows
       ([`training.md`](training.md)).
     - Each trace doc has a "Not done" list. No trace doc compares JP.
     - The trace docs give the PS1 names of some SDK calls from the
       argument shape only. Confirm each one when the library is split.
9. **Use and extend the matching tools.** `tools/match/` has the tools of
   the lanes as one set: compile and compare (`try.py`), RTL dumps,
   register priorities, a line permuter, a source-variant runner, a twin
   search, the JP port helpers and an m2c wrapper
   ([`tools/match/README.md`](../tools/match/README.md)). [`drafts/`](../drafts/README.md)
   has the draft of the one open US function and the one open JP port
   that has a draft, and the notes of the lanes of rounds 5 to 14. Tell each lane to use these tools, to start from the
   draft, and to save its best draft there when it stops. Still open:
   - The pairing of US and JP functions is not in the repo. The JP region
     maps hold the pairs that are ported. `twins.py --other` finds a twin.
   - `try.py` counts each changed row, so one saved-register swap gives
     a high count. A count of structure only is not in the tools. A
     fixed-window count for one block of a large function is not in the
     tools either (`drafts/notes/r14-v0.md` describes one).
   - `try.py` does not compare `.rodata` and masks relocations. A script
     that resolves the relocations of an object against the retail words
     was written again by many lanes of round 14. Add it to the tools.
   - `jpport.py syms` can propose a wrong JP address while the body does
     not match (`matching.md`, traps of JP round 7).
   - The drafts of rounds 3 and 4 for functions that have a newer draft,
     and the variant files of a lane (`_n4`, `_i1`, `_h1`), are in the WSL
     scratch folders of the owner's machine only.
10. **Find out what `D_800884DC` (US) is.** The US code updates and tests
   it, and the JP code does not. `D_8005ACA8` is now `gPadPaused`: the
   result of the US-only `Pad_DisconnectPause` ([`modes.md`](modes.md)).
11. **Decompress the `DT/*.DAT` files.** 13 of them differ between the
    discs, and they can hold text. The decompressor is probably the LZSS
    file at US `0x80016AE0` ([`exe-files.md`](exe-files.md)).
12. **When C files get more than one function, compile with `-O3`.**
   One-function files are the same at `-O2` and `-O3`. A file with several
   functions is not ([`toolchain.md`](toolchain.md)).

## Traps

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
  of the file. Run `rodata` first, or add the rodata lines by hand.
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
- The JP split prints "Unable to determine a segment" for `func_80017054`
  and `D_8008AA99`. The US split of an overlay prints it for exe names
  such as `Text_DrawGlyph`. The build still prints `OK`.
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

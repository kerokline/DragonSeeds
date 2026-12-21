# Handoff

What to pick up next, in order. Remove an item when it is done and record
the result in the doc it belongs to.

1. **Add a CI job that builds from a disc.** The overlays are split and
   `make` checks all eight US images. CI has no disc, so it checks only
   tools and docs. A disc job needs a runner that holds a disc, such as a
   self-hosted runner. The owner decides where that runner is.
2. **Port each new US match to JP.** JP round 5 ported 7 of the 8
   round-5 US matches, and round 6 ported both of its matches. Round 7
   ported one of its two matches, and SM `0x800C1D68`. Round 8 ported
   two of its three matches, and VM `0x8009E290`. Round 9 ported both
   of its matches, and three open SM ports. Round 10 ported three
   of its four matches, and round 11 ported both of its matches. Round 12
   ported two of its four matches. Round 13 ported none of its five
   matches: DM `0x800A35B4`, SM `SpecialGame_Init`, TM `0x800A0E18`,
   VM `0x800A195C` and `0x800A45D0`. Find the JP twin of each one first.
   Seven older US matches
   are open on JP: TM `0x800A5B94`
   and `0x800A35E8`, VM `0x800A5FB4`, SM `0x800CD6C4`, `Training_Run`
   and `Save_Run`, and VS
   `0x800C276C` (289 differences, `drafts/notes/r10-jp.md`). Each but
   `Save_Run` has a
   written JP body in
   `drafts/jp/` ([`matching.md`](matching.md), "Open JP ports after
   round 9"). SM `0x800CD6C4` is 3 differences off. `Training_Run` is 4
   rows off: first find what the exe name `func_800B9644` of
   `config/symbol_addrs.jp.txt` must point at, because its address is
   inside the JP `Training_Run` (`drafts/notes/r12-jp.md`). `Save_Run`
   is an older screen on JP and needs a JP body of its own: give it a
   draft stage, as for a new function. Keep the
   rule: a US
   match is done when its JP twin builds too, or when it has no JP twin.
   Check each twin by what it calls and what it writes. Six pairs in the
   round-1 pairing table were wrong ([`discs.md`](discs.md)), and rounds
   3 and 4 found "JP-only" names that are twins of US names.
3. **Match more functions.** Read [`matching.md`](matching.md) first,
   including the round-5 lessons, the open blockers and the near misses
   after round 5, and the notes of rounds 6 to 13. Only the tail is left:
   39 US functions. Each one has a whole draft after round 13, so the
   next rounds are Opus lanes on the tails only. Round 5 had 7 lanes and matched 8. Three lanes matched
   none. Round 6 had 2 lanes on the two breeding functions that had a
   name and a traced logic, and both matched. So trace and name a
   function before a matching try. Round 7 had 2 US lanes that each got
   one blocker and the source of the compiler pass. Each found the exact
   rule and matched one function. So for a blocker that a form search did
   not close, read the pass in the GCC source (WSL `~/gcc-src/` on the
   owner's machine) and predict the form from the rule. Round 8 had 3
   US lanes and matched 3 scenes of `JOB/SM.X`. Two came from the trace
   and a careful first draft. The third needed the pass research for its
   last 3 differences. Round 9 had 2 US lanes on the two nearest SM
   drafts, and both matched with the same method: read one pass, measure
   the priorities, then change the C. Leads, all US:
   - [`drafts/README.md`](../drafts/README.md) lists each draft with a
     count from one script. Start there.
   - The near-miss table in `matching.md`. Exe `0x8001365C` and
     `0x80018218` are 2 and 6 differences off, and exe `0x8001B06C` is 5. SM
     `0x800CCD78` is 7 and `0x800D9344` is 8. VS `0x800B9F70` is 14.
     Round 9 gives a next idea for exe `0x8001365C` and for SM
     `0x800CCD78` (`matching.md`, round 9).
   - Round 13 (2026-12-21) gave each function with no draft to a newer
     lighter model. Five of seven matched in the draft stage, in all
     three drafts. The new drafts are CM `0x8009DF18` (31),
     `Tournament_Run` (374) and `MuscleGame_Init` `0x800D9680` (64, with
     the loop blocker closed). Give each one an Opus lane.
     `drafts/notes/r13-round.md` has the counts, the cost and the lead
     for each.
   - Many drafts of rounds 3 to 5 have a high count and never had a
     first draft of the lighter model (exe `0x80017104` at 367, DM
     `0x800A1624` at 384, VS `0x800B7264` at 293). Three new first
     drafts can be a better start than the old draft: decide for each
     function before its Opus lane.
   - A pilot on 2026-12-21 gave three targets to a lighter model, three
     attempts each, and then gave each best draft to one Opus lane. Exe
     `Pad_DisconnectPause` `0x80013B54` (783 instructions) went from no
     draft to 58, and then to a match. SM `0x800CFCA4` (1,330
     instructions) went to 143, and then to 50. So get three first
     drafts of a large function from the lighter model, and give the
     best one and the notes of all three to an Opus lane
     (`drafts/notes/pilot-sonnet.md`).
   - Round 10 (2026-12-21) used that shape on six functions and matched
     four: SM `MuscleTraining_Run` and `SpecialTraining_Run` in the draft
     stage, and VS `0x800BA3B4` and `0x800C276C` after one Opus lane
     each. So use this shape for each large function that has a trace
     and no draft. `drafts/notes/r10-round.md` has the counts, the cost
     and the rules for the briefs.
   - Round 11 (2026-12-21) used the shape on seven functions and
     matched two: VS `0x8009E698` in the draft stage, and VS
     `0x800B82C0` after one Opus lane. `Forest_Run` (2,212 instructions)
     went from no draft to 4, so the shape works on the large scene
     functions. Round 12 used it on six of the targets that this
     round named. `drafts/notes/r11-round.md` has the counts and the
     cost.
   - Round 12 (2026-12-21) used the shape on six functions and matched
     four, each after one Opus lane: `Save_Run`, `Wager_Run`,
     `Training_Run` and SM `0x800D9EA4`. So the shape works on a scene
     of nearly 3,000 instructions. `Tournament_Run` (7,109 instructions)
     is the one large scene that is left. Round 13 wrote its first
     drafts. `drafts/notes/r12-round.md` has the counts and the cost.
   - Two drafts of round 12 are new: VS `0x800B1B58` (49) and VS
     `0x800B4364` (93). Each note gives the rows that are left and a
     lead (`r12-vb.md`, `r12-vf.md`). Give each one more Opus lane.
   - Four drafts are near, each with one measured cause and
     no plain C form yet: SM `Forest_Run` (4), VS `0x800C1594` (4), SM
     `0x800D49EC` (6) and VS `0x800BC248` (10). The tables "What is open"
     in `drafts/notes/r11-round.md` and `r12-round.md` give the cause
     and the lead for
     each. Give each one a lane with one job: that cause and the pass
     source. Round 12 did this for two of them: `0x800BC248` went from
     16 to 10, and `0x800D49EC` did not move. `Forest_Run` and
     `0x800C1594` had no such lane yet. `Forest_Run` needs the rodata
     split
     `[0x768, .rodata, 800B5EDC]` for its two jump tables when it lands.
   - VS `0x800B31A0` is at 377. The frame is `0xB8` and retail has
     `0xC0` (`drafts/notes/r11-vr.md`). Round 12 closed the same frame
     problem in VS `0x800B1B58` with one more induction variable that
     lives across a call: `base + (i - 1)` in place of `base + i - 1`
     (`r12-vb.md`). Try that kind of form here first.
   - One open problem holds three drafts. SM `Biobank_Cells`
     `0x800CFCA4` is 27 differences off, and TM `0x800A20F8` is 35 off
     with 27 of them the same thing: in a copy of a `0x82`-byte record,
     retail has the alignment temp in `v1` and the base in `v0`. Two
     lanes found the same cause in local-alloc and global-alloc
     (`drafts/notes/r10-bio.md`, `r10-tm.md`). The lead is a C form that
     makes the temp live in two blocks. TM `0x800A2708` and VS
     `0x8009FDC8` have the same retail pattern. Give one lane this
     problem only.
   - CM `0x8009F830` is 22 differences off, with a lead for the draw
     tail (`drafts/notes/r10-cm.md`).
   - For a block of VS `0x8009FCE0`, check the symbols against the asm:
     the loose count does not show a wrong symbol. Effects 7, 8 and 9
     are written in the skeleton. A block count moves by about 7 when
     other blocks change. The note of the pilot has a list for the brief
     of a block lane.
   - Read the trace of a function before a matching try. The trace pass
     (2026-12-20, US) wrote one doc for each system
     ([`README.md`](README.md) lists them). Each doc has a section "For a
     matching try": the size, the frame, the jump tables, the callees, the
     types and the matched siblings of each function.
   - `JOB/VS.X` `0x8009FCE0` is one function of 27 effect blocks
     ([`vs-split.md`](vs-split.md)). It is about 17 % of the unmatched
     code. Round 13 wrote all blocks: the draft
     (`drafts/us/vs/8009FCE0.c`) compiles and is at 6,260 differences,
     2,660 with the registers ignored. Its frame is `0x318` and retail
     has `0x310`: correct the frame first, because each spill offset
     depends on it. Then make the shape of each block correct, and the
     registers last. `try.py --block` selects a wrong window for
     effects 4, 5 and 10: add a fixed-window option to the tool first
     (`drafts/notes/r13-round.md`, `r13-vs-merge.md`). Check the symbols
     of the merged file against the asm again. When the function lands
     in `src/`, move the six new GTE macros of the draft into
     `include/gte.h`.
   - `JOB/VS.X` `0x800C3608` is the nearest of the battle functions. Start
     from `src/job/vs/800C32E8.c` ([`battle-systems.md`](battle-systems.md)).
   - Decide if `-fno-delayed-branch` is a real setting of `JOB/DM.X`
     `0x800A9128` (8 left with it). Round 7 did not change this.
   - For a saved-register swap, read the two priorities in the `.greg`
     dump first (`matching.md`, round 4). Then change a count or a life.
   - SM `0x800D9680` has the loop form of `SpecialGame_Init` now, and
     its loop matches. The 64 rows that are left are the store order of
     two sprite blocks (`drafts/notes/r13-mg.md`). Run `perm.py` on
     those stores.
   - Three archive-header loaders of the exe are open: `0x8001B06C` (5),
     `0x80019130` (35) and `0x800199AC` (39). Round 7 matched the fourth
     and found that each has its own cause (`matching.md`, round 7).
   - `JOB/SM.X` `0x800CC338` reads a local with no value in its US arm
     ([`refactor-targets.md`](refactor-targets.md)). Find the real form,
     or plan a seam for the native build.
   - Remove rows from [`refactor-targets.md`](refactor-targets.md): find
     the real source form for a weight block.
   - A round of about 8 Opus lane-runs fits one usage window of the
     owner. Round 5 had 7 US lanes and 1 JP lane, and no lane was
     stopped. Tell each lane to commit each match at once.
4. **Prove the file edges in `0x80018218`-`0x8001BF7C`** (US,
   [`exe-files.md`](exe-files.md)). Then split the library at `0x8001E2E0`
   into PsyQ objects.
5. **Fix the SDK count in `tools/progress.py`.** It now skips symbols of
   size 0, and counts the two hand-written functions of `JOB/DM.X` apart.
   It still counts the 8 false splits and misses the BIOS stub, as STATUS
   says. List the 8 addresses first: no doc has them.
6. **Name more of the functions that [`text.md`](text.md) lists.**
   The first 116 names and the rules are in [`names.md`](names.md).
   All 20 entries of the scene table of SM (`gSmSceneFuncs`) have a
   name. Give the 11 JP twins of the scenes that are not matched a line
   in the JP region map: `names.md` lists their addresses. The text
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
7. **Use and extend the matching tools.** `tools/match/` has the tools of
   the lanes as one set: compile and compare (`try.py`), RTL dumps,
   register priorities, a line permuter, a source-variant runner, a twin
   search, the JP port helpers and an m2c wrapper
   ([`tools/match/README.md`](../tools/match/README.md)). [`drafts/`](../drafts/README.md)
   has the newest draft of each open US function and each open JP port,
   with one comparable difference count for each, and the notes of the
   lanes of rounds 5 to 9. Tell each lane to use these tools, to start from the
   draft, and to save its best draft there when it stops. Still open:
   - The pairing of US and JP functions is not in the repo. The JP region
     maps hold the pairs that are ported. `twins.py --other` finds a twin.
   - `try.py` counts each changed row. For the JP drafts of TM
     `0x800A35E8` and VM `0x800A5FB4` it gives 157 and 171, because one
     saved-register swap changes nearly each row. A count of structure
     only, as the older lanes made, is not in the tools.
   - `jpport.py syms` can propose a wrong JP address while the body does
     not match (`matching.md`, traps of JP round 7).
   - The drafts of rounds 3 and 4 for functions that have a newer draft,
     and the variant files of a lane (`_n4`, `_i1`, `_h1`), are in the WSL
     scratch folders of the owner's machine only.
8. **Find out what `D_800884DC` (US) is.** The US code updates and tests
   it, and the JP code does not. `D_8005ACA8` is now `gPadPaused`: the
   result of the US-only `Pad_DisconnectPause` ([`modes.md`](modes.md)).
9. **Decompress the `DT/*.DAT` files.** 13 of them differ between the
    discs, and they can hold text. The decompressor is probably the LZSS
    file at US `0x80016AE0` ([`exe-files.md`](exe-files.md)).
10. **When C files get more than one function, compile with `-O3`.**
   One-function files are the same at `-O2` and `-O3`. A file with several
   functions is not ([`toolchain.md`](toolchain.md)).

## Traps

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
  ([`toolchain.md`](toolchain.md), section 6). Test each one before a
  long try on a function of that block.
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

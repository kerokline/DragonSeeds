# Tools

| Tool | Does |
|---|---|
| `disc.py ls DISC [--hash]` | Lists a disc's files with their LBA and size, and the boot exe from `SYSTEM.CNF`. |
| `disc.py compare A B [--all]` | Compares two discs file by file. The boot exes are paired by role. |
| `disc.py extract DISC FILE... --out DIR` | Copies files off a disc. Use an ignored `DIR` (`build/`). |
| `battle_files.py DISC [--out FILE] [--unpack DIR]` | Reads each file of `CD/` and `DT/`, and catalogs the models, motions, effects and pictures ([`docs/battle-files.md`](../docs/battle-files.md)). It stops at a byte that it cannot explain. Write the output to `build/` only. |
| `dt_files.py COMMAND DISC` | Reads the picture archives of `DT/`: `ls`, `compare` (two discs, entry by entry), `unpack` (TIM and PNG files), `font`, and `prove` (the decoder against the matched C) ([`docs/dt-files.md`](../docs/dt-files.md)). Write the pictures to `build/` only. |
| `check-game-data.sh [--staged \| --history REV]` | Rejects game data in git: each binary file, splat output, generated data files, and text that holds a dump. The rules are in `check_game_data.py`. CI runs it on each commit of the history. The pre-commit hook runs it on staged files. It exits with 2 if it could not check. |
| `check_game_data_test.py` | The tests of the game-data check. They need no disc. |
| `codegen_fingerprint.py FILE [--raw --base ADDR] [--start A --end B]` | Counts how global addresses and divisions are compiled, to tell PS1 compilers apart (`docs/toolchain.md`). |
| `setup.sh [native]` | Fetches the pinned build tools and checks the SHA-256 of each download. With `native`, it gets only json-c and SDL3, and on Windows also the compiler, CMake and Ninja ([`docs/windows-build.md`](../docs/windows-build.md)). It also applies `patches/maspsx-lui.patch` to maspsx, and runs `fix_cc1.py`. Runs in WSL or Linux, and with `native` also in Git Bash. `make setup` runs it. |
| `fix_cc1.py` | Corrects one fault in `cc1` of GCC 2.8.0 and 2.8.1 ([`docs/toolchain.md`](../docs/toolchain.md), section 9). `setup.sh` runs it. With `--check` it changes nothing, and the `Makefile` runs that before it compiles. |
| `patches/` | Our patches for the pinned tools. `maspsx-lui.patch` makes maspsx keep a `nop` that ASPSX writes ([`docs/toolchain.md`](../docs/toolchain.md), section 8). |
| `native-tests.sh` | Builds the native program in `build/native/ci` and runs the tests that need no disc. It fails if too few tests pass. CI runs it for each pull request (`.github/workflows/native.yml`). |
| `clean_worktrees.py [--remove] [--hours N]` | Lists the worktrees in `.claude/worktrees/` whose pull request is merged. With `--remove`, it removes them with their build folders. It keeps a worktree that has changes, that has commits that are not in the pull request, or that had a commit or a checkout in the last 24 hours. It needs `gh`. |
| `clean_worktrees_test.py` | The tests of `clean_worktrees.py`. They need git, and no network. |
| `requirements.txt` | The Python packages for the build, with exact versions and hashes. `setup.sh` installs them. |
| `progress.py [--format yaml]` | Counts the matched functions and bytes in the built exe and in each `JOB/*.X` overlay. In the exe, game code and the PsyQ SDK are counted apart. Run it after `make` prints `OK`. The YAML form is the wiki's `_data/progress.yml`. |
| `disc-build.sh [--clean] [us] [jp]` | Builds both discs, and fails unless all 8 images of each disc print `OK`. It prints no other output of `make`. `DS_DISCS` gives the folder of the discs ([`docs/disc-runner.md`](../docs/disc-runner.md)). |
| `runner-guard.sh` | Refuses each job on the self-hosted runner that is not the disc build of `main` ([`docs/disc-runner.md`](../docs/disc-runner.md)). |
| `publish-status.sh` | Runs `make`, and if the build matches, writes the progress to the wiki worktree and commits and pushes it when the counts changed. The `post-merge` hook runs it after you pull `main`. |
| `glyphtext.py FILE`, or `--all DIR --out DIR` | Finds the glyph-code text tables of a US overlay and decodes them (`docs/text.md`). The output is game text: write it to `build/` only. |
| `textxref.py OVERLAY [--by-func]` | Lists the functions that use each text table of a US overlay. Run it from the repo root after `make`. The output holds addresses only. |
| `psyq.py COMMAND` | Finds the PsyQ library objects of the boot exe from object signatures, checks the names and the split, and lists the library functions that the game calls ([`docs/sdk.md`](../docs/sdk.md)). The signatures stay outside the repo. |
| `native/spike.py` | Compiles each C file for x86-64 with a host GCC or clang, with no link, and prints what fails and what is not correct on a 64-bit host ([`docs/native-spike.md`](../docs/native-spike.md)). It needs no disc for the compile part. |
| `native/gendata.py COMMAND FILE.c` | Takes the values of the data objects of a data file from the disc image: C initializers for the PS1 build, JSON files for a native build, and a loader table ([`docs/native-data.md`](../docs/native-data.md)). `make` runs `values`. |
| `native/datamap.py` | Lists each data object of the eight images on both discs, and writes and checks `config/data-map.txt` ([`docs/data-map.md`](../docs/data-map.md)). Run `--write` after a change to a config or a data file. |
| `native/names.py --out DIR` | Writes the rename header of each image and the lists of the C files for the native build. CMake runs it (`native/CMakeLists.txt`). It needs a C compiler for its preprocessor, and no disc. |
| `native/nativedata.py COMMAND` | `json` makes the data files of the native program from your disc. `check` tests the loader of the program: it compares each data file with the objects in the memory of the program. `tables` writes the loader tables, and CMake runs it (`native/CMakeLists.txt`). |
| `native/card_make.py --version V --player N OUT` | Makes a memory card with an invented save, for the runs of the two-player modes and of each place in the town ([`docs/native-plan.md`](../docs/native-plan.md), "The two-player modes" and the two sections after it). Give each side of a compare its own copy. |
| `native/state.py NATIVE EMULATOR` | Compares the game objects of the native program (`--state`) with a record of PCSX-Redux (`native/state_record.lua`), member by member ([`docs/native-plan.md`](../docs/native-plan.md), "The compare of the game objects"). `native/state_expected.txt` has the known differences. |
| `native/media_run.py NAME...`, or `--all` | Runs input files of `native/tests/` in PCSX-Redux and in the native program, with the cards that each one needs, and compares the picture and the sound of the two ([`docs/native-plan.md`](../docs/native-plan.md), "The compare of the picture and the sound"). It needs numpy. |
| `native/slide_report.py --program P --version V --disc CUE --out DIR` | Plays the input files and lists the 2D parts outside the battles that move or change their color, with and without a mark of the smooth pictures ([`docs/smooth-catalog.md`](../docs/smooth-catalog.md)). It needs a program with debug data, and `llvm-nm` and `llvm-symbolizer` on the PATH. |
| `native/media.py NATIVE EMULATOR` | The compare of `media_run.py` for one run: the GPU words of each pass, the pixels, the calls of the sound library, and the waves. `--sheet` writes a picture of the largest differences. It needs numpy. |
| `native/package.py [--disc CUE]` | Makes the `.zip` file of the native program for Windows, and checks it ([`docs/windows-build.md`](../docs/windows-build.md)). It publishes nothing. |
| `native/icon.py --out FILE.ico` | Makes the icon of the program from the drawing in this file. CMake runs it on Windows. |
| `native/wdc_names.py` | Checks `native/data/wdc-names.json`, the US names of the 432 `WDC` dragons ([`docs/shared-names.md`](../docs/shared-names.md)). `--discs build` also compares it with the name table of the two discs. |
| `native/textcodec.py` | Changes glyph codes to text and back with no loss. `selftest` needs no disc. `check --version us\|jp` proves the round trip on each data object of the built images ([`docs/text-codec.md`](../docs/text-codec.md)). `gendata.py` uses it for text objects. |
| `native/shared_names.py` | Checks [`native/data/shared-names.json`](../native/data/shared-names.json), the names with an effect on breeding for the two games ([`docs/shared-names.md`](../docs/shared-names.md)). `--discs build` also compares it with the name lists of the two discs. `--c FILE` writes the tables of the native build. |
| `rename.py LIST` | Gives names to functions and objects: it changes the US symbol file, the JP region map and the C (`docs/names.md`). Run `make` for both discs after it. |
| `match/` | The matching tools: compile and compare one file, a relocation check, the US and JP pair table, RTL dumps, register priority, line-order and form search, twin search, JP port helpers and m2c ([`match/README.md`](match/README.md)). Run them in WSL or Linux after `make`. |
| `pad_exe.py EXE` | Pads a built PS-X EXE with zeros to the size in its header. The build uses it. |

`DISC` is a `.cue` (the first data track is read) or a cooked `.iso`. Python
3.8 or later, standard library only, except the two `media` tools.

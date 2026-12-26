# The Windows build

How to build the native program on Windows, and how to make the `.zip` file for players.
Status: the build, the tests and the `.zip` file work since 2026-12-26. **No build is published.**
Where to publish one, and in what form, is a decision of the owner ([`PLAN.md`](PLAN.md), "Open
questions").

## Build it

You need Git for Windows and Python 3.8 or later. Do these steps in Git Bash:

```sh
sh tools/setup.sh native          # one time: the compiler, CMake, Ninja, json-c and SDL3
bash tools/native-tests.sh        # build the program, and run the tests that need no disc
python tools/native/package.py    # make build/package/dragon-seeds-windows-x64-COMMIT.zip
```

`tools/setup.sh` has a version and a SHA-256 for each download. They go to
`~/.local/share/dragonseeds/tools`, and nothing goes into the system.

| Tool | Version | Reason |
|---|---|---|
| llvm-mingw | 20260616 (clang 22.1.8, UCRT) | The compiler of all compares with the emulator on Windows ([`native-plan.md`](native-plan.md)). A newer one needs these compares again. |
| CMake | 3.31.12 | It has CTest. |
| Ninja | 1.13.2 | |

The build is a Debug build, because only that one is compared with the PS1 game
(`native/CMakeLists.txt`). `package.py` removes only the debug information.

## The .zip file

It has one folder with the program, `README.txt`, `LICENSE.txt`, `NOTICE.txt` and
`THIRD-PARTY.txt`. The source of the first text is `native/package-readme.txt`. The licenses
of the libraries come from the pinned tools.

`package.py` makes no `.zip` file if one of these checks fails:

- The program uses only DLLs of Windows. So a player installs nothing.
- The program holds no path of the computer that built it.
- The program starts from a folder with only its own files, with only Windows in `PATH`.
- The `.zip` file has only its five files.
- With `--disc CUE`, no part of 32 bytes of a file of the disc is in the program. The check ignores
  parts that have fewer than 8 different bytes, numbers with one step between them, and the reverbs
  of the sound chip. Our LIBSND has these reverbs from psx-spx, and the library on the disc has the
  same numbers. Run this check with the two discs before you give a build to a person.

`native/tests/package_test.py` tests these checks with invented programs.

The icon is a drawing of our own: a seed with two leaves and two eyes. `tools/native/icon.py` holds
it as text, and CMake makes the `.ico` file.

## CI

The job "Native tests and package (Windows)" of `.github/workflows/native.yml` does the same three
steps for each pull request. It has no disc, so it does not use `--disc`. The `.zip` file goes away with
the runner. The job does not upload it, because each person with a GitHub account can download an
artifact of a public repo.

## The results

2026-12-26, Windows 11 (build 26300), US `SLUS_007.34` and JP `SLPS_015.14`:

- All 185 tests that need no disc pass.
- The `.zip` file has 3.6 MB, and the program has 12.5 MB.
- No part of the 314 files of each disc is in the program.
- With the program from the `.zip` file, `native/tests/launcher_test.py` prepares the data and starts
  the game, with 0 failures on each disc.

**Not checked.** A computer that never had the tools, Windows 10, the warning of Windows for a program
with no signature, and the icon on the desktop. The `.zip` file is not the same, byte for byte, in two
builds: nobody measured this.

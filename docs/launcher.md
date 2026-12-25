# The launcher

The window that the player sees first. It is step 6 of [`PLAN.md`](PLAN.md). The code is
`native/platform/launcher.c` (the pages), `ui.c` (the widgets), `ui_font.h` (the letters) and
`settings.c` (the settings file). [`native-data.md`](native-data.md), "The home folder", has the
folder and the preparation that it uses.

## Decisions

**Decided (owner, 2026-12-24).**

| Point | Decision | Cost and effect |
|---|---|---|
| Widgets | Our own, in C, on the renderer of SDL3. Not Dear ImGui. | No C++ and no new library. We write the text, the selection and the controller support ourselves. A list that scrolls does not exist yet, and a page for the saves needs one. |
| Program | One program. `dragon-seeds` with no option opens the launcher. | The other options do not change, so the tests and the compares stay the same. |
| Layout | A title page with Play, Configure and Exit. All settings are behind Configure. | This is the form of the owner's BoF3 PC port. |
| Code of the BoF3 PC port | The owner permits a copy of parts of its launcher (`src/launcher/ui/`) here, under the MIT license. | **Nothing is copied up to now.** The port is C++ on Dear ImGui, so it was only read. Name each copied file in `NOTICE` if that changes. |

The compare with the PS1 is not weaker: the launcher starts the same program with `--home` and
`--window`, and no game C changed.

## How it works

- **The launcher runs its own program again** for its work: `--prepare` to check a disc, and
  `--home HOME --window` for the game. A stop in the preparation or in the game does not end the
  launcher, and the player sees the message.
- **A new disc** goes into the settings only after the preparation ends with no error.
- **Data that is not ready.** The game ends with the exit code 23 (`HOME_EXIT_NOT_READY`), for example
  after an update of the program. The launcher then prepares the disc and starts the game again, one
  time.
- **The end of the game.** After a normal end, the launcher ends too. After an error, it comes back
  and shows the cause.
- **No console window.** `windows_utf8.manifest` has the policy `detached`, which Windows 11 24H2 and
  later know. An older Windows opens a console window behind the launcher.

## The widgets

The picture has 320 by 240 pixels, as the game has. The letters are our own and have only ASCII. **A
file name with other letters shows a box for each of them.** The file still works.

The arrow keys and the d-pad select a widget. Enter, Space and the lower button of the controller use
it. Escape and the right button go back. The mouse works too.

## The settings file

`settings.txt` in the home folder. `settings.h` has the format. The launcher writes each change
immediately. A line that is not correct stops the program with its number.

- It has the disc file, the full screen, and one key and one controller button for each button of the PS1
  controller. The two controllers use the same buttons.
- If the player selects a key that another button has, the two buttons exchange their keys.
- Escape and F11 cannot be a control: Escape cancels, and F11 is for the full screen.
- `--home` with no `--disc` uses the disc of this file. `--window` with `--home` uses its controls. With
  `--data`, the program does not read the file.

## The check

`--launcher-steps FILE --home HOME` does the steps of a file with no window on the screen
(`launcher.h` has the steps). `native/tests/launcher_test.py` uses it:

- `us-launcher` and `jp-launcher` need no disc: the pages, the mouse, a controller, a wrong disc, and
  the errors of the settings file.
- `us-launcher-game` and `jp-launcher-game` need the disc: they prepare the data and start the game.
- `window-controls` checks changed controls in the window of the game.

To look at a page, use the step `shot FILE.png`.

**The results (2026-12-24, US `SLUS_007.34` and JP `SLPS_015.14`).** On Windows with clang, 209 of 209 tests
pass. In WSL, the 10 tests of the launcher, the window and the disc stops pass with GCC, and with clang and
its checks for memory and undefined behavior. On Windows 11 (build 26300), the launcher also ran in a real window: a key
message on Play started the game with no console window, and the end of the game ended the two programs.

**Not checked.** The file dialog of the host with a person, a real controller in the launcher, a
window on Linux, the console on a Windows before 11 24H2, and a screen that is smaller than the window.

## Later

- `recomplauncher.json`, and a try with that launcher.
- A page for the saves, and slot 2 of the memory card.
- An icon for the program.

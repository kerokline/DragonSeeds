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
| Layout | A title page with Play, Gallery, Jukebox, Configure and Exit. All settings are behind Configure. | This is the form of the owner's BoF3 PC port. |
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
- **No disc file for the game.** The preparation copies the game files of the disc to the cache
  ([`native-data.md`](native-data.md), "The game files"). The launcher needs the disc file again only for
  a new preparation.
- **The end of the game.** After a normal end, the launcher ends too. After an error, it comes back
  and shows the cause.
- **No console window.** `windows_utf8.manifest` has the policy `detached`, which Windows 11 24H2 and
  later know. An older Windows opens a console window behind the launcher.

## The gallery

**Decided (owner, 2026-12-27).** The title page has the button "Gallery". It opens a live viewer of the dragons, and
not a page of still pictures. The owner plans four entries for the title page: Play, Gallery, Jukebox and Settings.
"Configure" keeps its name up to now.

- **The game draws the dragons.** The launcher starts the program with `--gallery-view --window`. The main loop of
  the game runs, and the gallery is in the place of its modes (`gModeFuncs`). It uses the functions, the angle and
  the light of the town map (`gallery_game.c`). No game C changed, and no overlay loads.
- **144 forms.** `gDragonFiles` has 8 families. Each has 10 raised forms and 8 wild ones. The two discs give the
  same pictures (measured 2026-12-27, the 144 files of `--gallery`).
- **The dragons have no gear**, as on the town map with no gear.
- **The movements** are the animations of [`battle-files.md`](battle-files.md), without 9, which is the same as 3.
- **The buttons** are those of the settings. The words at the bottom show the keys, or the buttons of the controller
  when there is one. Escape also closes the viewer, and the launcher comes back.
- **The picture is always 4:3**, and all forms have the same scale.
- **The gallery does not open the saves.**
- Without a game, the button is not there.

| Button of the PS1 | What it does |
|---|---|
| Left, right | The form |
| Up, down | The family |
| Square | Raised or wild |
| Cross | The next movement |
| L2, R2 | Turn the dragon, as on the town map |
| L1, R1 | The distance |
| Circle | Back to the launcher |

`--gallery FOLDER` writes each form to a picture file, and `tools/native/gallery.py` makes a GIF file of each idle
animation. These files are game data. Keep them in a folder that git ignores.

## The jukebox

The title page has the button "Jukebox" (owner, 2026-12-27). It plays the music of the game, and the player can give
each track a name.

- **The game plays the music.** The launcher starts the program with `--jukebox --window`. The jukebox is in the place
  of the modes of the game, as the gallery. It uses `Snd_LoadBgm`, `Snd_PlayXa` and the start of the sound of mode 1
  (`jukebox_game.c`). No game C changed, and no overlay loads.
- **The two discs have the same 25 tracks.** The files `SND/BGM/*`, `XA/ALL0.XA` and `XA/ALL1.XA` are the same.
- **The page looks as the launcher does** (owner, 2026-12-27): it does not use the picture filter.
- **The jukebox does not open the saves.** Without a game, the button is not there.

### Music and sound effects

The disc has no mark on a single sound, but the form and the file tell them apart (measured 2026-12-27, US files):

| Files | What they are | In the jukebox |
|---|---|---|
| `SND/BGM/`, 12 files | Songs: notes and instruments. Each one repeats | Yes, "Places" |
| `XA/ALL0.XA`, 8 channels | The music of the battles, 249 to 386 seconds. Each one repeats | Yes, "Battles" |
| `XA/ALL1.XA`, channels 0 to 4 | The prologue, the victory, the defeat, the ending and the draw. They play one time | Yes, "Scenes and results" |
| `XA/ALL1.XA`, channels 5 to 7 | The same sound data as channel 0. The game does not play them | No |
| `XA/ALL2.XA`, `XA/ALL3.XA`, 32 channels | Voices of about 2 seconds for the breeding (`800CE22C.c`) | No |
| `SND/SE/` | The banks of the sound effects (`Snd_LoadSeBank`) | No |

### The names

The disc has no names for the tracks. The names in `tracks.c` are ours. They tell where the game plays a track, from
the calls in `src/` and from `gBattleMusic` and `gVersusMusic`. They are not the titles of the composer.

- Triangle changes the name of the selected track. The player writes it with the keyboard, in ASCII and with 35 letters
  at most. An empty name brings our name back.
- The names of the player are in `track-names.txt` of the home folder, one line for each: `bgm04 = My town song`. The
  player can also change this file with a text editor. A wrong line stops the jukebox with its number.
- To give all players a better name, change the table in `tracks.c`.

| Button of the PS1 | What it does |
|---|---|
| Up, down | The track |
| Left, right | The group |
| Cross | Play the track from its start, or stop it |
| Triangle | Change the name |
| Circle | Back to the launcher |

**Checked (2026-12-27).** Each of the 25 tracks plays for 15 seconds on the two discs, with sound in the WAV file. The
defeat and the draw stop at their ends, and the music of the WDC starts again at its end. The owner
listened to the tracks and typed a name with a real keyboard, and the two are good (2026-12-30).

## The widgets

The picture has 320 by 240 pixels, as the game has. The letters are our own and have only ASCII. **A
file name with other letters shows a box for each of them.** The file still works.

The arrow keys and the d-pad select a widget. Enter, Space and the lower button of the controller use
it. Escape and the right button go back. The mouse works too.

**A list** (`Ui_Select`) is a button that opens its rows over the page. While it is open, the other widgets do
nothing. Escape, the right button of the controller and a click outside close it with no change.

## The pages of Configure

**Decided (owner, 2026-12-26):** the tabs follow the launcher of the BoF3 PC port, and a choice of more than two
is a list and not a row of buttons.

| Tab | It has |
|---|---|
| Display | The language, the filter, the shape of the picture, whole multiples, the full screen. Configure opens here. |
| Controls | The keys and the buttons of the controller. |
| Rules | The recommended rules. |
| Extras | The 2x speed mode: its key and its controller button (the owner, 2026-12-28, [`double-speed.md`](double-speed.md)). |
| Data | The list of the discs, and the folder of the saves and the settings. |

**The list of the discs (owner, 2026-12-26).** Data has one row for each game that is there: its disc file, the
folder of the file, and "Check this disc". The settings keep one disc file for each game (`disc.us`, `disc.jp`).
When a new version of the program must make the data of a game again, "Play" uses the file of that game.

- A row tells the player if the file is not there now, or if the program does not know it. The second case occurs
  when `--prepare` made the data with no launcher: it does not write the settings.
- The launcher looks for the files when the page opens, and not in each frame.
- "Check this disc" does not change the game to play. A disc that the player adds becomes the game to play.

## The selection of the language

The page "Display" of Configure has a list of the languages: English (US) and Japanese (JP) (idea of the owner,
2026-12-25). It was on the title page first, and the owner moved it (2026-12-26).

- **A language is not a disc.** The launcher has a table of the languages (`sLanguages` in `launcher.c`), and each
  one names the disc that it needs. A later language can use a disc that we have, for example Spanish on the US
  disc with a mod (idea of the owner). That is not made. It needs a row in the table, a key for the language in
  the settings, and a way to give the texts to the game. Data shows the discs, and not the languages.

- **The list has only the languages whose disc is there.** The player selects the second disc on the page "Data" of
  Configure. A new disc also becomes the selected game.
- **A game is there** if the settings have its disc file, or if `cache/<disc>/ready.txt` is there. So a
  game does not go out of the list when a new preparation of it stops in the middle.
- **This selects the whole US or JP game.** The two differ in more than text: code, numbers, voices, and
  the saves (each game shows only its own). One game with two languages of text is a much larger step.
- **Only the launcher uses the selection.** It starts the game with `--game`. A start by hand or by
  another launcher, with `--home` and no `--game`, plays the last disc that was prepared, as before.
- **A game with no disc file.** The settings of an older version have one disc file for the two games. The
  launcher gives it to the last disc that was prepared. The other game plays from the cache. If its data
  must be made again, the launcher asks for its disc file.

## The Rules page

Configure has a tab "Rules" with one checkbox, "Use the recommended rules". It is on in a new home
folder. [`regions.md`](regions.md), "One set of rules", tells what each rule does.

## The Display page

- "Start the game in full screen (F11)". F11 changes this during the game.
- "Picture shape": 4:3, 16:10, 16:9 or 21:9 ([`widescreen.md`](widescreen.md)). 4:3 is
  the default.
- "Picture filter": Sharp, Smooth or CRT ("The filters" below). Sharp is the default.
- "Resolution": 1x to 9x ([`frame-rate.md`](frame-rate.md), "The resolution"). 1x is the default.
- "Screen sync": VSync, Mailbox or Immediate ([`performance.md`](performance.md), "Screen sync"). VSync is the default.
- "Draw it with": Automatic, Processor, Vulkan or Direct3D 12 ([`frame-rate.md`](frame-rate.md), "The renderer on the
  graphics card"). Automatic is the default. Direct3D 12 is only in the list on Windows. If this computer cannot use the
  selected one, the processor draws the pictures, and the title of the window and stderr tell the player.
- "Use only whole multiples of the picture". It is off in a new home folder. When it is on, a drag of the window
  goes from one multiple to the next ([`widescreen.md`](widescreen.md), "A drag of the window").
- "Show 60 pictures a second (trial)" ([`frame-rate.md`](frame-rate.md), "The smooth battles"). It is off
  in a new home folder.

## The filters

They are the three looks of the owner's BoF3 PC port (owner, 2026-12-26). A filter changes only how the window
makes the picture larger. The picture of the game (`--picture`) and the compares with the PS1 do not change.

| Filter | `filter` in the settings | What it does |
|---|---|---|
| Sharp | `sharp` | Each pixel keeps its edges (`SDL_SCALEMODE_PIXELART`). The window did this before the filters too. |
| Smooth | `smooth` | Bilinear: soft edges between the pixels. |
| CRT | `crt` | CRT-SatPixie: scan lines, dark corners, color edges and a short trail of light. |

- **The CRT shader** is a port of [CRT-SatPixie](https://github.com/Conkwer/satpixie-crt-shader), under the MIT
  license (`NOTICE`). The code comes from the GLSL of the owner's BoF3 PC port, and it is HLSL now. The defaults are those of that port.
  The two passes of the blur run only if a blur is not 0.
- **The code** is `native/platform/crt.c`, on the renderer of SDL3 with our own fragment shaders
  (`SDL_GPURenderState`). The shaders are in `native/shaders/`. After a change there, run
  `tools/native/shaders.py`, which writes `crt_shaders.h`. The build needs no shader compiler.
- **It needs Vulkan or Direct3D 12.** The shaders are there as SPIR-V and as DXIL. "Draw it with" selects the one that
  the program tries first, and Vulkan is the default. With none of them, the game
  uses the sharp filter, and the title of the window and stderr tell the player.
- **The check.** `window-test smooth`, `no-crt`, `crt` and `crt-options` need no disc. The two `crt` runs are skipped if the host cannot use the graphics card
  with no screen. Windows with an NVIDIA driver is such a host: there, run it in a window with
  `SDL_VIDEO_DRIVER=windows window-test crt`.
- **The results (2026-12-26).** On Windows with clang and the two discs, 252 of 253 tests pass, and `crt` is
  skipped. In a window on the NVIDIA card of that computer, `crt` passes. In WSL, the `state`, `wide 16:9`, `smooth`,
  `no-crt` and `crt` runs of `window-test` pass with GCC, and with clang and its checks for memory and undefined behavior.
  US ran for 420 frames with CRT at 16:9 and at 21:9 in full screen, and with Smooth at 4:3, with no error.
  Nobody has played with the filters yet.

### The options of the CRT filter

"Options" beside the filter opens them (owner, 2026-12-26). The button is there only with the filter CRT. They are
the options of CRT-SatPixie, in `gSettingsCrtOptions` of `settings.c`. A change starts with the next game.

| Option | In the settings | Default | Name in CRT-SatPixie |
|---|---|---|---|
| Light trail | `crt.trail`, 0 to 1 | 0.65 | `acc_modulate` |
| Gamma (only with natural colors) | `crt.gamma`, 1.8 to 2.6 | 2.30 | `gamma` |
| Color edges | `crt.color-edges`, 0 to 5 | 0.70 | `chroma_strength` |
| Horizontal blur, Vertical blur | `crt.blur-across`, `crt.blur-down`, 0 to 5 | 0 | `blur_x`, `blur_y` |
| Screen mask | `crt.mask`: `off`, `lines`, `colors` | `off` | `shadow_mask` |
| Natural colors | `crt.natural-colors` | `yes` | `natural_vision` |
| Rolling scan lines | `crt.rolling-lines` | `yes` | `scanroll` |
| Dark corners | `crt.dark-corners` | `yes` | `vignette_on` |
| Dark corners of 4:3 | `crt.dark-corners-4-3` | `no` | `vignette_aspect` |
| Ghost picture | `crt.ghost` | `no` | `ghosting_on` |
| Moving wave | `crt.wave` | `no` | `wiggle_toggle` |
| Cut the edges | `crt.cut-edges` | `no` | `overscan_crop` |

- `chroma_on` has no switch: a strength of 0 gives the same picture.
- The left and right keys change a slider, and the mouse moves it. A direction that the player holds on a
  controller repeats, because a controller does not repeat it for us.

## The settings file

`settings.txt` in the home folder. `settings.h` has the format. The launcher writes each change
immediately. A line that is not correct stops the program with its number.

- It has the selected game (`game = us` or `jp`), one disc file for each game (`disc.us`, `disc.jp`),
  the full screen, the ratio (`ratio`), the whole multiples (`whole-multiples`), the smooth battles (`smooth-battles`), the resolution (`resolution`, 1 to 9), the graphics (`graphics = automatic`, `processor`, `vulkan` or `direct3d12`), the screen sync (`screen-sync = vsync`, `mailbox` or `immediate`), the filter (`filter`), the options of the CRT filter (`crt.*`), the rules (`rules = recommended` or `original`,
  [`regions.md`](regions.md), "One set of rules"), and one key and one controller button for each button of the PS1
  controller. The two controllers use the same buttons.
- If the player selects a key that another button has, the two buttons exchange their keys.
- Escape and F11 cannot be a control: Escape cancels, and F11 is for the full screen.
- The 2x speed mode has one key and one controller button too (`key.2x-speed`, `pad.2x-speed`). If a file gives a
  button the same input, the button keeps it, and the mode has none.
- The program still reads `disc`, the one disc file of an older version.
- The disc files are for the preparation. `--home` with no `--disc` plays the last disc that is ready, or the
  one of `--game`. `--window` with `--home` uses its controls. With
  `--data`, the program does not read the file.

## The check

`--launcher-steps FILE --home HOME` does the steps of a file with no window on the screen
(`launcher.h` has the steps). `native/tests/launcher_test.py` uses it:

- `us-launcher` and `jp-launcher` need no disc: the pages, the mouse, a controller, a wrong disc,
  the errors of the settings file, and the list of the languages with invented `ready.txt` files.
- `us-launcher-game` and `jp-launcher-game` need the disc: they prepare the data and start the game.
- `launcher-languages` needs the two discs: it prepares them, and it plays each game from the list.
- The same tests open the gallery from the launcher, press its buttons, and write the files of one family.
- They also open the jukebox, listen to a song and a stream, and read the file of the names.
- `window-entry` checks the text that the player writes, and `tracks` checks the file of the names.
- `window-controls` checks changed controls in the window of the game.

To look at a page, use the step `shot FILE.png`.

**The results (2026-12-24, US `SLUS_007.34` and JP `SLPS_015.14`).** On Windows with clang, 209 of 209 tests
pass. In WSL, the 10 tests of the launcher, the window and the disc stops pass with GCC, and with clang and
its checks for memory and undefined behavior. On Windows 11 (build 26300), the launcher also ran in a real window: a key
message on Play started the game with no console window, and the end of the game ended the two programs.

**The results of the list of the languages (2026-12-26, US and JP).** The tests of the launcher and the
window pass on Windows with clang, and in WSL with GCC and with clang and its checks for memory and
undefined behavior. Nobody used the list in a real window up to now.

The owner used the file dialog of the host and a real controller in the launcher, and they work (2026-12-30).

**Not checked.** A window on Linux, the console on a Windows before 11 24H2, and a screen that is smaller than the window.

## Later

- The name "Settings" for "Configure" (idea of the owner, 2026-12-27).
- `recomplauncher.json`, and a try with that launcher.
- A page for the saves, and slot 2 of the memory card.
- An icon for the program on Linux. The one for Windows is done ([`windows-build.md`](windows-build.md)).

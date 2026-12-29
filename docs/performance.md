# The time of the pictures

Status: **measured** 2026-12-29 on the US disc, on the computer of the owner (Ryzen 5 7600X, RTX 3060 Ti, a screen of 60 Hz,
Windows 11), with a debug build. JP is not measured. The other cards are not measured.

The method is from the owner's BoF3 PC port (`tools/frame_times.py` there): one line for each frame, then the mean, the
1% low, the 0.1% low, the longest wait and the frames that were late.

## The tool

`tools/native/frame_times.py` plays the runs of `native/tests/`, with the cards that they need. Its first lines tell the commands.

- `sweep` has no window. It finds the scenes that cost the most.
- `window` has a window and the real speed. It tells what the player gets.
  `--sync` selects the screen sync.
- `--window-log` of the program has one line for each vertical blank: the pass, the overlay, the time of the game (`game_ms`), of the
  drawing (`draw_ms`), of the present (`present_ms`), of the wait, and how late the frame was (`late_ms`). A `late_ms` less than 0 is in time.

**Use a quiet computer.** The tests of another session ran during the first sweep. One run then had 38 ms for a step in place of
0.75 ms. The tool now writes BUSY for a run if another game or test runs before or after it.

## The limits

A step of the game has 33.4 ms. With the smooth pictures, the renderer draws two pictures in it. The halfway picture comes first, and it must be
ready in 16.7 ms. If not, the screen shows the old picture again for one more vertical blank.

## The renderer

22 US runs alone, no window, 16:9, 4x, 60 pictures a second, Vulkan. No step and no halfway picture was over its limit.

| Scenes | Steps | One step, most | Halfway picture, most |
|---|---|---|---|
| Battles (15 runs) | 58,971 | 12.3 ms (`wdc-us`) | 9.1 ms (`wdc-us`) |
| Other scenes (22 runs) | 76,774 | 6.7 ms (`fighter-us`) | 6.0 ms (`wdc-us`) |

## In a window, at the real speed

These runs are from before "Screen sync" below, so they are with Immediate. 16:9, 60 pictures a second, one run for each row. No frame was late in play. In the first run, the opening of the program had one wait of 48.9 ms.

| Run | Draws | The game, most | One picture, 99.9% | Halfway picture, most | Drawn | Shown |
|---|---|---|---|---|---|---|
| `demo-us`, 4x | Vulkan | 32.5 ms (the start), then 12.6 ms | 12.0 ms | 13.1 ms | 5,656 | 5,651 |
| `demo-us`, 4x | Direct3D 12 | 12.2 ms | 5.2 ms | 5.2 ms | 5,656 | 5,653 |
| `demo-us`, 9x | Vulkan | 12.5 ms | 11.7 ms | 12.8 ms | 5,656 | 5,653 |
| `wdc-us`, first 6,000 frames, 4x | Vulkan | 13.5 ms | 10.3 ms | 12.2 ms | 4,790 | 4,786 |
| `shops-us`, first 6,000 frames, 4x | Vulkan | 8.9 ms | 5.7 ms | 4.9 ms | 4,724 | 4,722 |

- **4x and 9x need the same time.** So the pixels are not the cost on this card.
- **Vulkan needs up to 2.5 times the time of Direct3D 12** for its slowest pictures in a window, and more than Vulkan with no window
  (13.1 and 5.3 ms). The lower clock of a card that waits can be the cause (**guess**).
- Most pictures that did not show are at a change of scene. In the Vulkan demo battle, one step (pass 2,112) had no new picture, but its
  halfway picture needed only 4.8 ms. The thread of the renderer probably started late (**guess**).

## Screen sync

**The cause.** Before 2026-12-29, the window showed each picture and then waited for the vertical blank. So the time of the game moved the
picture. The first vertical blank of a step has the work of the game (some ms), and the second one has almost none. The frames were in time, but the
1% low was 45 to 48 a second, and a screen of 60 Hz lost pictures.

**The options** ("Screen sync" of the launcher, `--screen-sync`, `screen-sync` in `settings.txt`; `window.c`, "The screen"):

| Option | What the window does | The game |
|---|---|---|
| VSync (the default) | It waits, and then it shows the picture at the same place between two refreshes (`FollowScreen`). | It follows the screen: 60.00 vertical blanks a second at 60 Hz. |
| Mailbox | It waits, and then it shows the picture. The screen takes the newest picture at each refresh. | 59.826 a second |
| Immediate | It shows the picture, and then it waits, as before. In full screen, the screen can show parts of two pictures. | 59.826 a second |

- **The refreshes** come from the driver of the graphics card (`D3DKMTWaitForVerticalBlankEvent`, `refresh.c`). A thread waits for each of them, for the
  screen that has the window. VSync needs them, and a screen with a multiple of the 59.826 of the game, with 1 % of
  difference at most (60 or 120 Hz). Without that, as on Linux or at 144 Hz, VSync does the same as Mailbox.
- **The delay.** VSync and Mailbox show a picture after the wait, so a button has its effect up to one vertical blank later than with Immediate.
- **The double speed** has two frames for one refresh of 60 Hz. The window leaves out each second one.

**The measurement.** `demo-us`, 4,200 frames, 16:9, 4x, 60 pictures a second, one run for each row. The log has the refresh of each present (the column
`refresh`), and `frame_times.py` counts the pictures that had a newer one before the next refresh. It is the clock of the driver, and not a camera
in front of the screen.

| Option | Draws | Frames a second | 1% low | Late | Pictures that never show |
|---|---|---|---|---|---|
| VSync | Vulkan | 60.00 | 57.4 | 1 | 0 |
| VSync | Direct3D 12 | 60.00 | 55.3 | 0 | 0 |
| Mailbox | Vulkan | 59.82 | 58.5 | 0 | 5 a minute |
| Mailbox | Direct3D 12 | 59.82 | 55.8 | 0 | 40 a minute |
| Immediate | Vulkan | 59.81 | 46.2 | 0 | 140 a minute |

The two Mailbox rows used the refreshes of `DwmGetCompositionTimingInfo` for the count (see below). Mailbox loses pictures because 59.826 and 60 are not the
same: about each 5.5 seconds, the pictures go across a refresh. All the lost pictures were less than 1 ms from a refresh.

**At double speed**, with VSync, the last 3,000 frames of `demo-us`, about 1,355 pictures in each run:

| Draws | Runs | Frames a second | Late frames in a run | Pictures that never show |
|---|---|---|---|---|
| Vulkan | 2 | 120.0 | 1 and 3 | 0 |
| Direct3D 12 | 5 | 120.0 to 120.2 | 1 to 5, and 23 in one run | 0 in four runs, 4 in one run |

The run with 23 late frames had a short disturbance, and then VSync was good again. Its cause is not known.

**When the mailbox waits.** In three runs one after the other with Vulkan (US, 2026-12-29), each present waited 16.7 ms (mean), and the game had 55 frames a second.
Later runs with the same options were good. The cause is not known: a window that covers the game does not do it (9 runs). So `CheckPresent` counts the presents
that need more than 4 ms. After 20 of them, the window gives the pictures at once (the present mode of Immediate), at the same times as before. In full screen,
the screen can then show parts of two pictures. The next change of the screen tries the mailbox again. A build with a present mode that always
waits had its last late frame before frame 85 of 900, with Vulkan and with Direct3D 12. The program has not met the true condition with this change yet.

**Three ways that did not work:**

- **The VSync of the graphics card** (`SDL_SetRenderVSync`). It keeps the pictures in a line. With Vulkan, the demo battle had 49.7 frames a second, and
  a present waited 17 ms (mean). The card probably holds the work of the renderer until the line moves (**guess**).
- **The refreshes of `DwmGetCompositionTimingInfo`.** In two of the four runs with Direct3D 12 at double speed, its times moved away from the true ones, by more than 50
  refreshes in one run. The game followed them, and 49 and 98 of 1,355 pictures did not show. The signal of the driver was steady: in two runs of 40 seconds,
  98 % of the times between two refreshes were in 16.59 to 16.75 ms.
- **The mailbox with the two pictures of SDL.** With Direct3D 12, some runs were good, and in others a present waited 5 to 8 ms (mean) and most frames were
  late. The mailbox needs three (`SDL_SetGPUAllowedFramesInFlight`). After that change, the present needs 0.2 to 0.3 ms.

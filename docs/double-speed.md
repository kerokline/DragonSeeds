# The double speed

Status: **done** 2026-12-28 for US and JP, on Windows. The sound is good by ear (owner, 2026-12-30). Not checked: Linux.

The launcher calls it "2x speed mode". F1 turns it on and off during the game. The game and its pictures then go two
times as fast. The music, the voices and the sound effects keep their speed and their pitch. It is off at each start, and
no setting keeps it. The owner's BoF3 PC port has the same function on the same key. That port was only read: no code comes
from it.

The page Extras of the launcher selects the key and a button of the controller. At the start there is no controller button,
because the game has all buttons of a usual controller. L stick and R stick are good ones to select: no button mask in the
matched C of the two discs has L3 or R3 (a search of `src/`, 2026-12-28). The button of the game and the mode then exchange
their inputs, as in Controls.

## How it works

The game counts frames and reads no clock ([`frame-rate.md`](frame-rate.md)). So a shorter frame changes nothing in it.

- **The frame clock** (`frame_clock.c`). `Clock_SetDouble` turns the speed on. The window then waits for half of the usual
  time in each step (`Clock_IsFastStep`).
- **The sound.** Each second step has no sound: the sound chip makes no samples, and the callback of LIBSND
  (`CLOCK_SOUND_SLOT`) does not run. So the two go on as fast as at normal speed.
- **The music from the disc (XA).** The battles, the prologue and the phrases of the breeding play a track from the disc. The
  drive goes on only in the steps with sound (`Clock_HasSound`, `libcd.c`). All other reads have the double speed.
- **The movies** have the normal speed (`Clock_HoldSpeed`), because their pictures and their sound are in one stream.
- **A slow computer.** If a picture is late, the window leaves out the next one, but never two pictures one after the other.
- **The smooth pictures** stop at double speed (the owner, 2026-12-29). The game then has 60 pictures a second itself, and 40 in an
  evade. The renderer would have only 8.4 ms for a picture between two others (`PictureDrawn`, `smooth_battle.c`). The resolution
  stays. When the normal speed comes back, or a movie holds it, the smooth pictures come back too. A faster mode must do the same.
- **The screen sync.** The game has 120 frames in one second, but only 60 pictures. With VSync on a screen of 60 Hz, the window leaves
  out each second frame, so each picture has its own refresh (`LeavesOutPicture`, `window.c`).
- **The note.** The window shows "2x speed" or "1x speed" for 90 frames.

The jukebox and the gallery do not have this mode.

`--double-speed yes` starts the game at this speed, also with no window. With `--wave`, the file has the sound as the player
hears it.

## The evidence

`native/tests/double_speed_test.py` plays the same buttons at the two speeds (2026-12-28).

| Run | Disc | Passes | Difference in the GPU words | Normal | Double |
|---|---|---|---|---|---|
| The demo battle | US | 2,900 | 0 | 107.2 s | 55.5 s |
| The demo battle | JP | 2,400 | 0 | 92.2 s | 48.1 s |
| The prologue | US | 7,500 | 0 up to the pass 3,450 | 263.8 s | 133.6 s |
| The prologue | JP | 7,500 | 0 up to the pass 3,394 | 265.9 s | 134.8 s |

- In the demo battle, the pictures and the sound calls are also the same. In the memory, only `gXaPosition` differs: it is
  the place of the music on the disc.
- The music of the battle is in the two recordings with the same distance between its parts: 48 s, 50 s and 54 s are at
  26.05 s, 28.05 s and 32.05 s (US).
- **The end of the prologue.** `Prologue_Run` ends when its music ends, or at its timer. At double speed the timer comes
  first, so the title comes 15 passes later, and the end of the music is not there.
- Seven more US runs and one JP run had no difference in the GPU words (one time, by hand): `story`, `training`, `shops`,
  `home`, `breeding` (US and JP), `final` and `wdc` with the ending.
- In a window, 7,200 steps of `story-us.txt` need 62.5 s, with 7,191 pictures. With `--resolution 9` and the smooth
  battles, they need 63.2 s with 7,193 pictures (Vulkan, RTX 3060 Ti).

## What the player can notice

- The effects of the game come two times as often, so more of them play at the same time.
- A fade of the music that LIBSND makes keeps its time. The game can stop the music before the fade ends.
- The menus repeat a held button two times as fast.

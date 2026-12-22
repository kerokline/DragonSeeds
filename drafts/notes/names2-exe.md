# Exe names: evidence

All addresses are US. "read" means: I read the matched C that does it. The names of library calls are inferred from their arguments, and no name is checked in the running game.

### Boot and display

| Name | US address | Evidence |
|---|---|---|
| `Game_Main` | `0x80012F08` | read: the first game function. It sets up the hardware, then runs the frame loop: pads, mode table (`gMode`), fade, vertical sync, swap of buffers. |
| `Gfx_InitDisplay` | `0x8001365C` | read: sets the draw and display offsets of the two buffers and the screen size from entry 1 of the size table `0x80051910`. The main function calls it one time. |
| `Gfx_SetScreenMode` | `0x80015520` | read: takes an index below 10 into the same size table and sets the screen size again. The frame loop calls it, and it returns at once when nothing changed. |
| `Gfx_InitOts` | `0x80013844` | read: sets the length and memory of the four ordering tables for both buffers, then clears them. |
| `Gfx_InitView` | `0x800139F8` | read: sets the projection distance, `gCamView`, three lights, the ambient colour and the fog. Each battle state of the exe calls it after the battle. |
| `Gfx_SetClipAreas` | `0x8001AA94` | read: fills two 12-byte draw-area packets, one for each screen buffer, from a rectangle (x0, y0, x1, y1). `TownMap_Run` uses it to clip the 3D dragon to a window. That the library call is `SetDrawArea` is inferred. |
| `Fade_Update` | `0x80014790` | read: steps the block that `Fade_Start` writes, and draws a full-screen box with the new level. |
| `Load_DrawNowLoading` | `0x80014A8C` | read: draws one 128 by 16 sprite while `0x800884C0` is not 0. The picture is entry 0 of `DT\L0.DAT`, which the main function loads. I decoded it: it is the loading sign. |
| `Debug_SaveScreenshot` | `0x80019890` | read: copies the shown buffer from VRAM and writes it as a TIM file with a counter in the name, through the `sim:` file device. No caller was found. |

### Pads

| Name | US address | Evidence |
|---|---|---|
| `Pad_SetupVibration` | `0x80015758` | read: for one port, tests the pad state and, when the pad is stable, gives the library the two motor bytes. The names of the library calls are inferred. |
| `Pad_SetVibration` | `0x80015810` | read: `(port, motor, value)`. Stores one of the two motor bytes that `0x80015758` gave to the library. VS uses it for timed patterns, and only when the vibration option is on. |
| `Pad_OpenPauseMenu` | `0x80014E48` | read: puts the state of `Pad_DisconnectPause` at 4, the menu with "go on" and "quit", for one pad. VS calls it on START in battle mode 0. |
| `Pad_SetPauseSprite` | `0x80014C84` | read: fills the sprite `0x8008A800`. Only `Pad_DisconnectPause` calls it. |

### CD and files

| Name | US address | Evidence |
|---|---|---|
| `Cd_Init` | `0x80014BAC` | read: sets up the CD, tests for the `sim:` device, loads `DRATOC.TBL`, and reads the disc's table of contents. |
| `Cd_FindTocEntry` | `0x800158AC` | read: walks the records of the file table (level, position, size, name) and returns the entry with a given name and level. |
| `Cd_FindFile` | `0x80015A44` | read: splits a path at each backslash and finds each part in the file table with `0x800158AC`. It gives the position and size of the file. |
| `Cd_StartReadFile` | `0x80015BD8` | read: finds a file, seeks, and starts the read of all its sectors. It sets `gCdReadPending` and does not wait. |
| `Cd_StartReadSectors` | `0x800160B8` | read: the same for a count of sectors from a sector offset in the file. |
| `Cd_ReadFileNoToc` | `0x800165FC` | read: finds a file with the library search, not with the file table, reads it and waits. `Cd_Init` uses it to load the file table. |
| `Host_IsPresent` | `0x800165A0` | read: tries one time to open a file on the `sim:` device and keeps the answer. The retail disc then uses the CD path. |
| `Host_ReadFile` | `0x800166D0` | read: reads a whole file through the file functions and a buffer at `0x80700000`. That address is outside the 2 MB of a retail console, so this is a development path (inferred). |
| `Host_ReadSectors` | `0x80016780` | read: the same for a count of sectors from a sector offset. |
| `File_StartLoad` | `0x80015DB8` | read: selects the CD or the host device for a file name, makes the full path, and calls the read of that device. |
| `File_StartLoadSectors` | `0x80016234` | read: the same selection for a sector range. It tries again until the read does not fail. |
| `File_Load` | `0x800168F4` | read: loads a file to an address. It waits for the end of the read and tries again after an error. The overlays and all `Load_` functions use it. |
| `File_LoadSectors` | `0x80016998` | read: the same for a sector range. No caller was found. |
| `File_ReadSync` | `0x80016A98` | read: returns the state of the read, and clears `gCdReadPending` when it is 0. The `Load_` functions wait for 0. |
| `Str_Find` | `0x80016874` | read: returns the position of one string in another, counted from 1, or 0. |
| `Mem_Move` | `0x80016A44` | read: copies bytes forward or backward, by the order of the two addresses. No caller was found. |

### LZSS

| Name | US address | Evidence |
|---|---|---|
| `Lzss_Decode` | `0x80016AE0` | read: starts a decode of packed data. With no stop flag it decodes all of it now. All callers do that. |
| `Lzss_DecodeChunk` | `0x80016B78` | read: continues the decode, and stops after a chunk when the stop flag is set. No caller was found. |
| `Lzss_DecodeAll` | `0x80016E48` | read: decodes the rest of the stream with no stop. |
| `Lzss_IsActive` | `0x80017054` | read: returns the flag that is 1 from the start to the end of a decode. |
| `Lzss_GetRemaining` | `0x80017064` | read: returns the count of packed bytes that are left, or 0 when no decode is active. |
| `Lzss_SetCallback` | `0x80017088` | read: sets the function that `Lzss_DecodeChunk` calls at the end, and returns the old one. |
| `Lzss_GetChunkSize` | `0x8001709C` | read: returns the chunk size byte. |
| `Lzss_SetChunkSize` | `0x800170AC` | read: sets the chunk size byte. |
| `Lzss_Init` | `0x800170BC` | read: sets the start values of the decoder. The main function calls it one time. |
| `Lzss_GetDest` | `0x800170F4` | read: returns the output pointer. |

### Memory card

| Name | US address | Evidence |
|---|---|---|
| `Card_Init` | `0x80018170` | read: sets the start values of `gCardPort` and `gCardRequest`. |
| `Card_Update` | `0x80018218` | read: takes a request by value and runs one step of the card state machine: file commands, results, and the read of the directory. |
| `Card_Sync` | `0x8001A624` | read: returns the result of the library's card sync call. Callers wait for -1, "no command runs", before they start. |
| `Card_Probe` | `0x80017F34` | read: a sequence of three steps for one port. It returns 0 while it works, then 1 to 4 for the card state. The title and the forest use it. |
| `Card_ResetProbe` | `0x8001A6A8` | read: clears the step word of `Card_Probe`. Both callers call it directly before the probe. |
| `Card_CountBlocks` | `0x8001A654` | read: adds the size of each directory entry in blocks of `0x2000` bytes, rounded up. The save code uses it to find free space. |

### Sound

| Name | US address | Evidence |
|---|---|---|
| `Snd_Init` | `0x8001872C` | read: starts the sound library, sets the default sound options and marks all four sound banks as empty. |
| `Snd_Shutdown` | `0x8001A6B4` | inferred: calls two library functions that end the sound library (one removes its timer, one closes the sound chip). No caller was found. |
| `Snd_LoadBgm` | `0x800187F4` | read: loads one `SND\BGM` file: bank head, bank body and sequence. Then it opens the sequence. It does nothing when that music is loaded already. |
| `Snd_LoadSeBank` | `0x800189FC` | read: `(bank, channel)`. Loads the two files of one `SND\SE` bank into a channel. |
| `Snd_Unload` | `0x80018BBC` | read: takes a mask of channels 1 to 3. It closes the sequence and the bank of each one. Channel 3 is the music. |
| `Snd_StopSe` | `0x8001A760` | read: makes the key-off call that `Snd_PlaySe` makes first, with no key-on. Callers use it to end a sound. |
| `Snd_StopAllVoices` | `0x8001A798` | read: one library call that writes a key-off to all 24 voices (seen in its loop). The pause and the reset use it. |
| `Snd_PlayBgm` | `0x8001A7B8` | read: starts the loaded sequence with endless repeat, and sets bit 1 of `gSndActive`. |
| `Snd_StopBgm` | `0x8001A7F0` | read: sets the volume of the sequence to 0 (US), stops it, and clears bit 1. Used for the pause and also at the end of a scene. |
| `Snd_ResumeBgm` | `0x8001A8E4` | read: sets the volume back and continues the sequence. The end of the pause and the title use it. |
| `Snd_FadeBgm` | `0x8001A840` | read: mode 1 fades the music out and mode 0 fades it in, over a time. The library adds the volume with a minus sign for mode 1. |
| `Snd_PlayXa` | `0x80018CC4` | read: bits 0-15 select one of the four `\XA\ALL` files, bits 16-19 the channel, bit 20 repeat. It starts the stream from the CD. |
| `Snd_UpdateXa` | `0x80018E8C` | read: each 32 frames, tests the CD position against the end. It starts the stream again or stops it and sets `gXaDone`. |
| `Snd_StopXa` | `0x8001A938` | read: sets the CD volume to 0 and gives the CD the pause command. |
| `Snd_ResumeXa` | `0x80019060` | read: sets the CD volume and gives the CD the read command again, from the place where it stopped. |
| `Snd_XaPositionCallback` | `0x8001B2E8` | read: `Snd_UpdateXa` gives it to the CD call. It stores the position in the track word that the end test reads. |
| `Snd_UpdatePause` | `0x80014D7C` | read: when `gPadPaused` changes, stops all sound, or starts the parts that played before (bits of `0x8005AC48`). |
| `Snd_ApplyBgmVolume` | `0x8001A9A0` | read: sets the sequence volume and the CD volume from the music volume option. |
| `Snd_ApplyOutputMode` | `0x8001AA58` | read: sets stereo (0) or mono (1) from the sound option. The options menu draws the word for each value. |

### Models

| Name | US address | Evidence |
|---|---|---|
| `Model_Load` | `0x8001B06C` | read: `(slot, species, form)`. Loads the file of a dragon and unpacks its model, its animations and its textures. |
| `Model_LoadGearFiles` | `0x8001B034` | read: loads `CD\WP.DAT` and `CD\RF.DAT`, the weapon and reflector files. |
| `Model_UnpackGear` | `0x800199AC` | read: `(slot, weapon, reflector)`. Unpacks one weapon and one reflector from the two loaded files, and their textures. |
| `Model_LinkObjects` | `0x80019B74` | read: `(slot, hideWeapon, hideReflector)`. Connects the model parts to the draw objects. Objects 0 and 1 are the weapon and object 2 is the reflector. |
| `Model_InitCoords` | `0x80019F28` | read: sets up the tree of coordinates for two dragons, and clears the rotations. |
| `Model_SetAnim` | `0x8001AFEC` | read: stores the animation number, frame 0 and the length for one slot. |
| `Model_Draw` | `0x80019E44` | read: applies the rotation of a slot, calls `Model_PoseAndDraw`, and steps the animation frame unless the hold argument is set. |
| `Model_SetObjPos` | `0x80017E1C` | read: gives one draw object no rotation and a position, then sets its light and screen matrices. VS effects use it. |
| `Model_MoveTexRows` | `0x8001B1A4` | read: changes each textured polygon of a TMD so that its texture and palette are 256 rows lower in VRAM. The second fighter uses it. It agrees with the `+0x100` of `Tex_Load`. |
| `Coord_SetRotation` | `0x8001B25C` | read: puts a rotation in a coordinate and keeps its position. The dragons and the arena use it. |

### Pictures and sprites

| Name | US address | Evidence |
|---|---|---|
| `Tex_Load` | `0x8001A098` | read: sends a TIM to VRAM and stores its place in row `idx` of `gTextures`. Page 1 adds 256 rows. |
| `Tex_SetSprite` | `0x8001E1E8` | read: fills a sprite with the full texture of one row of `gTextures`. |
| `Tim_Load` | `0x8001AB78` | read: sends a TIM to VRAM at its own position. No caller was found. |
| `Tim_LoadAt` | `0x8001AC08` | read: sends a TIM to VRAM at the given picture and palette positions. |
| `Tim_LoadEntryAt` | `0x8001AD7C` | read: unpacks entry `i` of the archive at `0x80160000`, then does the same as `Tim_LoadAt`. |
| `Tim_LoadBackground` | `0x8001ACC4` | read: the same with one fixed place, `(0x1C0, 0)`. The scenes draw that place as a full-screen picture behind all others. |
| `Sprite_Set` | `0x8001AE4C` | read: fills entry `i` of `gSprites` from 12 values. x and y are screen positions from the top left corner. |
| `Box_Set` | `0x8001AF50` | read: fills entry `i` of `gBoxes`: attribute, rectangle and colour. |

### Dialogue, text and lists

| Name | US address | Evidence |
|---|---|---|
| `Portrait_Load` | `0x80019130` | read: loads four pictures of a character: the body and three rows of small face parts. All dialogue scenes call it with a character offset. |
| `Portrait_Draw` | `0x800193DC` | read: draws the body, one of two mouth pictures (flags 1 and 2) and an upper-face picture (flag 16). SM `0x800BFC08` moves the mouth while text appears and sets flag 16 at random when it does not. So flag 16 is a blink (inferred). |
| `Dlg_InitWindow` | `0x800197AC` | read: sets up the four-corner coloured box `0x80092078`. All dialogue scenes make it at the bottom of the screen and draw it behind the text. |
| `Menu_MoveListCursor` | `0x80019540` | read: moves a cursor and a scroll position in a list with up and down, with the cursor sound. `win` is the count of visible rows. |
| `Num_SplitDigits` | `0x8001B324` | read: splits a number into eight decimal digits, with a limit of 99,999,999. |
| `Text_Init` | `0x8001B3FC` | read: sets the start values of `gTextSprite` and `gTextSpriteOt2`. |
| `Text_LoadFontPage` | `0x8001B6AC` | read: sends one unpacked font picture to VRAM. |
| `Text_LoadFont` | `0x8001B710` | read: calls it for three pages and loads the font palettes. The places agree with the pages in `Text_SetGlyphSprite`. |

### Modes

| Name | US address | Evidence |
|---|---|---|
| `Mode_Start` | `0x8001BDA4` | read: mode 0. Clears two words and sets mode 1. |
| `Mode_InitSound` | `0x80015068` | read: mode 1. Sets reverb and volumes, loads the system sound bank, then sets mode 2. |
| `DmMode_Run` | `0x8001B878` | read: mode 2. Calls the function of `gDmModeState`. A button in states 2 to 5 ends the demo loop. |
| `StoryMode_Run` | `0x8001BDC8` | read: mode 3. Calls the function of `gStoryState`. |
| `VmMode_Run` | `0x8001BE2C` | read: mode 4. Calls the function of `gVmModeState`. |
| `CmMode_Run` | `0x8001BE90` | read: mode 5. Calls the function of `gCmModeState`. |
| `TmMode_Run` | `0x8001BEF4` | read: mode 6. Calls the function of `gTmModeState`. |
| `Mode_Unused` | `0x8001BF58` | read: mode 7. Clears its start flag only. No store of 7 was found (`modes.md`). |
| `DmMode_LoadBattle` | `0x8001B948` | read: state 4: loads `VS.X`, then state 5. |
| `DmMode_RunBattle` | `0x8001B9A0` | read: state 5: runs the battle each frame until its end word is set, then loads DM again. |
| `StoryMode_LoadFirstBattle` | `0x8001BA18` | read: state 2: loads `VS.X` for the battle of a new game, then state 3. |
| `StoryMode_RunFirstBattle` | `0x8001BA70` | read: state 3: runs that battle, then state 4 (load `O1.X`). |
| `StoryMode_EnterTown` | `0x8001BAD0` | read: state 6: sets SM scene 1 and state 7 (load `SM.X`). |
| `StoryMode_LoadBattle` | `0x8001BAFC` | read: state 9: loads `VS.X` for a battle from the town, then state 10. |
| `StoryMode_RunBattle` | `0x8001BB54` | read: state 10: runs that battle, then loads SM again. |
| `VmMode_Start` | `0x8001BBC0` | read: state 0: sets step 1 in `gBattleCtx`, then state 1. |
| `VmMode_LoadBattle` | `0x8001BBF0` | read: state 3: loads `VS.X`, then state 4. |
| `VmMode_RunBattle` | `0x8001BC48` | read: state 4: runs the battle, then loads VM again. |
| `CmMode_Start` | `0x8001BCBC` | read: state 0: sets step 1 in `gBattleCtx`, then state 1. |
| `CmMode_LoadBattle` | `0x8001BCE0` | read: state 3: loads `VS.X`, then state 4. |
| `CmMode_RunBattle` | `0x8001BD38` | read: state 4: runs the battle, then loads CM again. |

### The options menu

| Name | US address | Evidence |
|---|---|---|
| `OptMenu_Run` | `0x8001BF7C` | read: opens or runs the menu that `Options_Run`, DM and the VS pause share. It draws the frame and calls one of six pages (`0x80052388`). |
| `OptMenu_Main` | `0x8001C25C` | read: page 0. Four items: keys, battle, sound, exit. The labels were read from the decoded picture (`DT\D0.DAT`, entry 20). |
| `OptMenu_Surrender` | `0x8001C654` | read: page 1. The VS pause opens it. It asks one player to give up, and the cursor starts on "no". "Yes" gives result 2 or 3, and VS then ends the battle. |
| `OptMenu_BattleConfig` | `0x8001C954` | read: page 2. Changes bytes 0 to 3 of `gOptions`: pad or automatic for each player, input time limit, how much data the screen shows, vibration. |
| `OptMenu_KeyPickPlayer` | `0x8001D180` | read: page 3. Selects player 1 or 2, then opens page 4. Used for two players only. |
| `OptMenu_KeyConfig` | `0x8001D454` | read: page 4. Selects one of four button layouts for one player (`gOptions[4 + player]`) and draws a picture of it. |
| `OptMenu_SoundConfig` | `0x8001D990` | read: page 5. Changes stereo or mono, music volume and sound volume, and plays the music as a test. |

### Flying object

| Name | US address | Evidence |
|---|---|---|
| `Shot_Start` | `0x800514A4` | read: starts an object that flies from one point to another in N frames: path, model and camera. `SpecialTraining_Run` calls it at the chosen tile, with a model for the type of the dragon. |
| `Shot_SetPath` | `0x80051090` | read: stores both points and computes the step of each axis. |
| `Shot_Step` | `0x800512F0` | read: moves the object one step to its target and turns it. |
| `Shot_Update` | `0x80051548` | read: steps the object and draws all its parts. It returns 0 when the flight is over. |
| `Shot_InitView` | `0x80051688` | read: sets the camera of the flight. |
| `Shot_SetRotation` | `0x80051714` | read: puts a rotation in the coordinate of the object. Only `Shot_Step` calls it. |
| `Shot_LinkModel` | `0x800517A0` | read: connects the parts of a TMD to the draw objects of the flight. |

### Globals

| Name | US address | Evidence |
|---|---|---|
| `gNowLoading` | `0x800884C0` | read: `Load_DrawNowLoading` draws its sign while it is not 0. Each change of mode or scene sets it, and a fade-in clears it. |
| `gFrameCount` | `0x8008A774` | read: the frame loop adds 1 each frame, but not while `gPadPaused` is set (US). |
| `gDrawBuffer` | `0x800972FC` | read: the library function that returns the active buffer (`0x80036500`) returns this word. All draw code uses it as the index 0 or 1 of a table pair. It is a library object. |
| `gOt0` | `0x8005AC58` | read: ordering table 0, the front one. `Text_DrawGlyph` and `Fade_Update` use the numbers 0 to 3 for the four tables. |
| `gOt1` | `0x8005AC80` | read: ordering table 1, the long one for the 3D models. |
| `gOt2` | `0x8008A7B0` | read: ordering table 2. `Text_DrawGlyphOt2` uses it. |
| `gOt3` | `0x8008A7D8` | read: ordering table 3, the back one. The backgrounds go here. |
| `gSprites` | `0x80092170` | read: the sprites that `Sprite_Set` fills. |
| `gBoxes` | `0x800931F8` | read: the filled boxes that `Box_Set` fills. |
| `gTextures` | `0x8008D830` | read: the table that `Tex_Load` writes and `Tex_SetSprite` reads: mode, place and palette place. |
| `gFade` | `0x8008A750` | read: the block of `Fade_Start` and `Fade_Update`. |
| `gOptions` | `0x80088690` | read: the 8 option bytes in use. Bytes 0-3 are the battle page, 4 and 5 the button layouts. The save keeps them at `+0xFE7`. |
| `gOptionSets` | `0x80086490` | read: two sets of 8 option bytes. DM copies set 0 or 1 to `gOptions` for one or two players. |
| `gSoundOptions` | `0x8008A718` | read: byte 1 music volume, 2 sound volume, 3 mono. Byte 0 has no known use. The save keeps them at `+0xFE3`. |
| `gOptMenuResult` | `0x80093874` | read: 0 while the options menu is open, 1 closed, 2 or 3 when player 1 or 2 gave up. |
| `gOptMenuKind` | `0x80093878` | read: second argument of `OptMenu_Run`: 0 to 2 options, 3 and 4 the pause of player 1 and 2, 5 other. |
| `gOptMenu` | `0x80093880` | read: the state of the options menu: page, cursors and values. |
| `gModelCoords` | `0x80091DF8` | read: the coordinates: 0 and 1 the two dragons, 2 the parent of both. |
| `gModelRots` | `0x80092028` | read: the rotation of each slot that `Model_Draw` applies. |
| `gModelAnims` | `0x80093238` | read: animation, frame and length for each slot. |
| `gCdReadPending` | `0x80051944` | read: set when a CD read starts, cleared when it is complete. |
| `gSndActive` | `0x800884DC` | read: bit 0: the CD stream plays. Bit 1: the music sequence plays. US only. |
| `gXaDone` | `0x800937C0` | read: 1 when the CD stream reached its end. The breeding effect and the first demo scene wait for it. |

## Unclear

Every function of the exe has a proposed name. These points about them are still open.

1. **The four CD sound files.** `Snd_PlayXa` (`0x80018CC4`) plays one of four streams, each with up to 16 channels. VS uses files 0 and 1 for battles and results. The demo uses file 1. `Breed_Combine` (SM `0x800CE22C`) plays file 2 and then file 3, one after the other. It selects the channel from two parts of the word `0x8010D390`.
   QUESTION: When the lab makes a new dragon from your phrase, does a voice say the two words, one after the other? If not, what do you hear there?
2. **The disconnect menu in some battles.** VS `0x800BE954` opens the "go on / quit" menu of the controller pause when a player presses START in battle mode 0 (`Pad_OpenPauseMenu`, `0x80014E48`). In other modes START opens the surrender question (`OptMenu_Surrender`, `0x8001C654`). The first battle of a new game is mode 0.
   QUESTION: When you press START in the very first battle, do you see "continue / quit game" and not "surrender"? Is there another battle that does that?
3. **Automatic control.** Byte 0 of `gOptions` gives pad or automatic control to each player (`OptMenu_BattleConfig`, `0x8001C954`). VS then runs the CPU for that player.
   QUESTION: Can you set your own dragon to "auto" in the options and let it fight alone? Does that work in town battles too?
4. **The end of a card test.** `Card_Probe` (`0x80017F34`) returns 1 to 4. The code shows 4 as "no card" and 3 as "not formatted" (both inferred from library numbers). The forest tests card slot 2 with it.
   QUESTION: Does the forest change when a memory card with other games is in slot 2, and what does the host say when slot 2 is empty?
5. **The portrait characters.** `Portrait_Load` (`0x80019130`) takes 0, 4, 8 or 12 in the lab rooms. So one file holds four characters.
   QUESTION: Do the four lab rooms (reception, breeding, Biobank, nursery) have four different people?

Words with no name: `0x8008A718` byte 0 (set to 0, never read in the exe), `0x800863A0` (1 at a new game, 0 after a load; `Save_Run` also uses it, so it can be "this session has no save file yet"), `0x80093858` (two words, the demo exit flag is the first).

## Notes

- `modes.md` says that a loader "starts the read" and then waits. `File_Load` (`0x800168F4`) itself waits for the end of the read. So the test after it is true at once.
- `save.md` leaves the card commands open. `Card_Update` (`0x80018218`) shows: 1 create and write, 2 write, 3 read, 4 format, 5 accept the card, 7 delete, 8 test the card. A command that needs the card first tests it, then the state is the command times 16. Reads of the library calls are inferred, but the order of the steps is read.
- `save.md` and `game-start.md` do not know the 12 bytes at save `+0xFE3`. They are `gSoundOptions` (4 bytes) and `gOptions` (8 bytes). This also answers the guess about `0x80086490` in `game-start.md`.
- `names.md` says that the items of the menu of scene 7 are not read. They are the six pages of `OptMenu_` above.
- `names.md` marks "sound effect" in `Snd_PlaySe` as inferred. The debug strings and the file names (`SND\SE`) now support it. The two library calls are a key-off and a key-on.
- `exe-files.md` says that the table at `0x80052388` has seven functions. It has six. The two words after them are not code addresses.
- `exe-files.md` asks what `0x80051090`-`0x8005186C` is. It is the flying object (`Shot_`) of the special training.
- `modes.md` gives `0x800884C0` as "set to 1 when a mode change starts". It also shows the loading sign.
- `Mem_Move` has a bug: its counter has no sign, so the backward copy never ends. No caller was found.
- `Snd_StopBgm` and `Snd_StopXa` are also the first half of the pause. The library calls keep the place, so `Snd_ResumeBgm` and `Snd_ResumeXa` can go on.
- The body of `Sprite_Set`, `Box_Set` and `Model_SetObjPos` is also inlined in other files as `SetSprite`, `SetBox` and `Model_ResetCoord`.
- `gDrawBuffer` is in library memory. Skip that line if only game objects get names.
- Several C files have type names such as `D_8008A7B0_t`. The rename tool leaves them.
- I decoded two pictures from the disc in the scratch folder to read the loading sign and the menu labels, and then deleted them.

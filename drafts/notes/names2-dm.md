# JOB/DM.X names: evidence (US disc)

The evidence is the matched C in `src/job/dm/`. I did not check a name in the running game.
"State N" is a value of `gDmModeState` (`docs/modes.md`).

| Name | US address | Evidence |
|---|---|---|
| `Title_Load` | `0x8009DD84` | read: loads `DT\D0.DAT`, sends the font and the title pictures to VRAM, then sets state 7 or 2. On its first call it sets state 13 (the logo movie) and does nothing else |
| `Demo_SetupBattle` | `0x8009DF50` | read: picks two different entries of a table of 12, writes two dragon records with random stats, fills `gBattleSetup` and sets state 4, which loads `VS.X` |
| `Title_Run` | `0x8009E3A4` | read: draws a pulsing sprite and waits for Start (`0x800`). Start runs a card check and goes to the menu. After 900 frames it goes to state 2 or 3, in turn |
| `Title_Menu` | `0x8009E908` | read: moves a cursor on a grid of items. Each item sets a mode or a DM state |
| `Title_DrawItemFrame` | `0x8009F30C` | read: draws the edges of one menu item. The palette row changes with a counter of 14 frames when the item is selected. The load and card-check screens call it for their heading |
| `Title_Options` | `0x8009F658` | read: a list of three rows. Two rows open the exe menu `0x8001BF7C` on option set 0 or 1. The third row goes back to the title |
| `Debug_ViewModels` | `0x8009FE88` | read: pad 1 selects one of 8 kinds, 20 forms and 12 animations. Pad 2 moves and turns the model. Pad 1 also plays 45 XA tracks. "Debug" is inferred: the US menu grid has no reachable cell for it |
| `Debug_ViewDragons` | `0x800A06CC` | read: steps through 464 records. For each one it loads the model and gear and draws the name and stats. Pad 2 moves the model. "Debug" is inferred, as above |
| `NewGame_CheckCard` | `0x800A0F84` | read: checks card slot 1. With 15 blocks in use or no usable card it shows a warning. Confirm starts mode 3, and cancel goes back to the menu |
| `LoadGame_Run` | `0x800A1624` | read: lists the saves on card 1, reads the selected one, tests the checksum, copies the options and starts mode 3 |
| `Text_DrawNumber` | `0x800A2EF0` | read: splits a number into digits and draws the last N digits without leading zeros |
| `LoadGame_DrawSaveInfo` | `0x800A32A4` | read: draws the month name, two numbers (day and year, inferred from the save layout) and the 10-code name of the selected save |
| `NewGame_RunScenes` | `0x800A35B4` | read: 41 steps: dialogue, the name entry, the first dragon, the question, and the setup of the first battle |
| `NewGame_LoadPictures` | `0x800A55F8` | read: loads `DT\G0.DAT`, sends the font and seven pictures to VRAM, then loads `DT\S0.DAT` for the scenes |
| `Story_SelectStart` | `0x800A713C` | read: story state 0. It sets the next story state from bit 0 of the title item: the town for a load, the first scenes for a new game |
| `Dlg_DrawPages` | `0x800A574C` | read: types a text code by code, waits for a button at the end of each page, and draws the page. `JOB/O1.X` `0x8009DF04` is the same code |
| `Dlg_Reset` | `0x800A6FA8` | read: clears the work record of `Dlg_DrawPages`. Callers use it before each new text |
| `Dlg_DrawPageIcon` | `0x800A6FD8` | read: draws a sprite with two frames when a page is complete and more text follows |
| `Dlg_AnimateFace` | `0x800A7070` | read: while text types, it cycles a frame from 0 to 2. When text stops, it sets bit 4 at random, 1 time in 20. The exe draws small parts over a picture from this value. Mouth and eyes are inferred |
| `NameEntry_Reset` | `0x800A5B1C` | read: sets up the sprites of the name entry and clears its cursor, codes and string |
| `NameEntry_Run` | `0x800A5D00` | read: moves a cursor on a grid of 10 columns and 9 rows, adds or removes codes (10 at most), draws all, and returns 1 at the end |
| `Prologue_Run` | `0x800A718C` | read: starts XA track 1 and runs four pictures with scrolling text, then sets state 6. I read parts of the text pictures: they tell the history of the world and of the cloning, so "prologue" is inferred from them |
| `Prologue_LoadText` | `0x800A7564` | read: sends four text pictures to VRAM, and resets the row positions, row brightness and scroll |
| `Prologue_ScrollText` | `0x800A7648` | read: draws the text rows of a list, moves them up and fades them. With `arg1` set it stops at row 3, holds, and returns 1 |
| `Prologue_DrawPicture1` | `0x800A78F8` | read: draws the first scene: a picture that grows to full scale, and two sprites, one of which moves up |
| `Prologue_DrawPicture2` | `0x800A7C4C` | read: draws the second scene. With `arg0` set, the first picture moves up and out until 16 lines are left, and the other follows it from below to 240 lines |
| `Prologue_DrawPicture3` | `0x800A7E44` | read: draws the third scene, one still full-screen picture |
| `Prologue_DrawPicture4` | `0x800A7F48` | read: draws the fourth scene. It has the same movement as the second |
| `Prologue_LoadPicture1` to `4` | `0x800A8154`, `0x800A81D4`, `0x800A8240`, `0x800A8274` | read: `Prologue_Run` calls each before the draw function with the same number. Each sends one to three pictures to VRAM and sets the start values |
| `Prologue_InitSprite` | `0x800A82E0` | read: sets all fields of a sprite. Only the prologue draw functions call it |
| `Movie_PlayLogo` | `0x800A6DF0` | read: state 13. Plays one movie to its end or to a press of `0x840`, clears the screen and goes back to state 0. "Logo" is inferred from the file name in its argument |
| `Movie_Start` | `0x800A8330` | read: finds the movie file, sets the buffers, the stream and the last frame number, and unpacks the first frame |
| `Movie_OnSliceDone` | `0x800A8468` | read: the callback of the MDEC output. Sends one strip of 24 to VRAM, and asks for the next strip or marks the frame complete |
| `Movie_NextFrame` | `0x800A8594` | read: waits for the next frame of the stream, tests the last frame number, and clears the screen when the size changes |
| `Movie_DecodeFrame` | `0x800A86B8` | read: starts the decode of the unpacked frame, unpacks the next one, and waits for the end of the decode |
| `Movie_Stop` | `0x800A8744` | read: clears the "playing" flag and the callback, and stops the stream and the CD |
| `Movie_InitBuffers` | `0x800A87AC` | read: writes the addresses of the two code buffers and two picture buffers, and the two screen positions |
| `Movie_InitStream` | `0x800A8814` | read: resets the MDEC, sets the callback, sets the ring buffer of the stream, and starts the read |
| `Movie_UnpackFrame` | `0x800A8880` | read: gets a frame, changes to the other code buffer, unpacks the frame into it, and frees the frame |
| `Movie_WaitFrame` | `0x800A8904` | read: waits for the "frame complete" flag, prints a timeout message if it does not come, and clears the flag |
| `Movie_StartRead` | `0x800A89C4` | read: seeks to the file, sets the CD speed and starts the stream read. It tries again until this works |
| `Movie_ShowFrame` | `0x800A8A84` | read: sets the display to the complete half of the buffer in 24-bit colour, turns the display on and waits for the GPU. `Movie_Start` has an inline copy |
| `Mdec_Init` | `0x800A8B1C` | read: calls `0x8002BF60` for mode 0, then `Mdec_Reset` |
| `Mdec_GetTables`, `Mdec_SetTables` | `0x800A8B50`, `0x800A8BDC` | read: copy the two quantization tables and the scale table out, or copy the two quantization tables in and send the tables to the MDEC |
| `Mdec_GetCodeSize` | `0x800A8C74` | read: returns the first halfword of a code buffer. `Mdec_StartDecode` uses it as the length |
| `Mdec_StartDecode` | `0x800A8C80` | read: sets two mode bits in the command word and starts the input DMA |
| `Mdec_ReceiveImage` | `0x800A8CFC` | read: starts the output DMA |
| `Mdec_SyncIn`, `Mdec_SyncOut` | `0x800A8D1C`, `0x800A8D58` | read: wait for the input or output when the argument is 0. If not, return one status bit |
| `Mdec_SetInCallback`, `Mdec_SetOutCallback` | `0x800A8D94`, `0x800A8DB8` | read: call `0x8002BFC0` with DMA channel 0 (input) or 1 (output) and the callback |
| `Mdec_Reset` | `0x800A8DDC` | read: writes the reset bit, stops both DMA channels, and for mode 0 sends the tables. Its error string has the name of a reset function |
| `Mdec_StartDmaIn`, `Mdec_StartDmaOut` | `0x800A8ECC`, `0x800A8F5C` | read: wait for the last transfer, then write the address, count and control registers of DMA channel 0 or 1 |
| `Mdec_WaitIn`, `Mdec_WaitOut` | `0x800A8FE8`, `0x800A907C` | read: wait on a busy bit with a limit. The strings that they pass on a timeout name the input sync and the output sync |
| `Mdec_GetStatus` | `0x800A9110` | read: returns the MDEC status register |
| `Mdec_HandleTimeout` | `0x800A9128` | read: prints a timeout message and resets the MDEC and both DMA channels |
| `Mdec_SetVlcSize` | `0x800A91AC` | read (assembly): stores two times its argument as the output limit of `Mdec_DecodeVlc`, or a very large limit for an argument of 1 or less. Returns the old value. Nothing calls it |
| `Mdec_DecodeVlc` | `0x800A91DC` | read (assembly, first half, and its caller): expands the variable-length codes of a frame into MDEC codes. With source 0 it goes on from its saved state |

Globals:

| Name | US address | Evidence |
|---|---|---|
| `gDmSteps`, `gDmStep`, `gDmSubStep` | `0x800C25A0`, `0x800C25A4`, `0x800C25A8` | read: words 0, 1 and 2 of one array. `LoadGame_Run` and `NewGame_RunScenes` use word 0 as the step. The title functions and `NewGame_CheckCard` use word 1, and word 2 is an inner step or a cursor |
| `gDmVars` | `0x800C2708` | read: 15 work words. Each function gives them its own meaning. The name is from `game-start.md` |
| `gTitleGlowFrame`, `gTitleCancelled` | `0x800C2548`, `0x800C2650` | read: the 14-frame counter of `Title_DrawItemFrame`, and the flag that cancel sets in `Title_Menu` |
| `gTitleItemRects`, `gTitleItemGrid` | `0x800AFDD0`, `0x800AFE08` | read: 8 bytes for each item (place, size, picture place, tall flag), and the item number of each grid cell, 3 for each row |
| `gDemoDragons`, `gDemoStats`, `gDemoStages` | `0x800AFD90`, `0x800AFDC0`, `0x800AFD8C` | read: `Demo_SetupBattle` picks from 12 dragons, takes base stats by a level, and picks 1 of 3 values for `gBattleSetup+6`. "Stage" is inferred |
| `gLoadGameMessage` | `0x800C2558` | read: word 0 selects the message text. The other words select the panels |
| `gDlgWork`, `gDlgCurCode`, `gDlgPageDone` | `0x800C2658`, `0x800C2670`, `0x800C2674` | read: the work record of `Dlg_DrawPages`, its current code (-1 at the end), and its page flag |
| `gNameEntryCursor`, `gPlayerNameCodes`, `gPlayerNameString`, `gPlayerNameSums` | `0x800C2680`, `0x800C26B8`, `0x800C2698`, `0x800C2690` | read: column, row, length and page. Then the glyph codes, the same name as two-byte characters, and two sums of the codes |
| `gPrologueStep`, `gPrologueTimer`, `gPrologueScroll`, `gPrologueRowY`, `gPrologueRowLight`, `gPrologueSprites` | `0x800C2748`, `0x800C286C`, `0x800C2874`, `0x800C2818`, `0x800C2848`, `0x800C2758` | read: the state of `Prologue_Run` and of its text |
| `gMovie`, `gMovieLastFrame`, `gMovieDone`, `gMovieWidth`, `gMovieHeight`, `gMovieDispEnv` | `0x800C2880`, `0x800C2878`, `0x800C28B8`, `0x800B13B8`, `0x800B13BC`, `0x800C2920` | read: the decode record, the frame that ends the movie, the end flag, the frame size, and the display record |
| `gMdecInAddrReg`, `gMdecInCountReg`, `gMdecInCtrlReg`, `gMdecOutAddrReg`, `gMdecOutCountReg`, `gMdecOutCtrlReg`, `gMdecCommandReg`, `gMdecStatusReg`, `gDmaEnableReg` | `0x800B14D8`, `0x800B14DC`, `0x800B14E0`, `0x800B14E4`, `0x800B14E8`, `0x800B14EC`, `0x800B1508`, `0x800B150C`, `0x800B1510` | read: pointers. Their values are `0x1F801080`-`0x1F801088`, `0x1F801090`-`0x1F801098`, `0x1F801820`, `0x1F801824` and `0x1F8010F0` |

Exe names seen from DM (the exe lane decides; they are comments in the list):

| Name | US address | Evidence |
|---|---|---|
| `Xa_Play`, `Xa_Update`, `Xa_Stop` | `0x80018CC4`, `0x80018E8C`, `0x8001A938` | read: find one of four `XA\ALLn.XA` files and start a channel, loop it or end it at its last sector, and set the CD volume to 0 with a CD command 9. `gXaDone` (`0x800937C0`) is set at the end |
| `Snd_LoadBgm`, `Snd_FadeBgm` | `0x800187F4`, `0x8001A840` | read: the first loads a file by index from a list of `SND\BGM\` names. The second is inferred: callers use it with each fade-out |
| `Load_File`, `Lzss_Decode` | `0x800168F4`, `0x80016AE0` | read: read a named file to an address, and unpack a stream |
| `Tim_Load`, `Tim_LoadEntry` | `0x8001AC08`, `0x8001AD7C` | read: send a picture and its palette to VRAM. The second unpacks entry `i` of the file at `0x80160000` first |
| `Sprite_Init`, `Box_Init` | `0x8001AE4C`, `0x8001AF50` | read: set all fields of one entry of the sprite array `0x80092170` or of the box array `0x800931F8` |
| `Dlg_LoadFace`, `Dlg_DrawFace` | `0x80019130`, `0x800193DC` | read: load four picture parts, and draw a large picture with small parts over it, selected by the value of `Dlg_AnimateFace` |
| `Card_Update`, `Card_Check`, `Card_CountBlocks` | `0x80018218`, `0x80017F34`, `0x8001A654` | read: run the card request, get the status of one slot in three steps, and count the blocks that files use |
| `Text_SplitDigits`, `Menu_MoveListCursor` | `0x8001B324`, `0x80019540` | read: split a number into 8 digits, and move the cursor and the top row of a list |
| `Model_LoadDragon`, `Model_LoadGear`, `Model_SetAnim`, `Model_DrawSlot` | `0x8001B06C`, `0x800199AC`, `0x8001AFEC`, `0x80019E44` | read: load the model by kind and form, load a weapon and a reflector, start an animation, and draw a slot and advance its frame |
| `gTitleItem` | `0x80092138` | read: `Title_Menu` stores the item, then its column and row |
| `gAttractSkip`, `gReturnToTitleMenu`, `gAttractToggle`, `gLogoShown` | `0x80093858`, `0x8009385C`, `0x80093854`, `0x800884D8` | read: a press in states 2 to 5; "open the menu at once", which each overlay sets when it leaves; prologue or demo next; and the movie played one time |
| `gMoviePlaying`, `gNowLoading` | `0x8005ACB0`, `0x800884C0` | read: set from `Movie_Start` to `Movie_Stop`; and set at each mode change, when exe `0x80014A8C` draws one fixed sprite. "Loading" is inferred |
| `gOptionSets`, `gOptions` | `0x80086490`, `0x80088690` | read: two option records, and the active copy. Set 1 is copied for the two-player modes |

## Unclear

**Empty functions, no name.** `0x800A7134`, `0x800A717C`, `0x800A7184`. Each only returns. I found no call and no table entry. They are between the first scenes and the prologue. No question: play cannot answer it.

**Dead movie hook, no name.** `0x800A8A34` calls entry `D_800C287E` of the table `0x800B13C0`. The table holds two empty functions, `0x800A8A74` and `0x800A8A7C`. I found no caller and no store to `D_800C287E`. QUESTION: "Does any movie other than the first logo play in the game, with something drawn on it, such as a subtitle?" The US disc has one movie file only, so the answer is probably no.

**Named, but the owner can make these names better:**

- Prologue: `0x800A718C`, `0x800A78F8`, `0x800A7C4C`, `0x800A7E44`, `0x800A7F48`. Four pictures with rising text and an XA track. In 2 and 4, the view moves down: one picture leaves at the top and another comes from below. QUESTION: "If you leave the title alone, a story text rises over four pictures. What does each picture show, and what comes into view in the second and the fourth?" The numbers 1 to 4 could then be subjects.
- Face: `0x800A7070`, exe `0x800193DC`. QUESTION: "When the host of a new game talks, does his mouth move, and does he blink when he stops?"
- Movie: `0x800A6DF0`. It plays one time after power-on, for 60 frames at most. QUESTION: "What do you see before the title? One moving company logo, or more?"
- Viewers: `0x8009FE88`, `0x800A06CC`. QUESTION: "Did you ever see, or read about, a hidden screen that shows any dragon and lets the second pad turn it?"
- Demo: `0x8009DF50`. QUESTION: "Does the title show a computer battle with random dragons, in turn with the story text?"
- Options: `0x8009F658`. Row 1 uses pad 1, and row 2 uses both pads. QUESTION: "On the title options screen, what do the first two rows say? One player and two players?"

## Notes

- **The MDEC block is probably SDK code.** `0x800A8B1C`-`0x800A9540` has the shape of the PsyQ MDEC library (libpress). `toolchain.md` already shows other compiler settings for part of it. The brief forbids SDK names, so I used `Mdec_`. From memory, not checked against a library, the SDK names are: `DecDCTReset`, `DecDCTGetEnv`, `DecDCTPutEnv`, `DecDCTBufSize`, `DecDCTin`, `DecDCTout`, `DecDCTinSync`, `DecDCToutSync`, `DecDCTinCallback`, `DecDCToutCallback` (`0x800A8B1C`-`0x800A8DB8`, in order), and `DecDCTvlcSize` and `DecDCTvlc` for the two assembly functions. If you want SDK names, change these lines. These functions are then not game code, and `progress.py` counts them as game code now.
- **Twins in other overlays.** The brief forbids a name that SM has. `names.md` allows it, because an overlay name is valid in its own overlay only. If you allow it, these SM names fit better: `Dlg_DrawText` for `Dlg_DrawPages`, `Dlg_DrawNextIcon` for `Dlg_DrawPageIcon`, `NameEntry_Update` for `NameEntry_Run`. The C says that O1 `0x8009DF04` and `0x8009E39C` are the same code as `Dlg_DrawPages` and `Dlg_AnimateFace`: use one name for each pair.
- **`game-start.md`, wrong:** it calls exe `0x80019130` music (steps 8 to 11 and 28). The function loads four picture parts to VRAM. The music calls of step 28 are `0x800187F4(1)` and `0x8001A7B8(0)`.
- **`game-start.md` and `save.md`, now answered:** `0x800C2690` holds two sums of the name codes, one of the even places and one of the odd places, each modulo 256. They go to session offsets `0x44` and `0x48`. So the four hexadecimal characters of a save-file name come from the player name. `0x800C2698` is the name as two-byte characters, for the save title.
- **`save.md`, partly answered:** the 8 bytes at `0xFE7` are the option record (`0x80088690`). The 4 bytes at `0xFE3` go to `0x8008A718`. Byte 1 of that word is the music volume (exe `0x80018CC4` uses it).
- **`game-start.md`:** `gDmState` is not one word. See `gDmSteps` above. I did not use the old name.
- **`modes.md`, title items:** US item 8 sets state 12. The US default sets state 6 (cancel goes back to the title screen). Items 6, 7 and 8 are in grid rows 4 to 6, but the cursor stops at row 3. So no US menu item reaches states 11 and 12, and state 13 runs only at the first start.
- **`text.md`:** the DM copy of the 464 names is read. `Debug_ViewDragons` uses it. The tables `0x800AD864` and `0x800AE344` have the spacing of SM `gWildDragonForms` and `gWildDragonStats`.
- **Odd code in `Demo_SetupBattle`:** the gear data of dragon 2 is looked up with the gear number of dragon 1. It is in the retail code, so it must stay.
- **`Movie_Start` does not use its first argument.** The caller gives the name of a file that is not on the US disc. The function opens another name, which is the only movie on the disc.
- `Text_DrawNumber` and exe `0x8001B324` have likely twins in SM, TM, VM and CM: their C also calls `0x8001B324`.

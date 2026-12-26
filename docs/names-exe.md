# Names of the exe pass

These are the tables of the pass of 2026-12-26 on the main program, in [`names.md`](names.md),
"Names of the exe pass". `names.md` has the rules for a name.

Status: **read** 2026-12-26 from the matched C, which is one source for the two discs, so a name has
the same role on both. "measured" means that the bytes of the US exe were read. "inferred" means
that the use of the object agrees with the name, but does not prove it. No name was checked in the
running game. "none" in a disc column means that the object is not on that disc, or that the C of
that disc does not use it.

After the renames, `make` and `make VERSION=jp` rebuild all 16 images to their retail SHA-1. The
native program gives the same `--gpu-log` output for the demo battle as the program before the pass,
on both discs (measured).

The pass gave a name to 194 objects: 192 of the US exe and 2 that only JP has.

## Sound

| Name | US | JP | Evidence |
|---|---|---|---|
| `gXaStart` | `0x800922E0` | `0x80097DD8` | read: `Snd_PlayXa` stores the position of the file on the disc in it. A stream that repeats starts there again. DM prints it as the start |
| `gXaEnd` | `0x80091DF0` | `0x80064ED8` | read: `gXaStart` and the length from `gXaLengths`. `Snd_UpdateXa` ends or repeats the stream after it |
| `gXaLoop` | `0x80091DEC` | `0x80064EBC` | read: bit 20 of the argument of `Snd_PlayXa`. If it is not 0, `Snd_UpdateXa` starts the stream again at the end |
| `gXaChannel` | `0x800931F0` | `0x80098FDC` | read: bits 16 to 19 of the same argument. It goes to the drive as the channel of the filter, and selects the length |
| `gXaCdMode` | `0x8005AC40` | `0x800601C0` | read: the parameter `0xC8` of the drive command `0xE`, the mode for a stream. `Snd_StopXa` and `Snd_ResumeXa` give it to their commands too |
| `gXaFiles` | `0x80051D64` | `0x80050208` | read: `Snd_PlayXa` gives entry `track` to `Cd_FindFile`. The four strings are the paths of the XA files |
| `gXaFileNames` | `0x80010AEC` | `0x80010A84` | read: the strings of `gXaFiles` |
| `gXaLengths` | `0x80051D74` | `0x80050218` | read: the length of each channel of each XA file, in sectors: `Snd_PlayXa` adds it to the start position |
| `gBattleXaTrack` | `0x800938AC` | `0x80098E08` | read: `Battle_Init` stores the music of the battle in it, and gives it to `Snd_PlayXa`. Nothing else reads it. "Current music" is too wide: only a battle writes it |
| `gBgmFiles` | `0x80051D34` | `0x800501D8` | read: `Snd_LoadBgm` loads entry `idx` |
| `gBgmFileNames` | `0x800109FC` | `0x80010994` | read: the strings of `gBgmFiles` |
| `gSeBankFiles` | `0x80051B9C` | `0x80050040` | read: `Snd_LoadSeBank` loads the two files of entry `id`: the head and the body of the sound bank |
| `gSeBankFileNames` | `0x80010394` | `0x8001032C` | read: the strings of `gSeBankFiles` |
| `gSeBankHeads` | `0x80051E74` | `0x80050318` | read: the address where the head of the bank of each slot goes. `SsVabOpenHead` gets it |
| `gSeBankBodies` | `0x80051E84` | `0x80050328` | read: the same for the body, for `SsVabTransBody` |
| `gSeBankVabIds` | `0x80051E94` | `0x80050338` | read: the second argument of `SsVabOpenHead` for each slot. Measured: entry i is i. The code uses 4 at most, and the end is weak |
| `gSeTones` | `0x80051954` | `0x8004FDF8` | read: the two arguments of `SsVoKeyOn` and `SsVoKeyOff` for each sound effect: the bank with the program, and the tone with the note |
| `gVabIds` | `0x800922D8` | `0x80095B68` | read: the result of `SsVabOpenHead` for each slot. `Snd_Unload` gives it to `SsVabClose` |
| `gSeqTable` | `0x80093708` | `0x8009AE08` | read: the memory that `SsSetTableSize` gets, for one sequence |
| `gSndLoadError` | `0x80092154` | `0x80095928` | read: 1 if the head of a bank does not open, and 2 if the body does not go to the sound memory. No C reads it |
| `gPausedSounds` | `0x8005AC48` | none | read: `Snd_UpdatePause` copies `gSndActive` to it at a pause, and starts these sounds again after it |
| `gPadWasPaused` | `0x8008A84C` | none | read: `gPadPaused` of the frame before. `Snd_UpdatePause` acts only when the two are different |
| `gPauseStartDebugText` | `0x800100B0` | none | read: `Snd_UpdatePause` prints it when a pause starts |
| `gPauseEndDebugText` | `0x800100A0` | none | read: the same, when a pause ends |
| `gBgmLoadedDebugText` | `0x80010B2C` | `0x80010AC4` | read: `Snd_LoadBgm` prints it when the music is already loaded |
| `gBgmLoadDebugText` | `0x80010B38` | `0x80010AD0` | read: `Snd_LoadBgm` prints it before it loads |
| `gBgmHeadErrorDebugFormat` | `0x80010B40` | `0x80010AD8` | read: `Snd_LoadBgm` prints it for error 1 of `gSndLoadError` |
| `gBgmBodyErrorDebugText` | `0x80010B50` | `0x80010AE8` | read: the same for error 2 |
| `gSeHeadErrorDebugText` | `0x80010B60` | `0x80010AF8` | read: `Snd_LoadSeBank` prints it for error 1 |
| `gSeBodyErrorDebugText` | `0x80010B6C` | `0x80010B04` | read: the same for error 2 |

## The display and the frame

| Name | US | JP | Evidence |
|---|---|---|---|
| `gDrawBuffer` | `0x8008A95C` | `0x8009BA20` | read: `Game_Main` copies `gActiveBuffer` to it at the start of a frame. The change of the buffers comes before `GsDrawOt`, so the frame draws the tables of this index |
| `gDisplayInterlaced` | `0x8005AC38` | `0x800600DC` | read: the height divided by 480, so 1 for a picture of 480 lines. It is bit 0 of the third argument of `GsInitGraph` |
| `gScreenMode` | `0x80086440` | `0x800920B8` | read: `Game_Main` gives it to `Gfx_SetScreenMode`, which uses it as the index of `gScreenSizes` |
| `gScreenModePending` | `0x800884A8` | `0x80095958` | read: `Gfx_SetScreenMode` returns at once if it and `gDispEnvOnly` are 0. It clears it at the end |
| `gDispEnvOnly` | `0x80086488` | `0x80093190` | read: if it is not 0, `Gfx_SetScreenMode` only sends the display environment, and does not call `GsInitGraph2`. The C only writes 0 to it |
| `gDrawWidths` | `0x8008A828` | `0x80099598` | inferred: the width of each buffer that `Gfx_InitDisplay` gives to `GsInitGraph`. `gDispWidths` has the same values |
| `gDrawHeights` | `0x8008A830` | `0x800995A8` | inferred: the same for the height |
| `gDispWidths` | `0x8008A838` | `0x800995B0` | read: the width of each buffer in the display environment, and for `GsInitGraph2` |
| `gDispHeights` | `0x8008A840` | `0x800995D0` | read: the same for the height |
| `gDispX` | `0x8008A980` | `0x8009BA50` | read: the place of each buffer in VRAM, for `GsDefDispBuff` and the display environment: x |
| `gDispY` | `0x8008A990` | `0x8009BA60` | read: the same: y |
| `gClearColor` | `0x80086350` | `0x800911CC` | read: the color that `GsSortClear` gets |
| `gDimBox` | `0x800884B0` | `0x80095960` | read: when `gNormalSpeed` is 0, `Game_Main` sorts this gray half-transparent box in place of the clear |
| `gFadeBox` | `0x800884F0` | `0x80095B78` | read: `Fade_Update` draws it over the full screen, with the color `gFadeLevel` |
| `gFadeLevel` | `0x800884E4` | `0x800959E8` | read: the level of the fade, from 0 to 255. `Fade_Update` changes it by `gFade.unk4` |
| `gFogParam` | `0x800884C8` | `0x800959A0` | read: the argument of `GsSetFogParam` |
| `gProjectionDistance` | `0x8008A788` | `0x8009906C` | read: `Gfx_InitView` sets it to 1000, the argument of `GsSetProjection`, and makes the fog values from it |
| `gLights` | `0x8008A9D8` | `0x8009BB00` | read: the argument of `GsSetFlatLight` for lights 0 to 2. `Battle_InitLights` copies `gBattleLights` to it |
| `gOt0Tags` | `0x80088698` | `0x80095D50` | read: `Gfx_InitOts` makes it the list (`org`) of `gOt0` |
| `gOt1Tags` | `0x80088718` | `0x80095DD0` | read: the same for `gOt1` |
| `gOt2Tags` | `0x80086448` | `0x800920F8` | read: the same for `gOt2` |
| `gOt3Tags` | `0x80086468` | `0x80092118` | read: the same for `gOt3` |
| `gOt0Point` | `0x8005ACAC` | `0x80060450` | read: the point of `gOt0` for `GsClearOt`, as `gOt2Point` for `gOt2` |
| `gOt1Point` | `0x8005ACAE` | `0x800647E8` | read: the same for `gOt1` |
| `gOt3Point` | `0x8008A84A` | `0x8009ADF0` | read: the same for `gOt3` |
| `gPacketAreas` | `0x8005B2F8` | `0x800657A0` | read: `GsSetWorkBase` gets the area of each buffer, and `Game_Main` sets the next packet address to its start |
| `gTpagePackets` | `0x80092158` | `0x80095938` | read: DM and SM fill the two packets with the GPU command `0xE1`, which sets the texture page, and add the one of the active buffer to `gOt0` |
| `gScreenshotNameFormat` | `0x80010B78` | `0x80010B10` | read: `Debug_SaveScreenshot` makes the name of the file with it |
| `gScreenshotHeader` | `0x80051ED4` | `0x80050378` | read: the 20 bytes that `Debug_SaveScreenshot` writes before the picture: the header of a TIM file |
| `gScreenshotCount` | `0x80051EE8` | `0x8005038C` | read: the number in the name of the file. It goes up after each picture |
| `gScreenshotErrorDebugText` | `0x80010B90` | `0x80010B28` | read: printed when the file does not open |
| `gScreenshotDoneDebugFormat` | `0x80010BA4` | `0x80010B3C` | read: printed after the picture, with the name |

## The modes and the overlay loaders

| Name | US | JP | Evidence |
|---|---|---|---|
| `gModeFuncs` | `0x8005186C` | `0x8004FD88` | read: `Game_Main` calls entry `gMode.s.unk0` ([`modes.md`](modes.md)) |
| `gModeFunc` | `0x8005AC3C` | `0x800601B4` | read: `Game_Main` stores that function in it, and calls it |
| `gDmModeFuncs` | `0x800522F4` | `0x80050798` | read: `DmMode_Run` calls entry `gDmModeState.s.unk0` |
| `gDmModeFunc` | `0x80093844` | `0x80065120` | read: the function from that table |
| `gStoryModeFuncs` | `0x8005232C` | `0x800507D0` | read: the same table for `StoryMode_Run` |
| `gStoryModeFunc` | `0x80093848` | `0x8008E814` | read: the function from that table |
| `gVmModeFuncs` | `0x80052358` | `0x800507FC` | read: the same table for `VmMode_Run` |
| `gVmModeFunc` | `0x80093850` | `0x8008E81C` | read: the function from that table |
| `gCmModeFuncs` | `0x8005236C` | `0x80050810` | read: the same table for `CmMode_Run` |
| `gCmModeFunc` | `0x80093840` | `0x8006511C` | read: the function from that table |
| `gTmModeFuncs` | `0x80052380` | `0x80050824` | read: the same table for `TmMode_Run` |
| `gTmModeFunc` | `0x8009384C` | `0x8008E818` | read: the function from that table |
| `gDmFile` | `0x800100C0` | `0x80010058` | read: `Load_Dm` loads it |
| `gO1File` | `0x800100CC` | `0x80010064` | read: `Load_O1` loads it |
| `gSmFile` | `0x800100D8` | `0x80010070` | read: `Load_Sm` loads it |
| `gVmFile` | `0x800100F4` | `0x8001008C` | read: `Load_Vm` loads it |
| `gCmFile` | `0x80010100` | `0x80010098` | read: `Load_Cm` loads it |
| `gTmFile` | `0x8001010C` | `0x800100A4` | read: `Load_Tm` loads it |
| `gVsFile` | `0x80010118` | `0x800100B0` | read: `Load_Vs` loads it |
| `gSmLoadedDebugFormat` | `0x800100E4` | `0x8001007C` | read: `Load_Sm` prints the mode with it after the load |
| `gBootPicturesFile` | `0x80010000` | `0x80010000` | read: `Game_Main` loads it one time. It has the pictures of the loading sign and, on US, of the pad pause |
| `gMemClearDebugFormat` | `0x80010BB4` | `0x80010B4C` | read: `Mem_Clear` prints it |

## The pads

| Name | US | JP | Evidence |
|---|---|---|---|
| `gPadBuffers` | `0x8008AA10` | `0x80093220` | read: `PadInitDirect` gets the two halves (`0x22` bytes) as the receive buffers, and `Pad_Update` reads the buttons from them. It is not vibration data: `Pad_SetupVibration` gets a second argument, but does not read it |
| `gPadVibration` | `0x8008AA58` | `0x80095978` | read: `Pad_SetVibration` writes the two motors of a pad, and `Pad_SetupVibration` gives them to `PadSetAct` |
| `gPadActAlign` | `0x80051908` | `0x8004FDAC` | read: the second argument of `PadSetActAlign` |
| `gPadTypes` | `0x8005AC50` | `0x800601E0` | read: the upper half of byte 1 of each buffer. `Pad_DisconnectPause` accepts 2, 4, 5 and 7 |
| `gPadRepeatTimer` | `0x8008AA08` | `0x80060348` | read: the countdown of the repeat of port 1: 20 after a press, and then 4 ([`modes.md`](modes.md)) |
| `gPad2RepeatTimer` | `0x8008AA0C` | `0x80060370` | read: the same for port 2 |
| `gPadPause` | `0x8008A738` | none | read: the state, the two cursors and the pad of the pause at a missing pad |
| `gPadPauseSprite` | `0x8008A800` | none | read: `Pad_SetPauseSprite` sets it, and `Pad_DisconnectPause` draws it |
| `gPadPauseFrames` | `0x8008A954` | none | read: goes up in each frame of `Pad_DisconnectPause`. The brightness of the selected row comes from it |
| `gPadWasMissing` | `0x80084338` | none | read: 1 for each pad that was not there in the frame before. It selects the pad that can close the pause |
| `gPauseLastPad` | `0x80086430` | none | read: `gPadHeld` of the frame before. `Pad_DisconnectPause` finds new presses with it |
| `gPauseLastPad2` | `0x80086434` | none | read: the same for `gPad2Held` |

## The files and the CD

| Name | US | JP | Evidence |
|---|---|---|---|
| `gCdFileTable` | `0x800864A0` | `0x80093278` | read: `Cd_Init` loads `gCdFileTableFile` here, and `Cd_FindTocEntry` reads the level, the place, the size and the name of each file from it |
| `gCdFileTablePtr` | `0x8008AA78` | `0x8009595C` | read: the address of `gCdFileTable`. `Cd_FindFile` starts there |
| `gCdFileTableFile` | `0x8001002C` | `0x80010020` | read: the name of that file |
| `gCdToc` | `0x80088500` | `0x80095B98` | read: the argument of `DsGetToc`: the table of contents of the disc. Nothing reads it. On JP, `Wager_Run` writes past the end of `gSprites` into it ([`DIVERGENCE.md`](DIVERGENCE.md)) |
| `gCdTocResult` | `0x8008A850` | `0x8009AE00` | read: the result of `DsGetToc`. 0 is an error. No C reads the object |
| `gCdTocErrorDebugText` | `0x80010038` | `0x8001002C` | read: `Cd_Init` prints it for that error |
| `gCdStatus` | `0x80086358` | `0x800919E8` | read: the result bytes of the drive command 1 in `Cd_Init`. If bit 4 of the first one is set, `Cd_Init` waits until the drive is ready |
| `gCdReadMode` | `0x80051948` | `0x8004FDEC` | read: the parameter of the drive command `0xE` before each read of a file |
| `gCdVersionMark` | `0x80010128` | `0x800100C0` | read: `Cd_StartReadFile` looks for it in the path, and adds `gCdVersionSuffix` if it is not there |
| `gCdDeviceName` | `0x80010130` | `0x800100C8` | read: `File_StartLoad` puts it before a path on the CD |
| `gHostDeviceName` | `0x80010138` | `0x800100D0` | read: the same for a path on the development host |
| `gHostProbePath` | `0x80010018` | `0x8001000C` | read: `Cd_Init` stores its address in `gHostProbeFile` |
| `gHostProbeFile` | `0x80051938` | `0x8004FDDC` | read: `Host_IsPresent` opens this file to find out if there is a host |
| `gLoadFromCd` | `0x80051940` | `0x8004FDE4` | read: when there is a host, bit 0 sends a path with no device to the CD. The C only reads it, and its value is 0 |
| `gLzssSrc` | `0x8008AA88` | `0x80092150` | read: `Lzss_Decode` stores the place of the packed data in it, and the decoder reads from there |
| `gLzssFlags` | `0x8008AA84` | `0x8009214C` | read: the flag bits of the decoder between two calls |
| `gLzssStop` | `0x8008AA90` | `0x80092158` | read: the third argument of `Lzss_Decode`. `Lzss_DecodeChunk` stops after a chunk if the byte there is not 0 |
| `gLzssCallback` | `0x8008AA94` | `0x8009215C` | read: `Lzss_SetCallback` sets it, and the decoder calls it at the end |
| `gLzssClearPending` | `0x8008BAAD` | `0x80093175` | read: 1 after a decode. The next one then clears the ring |
| `gLzssClearPos` | `0x8008BAAE` | `0x80093176` | read: the word of the ring where that clear continues |

## The memory card

| Name | US | JP | Evidence |
|---|---|---|---|
| `gCardCommand` | `0x80093700` | `0x800995A0` | read: the command that `MemCardSync` tells. `Card_Update` selects its action by it |
| `gCardResult` | `0x800937BC` | `0x8009AFA4` | read: the result that `MemCardSync` tells |
| `gCardProbeStep` | `0x800937B8` | `0x8009AEC0` | read: the step of `Card_Probe`. `Card_ResetProbe` clears it |

## Menus

| Name | US | JP | Evidence |
|---|---|---|---|
| `gChoiceBox` | `0x80092148` | `0x800931F8` | read: the state and the frame of the box with the choices. `Menu_ResetChoiceBox` clears it. `unk8` is 1 when `Menu_DrawChoiceBox` drew the open box |
| `gChoiceBoxFrames` | `0x800522AC` | `0x80050750` | read: the scale and the height of the box in each frame while it opens |
| `gChoiceTextUv` | `0x8005228C` | `0x80050730` | read: the texture place of the text of each choice, for each set |
| `gOptMenuMode` | `0x80093870` | `0x8008E820` | read: the first argument of `OptMenu_Run`, without bit 31. At 0 the menu takes no button |
| `gOptMenuPageFuncs` | `0x80052388` | `0x8005082C` | read: `OptMenu_Run` calls entry `gOptMenu.s.flags & 0xF`: the page |
| `gOptMenuPageFunc` | `0x800938A0` | `0x80095B60` | read: the function from that table |
| `gOptMenuPadHeld` | `0x800938A4` | `0x80097E08` | read: the held buttons, with the same mask as `gOptMenuPad`. `OptMenu_SoundConfig` moves the volume with it |
| `gOptMenuKeyTex` | `0x800938B4` | none | read: the texture after `gOptMenuTex`. `OptMenu_KeyConfig` draws the picture of the button layout from it |
| `gOptMenuRects` | `0x800116D0` | `0x80011668` | read: the sprites of the frame that `OptMenu_Run` draws for all pages |
| `gOptMainRects` | `0x800117C0` | `0x80011728` | read: the sprites of `OptMenu_Main`. JP has one set for each row |
| `gOptSurrenderRects` | `0x80011838` | `0x800117B8` | read: the sprites of `OptMenu_Surrender` |
| `gOptBattleRects` | `0x8001188C` | `0x800117F4` | read: the sprites of `OptMenu_BattleConfig` |
| `gOptBattleValueRects` | `0x8001191C` | `0x80011854` | read: the picture of each value of the five rows of that page |
| `gOptKeyPickRects` | `0x80011A9C` | none | read: the sprites of `OptMenu_KeyPickPlayer`. US only |
| `gOptKeyRects` | `0x80011AFC` | none | read: the sprites of `OptMenu_KeyConfig`. US only |
| `gOptKeyPlayerRects` | `0x80011B68` | none | read: the sprite of the selected player on that page |
| `gOptKeyLayoutRects` | `0x80011B80` | none | read: the picture of the button layout. The index is bit 0 of `gOptions.unk4` |
| `gOptSoundRects` | `0x80011B98` | `0x800119BC` | read: the sprites of `OptMenu_SoundConfig` |
| `gOptSoundModeRects` | `0x80011C28` | `0x80011A1C` | read: the sprite for stereo and the one for mono. The index is `gSoundOptions.unk0[3]` |
| `gOptSoundBarRects` | `0x80011C40` | `0x80011A34` | read: the bars of the two volumes. The width comes from the volume |

## The models

| Name | US | JP | Evidence |
|---|---|---|---|
| `gModelObjs` | `0x8008BB58` | `0x8008E828` | read: 100 objects for each model. `Model_LinkObjects` and `Fighter_InitModels` link the TMD parts to them, and `Model_PoseAndDraw` draws them |
| `gModelObjCounts` | `0x80092068` | `0x8008F550` | read: `Model_LinkObjects` copies the count of objects of the TMD to it, and shows that many objects |
| `gModelMotions` | `0x80051EEC` | `0x80050390` | read: `Model_LoadDragon` puts the motions of each model there. `Model_SetAnim` reads the count of frames from it, and `Model_PoseAndDraw` gets it as its file |
| `gModelMeshes` | `0x80051EF4` | `0x80050398` | read: the same for the TMD of the dragon. `Model_LinkObjects` gives it to `GsMapModelingData` |
| `gWeaponMeshes` | `0x80051F04` | `0x800503A8` | read: `Model_UnpackGear` puts the two meshes of the weapon there: `[i]` for object 0 and `[i + 2]` for object 1 |
| `gReflectorMeshes` | `0x80051F14` | `0x800503B8` | read: the same for the reflector, object 2 |
| `gWeaponsFile` | `0x800116B4` | `0x8001164C` | read: `Model_LoadGearFiles` loads it at the place where `Model_UnpackGear` looks for the weapon |
| `gReflectorsFile` | `0x800116C0` | `0x80011658` | read: the same for the reflector |
| `gDragonFileNames` | `0x80010BC4` | `0x80010B5C` | read: the strings of `gDragonFiles`. Each of its 220 entries points into this object |
| `gModelStartRot` | `0x80092058` | `0x80065798` | read: `Model_InitCoords` and `Battle_InitCoords` set it to 0, and copy it to each rotation of the models |
| `gModelPartX` | `0x8008D030` | `0x80091A40` | read: the place of each part of the model in this frame, and then of the points of the wait effect: x. `Model_PoseAndDraw` makes them |
| `gModelPartY` | `0x8008D210` | `0x80091C20` | read: the same: y |
| `gModelPartZ` | `0x8008D3F0` | `0x80091E00` | read: the same: z |
| `gModelPointCount` | `0x8008D5E8` | `0x80095948` | read: the count of the points of the wait effect, from the motion file. The pose and the effect use it as the count of `gModelPointDirs` |
| `gModelFirstPoint` | `0x8008D68C` | `0x80098FB8` | read: the index in `gModelPartX` of the first of these points |
| `gModelPointDirs` | `0x8008C7E0` | `0x8008F4B0` | read: the direction of each of these points. The wait effect multiplies it by a scale to get the speed of a particle |
| `gModelBaseHeightSet` | `0x8008D688` | `0x80098E2C` | read: 0 makes the next pose store `gModelBaseHeight`. `Fx_ResetState` clears it at the start of a battle |
| `gModelBaseHeight` | `0x8008D768` | `0x8009BA58` | read: the height of the body in the first pose. The size of the flat part on the floor is made from it and the height now |
| `gPoseFile` | `0x8008D710` | `0x8009B8F0` | read: the motion file that `Model_PoseAndDraw` works on |
| `gPoseFrameCount` | `0x8008C898` | `0x8008F588` | read: the count of frames of the motion. The rotations of a part are this many entries after those of the part before it |
| `gPoseMotionOffset` | `0x8008D694` | `0x80099068` | read: the place of the rotations of the motion in the file |
| `gPoseRotOffset` | `0x8008BAB4` | `0x80060180` | read: the offset of the table and then of the rotations that the pose reads next |
| `gPoseOffsetTable` | `0x8008C7D8` | `0x8008F4A8` | read: the entry of that table for the motion |
| `gPoseFrames` | `0x8008D608` | `0x80097E54` | read: the frames of the body, and of each extra rotation, which the pose reads by the frame number |
| `gPosePartData` | `0x8008BAB0` | `0x8006017C` | read: the frames of one part: its rotation, or its place for four parts of a special fighter |
| `gPosePartCount` | `0x8008C89C` | `0x8008F5F4` | inferred: the first word of the list of joints. The pose draws this many parts, and then the flat part on the floor |
| `gPoseExtraCount` | `0x8008D76C` | `0x8009BA68` | inferred: the count of matrices after those of the parts, each with its own rotations |
| `gPoseJoints` | `0x8008D6E8` | `0x8009B0C0` | read: the list of joints: a place, the matrix to use, the part to set and the part that it hangs on |
| `gPoseJointCount` | `0x8008D690` | `0x80098FE0` | read: the count of joints in that list |
| `gPoseJointPos` | `0x8008D6C0` | `0x8009ADF4` | read: the place in that list |
| `gPoseMatrices` | `0x8008C8B0` | `0x800911D0` | read: the matrix of each part |
| `gPosePointOffset` | `0x8008BAB8` | `0x800601B8` | read: the offset of the joints, and then of each of the four kinds of points below |
| `gPoseShotPos` | `0x8008D6C4` | `0x8009AF70` | read: the point in the file that the pose copies to `gModelShotPos` |
| `gPoseHitPos` | `0x8008BAD8` | `0x80060204` | read: the same for `gModelHitPos` |
| `gPoseGroundPos` | `0x8008D698` | `0x80099594` | read: the same for `gModelGroundPos` |
| `gPosePointDirs` | `0x8008BABC` | `0x800601C8` | read: the same for `gModelPointDirs` |

## The flying object of the special training

| Name | US | JP | Evidence |
|---|---|---|---|
| `gShotStart` | `0x8009D710` | `0x80097E28` | read: the start point of `Shot_SetPath`, with y negative |
| `gShotEnd` | `0x8009D708` | `0x80097E00` | read: its end point |
| `gShotSteps` | `0x8009D678` | `0x80091100` | read: the distance for one frame, on each axis |
| `gShotDirs` | `0x8009D650` | `0x800601E8` | read: 1 if the object moves to a higher x (entry 0) or y (entry 1, US only) |
| `gShotDirY` | none | `0x80060200` | read: the same for y. JP has it in an object of its own |
| `gShotFramesLeft` | `0x8009D6D8` | `0x80093204` | read: the count of frames. It goes down in `Shot_Update`, and at 0 the object is gone |
| `gShotPathFrame` | none | `0x80097DF8` | read: goes up in each `Shot_Update` of JP, which gives it to `Shot_Step`. JP only |
| `gShotView` | `0x8009D658` | `0x80060350` | read: the argument of `GsSetRefView2`. Its reference point moves along the path |
| `gShotRot` | `0x8009D6D0` | `0x80093180` | read: the rotation of the object. `Shot_Step` adds to it |
| `gShotCoord` | `0x8009D680` | `0x800919F0` | read: the coordinate system of the object |
| `gShotObjs` | `0x8009D6E0` | `0x80095280` | read: the parts of its model, which `Shot_LinkModel` links |
| `gShotObjCount` | `0x8009D700` | `0x800958D8` | read: the count of the parts, from the model file |

## The library

| Name | US | JP | Evidence |
|---|---|---|---|
| `rcossin_tbl` | `0x8005509C` | `0x800533F8` | read: 4,096 pairs of a sine and a cosine. The `RotMatrix` functions and the effects of VS read it. The PsyQ name is that of LIBGTE |
| `StCdIntrFlag` | `0x80094BE4` | `0x8008F5F8` | read: the library sets it when a movie sector waits. `Movie_OnSliceDone` then calls `StCdInterrupt` and clears it. The PsyQ name is that of LIBCD |
| `PSDBASEX` | `0x80097260` | `0x80060374` | read: `GsSwapDispBuff` puts the entry of the buffer in the display environment: the x of each buffer in VRAM. The PsyQ name is in `libgs.h` |
| `PSDBASEY` | `0x80097264` | `0x80060378` | read: the same: y |
| `GsDRAWENV` | `0x80097278` | `0x80093198` | read: the drawing environment of LIBGS. The PsyQ name is in `libgs.h` |
| `GsDISPENV` | `0x800972D8` | `0x80093208` | read: `GsSwapDispBuff` gives it to `PutDispEnv`. The PsyQ name is in `libgs.h` |
| `GsOUT_PACKET_P` | `0x80097480` | `0x8008F574` | read: `GsSetWorkBase` sets it, and the `GsSort` functions take the address of the next packet from it. The PsyQ name is in `libgs.h` |

## Leads that changed

- `gPadBuffers` had the lead "vibration data". The code shows the receive buffers of the pads.
- `gBattleXaTrack` had the lead "current music". Only `Battle_Init` uses it.
- `D_80091778` had the lead "part rotations". It keeps its splat name (see below).
- Some leads are places in an object that has a name. They get no name of their own:

| Address (US) | The place |
|---|---|
| `0x80084342` | `gBattleSetup.unk2`, the mode of the battle |
| `0x8008A79C`, `0x8008A7A0`, `0x8008A7A4` | `gCamView.vrx`, `.vry` and `.vrz` |
| `0x8008A9B8`, `0x8008A9BC` | `gBattleCtx[8]` and `[9]` |
| `0x8008D664` | `gBattleState[21]`, the step of the end of a battle |
| `0x80091F38` | `gModelCoords[4]` |

## Second names

A second name is a splat name for a place in an object that has a name.

| Second name | The member | Result |
|---|---|---|
| `D_80092150` | `gChoiceBox.unk8` | Removed from 8 files. The code matches on both discs. The symbol file gives `gChoiceBox` a size now, so the US link of the overlays has its symbol |
| `D_800863AC` | `gSession[].unk4C` | Removed from TM and VM by the pass on those overlays ([`names-vm-tm-o1.md`](names-vm-tm-o1.md)) |
| `D_80084670` | `gSave[0].unk320` | Removed from O1. One use stays, in the US arm of `WeaponShop_Greet`. Each of five member forms gave 30 or 36 differences (measured, US) |
| `D_80092248` | `gSprites[6]` | Stays in `Title_Menu`. With the member, `JOB/DM.X` does not match on US and on JP (measured) |
| `D_800922B4` | `gSprites[9]` | Stays in `Shop_DrawFace`. The 16 differences are from an earlier pass, and this pass did not measure them again |

The three that stay have the tag `REFACTOR(view)` and a row in
[`refactor-targets.md`](refactor-targets.md).

## Objects that keep the splat name

`src/main/` and `include/` hold 181 splat names (a count of the `D_` names). There were 377 before
the pass. No C reads or writes 163 of the 177 names that are addresses in the exe.

| Object (US) | Why |
|---|---|
| `D_80051EFC` | `Model_LoadDragon` puts the third part of a dragon file there. `Model_PoseAndDraw` gets it as an argument, but does not read it |
| `D_800884D4`, `D_800884E0`, `D_8008A768`, `D_8008A968`, `D_8008A978` | The code only writes start values to them |
| `D_8008BB50` | The code writes it. No reader was found |
| `D_80091778` | VS only writes the start value 0 to it |
| `D_80084670`, `D_80092248`, `D_800922B4` | Second names (see above) |
| `D_8008A756`, `D_8008A75C`, `D_8008A760` | Second names for members of `gFade` ([`refactor-targets.md`](refactor-targets.md)) |
| `D_8001000C`, `D_80010144`, `D_8001014C`, `D_8005194C` | No C reads them |
| `D_80160004`, `D_80160008`, `D_8016000C`, `D_801B0008` | Words of a file at a fixed address, not objects of the exe |
| The others, in `src/main/bss_jp.c` | Labels of the JP library. No game code uses them |

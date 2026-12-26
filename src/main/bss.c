/* The game BSS of the US boot exe, 0x8005AC38-0x800938B8. Only the US config uses
   this file. bss_jp.c and bss_text_jp.c have the JP objects, in the JP order.
   BSS has no values. The order of the objects is their order in the image, and
   include/bss.h has the marks. exe.h has the address of each object.
   A gUnused_ object is a guess: the bytes are there, but no code uses them, so
   they can be more than one object. */
#include "exe_types.h"
#include "bss.h"

s32 gDisplayInterlaced BSS;
void (*gModeFunc)(void) BSS;
/* The end is weak on US. On JP the next object is 4 bytes after it. */
u8 gXaCdMode[4] BSS;
s32 gUnused_8005AC44 BSS;
s32 gPausedSounds BSS;
s32 gPadTypes[2] BSS8;
GsOT gOt0[2] BSS8;
GsOT gOt1[2] BSS8;
s32 gPadPaused BSS;
u16 gOt0Point BSS;
u16 gOt1Point BSS;
s32 gMoviePlaying BSS;
u8 gUnused_8005ACB8[0x640] BSS8;
u8 gPacketAreas[2][0x14820] BSS8;
s32 gPadWasMissing[2] BSS8;
BattleSetup gBattleSetup BSS8;
SaveData gSave[2] BSS8;
u8 gClearColor[3] BSS;
u8 gCdStatus[8] BSS8;
SessionRec gSession[2] BSS8;
u32 gPauseLastPad BSS;
u32 gPauseLastPad2 BSS;
s32 gScreenCenterX BSS;
s32 gScreenCenterY BSS;
s32 gScreenMode BSS;
GsOT_TAG gOt2Tags[2][4] BSS8;
GsOT_TAG gOt3Tags[2][4] BSS8;
s32 gDispEnvOnly BSS;
s32 gSoftReset BSS;
GameOptions gOptionSets[2] BSS8;
/* The C loads DRATOC.TBL here, 4,920 bytes on US. The end is weak: it is the
   start of the next object. */
u8 gCdFileTable[0x2004] BSS8;
s32 gNormalSpeed BSS;
s32 gScreenModePending BSS;
GsBOXF gDimBox BSS8;
u8 gNowLoading BSS;
GsFOGPARAM gFogParam BSS8;
s16 D_800884D4 BSS;
s32 gLogoShown BSS;
s32 gSndActive BSS;
s32 D_800884E0 BSS;
s32 gFadeLevel BSS;
u8 gUnused_800884E8[8] BSS8;
GsBOXF gFadeBox BSS8;
/* The result of DsGetToc: 100 entries of 4 bytes. */
u8 gCdToc[0x190] BSS8;
GameOptions gOptions BSS8;
GsOT_TAG gOt0Tags[2][16] BSS8;
GsOT_TAG gOt1Tags[2][1024] BSS8;
SoundOptions gSoundOptions BSS;
u8 gUnused_8008A720[8] BSS8;
/* The C uses 7 bytes. */
u8 gReflectorShopStock[7] BSS;
/* The C uses 6 bytes. On JP it is at 4n, so it has less than 8 bytes. */
u8 gWeaponShopStock[6] BSS;
PadPauseState gPadPause BSS8;
s32 gVsLoadPending BSS;
u32 gRngSeed BSS;
FadeState gFade BSS8;
u16 gUnused_8008A764 BSS;
#if defined(PSX) && !defined(GENDATA_SCAN)
/* GCC aligns each array to 4 bytes, and this one is at 4n + 2. */
u16 bss_8008A766 __asm__("gShopStockAge") BSS;
#else
u8 gShopStockAge[2] BSS;
#endif
s32 D_8008A768 BSS;
StepWord gCmStep BSS;
s32 gUnused_8008A770 BSS;
s32 gFrameCount BSS;
StepWord gSmScene BSS;
StepWord gTmStep BSS;
StepWord gMode BSS;
StepWord gVmStep BSS;
s32 gProjectionDistance BSS;
GsRVIEW2 gCamView BSS8;
GsOT gOt2[2] BSS8;
GsOT gOt3[2] BSS8;
GsSPRITE gPadPauseSprite BSS8;
s32 gDrawWidths[2] BSS8;
s32 gDrawHeights[2] BSS8;
s32 gDispWidths[2] BSS8;
s32 gDispHeights[2] BSS8;
u16 gOt2Point BSS;
u16 gOt3Point BSS;
s32 gPadWasPaused BSS;
s32 gCdTocResult BSS;
char gSaveTitleName[2][PLAYER_NAME_LEN] BSS8;
s32 gUnused_8008A898 BSS;
s32 gPadHeld BSS;
s32 gPad2Held BSS;
u8 gUnused_8008A8A8[0x90] BSS8;
s32 gPadPressed BSS;
s32 gPad2Pressed BSS;
s32 gPadRepeat BSS;
s32 gPad2Repeat BSS;
s32 gPadCheckMode BSS;
StepWord gCmModeState BSS;
StepWord gDmModeState BSS;
s32 gPadPauseFrames BSS;
s32 gUnused_8008A958 BSS;
u16 gDrawBuffer BSS;
StepWord gStoryState BSS;
s32 D_8008A968[2] BSS8;
StepWord gTmModeState BSS;
s32 D_8008A978[2] BSS8;
s32 gDispX[2] BSS8;
StepWord gVmModeState BSS;
s32 gDispY[2] BSS8;
s32 gBattleCtx[15] BSS8;
GsF_LIGHT gLights[3] BSS8;
s32 gPadRepeatTimer BSS;
s32 gPad2RepeatTimer BSS;
/* The receive buffers of the two pads, 0x22 bytes each. */
u8 gPadBuffers[0x44] BSS8;
PadVibrationPort gPadVibration[2] BSS8;
u8 *gCdFileTablePtr BSS;

/* The block of the LZSS file, 0x8008AA80-0x8008BAB0. The block starts at a
   multiple of 8, and the objects in it do not follow the rule of 8 bytes. */
s32 gLzssRemaining BSS8;
u32 gLzssFlags BSS;
u8 *gLzssSrc BSS;
u8 *gLzssDest BSS;
u8 *gLzssStop BSS;
void (*gLzssCallback)(void) BSS;
LzssWork gLzssWork BSS;
u8 gUnused_8008BAAC BSS;
u8 gLzssClearPending BSS;
u16 gLzssClearPos BSS;

u8 *gPosePartData BSS;
s32 gPoseRotOffset BSS;
s32 gPosePointOffset BSS;
s16 *gPosePointDirs BSS;
u8 gUnused_8008BAC0[8] BSS8;
SVECTOR gModelReflectorPos[2] BSS8;
s16 *gPoseHitPos BSS;
u8 gUnused_8008BAE0[0x20] BSS8;
SVECTOR gModelShotPos[2] BSS8;
u8 gUnused_8008BB10[0x40] BSS8;
s32 D_8008BB50 BSS;
GsDOBJ2 gModelObjs[2][100] BSS8;
s32 *gPoseOffsetTable BSS;
SVECTOR gModelPointDirs[2][10] BSS8;
VECTOR gModelScale BSS8;
u8 gUnused_8008C890[8] BSS8;
s32 gPoseFrameCount BSS;
s32 gPosePartCount BSS;
SVECTOR gModelHitPos[2] BSS8;
/* No C gives the length. It is 60, as in the three tables after it, and the
   next object starts at its end on the two discs. */
MATRIX gPoseMatrices[60] BSS8;
s32 gModelPartX[2][60] BSS8;
s32 gModelPartY[2][60] BSS8;
s32 gModelPartZ[2][60] BSS8;
u8 gUnused_8008D5D0[0x18] BSS8;
s16 gModelPointCount[2] BSS;
u8 gUnused_8008D5F0[0x18] BSS8;
u8 *gPoseFrames BSS;
s32 gBattleState[30] BSS8;
s16 gModelBaseHeightSet[2] BSS;
s16 gModelFirstPoint[2] BSS;
s32 gPoseJointCount BSS;
s32 gPoseMotionOffset BSS;
s16 *gPoseGroundPos BSS;
SVECTOR gModelGroundPos[2] BSS8;
SVECTOR gModelWeaponPos[2] BSS8;
s32 gPoseJointPos BSS;
s16 *gPoseShotPos BSS;
u8 gUnused_8008D6C8[0x20] BSS8;
s16 *gPoseJoints BSS;
u8 gUnused_8008D6F0[0x20] BSS8;
s32 *gPoseFile BSS;
u8 gUnused_8008D718[0x50] BSS8;
s16 gModelBaseHeight[2] BSS;
s32 gPoseExtraCount BSS;
CardPort gCardPort[2] BSS8;
CardRequest gCardRequest BSS8;
/* No C gives the length. The next object starts at the end of entry 19. */
TexInfo gTextures[20] BSS8;
GsCOORDINATE2 gModelPartCoords[2][100] BSS8;
SVECTOR D_80091778[2][100] BSS8;
TeamRec gTeam[2] BSS8;
s32 gXaLoop BSS;
s32 gXaEnd BSS;
GsCOORDINATE2 gModelCoords[6] BSS8;
u8 gUnused_80091FD8[0x50] BSS8;
SVECTOR gModelRots[6] BSS8;
SVECTOR gModelStartRot BSS8;
s32 gXaPosition BSS;
/* The C uses [0] and [1]. The end is weak: it is the start of the next object. */
s32 gModelObjCounts[4] BSS8;
POLY_G4 gDlgWindow BSS8;
s32 gCardFileDirIndex[2][15] BSS8;
IntPair gSndLoaded[4] BSS8;
s32 gTitleItem[3] BSS8;
ChoiceBox gChoiceBox BSS8;
s32 gSndLoadError BSS;
TpagePrim gTpagePackets[2] BSS8;
u8 gVabOpen[4] BSS;
u8 gSeqOpen[4] BSS;
GsSPRITE gSprites[10] BSS8;
s16 gVabIds[4] BSS8;
s32 gXaStart BSS;
s16 gSeqIds[4] BSS8;
CardFileInfo gCardFileInfo[2][15] BSS8;
s32 gXaChannel BSS;
GsBOXF gBoxes[4] BSS8;
ModelAnim gModelAnims[2] BSS8;
CardDirEntry gCardDir[2][15] BSS8;
s32 gCardCommand BSS;
/* The table of SsSetTableSize for one sequence. */
u8 gSeqTable[0xB0] BSS8;
s32 gCardProbeStep BSS;
s32 gCardResult BSS;
s32 gXaDone BSS;
CdlATV gXaVolume BSS;
GsSPRITE gTextSpriteOt2 BSS8;
u8 gUnused_800937F0[8] BSS8;
GsSPRITE gTextSprite BSS8;
VmWager gVmWager[2] BSS8;
void (*gCmModeFunc)(void) BSS;
void (*gDmModeFunc)(void) BSS;
void (*gStoryModeFunc)(void) BSS;
void (*gTmModeFunc)(void) BSS;
void (*gVmModeFunc)(void) BSS;
u8 gAttractToggle BSS;
AttractExit gAttractSkip BSS8;
WagerOpponent gWagerOpponents[3] BSS8;
u8 gDragonDeparted BSS;
s32 gOptMenuMode BSS;
s32 gOptMenuResult BSS;
s32 gOptMenuKind BSS;
OptMenu gOptMenu BSS8;
void (*gOptMenuPageFunc)(void) BSS;
u32 gOptMenuPadHeld BSS;
u32 gOptMenuPad BSS;
s32 gBattleXaTrack BSS;
s32 gOptMenuTex BSS;
s32 gOptMenuKeyTex BSS;

/* After the definitions: include/bss.h. */
#include "exe.h"

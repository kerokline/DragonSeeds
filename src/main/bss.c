/* The game BSS of the US boot exe, 0x8005AC38-0x800938B8. Only the US config uses
   this file. bss_jp.c and bss_text_jp.c have the JP objects, in the JP order.
   BSS has no values. The order of the objects is their order in the image, and
   include/bss.h has the marks. exe.h has the address of each object.
   A gUnused_ object is a guess: the bytes are there, but no code uses them, so
   they can be more than one object. */
#include "exe_types.h"
#include "bss.h"

s32 D_8005AC38 BSS;
void (*D_8005AC3C)(void) BSS;
/* The end is weak on US. On JP the next object is 4 bytes after it. */
u8 D_8005AC40[4] BSS;
s32 gUnused_8005AC44 BSS;
s32 D_8005AC48 BSS;
s32 D_8005AC50[2] BSS8;
GsOT gOt0[2] BSS8;
GsOT gOt1[2] BSS8;
s32 gPadPaused BSS;
u16 D_8005ACAC BSS;
u16 D_8005ACAE BSS;
s32 gMoviePlaying BSS;
u8 gUnused_8005ACB8[0x640] BSS8;
u8 D_8005B2F8[2][0x14820] BSS8;
s32 D_80084338[2] BSS8;
BattleSetup gBattleSetup BSS8;
SaveData gSave[2] BSS8;
u8 D_80086350[3] BSS;
u8 D_80086358[8] BSS8;
SessionRec gSession[2] BSS8;
u32 D_80086430 BSS;
u32 D_80086434 BSS;
s32 gScreenCenterX BSS;
s32 gScreenCenterY BSS;
s32 D_80086440 BSS;
GsOT_TAG D_80086448[2][4] BSS8;
GsOT_TAG D_80086468[2][4] BSS8;
s32 D_80086488 BSS;
s32 gSoftReset BSS;
GameOptions gOptionSets[2] BSS8;
/* The C loads DRATOC.TBL here, 4,920 bytes on US. The end is weak: it is the
   start of the next object. */
u8 D_800864A0[0x2004] BSS8;
s32 gNormalSpeed BSS;
s32 D_800884A8 BSS;
GsBOXF D_800884B0 BSS8;
u8 gNowLoading BSS;
GsFOGPARAM D_800884C8 BSS8;
s16 D_800884D4 BSS;
s32 gLogoShown BSS;
s32 gSndActive BSS;
s32 D_800884E0 BSS;
s32 D_800884E4 BSS;
u8 gUnused_800884E8[8] BSS8;
GsBOXF D_800884F0 BSS8;
/* The result of DsGetToc: 100 entries of 4 bytes. */
u8 gCdToc[0x190] BSS8;
GameOptions gOptions BSS8;
GsOT_TAG D_80088698[2][16] BSS8;
GsOT_TAG D_80088718[2][1024] BSS8;
SoundOptions gSoundOptions BSS;
u8 gUnused_8008A720[8] BSS8;
/* The C uses 7 bytes. */
u8 gReflectorShopStock[7] BSS;
/* The C uses 6 bytes. On JP it is at 4n, so it has less than 8 bytes. */
u8 gWeaponShopStock[6] BSS;
PadPauseState D_8008A738 BSS8;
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
s32 D_8008A788 BSS;
GsRVIEW2 gCamView BSS8;
GsOT gOt2[2] BSS8;
GsOT gOt3[2] BSS8;
GsSPRITE D_8008A800 BSS8;
s32 D_8008A828[2] BSS8;
s32 D_8008A830[2] BSS8;
s32 D_8008A838[2] BSS8;
s32 D_8008A840[2] BSS8;
u16 gOt2Point BSS;
u16 D_8008A84A BSS;
s32 D_8008A84C BSS;
s32 D_8008A850 BSS;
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
s32 D_8008A954 BSS;
s32 gUnused_8008A958 BSS;
u16 gDrawBuffer BSS;
StepWord gStoryState BSS;
s32 D_8008A968[2] BSS8;
StepWord gTmModeState BSS;
s32 D_8008A978[2] BSS8;
s32 D_8008A980[2] BSS8;
StepWord gVmModeState BSS;
s32 D_8008A990[2] BSS8;
s32 gBattleCtx[15] BSS8;
GsF_LIGHT gLights[3] BSS8;
s32 D_8008AA08 BSS;
s32 D_8008AA0C BSS;
/* The receive buffers of the two pads, 0x22 bytes each. */
u8 gPadBuffers[0x44] BSS8;
PadVibrationPort D_8008AA58[2] BSS8;
u8 *D_8008AA78 BSS;

/* The block of the LZSS file, 0x8008AA80-0x8008BAB0. The block starts at a
   multiple of 8, and the objects in it do not follow the rule of 8 bytes. */
s32 gLzssRemaining BSS8;
u32 D_8008AA84 BSS;
u8 *D_8008AA88 BSS;
u8 *gLzssDest BSS;
u8 *D_8008AA90 BSS;
void (*D_8008AA94)(void) BSS;
LzssWork gLzssWork BSS;
u8 gUnused_8008BAAC BSS;
u8 D_8008BAAD BSS;
u16 D_8008BAAE BSS;

u8 *D_8008BAB0 BSS;
s32 D_8008BAB4 BSS;
s32 D_8008BAB8 BSS;
s16 *D_8008BABC BSS;
u8 gUnused_8008BAC0[8] BSS8;
SVECTOR gModelReflectorPos[2] BSS8;
s16 *D_8008BAD8 BSS;
u8 gUnused_8008BAE0[0x20] BSS8;
SVECTOR gModelShotPos[2] BSS8;
u8 gUnused_8008BB10[0x40] BSS8;
s32 D_8008BB50 BSS;
GsDOBJ2 gModelObjs[2][100] BSS8;
s32 *D_8008C7D8 BSS;
SVECTOR gModelPointDirs[2][10] BSS8;
VECTOR gModelScale BSS8;
u8 gUnused_8008C890[8] BSS8;
s32 D_8008C898 BSS;
s32 D_8008C89C BSS;
SVECTOR gModelHitPos[2] BSS8;
/* No C gives the length. It is 60, as in the three tables after it, and the
   next object starts at its end on the two discs. */
MATRIX D_8008C8B0[60] BSS8;
s32 gModelPartX[2][60] BSS8;
s32 gModelPartY[2][60] BSS8;
s32 gModelPartZ[2][60] BSS8;
u8 gUnused_8008D5D0[0x18] BSS8;
s16 gModelPointCount[2] BSS;
u8 gUnused_8008D5F0[0x18] BSS8;
u8 *D_8008D608 BSS;
s32 gBattleState[30] BSS8;
s16 gModelBaseHeightSet[2] BSS;
s16 gModelFirstPoint[2] BSS;
s32 D_8008D690 BSS;
s32 D_8008D694 BSS;
s16 *D_8008D698 BSS;
SVECTOR gModelGroundPos[2] BSS8;
SVECTOR gModelWeaponPos[2] BSS8;
s32 D_8008D6C0 BSS;
s16 *D_8008D6C4 BSS;
u8 gUnused_8008D6C8[0x20] BSS8;
s16 *D_8008D6E8 BSS;
u8 gUnused_8008D6F0[0x20] BSS8;
s32 *D_8008D710 BSS;
u8 gUnused_8008D718[0x50] BSS8;
s16 D_8008D768[2] BSS;
s32 D_8008D76C BSS;
CardPort gCardPort[2] BSS8;
CardRequest gCardRequest BSS8;
/* No C gives the length. The next object starts at the end of entry 19. */
TexInfo gTextures[20] BSS8;
GsCOORDINATE2 gModelPartCoords[2][100] BSS8;
SVECTOR D_80091778[2][100] BSS8;
TeamRec gTeam[2] BSS8;
s32 D_80091DEC BSS;
s32 gXaEnd BSS;
GsCOORDINATE2 gModelCoords[6] BSS8;
u8 gUnused_80091FD8[0x50] BSS8;
SVECTOR gModelRots[6] BSS8;
SVECTOR gModelStartRot BSS8;
s32 gXaPosition BSS;
/* The C uses [0] and [1]. The end is weak: it is the start of the next object. */
s32 D_80092068[4] BSS8;
POLY_G4 gDlgWindow BSS8;
s32 gCardFileDirIndex[2][15] BSS8;
IntPair gSndLoaded[4] BSS8;
s32 gTitleItem[3] BSS8;
ChoiceBox D_80092148 BSS8;
s32 D_80092154 BSS;
TpagePrim gTpagePackets[2] BSS8;
u8 gVabOpen[4] BSS;
u8 gSeqOpen[4] BSS;
GsSPRITE gSprites[10] BSS8;
s16 D_800922D8[4] BSS8;
s32 gXaStart BSS;
s16 gSeqIds[4] BSS8;
CardFileInfo gCardFileInfo[2][15] BSS8;
s32 D_800931F0 BSS;
GsBOXF gBoxes[4] BSS8;
ModelAnim gModelAnims[2] BSS8;
CardDirEntry gCardDir[2][15] BSS8;
s32 D_80093700 BSS;
/* The table of SsSetTableSize for one sequence. */
u8 D_80093708[0xB0] BSS8;
s32 D_800937B8 BSS;
s32 D_800937BC BSS;
s32 gXaDone BSS;
CdlATV gXaVolume BSS;
GsSPRITE gTextSpriteOt2 BSS8;
u8 gUnused_800937F0[8] BSS8;
GsSPRITE gTextSprite BSS8;
VmWager gVmWager[2] BSS8;
void (*D_80093840)(void) BSS;
void (*D_80093844)(void) BSS;
void (*D_80093848)(void) BSS;
void (*D_8009384C)(void) BSS;
void (*D_80093850)(void) BSS;
u8 gAttractToggle BSS;
AttractExit gAttractSkip BSS8;
WagerOpponent gWagerOpponents[3] BSS8;
u8 gDragonDeparted BSS;
s32 D_80093870 BSS;
s32 gOptMenuResult BSS;
s32 gOptMenuKind BSS;
OptMenu gOptMenu BSS8;
void (*D_800938A0)(void) BSS;
u32 D_800938A4 BSS;
u32 gOptMenuPad BSS;
s32 gBattleXaTrack BSS;
s32 gOptMenuTex BSS;
s32 D_800938B4 BSS;

/* After the definitions: include/bss.h. */
#include "exe.h"

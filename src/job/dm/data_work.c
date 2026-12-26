/* The work variables of JOB/DM.X: US 0x800C2548-0x800C2934, JP
   0x800BED5C-0x800BF08C. The data of the MDEC library is before them. The
   order is not the same on the two discs. The values come from the disc
   (docs/native-data.md). */
#include "dm.h"

#define DISC_DATA "job/dm/data_work.h"
#include "disc_data.h"

#ifdef VERSION_JP
/* Not zero on the disc, and US does not have it. */
/* Type not known: no C reads it. */
u8 D_800BED5C_jp[4] DISC_INIT(D_800BED5C_jp, UNKNOWN);
s32 gTitleGlowFrame DISC_INIT(gTitleGlowFrame, STATE);
s32 gNewGameChoice DISC_INIT(gNewGameChoice, STATE);
s32 gLoadGameMessage[LOAD_MESSAGE_LEN] DISC_INIT(gLoadGameMessage, STATE);
s32 gLoadGameReadRetried DISC_INIT(gLoadGameReadRetried, STATE);
s32 gLoadGamePollCount DISC_INIT(gLoadGamePollCount, STATE);
s16 gPrologueStep DISC_INIT(gPrologueStep, STATE);
s32 gPrologueHoldFrames DISC_INIT(gPrologueHoldFrames, STATE);
/* Type not known: no C reads it. */
u8 D_800BED80_jp[8] DISC_INIT(D_800BED80_jp, UNKNOWN);
PrologueSprite gPrologueSprites[5] DISC_INIT(gPrologueSprites, STATE);
s16 gPrologueFrontY DISC_INIT(gPrologueFrontY, STATE);
s16 gPrologueZoom DISC_INIT(gPrologueZoom, STATE);
/* Type not known: no C reads it. */
u8 D_800BEE40_jp[8] DISC_INIT(D_800BEE40_jp, UNKNOWN);
s16 gPrologueRowY[PROLOGUE_ROWS] DISC_INIT(gPrologueRowY, STATE);
/* Type not known: no C reads it. */
u8 D_800BEE60_jp[8] DISC_INIT(D_800BEE60_jp, UNKNOWN);
s16 gPrologueRowLight[PROLOGUE_ROWS] DISC_INIT(gPrologueRowLight, STATE);
s32 gPrologueTimer DISC_INIT(gPrologueTimer, STATE);
s32 gPrologueFrontScroll DISC_INIT(gPrologueFrontScroll, STATE);
s32 gPrologueScroll DISC_INIT(gPrologueScroll, STATE);
/* Not zero on the disc, and US does not have it. */
/* Type not known: no C reads it. */
u8 D_800BEE8C_jp[4] DISC_INIT(D_800BEE8C_jp, UNKNOWN);
u32 gMovieLastFrame DISC_INIT(gMovieLastFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800BEE94_jp[0x14] DISC_INIT(D_800BEE94_jp, UNKNOWN);
s32 gDebugXaIndex DISC_INIT(gDebugXaIndex, STATE);
/* Type not known: no C reads it. */
u8 D_800BEEAC_jp[0x14] DISC_INIT(D_800BEEAC_jp, UNKNOWN);
s32 gDmSteps[4] DISC_INIT(gDmSteps, STATE);
/* Type not known: no C reads it. */
u8 D_800BEED0_jp[0x28] DISC_INIT(D_800BEED0_jp, UNKNOWN);
DlgWork gDlgWork DISC_INIT(gDlgWork, STATE);
/* Type not known: no C reads it. */
u8 D_800BEF1C_jp[4] DISC_INIT(D_800BEF1C_jp, UNKNOWN);
NameCursor gNameEntryCursor DISC_INIT(gNameEntryCursor, STATE);
u8 gUnused_StubIndex DISC_INIT(gUnused_StubIndex, STATE);
/* Type not known: no C reads it. */
u8 D_800BEF34_jp[4] DISC_INIT(D_800BEF34_jp, UNKNOWN);
MovieWork gMovie DISC_INIT(gMovie, STATE);
s32 gMovieDone DISC_INIT(gMovieDone, STATE);
/* Type not known: no C reads it. */
u8 D_800BEF74_jp[4] DISC_INIT(D_800BEF74_jp, UNKNOWN);
s32 gPlayerNameSums[2] DISC_INIT(gPlayerNameSums, STATE);
NameString gPlayerNameString DISC_INIT(gPlayerNameString, STATE);
/* Type not known: no C reads it. */
u8 D_800BEF94_jp[4] DISC_INIT(D_800BEF94_jp, UNKNOWN);
s16 gPlayerNameCodes[NAME_CODES] DISC_INIT(gPlayerNameCodes, STATE);
s32 gNewGameQuestionState[2] DISC_INIT(gNewGameQuestionState, STATE);
/* Type not known: no C reads it. */
u8 D_800BEFB0_jp[0x68] DISC_INIT(D_800BEFB0_jp, UNKNOWN);
MovieDispEnv gMovieDispEnv DISC_INIT(gMovieDispEnv, STATE);
/* Type not known: no C reads it. */
u8 D_800BF02C_jp[0xC] DISC_INIT(D_800BF02C_jp, UNKNOWN);
s32 gNewGameCardResult DISC_INIT(gNewGameCardResult, STATE);
/* Type not known: no C reads it. */
u8 D_800BF03C_jp[0x14] DISC_INIT(D_800BF03C_jp, UNKNOWN);
s32 gDmVars[15] DISC_INIT(gDmVars, STATE);
#else
s32 gTitleGlowFrame DISC_INIT(gTitleGlowFrame, STATE);
s32 gNewGameChoice DISC_INIT(gNewGameChoice, STATE);
/* Type not known: no C reads it. */
u8 D_800C2550[8] DISC_INIT(D_800C2550, UNKNOWN);
s32 gLoadGameMessage[LOAD_MESSAGE_LEN] DISC_INIT(gLoadGameMessage, STATE);
s32 gLoadGameDrawStep DISC_INIT(gLoadGameDrawStep, STATE);
s32 gLoadGameReadRetried DISC_INIT(gLoadGameReadRetried, STATE);
s32 gLoadGamePollCount DISC_INIT(gLoadGamePollCount, STATE);
/* Type not known: no C reads it. */
u8 D_800C2574[0x14] DISC_INIT(D_800C2574, UNKNOWN);
s32 gDebugXaIndex DISC_INIT(gDebugXaIndex, STATE);
/* Type not known: no C reads it. */
u8 D_800C258C[0x14] DISC_INIT(D_800C258C, UNKNOWN);
s32 gDmSteps[4] DISC_INIT(gDmSteps, STATE);
/* Type not known: no C reads it. */
u8 D_800C25B0[0xA0] DISC_INIT(D_800C25B0, UNKNOWN);
s32 gTitleCancelled DISC_INIT(gTitleCancelled, STATE);
/* Type not known: no C reads it. */
u8 D_800C2654[4] DISC_INIT(D_800C2654, UNKNOWN);
DlgWork gDlgWork DISC_INIT(gDlgWork, STATE);
/* Type not known: no C reads it. */
u8 D_800C267C[4] DISC_INIT(D_800C267C, UNKNOWN);
NameCursor gNameEntryCursor DISC_INIT(gNameEntryCursor, STATE);
s32 gPlayerNameSums[2] DISC_INIT(gPlayerNameSums, STATE);
NameString gPlayerNameString DISC_INIT(gPlayerNameString, STATE);
s16 gPlayerNameCodes[NAME_CODES] DISC_INIT(gPlayerNameCodes, STATE);
s32 gNewGameQuestionState[2] DISC_INIT(gNewGameQuestionState, STATE);
/* Type not known: no C reads it. */
u8 D_800C26E0[0x10] DISC_INIT(D_800C26E0, UNKNOWN);
s32 gNewGameCardResult DISC_INIT(gNewGameCardResult, STATE);
/* Type not known: no C reads it. */
u8 D_800C26F4[0x14] DISC_INIT(D_800C26F4, UNKNOWN);
s32 gDmVars[15] DISC_INIT(gDmVars, STATE);
/* Type not known: no C reads it. */
u8 D_800C2744[4] DISC_INIT(D_800C2744, UNKNOWN);
s16 gPrologueStep DISC_INIT(gPrologueStep, STATE);
s32 gPrologueHoldFrames DISC_INIT(gPrologueHoldFrames, STATE);
/* Type not known: no C reads it. */
u8 D_800C2750[8] DISC_INIT(D_800C2750, UNKNOWN);
PrologueSprite gPrologueSprites[5] DISC_INIT(gPrologueSprites, STATE);
s16 gPrologueFrontY DISC_INIT(gPrologueFrontY, STATE);
s16 gPrologueZoom DISC_INIT(gPrologueZoom, STATE);
/* Type not known: no C reads it. */
u8 D_800C2810[8] DISC_INIT(D_800C2810, UNKNOWN);
s16 gPrologueRowY[PROLOGUE_ROWS] DISC_INIT(gPrologueRowY, STATE);
/* Type not known: no C reads it. */
u8 D_800C283C[0xC] DISC_INIT(D_800C283C, UNKNOWN);
s16 gPrologueRowLight[PROLOGUE_ROWS] DISC_INIT(gPrologueRowLight, STATE);
s32 gPrologueTimer DISC_INIT(gPrologueTimer, STATE);
s32 gPrologueFrontScroll DISC_INIT(gPrologueFrontScroll, STATE);
s32 gPrologueScroll DISC_INIT(gPrologueScroll, STATE);
u32 gMovieLastFrame DISC_INIT(gMovieLastFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800C287C[2] DISC_INIT(D_800C287C, UNKNOWN);
u8 gUnused_StubIndex DISC_INIT(gUnused_StubIndex, STATE);
MovieWork gMovie DISC_INIT(gMovie, STATE);
s32 gMovieDone DISC_INIT(gMovieDone, STATE);
/* Type not known: no C reads it. */
u8 D_800C28BC[0x64] DISC_INIT(D_800C28BC, UNKNOWN);
MovieDispEnv gMovieDispEnv DISC_INIT(gMovieDispEnv, STATE);
#endif

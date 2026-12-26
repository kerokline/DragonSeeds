/* The work variables of JOB/VS.X:
   US 0x800EB870-0x800FBA34, JP 0x800E9928-0x800F9AF0. The order is not
   the same on the two discs.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data_work.h"
#include "disc_data.h"

#ifdef VERSION_JP
s16 D_800EB870[2] DISC_INIT(D_800EB870, STATE);
s32 gFlashStep DISC_INIT(gFlashStep, STATE);
s16 gFxDone[30][2] DISC_INIT(gFxDone, STATE);
s32 gFlashMode DISC_INIT(gFlashMode, STATE);
u16 *gReflectBurstFaces DISC_INIT(gReflectBurstFaces, STATE);
u16 *gFxReadPtr DISC_INIT(gFxReadPtr, STATE);
/* Type not known: no C reads it. */
u8 D_800E99B4_jp[4] DISC_INIT(D_800E99B4_jp, UNKNOWN);
SVECTOR gFxVerts[100] DISC_INIT(gFxVerts, MODEL);
s16 gFireShotSteps[2][50] DISC_INIT(gFireShotSteps, STATE);
s16 D_800EBCE0[2][10] DISC_INIT(D_800EBCE0, STATE);
SVECTOR gReflectBurstVerts[32] DISC_INIT(gReflectBurstVerts, MODEL);
s16 gFireShotAnglesX[2][40] DISC_INIT(gFireShotAnglesX, STATE);
s16 gFxReflectFrame[2] DISC_INIT(gFxReflectFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800E9F6C_jp[4] DISC_INIT(D_800E9F6C_jp, UNKNOWN);
s32 gFighterPartCounts[2] DISC_INIT(gFighterPartCounts, STATE);
/* Type not known: no C reads it. */
u8 D_800E9F78_jp[4] DISC_INIT(D_800E9F78_jp, UNKNOWN);
s16 gAquaShotReturnFrame[2] DISC_INIT(gAquaShotReturnFrame, STATE);
UvList gFxUvList[20] DISC_INIT(gFxUvList, STATE);
s16 gFxUvSingle[10] DISC_INIT(gFxUvSingle, STATE);
s16 gStormShotReturnFrame[2] DISC_INIT(gStormShotReturnFrame, STATE);
s16 gChargeLargeFaceCount DISC_INIT(gChargeLargeFaceCount, STATE);
s16 gChargeMediumFaceCount DISC_INIT(gChargeMediumFaceCount, STATE);
s16 gChargeLargeVertCount DISC_INIT(gChargeLargeVertCount, STATE);
s16 gVirtualBattle DISC_INIT(gVirtualBattle, STATE);
/* Type not known: no C reads it. */
u8 D_800EA130_jp[4] DISC_INIT(D_800EA130_jp, UNKNOWN);
s16 gChargeMediumVertCount DISC_INIT(gChargeMediumVertCount, STATE);
s16 gAquaShotAnglesY[2][24] DISC_INIT(gAquaShotAnglesY, STATE);
s32 gEffectPartCount DISC_INIT(gEffectPartCount, STATE);
/* Type not known: no C reads it. */
u8 D_800EA19C_jp[4] DISC_INIT(D_800EA19C_jp, UNKNOWN);
s32 gPendingDamage[2] DISC_INIT(gPendingDamage, STATE);
s16 gFxAction[6][2] DISC_INIT(gFxAction, STATE);
/* Type not known: no C reads it. */
u8 D_800EA1C0_jp[8] DISC_INIT(D_800EA1C0_jp, UNKNOWN);
POLY_FT4 *gReflectBurstPrims[4] DISC_INIT(gReflectBurstPrims, MODEL);
s16 gFxType[2] DISC_INIT(gFxType, STATE);
s16 gFxFrame[2] DISC_INIT(gFxFrame, STATE);
s16 gFxActionPrev[6][2] DISC_INIT(gFxActionPrev, STATE);
s32 gCamOrbitMotion DISC_INIT(gCamOrbitMotion, STATE);
/* Type not known: no C reads it. */
u8 D_800EA1FC_jp[4] DISC_INIT(D_800EA1FC_jp, UNKNOWN);
s16 gWaitPartAges[2][50] DISC_INIT(gWaitPartAges, STATE);
s16 gStrikeDepth[2] DISC_INIT(gStrikeDepth, STATE);
u16 *gReflectStormFaces DISC_INIT(gReflectStormFaces, STATE);
SVECTOR gAquaShotPos[2] DISC_INIT(gAquaShotPos, STATE);
s16 gHitBurstFrame[2] DISC_INIT(gHitBurstFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EA2E4_jp[4] DISC_INIT(D_800EA2E4_jp, UNKNOWN);
s16 gChargeRingTurns[2][16] DISC_INIT(gChargeRingTurns, STATE);
u16 D_800EC240 DISC_INIT(D_800EC240, STATE);
/* Type not known: no C reads it. */
u8 D_800EA32C_jp[4] DISC_INIT(D_800EA32C_jp, UNKNOWN);
SVECTOR gStormShotPos[2] DISC_INIT(gStormShotPos, STATE);
s16 gStormShotSteps[2][50] DISC_INIT(gStormShotSteps, STATE);
s16 gChargeRingMinRadius DISC_INIT(gChargeRingMinRadius, STATE);
s16 gFxBufferSet DISC_INIT(gFxBufferSet, STATE);
/* Type not known: no C reads it. */
u8 D_800EA40C_jp[4] DISC_INIT(D_800EA40C_jp, UNKNOWN);
VECTOR gCamOrbitOffset DISC_INIT(gCamOrbitOffset, STATE);
s16 D_800EC328[2][20] DISC_INIT(D_800EC328, STATE);
s16 gWaitPartSpeedX[2][50] DISC_INIT(gWaitPartSpeedX, STATE);
SVECTOR gReflectStormVerts[32] DISC_INIT(gReflectStormVerts, MODEL);
s16 gWaitPartSpeedY[2][50] DISC_INIT(gWaitPartSpeedY, STATE);
s16 gWaitPartSpeedZ[2][50] DISC_INIT(gWaitPartSpeedZ, STATE);
SVECTOR gStrikePos[2] DISC_INIT(gStrikePos, STATE);
s32 gEvadeState DISC_INIT(gEvadeState, MODE);
s16 gStrikeTargetX[2] DISC_INIT(gStrikeTargetX, STATE);
s16 gStrikeTargetY[2] DISC_INIT(gStrikeTargetY, STATE);
s16 gStrikeTargetZ[2] DISC_INIT(gStrikeTargetZ, STATE);
s16 gStrikeAimOffsetX[2] DISC_INIT(gStrikeAimOffsetX, STATE);
void *gFxCurPrim DISC_INIT(gFxCurPrim, STATE);
s16 gShotReturnFrame[2] DISC_INIT(gShotReturnFrame, STATE);
s32 gFlashLevel DISC_INIT(gFlashLevel, STATE);
/* Type not known: no C reads it. */
u8 D_800EA7F8_jp[8] DISC_INIT(D_800EA7F8_jp, UNKNOWN);
s16 gFxActionDone[6][2] DISC_INIT(gFxActionDone, STATE);
/* Type not known: no C reads it. */
u8 D_800EA818_jp[0x28] DISC_INIT(D_800EA818_jp, UNKNOWN);
s16 gStormShotAnglesY[2][24] DISC_INIT(gStormShotAnglesY, STATE);
s32 gCommands[2][2] DISC_INIT(gCommands, STATE);
s16 D_800EC798[2][24] DISC_INIT(D_800EC798, STATE);
s32 gBattleRound DISC_INIT(gBattleRound, STATE);
/* Type not known: no C reads it. */
u8 D_800EA914_jp[4] DISC_INIT(D_800EA914_jp, UNKNOWN);
POLY_FT4 *gWaitPartPrims[4] DISC_INIT(gWaitPartPrims, MODEL);
POLY_FT4 *gHitBurstPrims[4][8] DISC_INIT(gHitBurstPrims, MODEL);
u16 gFxHitScale[2] DISC_INIT(gFxHitScale, STATE);
s16 gFxSeq[2] DISC_INIT(gFxSeq, STATE);
/* Type not known: no C reads it. */
u8 D_800EA9B0_jp[8] DISC_INIT(D_800EA9B0_jp, UNKNOWN);
s16 gFireShotAnglesY[2][40] DISC_INIT(gFireShotAnglesY, STATE);
s16 gAquaShotMediumSteps[2][24] DISC_INIT(gAquaShotMediumSteps, STATE);
u16 *gChargeLargeFaces DISC_INIT(gChargeLargeFaces, STATE);
/* Type not known: no C reads it. */
u8 D_800EAABC_jp[4] DISC_INIT(D_800EAABC_jp, UNKNOWN);
CamSwing gCamSwing DISC_INIT(gCamSwing, STATE);
s16 gAquaShotAnglesX[2][24] DISC_INIT(gAquaShotAnglesX, STATE);
s32 gCommandInput[2][2] DISC_INIT(gCommandInput, STATE);
POLY_FT4 *gReflectStormPrims[4] DISC_INIT(gReflectStormPrims, MODEL);
s16 gWaitFrame[2] DISC_INIT(gWaitFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EAB54_jp[4] DISC_INIT(D_800EAB54_jp, UNKNOWN);
POLY_FT4 *gChargeRingPrims[4] DISC_INIT(gChargeRingPrims, MODEL);
s32 gDemoFrame DISC_INIT(gDemoFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EAB6C_jp[4] DISC_INIT(D_800EAB6C_jp, UNKNOWN);
POLY_FT4 *gChargeRayPrims[4] DISC_INIT(gChargeRayPrims, MODEL);
s16 gStormArcPicture DISC_INIT(gStormArcPicture, STATE);
u16 *gChargeMediumFaces DISC_INIT(gChargeMediumFaces, STATE);
Vibration gVibration[2] DISC_INIT(gVibration, STATE);
s16 gShotLength[2] DISC_INIT(gShotLength, STATE);
/* Type not known: no C reads it. */
u8 D_800EAB9C_jp[4] DISC_INIT(D_800EAB9C_jp, UNKNOWN);
SVECTOR gChargeLargeVerts[32] DISC_INIT(gChargeLargeVerts, MODEL);
s16 gStrikeFrame[2] DISC_INIT(gStrikeFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EACA4_jp[4] DISC_INIT(D_800EACA4_jp, UNKNOWN);
s16 gChargeRingSteps[2][16] DISC_INIT(gChargeRingSteps, STATE);
FighterAnim gFighterAnim[2] DISC_INIT(gFighterAnim, STATE);
POLY_FT4 *gStrikeSparkPrims[4][4] DISC_INIT(gStrikeSparkPrims, MODEL);
s16 gStrikeLength DISC_INIT(gStrikeLength, STATE);
u16 gShotMediumPictureCount DISC_INIT(gShotMediumPictureCount, STATE);
s16 gHitBurstPictureCount DISC_INIT(gHitBurstPictureCount, STATE);
CamOrbit gCamOrbit DISC_INIT(gCamOrbit, STATE);
s16 gStrikeTrailCount DISC_INIT(gStrikeTrailCount, STATE);
/* Type not known: no C reads it. */
u8 D_800EAD6C_jp[4] DISC_INIT(D_800EAD6C_jp, UNKNOWN);
u16 gWaitPartX[2][50] DISC_INIT(gWaitPartX, STATE);
u16 gWaitPartY[2][50] DISC_INIT(gWaitPartY, STATE);
u16 gWaitPartZ[2][50] DISC_INIT(gWaitPartZ, STATE);
SVECTOR gChargeMediumVerts[32] DISC_INIT(gChargeMediumVerts, MODEL);
s16 gFxSizeClass[2] DISC_INIT(gFxSizeClass, STATE);
/* Type not known: no C reads it. */
u8 D_800EB0CC_jp[4] DISC_INIT(D_800EB0CC_jp, UNKNOWN);
s16 D_800ECF38[2][16] DISC_INIT(D_800ECF38, STATE);
s16 gFxChargeTimer[2] DISC_INIT(gFxChargeTimer, STATE);
/* Type not known: no C reads it. */
u8 D_800EB114_jp[4] DISC_INIT(D_800EB114_jp, UNKNOWN);
SVECTOR gFireShotPos[2] DISC_INIT(gFireShotPos, STATE);
s32 D_800EDBF0 DISC_INIT(D_800EDBF0, STATE);
s32 gModelPartCount DISC_INIT(gModelPartCount, STATE);
s32 D_800EDBF8 DISC_INIT(D_800EDBF8, STATE);
s32 gFxSeqFighter DISC_INIT(gFxSeqFighter, STATE);
s32 gBattleFlags DISC_INIT(gBattleFlags, STATE);
/* Type not known: no C reads it. */
u8 D_800EB13C_jp[4] DISC_INIT(D_800EB13C_jp, UNKNOWN);
LogRow gRoundLog[100] DISC_INIT(gRoundLog, STATE);
void (*gCurCommandFunc)(void) DISC_INIT(gCurCommandFunc, STATE);
/* Type not known: no C reads it. */
u8 D_800EB5F4_jp[4] DISC_INIT(D_800EB5F4_jp, UNKNOWN);
s16 gAiSettings[3] DISC_INIT(gAiSettings, STATE);
/* Type not known: no C reads it. */
u16 D_800EB5FE_jp DISC_INIT(D_800EB5FE_jp, UNKNOWN);
s16 gReflectBurstVertCount DISC_INIT(gReflectBurstVertCount, STATE);
void (*gFxSeqFunc)(void) DISC_INIT(gFxSeqFunc, STATE);
POLY_FT4 *gStormArcPrims[4][5] DISC_INIT(gStormArcPrims, MODEL);
s32 gRoundLogIndex DISC_INIT(gRoundLogIndex, STATE);
void (*gCurEndFunc)(void) DISC_INIT(gCurEndFunc, STATE);
/* Type not known: no C reads it. */
u8 D_800EB660_jp[0x20] DISC_INIT(D_800EB660_jp, UNKNOWN);
POLY_GT4 *gChargeLargePrims[4] DISC_INIT(gChargeLargePrims, MODEL);
s32 gBattleOptions[5] DISC_INIT(gBattleOptions, STATE);
void (*gCurEvadeFunc)(void) DISC_INIT(gCurEvadeFunc, STATE);
s16 gAquaShotReturning[2] DISC_INIT(gAquaShotReturning, STATE);
s16 gAquaShotFrame[2] DISC_INIT(gAquaShotFrame, STATE);
POLY_FT4 *gShotMediumPrims[4] DISC_INIT(gShotMediumPrims, MODEL);
SVECTOR gShotModelRot DISC_INIT(gShotModelRot, STATE);
SVECTOR gFxRot DISC_INIT(gFxRot, STATE);
SVECTOR gStrikeImpactSpeeds[2][50] DISC_INIT(gStrikeImpactSpeeds, STATE);
s16 gStormShotMediumSteps[2][24] DISC_INIT(gStormShotMediumSteps, STATE);
s16 gFxCritical[2] DISC_INIT(gFxCritical, STATE);
/* Type not known: no C reads it. */
u8 D_800EBA54_jp[4] DISC_INIT(D_800EBA54_jp, UNKNOWN);
POLY_FT4 gArenaBackPrims[2][5] DISC_INIT(gArenaBackPrims, MODEL);
s16 gAquaShotSteps[2][50] DISC_INIT(gAquaShotSteps, STATE);
s16 gStormArcPhases[2][15] DISC_INIT(gStormArcPhases, STATE);
s16 gStormShotReturning[2] DISC_INIT(gStormShotReturning, STATE);
s16 gStormShotAnglesX[2][24] DISC_INIT(gStormShotAnglesX, STATE);
s16 D_800ED520[2][24] DISC_INIT(D_800ED520, STATE);
s16 gStormShotFrame[2] DISC_INIT(gStormShotFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EBDB4_jp[4] DISC_INIT(D_800EBDB4_jp, UNKNOWN);
POLY_FT4 *gStrikeTrailSmallPrims[4] DISC_INIT(gStrikeTrailSmallPrims, MODEL);
s16 gStormArcAngles[2][15] DISC_INIT(gStormArcAngles, STATE);
/* Type not known: no C reads it. */
u8 D_800EBE04_jp[4] DISC_INIT(D_800EBE04_jp, UNKNOWN);
POLY_FT4 gArenaNearPrims[2][10] DISC_INIT(gArenaNearPrims, MODEL);
s32 gCommandUser DISC_INIT(gCommandUser, STATE);
/* Type not known: no C reads it. */
u8 D_800EC12C_jp[4] DISC_INIT(D_800EC12C_jp, UNKNOWN);
FighterStats gFighterStats[2] DISC_INIT(gFighterStats, STATE);
s16 D_800ED5D8[2][24] DISC_INIT(D_800ED5D8, STATE);
POLY_GT4 *gChargeMediumPrims[4] DISC_INIT(gChargeMediumPrims, MODEL);
/* Type not known: no C reads it. */
u8 D_800EC220_jp[8] DISC_INIT(D_800EC220_jp, UNKNOWN);
SVECTOR gArenaVert DISC_INIT(gArenaVert, STATE);
/* Type not known: no C reads it. */
u8 D_800EC230_jp[0x18] DISC_INIT(D_800EC230_jp, UNKNOWN);
DVECTOR gArenaPoints[22][22] DISC_INIT(gArenaPoints, MODEL);
s16 gAquaShotLength[2] DISC_INIT(gAquaShotLength, STATE);
s32 gBattleTurn DISC_INIT(gBattleTurn, STATE);
s16 gStormShotLength[2] DISC_INIT(gStormShotLength, STATE);
/* Type not known: no C reads it. */
u8 D_800EC9E4_jp[4] DISC_INIT(D_800EC9E4_jp, UNKNOWN);
SVECTOR gAquaShotStartPos[2] DISC_INIT(gAquaShotStartPos, STATE);
s16 gShotReturnHitFrame[2] DISC_INIT(gShotReturnHitFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EC9FC_jp[4] DISC_INIT(D_800EC9FC_jp, UNKNOWN);
FighterStatus gFighterStatus[2] DISC_INIT(gFighterStatus, STATE);
/* Type not known: no C reads it. */
u8 D_800ECA48_jp[8] DISC_INIT(D_800ECA48_jp, UNKNOWN);
s16 gReflectBurstFaceCount DISC_INIT(gReflectBurstFaceCount, STATE);
/* Type not known: no C reads it. */
u8 D_800ECA54_jp[4] DISC_INIT(D_800ECA54_jp, UNKNOWN);
SVECTOR gStormShotStartPos[2] DISC_INIT(gStormShotStartPos, STATE);
s16 gShotHitFrame[2] DISC_INIT(gShotHitFrame, STATE);
s16 gAiMood[2] DISC_INIT(gAiMood, STATE);
s16 gShotFrame[2] DISC_INIT(gShotFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800ECA74_jp[4] DISC_INIT(D_800ECA74_jp, UNKNOWN);
SVECTOR gStrikeStartPos[2] DISC_INIT(gStrikeStartPos, STATE);
POLY_FT4 *gStrikeTrailLargePrims[4] DISC_INIT(gStrikeTrailLargePrims, MODEL);
s32 gCamLastArenaYaw DISC_INIT(gCamLastArenaYaw, STATE);
/* Type not known: no C reads it. */
u8 D_800ECA9C_jp[4] DISC_INIT(D_800ECA9C_jp, UNKNOWN);
s16 gFxOn[30][2] DISC_INIT(gFxOn, STATE);
s16 gHitBurstPartCount DISC_INIT(gHitBurstPartCount, STATE);
/* Type not known: no C reads it. */
u8 D_800ECB1C_jp[4] DISC_INIT(D_800ECB1C_jp, UNKNOWN);
GsDOBJ2 gFighterModels[2][20] DISC_INIT(gFighterModels, MODEL);
ClipArea gHorizonClipPrims[2] DISC_INIT(gHorizonClipPrims, STATE);
/* Type not known: no C reads it. */
u8 D_800ECDB8_jp[4] DISC_INIT(D_800ECDB8_jp, UNKNOWN);
s32 gCamMode DISC_INIT(gCamMode, MODE);
POLY_FT4 *gFireShotPrims[4][2] DISC_INIT(gFireShotPrims, MODEL);
POLY_GT4 *gFireShotCorePrims[4] DISC_INIT(gFireShotCorePrims, MODEL);
void (*gCurPhaseFunc)(void) DISC_INIT(gCurPhaseFunc, STATE);
/* Type not known: no C reads it. */
u8 D_800ECDF4_jp[4] DISC_INIT(D_800ECDF4_jp, UNKNOWN);
POLY_FT4 *gStormShotPrims[4][2] DISC_INIT(gStormShotPrims, MODEL);
s16 gReflectStormVertCount DISC_INIT(gReflectStormVertCount, STATE);
s16 D_800ED772 DISC_INIT(D_800ED772, STATE);
s16 gReflectBurstFrame[2] DISC_INIT(gReflectBurstFrame, STATE);
POLY_FT4 *gAquaShotPrims[4][2] DISC_INIT(gAquaShotPrims, MODEL);
s16 gFireShotCoreStep DISC_INIT(gFireShotCoreStep, STATE);
/* Type not known: no C reads it. */
u8 D_800ECE44_jp[4] DISC_INIT(D_800ECE44_jp, UNKNOWN);
Rect gClipRect DISC_INIT(gClipRect, STATE);
s32 gArenaDepthCues[22][22] DISC_INIT(gArenaDepthCues, MODEL);
s32 gCommandTarget DISC_INIT(gCommandTarget, STATE);
/* Type not known: no C reads it. */
u8 D_800ED5E4_jp[4] DISC_INIT(D_800ED5E4_jp, UNKNOWN);
POLY_FT4 *gChargeGlowPrims[4] DISC_INIT(gChargeGlowPrims, MODEL);
s32 gSeRequest[2] DISC_INIT(gSeRequest, STATE);
SVECTOR gStrikeImpactPositions[2][50] DISC_INIT(gStrikeImpactPositions, STATE);
s16 gStrikeImpactFrame[2] DISC_INIT(gStrikeImpactFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800ED924_jp[0xC] DISC_INIT(D_800ED924_jp, UNKNOWN);
GsCOORDINATE2 gFighterEffectCoords[2][20] DISC_INIT(gFighterEffectCoords, MODEL);
s16 gWaitGroupCount[2] DISC_INIT(gWaitGroupCount, STATE);
s32 gBattlePhase DISC_INIT(gBattlePhase, MODE);
GsCOORDINATE2 gArenaFloorCoord DISC_INIT(gArenaFloorCoord, MODEL);
/* Type not known: no C reads it. */
u8 D_800EE608_jp[4] DISC_INIT(D_800EE608_jp, UNKNOWN);
s16 gAquaShotReturnHitFrame[2] DISC_INIT(gAquaShotReturnHitFrame, STATE);
SVECTOR D_800F0578[2][20] DISC_INIT(D_800F0578, MODEL);
POLY_GT4 gArenaFloorPrims[2][441] DISC_INIT(gArenaFloorPrims, MODEL);
s16 gStormShotReturnHitFrame[2] DISC_INIT(gStormShotReturnHitFrame, STATE);
s16 gWaitGroupMax[2] DISC_INIT(gWaitGroupMax, STATE);
s16 gAquaShotHitFrame[2] DISC_INIT(gAquaShotHitFrame, STATE);
s16 gStormShotHitFrame[2] DISC_INIT(gStormShotHitFrame, STATE);
s32 gArenaId DISC_INIT(gArenaId, STATE);
/* Type not known: no C reads it. */
u8 D_800F9A8C_jp[4] DISC_INIT(D_800F9A8C_jp, UNKNOWN);
ClipArea gScreenClipPrims[2] DISC_INIT(gScreenClipPrims, STATE);
SVECTOR gArenaFloorRot DISC_INIT(gArenaFloorRot, STATE);
s16 gReflectStormFaceCount DISC_INIT(gReflectStormFaceCount, STATE);
u16 D_800EDAFA DISC_INIT(D_800EDAFA, STATE);
u16 D_800EDAFC DISC_INIT(D_800EDAFC, STATE);
s16 gShotReturning[2] DISC_INIT(gShotReturning, STATE);
/* Type not known: no C reads it. */
u8 D_800F9ABC_jp[4] DISC_INIT(D_800F9ABC_jp, UNKNOWN);
ViewLine gCamLine DISC_INIT(gCamLine, STATE);
/* Type not known: no C reads it. */
u8 D_800F9AD8_jp[8] DISC_INIT(D_800F9AD8_jp, UNKNOWN);
SVECTOR gShotStartPos[2] DISC_INIT(gShotStartPos, STATE);
#else
s16 D_800EB870[2] DISC_INIT(D_800EB870, STATE);
/* Type not known: no C reads it. */
u8 D_800EB874[4] DISC_INIT(D_800EB874, UNKNOWN);
s16 gFxDone[30][2] DISC_INIT(gFxDone, STATE);
u16 *gReflectBurstFaces DISC_INIT(gReflectBurstFaces, STATE);
u16 *gFxReadPtr DISC_INIT(gFxReadPtr, STATE);
SVECTOR gFxVerts[100] DISC_INIT(gFxVerts, MODEL);
s16 gFireShotSteps[2][50] DISC_INIT(gFireShotSteps, STATE);
s16 D_800EBCE0[2][10] DISC_INIT(D_800EBCE0, STATE);
SVECTOR gReflectBurstVerts[32] DISC_INIT(gReflectBurstVerts, MODEL);
s16 gFireShotAnglesX[2][40] DISC_INIT(gFireShotAnglesX, STATE);
s16 gFxReflectFrame[2] DISC_INIT(gFxReflectFrame, STATE);
s16 gAquaShotReturnFrame[2] DISC_INIT(gAquaShotReturnFrame, STATE);
UvList gFxUvList[20] DISC_INIT(gFxUvList, STATE);
s16 gFxUvSingle[10] DISC_INIT(gFxUvSingle, STATE);
s16 gStormShotReturnFrame[2] DISC_INIT(gStormShotReturnFrame, STATE);
s16 gChargeLargeFaceCount DISC_INIT(gChargeLargeFaceCount, STATE);
s16 gChargeMediumFaceCount DISC_INIT(gChargeMediumFaceCount, STATE);
s16 gChargeLargeVertCount DISC_INIT(gChargeLargeVertCount, STATE);
s16 gVirtualBattle DISC_INIT(gVirtualBattle, STATE);
s16 gChargeMediumVertCount DISC_INIT(gChargeMediumVertCount, STATE);
/* Type not known: no C reads it. */
u8 D_800EC064[4] DISC_INIT(D_800EC064, UNKNOWN);
s16 gAquaShotAnglesY[2][24] DISC_INIT(gAquaShotAnglesY, STATE);
s16 gFxAction[6][2] DISC_INIT(gFxAction, STATE);
/* Type not known: no C reads it. */
u8 D_800EC0E0[8] DISC_INIT(D_800EC0E0, UNKNOWN);
POLY_FT4 *gReflectBurstPrims[4] DISC_INIT(gReflectBurstPrims, MODEL);
s16 gFxType[2] DISC_INIT(gFxType, STATE);
s16 gFxFrame[2] DISC_INIT(gFxFrame, STATE);
s16 gFxActionPrev[6][2] DISC_INIT(gFxActionPrev, STATE);
s16 gWaitPartAges[2][50] DISC_INIT(gWaitPartAges, STATE);
s16 gStrikeDepth[2] DISC_INIT(gStrikeDepth, STATE);
u16 *gReflectStormFaces DISC_INIT(gReflectStormFaces, STATE);
SVECTOR gAquaShotPos[2] DISC_INIT(gAquaShotPos, STATE);
s16 gHitBurstFrame[2] DISC_INIT(gHitBurstFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EC1FC[4] DISC_INIT(D_800EC1FC, UNKNOWN);
s16 gChargeRingTurns[2][16] DISC_INIT(gChargeRingTurns, STATE);
u16 D_800EC240 DISC_INIT(D_800EC240, STATE);
/* Type not known: no C reads it. */
u8 D_800EC244[4] DISC_INIT(D_800EC244, UNKNOWN);
SVECTOR gStormShotPos[2] DISC_INIT(gStormShotPos, STATE);
s16 gStormShotSteps[2][50] DISC_INIT(gStormShotSteps, STATE);
s16 gChargeRingMinRadius DISC_INIT(gChargeRingMinRadius, STATE);
s16 gFxBufferSet DISC_INIT(gFxBufferSet, STATE);
/* Type not known: no C reads it. */
u8 D_800EC324[4] DISC_INIT(D_800EC324, UNKNOWN);
s16 D_800EC328[2][20] DISC_INIT(D_800EC328, STATE);
s16 gWaitPartSpeedX[2][50] DISC_INIT(gWaitPartSpeedX, STATE);
SVECTOR gReflectStormVerts[32] DISC_INIT(gReflectStormVerts, MODEL);
s16 gWaitPartSpeedY[2][50] DISC_INIT(gWaitPartSpeedY, STATE);
s16 gWaitPartSpeedZ[2][50] DISC_INIT(gWaitPartSpeedZ, STATE);
SVECTOR gStrikePos[2] DISC_INIT(gStrikePos, STATE);
s16 gStrikeTargetX[2] DISC_INIT(gStrikeTargetX, STATE);
s16 gStrikeTargetY[2] DISC_INIT(gStrikeTargetY, STATE);
s16 gStrikeTargetZ[2] DISC_INIT(gStrikeTargetZ, STATE);
s16 gStrikeAimOffsetX[2] DISC_INIT(gStrikeAimOffsetX, STATE);
void *gFxCurPrim DISC_INIT(gFxCurPrim, STATE);
s16 gShotReturnFrame[2] DISC_INIT(gShotReturnFrame, STATE);
s16 gFxActionDone[6][2] DISC_INIT(gFxActionDone, STATE);
/* Type not known: no C reads it. */
u8 D_800EC710[0x28] DISC_INIT(D_800EC710, UNKNOWN);
s16 gStormShotAnglesY[2][24] DISC_INIT(gStormShotAnglesY, STATE);
s16 D_800EC798[2][24] DISC_INIT(D_800EC798, STATE);
POLY_FT4 *gWaitPartPrims[4] DISC_INIT(gWaitPartPrims, MODEL);
POLY_FT4 *gHitBurstPrims[4][8] DISC_INIT(gHitBurstPrims, MODEL);
u16 gFxHitScale[2] DISC_INIT(gFxHitScale, STATE);
/* Type not known: no C reads it. */
u8 D_800EC88C[0xC] DISC_INIT(D_800EC88C, UNKNOWN);
s16 gFireShotAnglesY[2][40] DISC_INIT(gFireShotAnglesY, STATE);
s16 gAquaShotMediumSteps[2][24] DISC_INIT(gAquaShotMediumSteps, STATE);
u16 *gChargeLargeFaces DISC_INIT(gChargeLargeFaces, STATE);
/* Type not known: no C reads it. */
u8 D_800EC99C[4] DISC_INIT(D_800EC99C, UNKNOWN);
s16 gAquaShotAnglesX[2][24] DISC_INIT(gAquaShotAnglesX, STATE);
POLY_FT4 *gReflectStormPrims[4] DISC_INIT(gReflectStormPrims, MODEL);
s16 gWaitFrame[2] DISC_INIT(gWaitFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800ECA14[4] DISC_INIT(D_800ECA14, UNKNOWN);
POLY_FT4 *gChargeRingPrims[4] DISC_INIT(gChargeRingPrims, MODEL);
POLY_FT4 *gChargeRayPrims[4] DISC_INIT(gChargeRayPrims, MODEL);
s16 gStormArcPicture DISC_INIT(gStormArcPicture, STATE);
u16 *gChargeMediumFaces DISC_INIT(gChargeMediumFaces, STATE);
s16 gShotLength[2] DISC_INIT(gShotLength, STATE);
/* Type not known: no C reads it. */
u8 D_800ECA44[4] DISC_INIT(D_800ECA44, UNKNOWN);
SVECTOR gChargeLargeVerts[32] DISC_INIT(gChargeLargeVerts, MODEL);
s16 gStrikeFrame[2] DISC_INIT(gStrikeFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800ECB4C[4] DISC_INIT(D_800ECB4C, UNKNOWN);
s16 gChargeRingSteps[2][16] DISC_INIT(gChargeRingSteps, STATE);
POLY_FT4 *gStrikeSparkPrims[4][4] DISC_INIT(gStrikeSparkPrims, MODEL);
s16 gStrikeLength DISC_INIT(gStrikeLength, STATE);
u16 gShotMediumPictureCount DISC_INIT(gShotMediumPictureCount, STATE);
s16 gHitBurstPictureCount DISC_INIT(gHitBurstPictureCount, STATE);
s16 gStrikeTrailCount DISC_INIT(gStrikeTrailCount, STATE);
u16 gWaitPartX[2][50] DISC_INIT(gWaitPartX, STATE);
u16 gWaitPartY[2][50] DISC_INIT(gWaitPartY, STATE);
u16 gWaitPartZ[2][50] DISC_INIT(gWaitPartZ, STATE);
SVECTOR gChargeMediumVerts[32] DISC_INIT(gChargeMediumVerts, MODEL);
s16 gFxSizeClass[2] DISC_INIT(gFxSizeClass, STATE);
/* Type not known: no C reads it. */
u8 D_800ECF34[4] DISC_INIT(D_800ECF34, UNKNOWN);
s16 D_800ECF38[2][16] DISC_INIT(D_800ECF38, STATE);
s16 gFxChargeTimer[2] DISC_INIT(gFxChargeTimer, STATE);
/* Type not known: no C reads it. */
u8 D_800ECF7C[4] DISC_INIT(D_800ECF7C, UNKNOWN);
SVECTOR gFireShotPos[2] DISC_INIT(gFireShotPos, STATE);
s16 gReflectBurstVertCount DISC_INIT(gReflectBurstVertCount, STATE);
/* Type not known: no C reads it. */
u8 D_800ECF94[4] DISC_INIT(D_800ECF94, UNKNOWN);
POLY_FT4 *gStormArcPrims[4][5] DISC_INIT(gStormArcPrims, MODEL);
/* Type not known: no C reads it. */
u8 D_800ECFE8[0x10] DISC_INIT(D_800ECFE8, UNKNOWN);
POLY_GT4 *gChargeLargePrims[4] DISC_INIT(gChargeLargePrims, MODEL);
s16 gAquaShotReturning[2] DISC_INIT(gAquaShotReturning, STATE);
s16 gAquaShotFrame[2] DISC_INIT(gAquaShotFrame, STATE);
POLY_FT4 *gShotMediumPrims[4] DISC_INIT(gShotMediumPrims, MODEL);
SVECTOR gShotModelRot DISC_INIT(gShotModelRot, STATE);
SVECTOR gFxRot DISC_INIT(gFxRot, STATE);
SVECTOR gStrikeImpactSpeeds[2][50] DISC_INIT(gStrikeImpactSpeeds, STATE);
s16 gStormShotMediumSteps[2][24] DISC_INIT(gStormShotMediumSteps, STATE);
s16 gFxCritical[2] DISC_INIT(gFxCritical, STATE);
/* Type not known: no C reads it. */
u8 D_800ED3B4[4] DISC_INIT(D_800ED3B4, UNKNOWN);
s16 gAquaShotSteps[2][50] DISC_INIT(gAquaShotSteps, STATE);
s16 gStormArcPhases[2][15] DISC_INIT(gStormArcPhases, STATE);
s16 gStormShotReturning[2] DISC_INIT(gStormShotReturning, STATE);
s16 gStormShotAnglesX[2][24] DISC_INIT(gStormShotAnglesX, STATE);
s16 D_800ED520[2][24] DISC_INIT(D_800ED520, STATE);
s16 gStormShotFrame[2] DISC_INIT(gStormShotFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800ED584[4] DISC_INIT(D_800ED584, UNKNOWN);
POLY_FT4 *gStrikeTrailSmallPrims[4] DISC_INIT(gStrikeTrailSmallPrims, MODEL);
s16 gStormArcAngles[2][15] DISC_INIT(gStormArcAngles, STATE);
/* Type not known: no C reads it. */
u8 D_800ED5D4[4] DISC_INIT(D_800ED5D4, UNKNOWN);
s16 D_800ED5D8[2][24] DISC_INIT(D_800ED5D8, STATE);
POLY_GT4 *gChargeMediumPrims[4] DISC_INIT(gChargeMediumPrims, MODEL);
s16 gAquaShotLength[2] DISC_INIT(gAquaShotLength, STATE);
s16 gStormShotLength[2] DISC_INIT(gStormShotLength, STATE);
SVECTOR gAquaShotStartPos[2] DISC_INIT(gAquaShotStartPos, STATE);
s16 gShotReturnHitFrame[2] DISC_INIT(gShotReturnHitFrame, STATE);
s16 gReflectBurstFaceCount DISC_INIT(gReflectBurstFaceCount, STATE);
SVECTOR gStormShotStartPos[2] DISC_INIT(gStormShotStartPos, STATE);
s16 gShotHitFrame[2] DISC_INIT(gShotHitFrame, STATE);
s16 gShotFrame[2] DISC_INIT(gShotFrame, STATE);
SVECTOR gStrikeStartPos[2] DISC_INIT(gStrikeStartPos, STATE);
POLY_FT4 *gStrikeTrailLargePrims[4] DISC_INIT(gStrikeTrailLargePrims, MODEL);
s16 gFxOn[30][2] DISC_INIT(gFxOn, STATE);
s16 gHitBurstPartCount DISC_INIT(gHitBurstPartCount, STATE);
/* Type not known: no C reads it. */
u8 D_800ED71C[4] DISC_INIT(D_800ED71C, UNKNOWN);
POLY_FT4 *gFireShotPrims[4][2] DISC_INIT(gFireShotPrims, MODEL);
POLY_GT4 *gFireShotCorePrims[4] DISC_INIT(gFireShotCorePrims, MODEL);
POLY_FT4 *gStormShotPrims[4][2] DISC_INIT(gStormShotPrims, MODEL);
s16 gReflectStormVertCount DISC_INIT(gReflectStormVertCount, STATE);
s16 D_800ED772 DISC_INIT(D_800ED772, STATE);
s16 gReflectBurstFrame[2] DISC_INIT(gReflectBurstFrame, STATE);
POLY_FT4 *gAquaShotPrims[4][2] DISC_INIT(gAquaShotPrims, MODEL);
s16 gFireShotCoreStep DISC_INIT(gFireShotCoreStep, STATE);
/* Type not known: no C reads it. */
u8 D_800ED79C[4] DISC_INIT(D_800ED79C, UNKNOWN);
POLY_FT4 *gChargeGlowPrims[4] DISC_INIT(gChargeGlowPrims, MODEL);
SVECTOR gStrikeImpactPositions[2][50] DISC_INIT(gStrikeImpactPositions, STATE);
s32 gFxPaused DISC_INIT(gFxPaused, STATE);
s16 gStrikeImpactFrame[2] DISC_INIT(gStrikeImpactFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EDAD8[8] DISC_INIT(D_800EDAD8, UNKNOWN);
s16 gWaitGroupCount[2] DISC_INIT(gWaitGroupCount, STATE);
s16 gAquaShotReturnHitFrame[2] DISC_INIT(gAquaShotReturnHitFrame, STATE);
s16 gStormShotReturnHitFrame[2] DISC_INIT(gStormShotReturnHitFrame, STATE);
s16 gWaitGroupMax[2] DISC_INIT(gWaitGroupMax, STATE);
s16 gAquaShotHitFrame[2] DISC_INIT(gAquaShotHitFrame, STATE);
s16 gStormShotHitFrame[2] DISC_INIT(gStormShotHitFrame, STATE);
s16 gReflectStormFaceCount DISC_INIT(gReflectStormFaceCount, STATE);
u16 D_800EDAFA DISC_INIT(D_800EDAFA, STATE);
u16 D_800EDAFC DISC_INIT(D_800EDAFC, STATE);
s16 gShotReturning[2] DISC_INIT(gShotReturning, STATE);
/* Type not known: no C reads it. */
u8 D_800EDB04[4] DISC_INIT(D_800EDB04, UNKNOWN);
SVECTOR gShotStartPos[2] DISC_INIT(gShotStartPos, STATE);
s32 gFlashStep DISC_INIT(gFlashStep, STATE);
s32 gFlashMode DISC_INIT(gFlashMode, STATE);
s32 gFighterPartCounts[2] DISC_INIT(gFighterPartCounts, STATE);
/* Type not known: no C reads it. */
u8 D_800EDB28[8] DISC_INIT(D_800EDB28, UNKNOWN);
s32 gEffectPartCount DISC_INIT(gEffectPartCount, STATE);
/* Type not known: no C reads it. */
u8 D_800EDB34[4] DISC_INIT(D_800EDB34, UNKNOWN);
s32 gPendingDamage[2] DISC_INIT(gPendingDamage, STATE);
s32 gCamOrbitMotion DISC_INIT(gCamOrbitMotion, STATE);
/* Type not known: no C reads it. */
u8 D_800EDB44[4] DISC_INIT(D_800EDB44, UNKNOWN);
VECTOR gCamOrbitOffset DISC_INIT(gCamOrbitOffset, STATE);
s32 gEvadeState DISC_INIT(gEvadeState, MODE);
s32 gFlashLevel DISC_INIT(gFlashLevel, STATE);
/* Type not known: no C reads it. */
u8 D_800EDB60[8] DISC_INIT(D_800EDB60, UNKNOWN);
s32 gCommands[2][2] DISC_INIT(gCommands, STATE);
s32 gBattleRound DISC_INIT(gBattleRound, STATE);
s16 gFxSeq[2] DISC_INIT(gFxSeq, STATE);
CamSwing gCamSwing DISC_INIT(gCamSwing, STATE);
s32 gCommandInput[2][2] DISC_INIT(gCommandInput, STATE);
s32 gDemoFrame DISC_INIT(gDemoFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800EDBA4[4] DISC_INIT(D_800EDBA4, UNKNOWN);
Vibration gVibration[2] DISC_INIT(gVibration, STATE);
FighterAnim gFighterAnim[2] DISC_INIT(gFighterAnim, STATE);
CamOrbit gCamOrbit DISC_INIT(gCamOrbit, STATE);
s32 D_800EDBF0 DISC_INIT(D_800EDBF0, STATE);
s32 gModelPartCount DISC_INIT(gModelPartCount, STATE);
s32 D_800EDBF8 DISC_INIT(D_800EDBF8, STATE);
s32 gFxSeqFighter DISC_INIT(gFxSeqFighter, STATE);
s32 gBattleFlags DISC_INIT(gBattleFlags, STATE);
/* Type not known: no C reads it. */
u8 D_800EDC04[4] DISC_INIT(D_800EDC04, UNKNOWN);
LogRow gRoundLog[100] DISC_INIT(gRoundLog, STATE);
void (*gCurCommandFunc)(void) DISC_INIT(gCurCommandFunc, STATE);
/* Type not known: no C reads it. */
u8 D_800EE0BC[4] DISC_INIT(D_800EE0BC, UNKNOWN);
s16 gAiSettings[3] DISC_INIT(gAiSettings, STATE);
void (*gFxSeqFunc)(void) DISC_INIT(gFxSeqFunc, STATE);
s32 gRoundLogIndex DISC_INIT(gRoundLogIndex, STATE);
void (*gCurEndFunc)(void) DISC_INIT(gCurEndFunc, STATE);
/* Type not known: no C reads it. */
u8 D_800EE0D4[0x14] DISC_INIT(D_800EE0D4, UNKNOWN);
s32 gBattleOptions[5] DISC_INIT(gBattleOptions, STATE);
void (*gCurEvadeFunc)(void) DISC_INIT(gCurEvadeFunc, STATE);
POLY_FT4 gArenaBackPrims[2][5] DISC_INIT(gArenaBackPrims, MODEL);
POLY_FT4 gArenaNearPrims[2][10] DISC_INIT(gArenaNearPrims, MODEL);
s32 gCommandUser DISC_INIT(gCommandUser, STATE);
/* Type not known: no C reads it. */
u8 D_800EE5B4[4] DISC_INIT(D_800EE5B4, UNKNOWN);
FighterStats gFighterStats[2] DISC_INIT(gFighterStats, STATE);
/* Type not known: no C reads it. */
u8 D_800EE638[8] DISC_INIT(D_800EE638, UNKNOWN);
SVECTOR gArenaVert DISC_INIT(gArenaVert, STATE);
/* Type not known: no C reads it. */
u8 D_800EE648[0x18] DISC_INIT(D_800EE648, UNKNOWN);
DVECTOR gArenaPoints[22][22] DISC_INIT(gArenaPoints, MODEL);
s32 gBattleTurn DISC_INIT(gBattleTurn, STATE);
/* Type not known: no C reads it. */
u8 D_800EEDF4[4] DISC_INIT(D_800EEDF4, UNKNOWN);
FighterStatus gFighterStatus[2] DISC_INIT(gFighterStatus, STATE);
/* Type not known: no C reads it. */
u8 D_800EEE40[8] DISC_INIT(D_800EEE40, UNKNOWN);
s16 gAiMood[2] DISC_INIT(gAiMood, STATE);
s32 gCamLastArenaYaw DISC_INIT(gCamLastArenaYaw, STATE);
GsDOBJ2 gFighterModels[2][20] DISC_INIT(gFighterModels, MODEL);
ClipArea gHorizonClipPrims[2] DISC_INIT(gHorizonClipPrims, STATE);
s32 gCamMode DISC_INIT(gCamMode, MODE);
void (*gCurPhaseFunc)(void) DISC_INIT(gCurPhaseFunc, STATE);
Rect gClipRect DISC_INIT(gClipRect, STATE);
s32 gArenaDepthCues[22][22] DISC_INIT(gArenaDepthCues, MODEL);
s32 gCommandTarget DISC_INIT(gCommandTarget, STATE);
/* Type not known: no C reads it. */
u8 D_800EF88C[4] DISC_INIT(D_800EF88C, UNKNOWN);
s32 gSeRequest[2] DISC_INIT(gSeRequest, STATE);
GsCOORDINATE2 gFighterEffectCoords[2][20] DISC_INIT(gFighterEffectCoords, MODEL);
s32 gBattlePhase DISC_INIT(gBattlePhase, MODE);
/* Type not known: no C reads it. */
u8 D_800F051C[4] DISC_INIT(D_800F051C, UNKNOWN);
GsCOORDINATE2 gArenaFloorCoord DISC_INIT(gArenaFloorCoord, MODEL);
s32 gBattlePadPressed DISC_INIT(gBattlePadPressed, STATE);
/* Type not known: no C reads it. */
u8 D_800F0574[4] DISC_INIT(D_800F0574, UNKNOWN);
SVECTOR D_800F0578[2][20] DISC_INIT(D_800F0578, MODEL);
POLY_GT4 gArenaFloorPrims[2][441] DISC_INIT(gArenaFloorPrims, MODEL);
s32 gArenaId DISC_INIT(gArenaId, STATE);
/* Type not known: no C reads it. */
u8 D_800FB9E4[4] DISC_INIT(D_800FB9E4, UNKNOWN);
ClipArea gScreenClipPrims[2] DISC_INIT(gScreenClipPrims, STATE);
SVECTOR gArenaFloorRot DISC_INIT(gArenaFloorRot, STATE);
s32 gBattlePausedPhase DISC_INIT(gBattlePausedPhase, MODE);
/* Type not known: no C reads it. */
u8 D_800FBA0C[4] DISC_INIT(D_800FBA0C, UNKNOWN);
ViewLine gCamLine DISC_INIT(gCamLine, STATE);
/* Type not known: no C reads it. */
u8 D_800FBA28[8] DISC_INIT(D_800FBA28, UNKNOWN);
s32 gPausedFlashStep DISC_INIT(gPausedFlashStep, STATE);
#endif

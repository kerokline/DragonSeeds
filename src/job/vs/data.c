/* The tables of the battle effects, JOB/VS.X:
   US 0x800C474C-0x800C790C, JP 0x800C2874-0x800C5A24.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data.h"
#include "disc_data.h"

s16 gFxAuraType[2] DISC_INIT(gFxAuraType, STATE);
/* The game uses only the translation: Fx_DrawShotLarge gives this object to
   SetTransMatrix. */
MATRIX gZeroTransMatrix DISC_INIT(gZeroTransMatrix, MODEL);
MATRIX gIdentityMatrix DISC_INIT(gIdentityMatrix, MODEL);
u16 gStormUvFrames[5][4] DISC_INIT(gStormUvFrames, MODEL);
u16 gAquaUvFrames[8][4] DISC_INIT(gAquaUvFrames, MODEL);
u16 gFireUvFrames[8][4] DISC_INIT(gFireUvFrames, MODEL);
/* The count of the faces of 4 points of the mesh in row 4 of gShotLargeMeshes: that
   mesh has none. */
s16 gShotAquaLargeQuadCount DISC_INIT(gShotAquaLargeQuadCount, MODEL);
u16 gShotLargeDistances[3] DISC_INIT(gShotLargeDistances, MODEL);
AuraMote gAuraMotes[2][16] DISC_INIT(gAuraMotes, MODEL);
PrimUv gShotGlowUvs[3] DISC_INIT(gShotGlowUvs, SPRITE);
PrimUv gVirtualRingUv DISC_INIT(gVirtualRingUv, SPRITE);
PrimUv gChargeAquaRingUv DISC_INIT(gChargeAquaRingUv, SPRITE);
PrimUv gAquaRingUv DISC_INIT(gAquaRingUv, SPRITE);
PrimUv gStormRingUv DISC_INIT(gStormRingUv, SPRITE);
PrimUv gShotRingUv DISC_INIT(gShotRingUv, SPRITE);
PrimUv gFireRingUv DISC_INIT(gFireRingUv, SPRITE);
PrimUv gChargeFireBeamUv DISC_INIT(gChargeFireBeamUv, SPRITE);
PrimUv gShotFireSmallRingUv DISC_INIT(gShotFireSmallRingUv, SPRITE);
PrimUv gShotAquaSmallRingUv DISC_INIT(gShotAquaSmallRingUv, SPRITE);
PrimUv gShotStormSmallRingUv[2] DISC_INIT(gShotStormSmallRingUv, SPRITE);
u16 gShotLargeHeadLights[6] DISC_INIT(gShotLargeHeadLights, MODEL);
u16 gShotLargeBeamLights[6] DISC_INIT(gShotLargeBeamLights, MODEL);
s32 gShotLargeRingColors[6][3] DISC_INIT(gShotLargeRingColors, MODEL);
s16 gShotTrailDepths[20] DISC_INIT(gShotTrailDepths, MODEL);
s16 gStormShotTrailDepths[20] DISC_INIT(gStormShotTrailDepths, MODEL);
s16 gChargeRaySpeeds[16] DISC_INIT(gChargeRaySpeeds, MODEL);
u16 gChargeRayAngles[16] DISC_INIT(gChargeRayAngles, MODEL);
u16 gChargeRayWidths[16] DISC_INIT(gChargeRayWidths, MODEL);
s16 gChargeRingRadii1[16] DISC_INIT(gChargeRingRadii1, MODEL);
s16 gChargeRingRadii2[16] DISC_INIT(gChargeRingRadii2, MODEL);
u16 gChargeRingAngles[16] DISC_INIT(gChargeRingAngles, MODEL);
s16 gShotHitScaleZ[2][17] DISC_INIT(gShotHitScaleZ, MODEL);
s16 gShotHitScaleXy[2][17] DISC_INIT(gShotHitScaleXy, MODEL);
s16 gShotHitOffsets[18] DISC_INIT(gShotHitOffsets, MODEL);
u16 gHitBurstOffsets[12] DISC_INIT(gHitBurstOffsets, MODEL);
u8 gHitBurstPictures[6][25] DISC_INIT(gHitBurstPictures, MODEL);
u8 gHitBurstLights[6][25] DISC_INIT(gHitBurstLights, MODEL);
s16 gHitBurstSizes[6] DISC_INIT(gHitBurstSizes, MODEL);
u16 gStrikeImpactStartX[50] DISC_INIT(gStrikeImpactStartX, MODEL);
u16 gStrikeImpactStartY[50] DISC_INIT(gStrikeImpactStartY, MODEL);
u16 gStrikeImpactStartZ[50] DISC_INIT(gStrikeImpactStartZ, MODEL);
u16 gCriticalImpactStartX[50] DISC_INIT(gCriticalImpactStartX, MODEL);
u16 gCriticalImpactStartY[50] DISC_INIT(gCriticalImpactStartY, MODEL);
u16 gCriticalImpactStartZ[50] DISC_INIT(gCriticalImpactStartZ, MODEL);
u16 gCriticalImpactSizes[50] DISC_INIT(gCriticalImpactSizes, MODEL);
s16 gStrikeSparkFrames[14][91] DISC_INIT(gStrikeSparkFrames, MODEL);
s16 gShotTrailPaths[50][36] DISC_INIT(gShotTrailPaths, MODEL);
s16 gShotTrailSizes[64] DISC_INIT(gShotTrailSizes, MODEL);
s16 gWaitPartLights[10] DISC_INIT(gWaitPartLights, COLOR);
s16 gWaitPartStartScales[10] DISC_INIT(gWaitPartStartScales, MODEL);
s16 gWaitPartSpeedScales[10] DISC_INIT(gWaitPartSpeedScales, MODEL);
s16 gWaitPartSizes[10] DISC_INIT(gWaitPartSizes, MODEL);
u16 gCriticalTrailSmallCluts[4] DISC_INIT(gCriticalTrailSmallCluts, COLOR);
u16 gCriticalTrailLargeCluts[4] DISC_INIT(gCriticalTrailLargeCluts, COLOR);
E15Part gFireHitParts[30] DISC_INIT(gFireHitParts, MODEL);
E16Part gAquaHitParts[20] DISC_INIT(gAquaHitParts, MODEL);
E17Part gStormHitParts[24] DISC_INIT(gStormHitParts, MODEL);
#ifndef VERSION_JP
s16 gStormHitLastFrame[2] DISC_INIT(gStormHitLastFrame, STATE);
#endif
SVECTOR gStormHitCenter DISC_INIT(gStormHitCenter, MODEL);
s16 gShotStormBallDepths[4] DISC_INIT(gShotStormBallDepths, MODEL);
s16 gShotStormBallRadii[4] DISC_INIT(gShotStormBallRadii, MODEL);
BeamPart gChargeFireBeamParts[30] DISC_INIT(gChargeFireBeamParts, MODEL);
#ifndef VERSION_JP
s16 gChargeFireLastFrame[2] DISC_INIT(gChargeFireLastFrame, STATE);
#endif
s16 gChargeFireRingFrames[8] DISC_INIT(gChargeFireRingFrames, MODEL);
ArcPart gChargeAquaUprightParts[10] DISC_INIT(gChargeAquaUprightParts, MODEL);
#ifndef VERSION_JP
s16 gChargeAquaLastFrame[2] DISC_INIT(gChargeAquaLastFrame, STATE);
#endif
s16 gChargeAquaRingFrames[4] DISC_INIT(gChargeAquaRingFrames, MODEL);
StormPart gChargeStormUprightParts[32] DISC_INIT(gChargeStormUprightParts, MODEL);
StormArc gChargeStormArcs[8] DISC_INIT(gChargeStormArcs, MODEL);
#ifndef VERSION_JP
s16 gChargeStormLastFrame[2] DISC_INIT(gChargeStormLastFrame, STATE);
#endif
u16 gChargeStormRingFrames[2] DISC_INIT(gChargeStormRingFrames, MODEL);
s16 gShotLargeEndFrames[6] DISC_INIT(gShotLargeEndFrames, MODEL);
u8 gShotLargeRingTimes[4][2] DISC_INIT(gShotLargeRingTimes, MODEL);
SVECTOR gShotLargeOrigin DISC_INIT(gShotLargeOrigin, MODEL);
s16 gShotLargeReach[6] DISC_INIT(gShotLargeReach, MODEL);
s32 gShotLargeScales[6] DISC_INIT(gShotLargeScales, MODEL);
s16 gShotStormPartCounts[10] DISC_INIT(gShotStormPartCounts, MODEL);
Rec14 gShotStorm10Parts[27] DISC_INIT(gShotStorm10Parts, MODEL);
Rec14 gShotStormLargeParts[16] DISC_INIT(gShotStormLargeParts, MODEL);
Rec14 gShotStorm9Parts[32] DISC_INIT(gShotStorm9Parts, MODEL);
Mesh gShotLargeMeshes[6] DISC_INIT(gShotLargeMeshes, MODEL);
s16 gShotLargeInsets[4] DISC_INIT(gShotLargeInsets, MODEL);
Rec10 gShotFire9Puffs[32] DISC_INIT(gShotFire9Puffs, MODEL);
Rec10 gShotAqua9Puffs[32] DISC_INIT(gShotAqua9Puffs, MODEL);
Rec10 gShotStorm9Puffs[4] DISC_INIT(gShotStorm9Puffs, MODEL);
Rec10 *gShot9PuffTables[3] DISC_INIT(gShot9PuffTables, MODEL);
u8 gShot9PuffCounts[4] DISC_INIT(gShot9PuffCounts, MODEL);
u8 gShot9PuffFades[4] DISC_INIT(gShot9PuffFades, MODEL);
u8 gShot9PuffLives[4] DISC_INIT(gShot9PuffLives, MODEL);
s16 gAuraUvIndices[4] DISC_INIT(gAuraUvIndices, MODEL);
s32 D_800C78F4[2] DISC_INIT(D_800C78F4, STATE);
s16 gVirtualRingPhases[8] DISC_INIT(gVirtualRingPhases, MODEL);

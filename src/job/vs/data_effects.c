/* The work variables and buffers of the effects of JOB/VS.X that are in
   the same order on the two discs:
   US 0x800C9230-0x800EB870, JP 0x800C72E8-0x800E9928.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data_effects.h"
#include "disc_data.h"

s16 gDefeatFrame[2] DISC_INIT(gDefeatFrame, STATE);
s16 gFireHitFrame[2] DISC_INIT(gFireHitFrame, STATE);
s16 gFireHitTarget[2] DISC_INIT(gFireHitTarget, STATE);
s16 gFireHitScale[2] DISC_INIT(gFireHitScale, STATE);
s16 gAquaHitFrame[2] DISC_INIT(gAquaHitFrame, STATE);
s16 gAquaHitTarget[2] DISC_INIT(gAquaHitTarget, STATE);
s16 gAquaHitScale[2] DISC_INIT(gAquaHitScale, STATE);
/* Type not known: no C reads it. */
u8 D_800C924C[4] DISC_INIT(D_800C924C, UNKNOWN);
SVECTOR gAquaHitVert DISC_INIT(gAquaHitVert, STATE);
s16 gStormHitFrame[2] DISC_INIT(gStormHitFrame, STATE);
s16 gStormHitTarget[2] DISC_INIT(gStormHitTarget, STATE);
s16 gStormHitScale[2] DISC_INIT(gStormHitScale, STATE);
/* Type not known: no C reads it. */
u8 D_800C9264[0xC] DISC_INIT(D_800C9264, UNKNOWN);
s16 gStormHitSlots[2][8] DISC_INIT(gStormHitSlots, STATE);
s16 gChargeFireRingAges[2][5] DISC_INIT(gChargeFireRingAges, STATE);
/* Type not known: no C reads it. */
u8 D_800C92A4[0xC] DISC_INIT(D_800C92A4, UNKNOWN);
s16 gChargeFireRingStarts[2][5] DISC_INIT(gChargeFireRingStarts, STATE);
/* Type not known: no C reads it. */
u8 D_800C92C4[4] DISC_INIT(D_800C92C4, UNKNOWN);
s16 gChargeAquaRingAges[2][2] DISC_INIT(gChargeAquaRingAges, STATE);
s16 D_800C92D0 DISC_INIT(D_800C92D0, STATE);
/* Type not known: no C reads it. */
u8 D_800C92D4[0xC] DISC_INIT(D_800C92D4, UNKNOWN);
s16 gChargeStormArcSlots[2][8] DISC_INIT(gChargeStormArcSlots, STATE);
s16 gChargeStormUprightSlots[2][8] DISC_INIT(gChargeStormUprightSlots, STATE);
Rec10 *gShot9CurPuffs DISC_INIT(gShot9CurPuffs, STATE);
/* Type not known: no C reads it. */
u8 D_800C9324[4] DISC_INIT(D_800C9324, UNKNOWN);
s32 gCriticalArcsFrame[2] DISC_INIT(gCriticalArcsFrame, STATE);
s16 gVirtualRingFrame DISC_INIT(gVirtualRingFrame, STATE);
u8 *gFxPrimAlloc DISC_INIT(gFxPrimAlloc, MEMORY);
/* Type not known: no C reads it. */
u8 D_800C9338[8] DISC_INIT(D_800C9338, UNKNOWN);
POLY_FT4 *gChargeFireRingPrims[4] DISC_INIT(gChargeFireRingPrims, MODEL);
POLY_FT4 *gChargeFireBeamPrims[4] DISC_INIT(gChargeFireBeamPrims, MODEL);
SVECTOR gChargeStormArcVerts[16] DISC_INIT(gChargeStormArcVerts, MODEL);
POLY_FT4 *gChargeStormRingPrims[4] DISC_INIT(gChargeStormRingPrims, MODEL);
POLY_FT4 *gChargeStormUprightPrims[4] DISC_INIT(gChargeStormUprightPrims, MODEL);
POLY_FT4 *gChargeStormArcPrims[4] DISC_INIT(gChargeStormArcPrims, MODEL);
SVECTOR gChargeStormRingVerts[16] DISC_INIT(gChargeStormRingVerts, MODEL);
SVECTOR gChargeAquaWallVerts[16] DISC_INIT(gChargeAquaWallVerts, MODEL);
SVECTOR gChargeAquaRingVerts[32] DISC_INIT(gChargeAquaRingVerts, MODEL);
POLY_GT4 *gChargeAquaUprightPrims[4] DISC_INIT(gChargeAquaUprightPrims, MODEL);
POLY_FT4 *gChargeAquaRingPrims[4] DISC_INIT(gChargeAquaRingPrims, MODEL);
POLY_FT4 *gChargeAquaWallPrims[4] DISC_INIT(gChargeAquaWallPrims, MODEL);
POLY_FT3 *gDefeatDomeTris[4] DISC_INIT(gDefeatDomeTris, MODEL);
POLY_FT4 *gDefeatDomeQuads[4] DISC_INIT(gDefeatDomeQuads, MODEL);
SVECTOR gDefeatDomeVerts[34] DISC_INIT(gDefeatDomeVerts, MODEL);
SVECTOR gDefeatRingVerts[16] DISC_INIT(gDefeatRingVerts, MODEL);
POLY_FT4 *gHitPrims[4] DISC_INIT(gHitPrims, MODEL);
SVECTOR gShotRingVerts[32] DISC_INIT(gShotRingVerts, MODEL);
POLY_FT4 *gShotRingPrims[4] DISC_INIT(gShotRingPrims, MODEL);
POLY_FT4 *gShotGlowPrims[4] DISC_INIT(gShotGlowPrims, MODEL);
s16 gShotHeadVertCount DISC_INIT(gShotHeadVertCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800C9924[0xC] DISC_INIT(D_800C9924, UNKNOWN);
SVECTOR gShotHeadVerts[58] DISC_INIT(gShotHeadVerts, MODEL);
s16 gShotHeadTriCount DISC_INIT(gShotHeadTriCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800C9B04[0xC] DISC_INIT(D_800C9B04, UNKNOWN);
s16 gShotHeadTris[16][3] DISC_INIT(gShotHeadTris, MODEL);
void *gShotHeadTriPrims[4] DISC_INIT(gShotHeadTriPrims, MODEL);
s16 gShotHeadQuadCount DISC_INIT(gShotHeadQuadCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800C9B84[0xC] DISC_INIT(D_800C9B84, UNKNOWN);
s16 gShotHeadQuads[48][4] DISC_INIT(gShotHeadQuads, MODEL);
void *gShotHeadQuadPrims[4] DISC_INIT(gShotHeadQuadPrims, MODEL);
s16 gShotBeamVertCount DISC_INIT(gShotBeamVertCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800C9D24[0xC] DISC_INIT(D_800C9D24, UNKNOWN);
SVECTOR gShotBeamVerts[97] DISC_INIT(gShotBeamVerts, MODEL);
s16 gShotBeamTriCount DISC_INIT(gShotBeamTriCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CA03C[4] DISC_INIT(D_800CA03C, UNKNOWN);
s16 gShotBeamTris[16][3] DISC_INIT(gShotBeamTris, MODEL);
void *gShotBeamTriPrims[4] DISC_INIT(gShotBeamTriPrims, MODEL);
s16 gShotBeamQuadCount DISC_INIT(gShotBeamQuadCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CA0B4[0xC] DISC_INIT(D_800CA0B4, UNKNOWN);
s16 gShotBeamQuads[80][4] DISC_INIT(gShotBeamQuads, MODEL);
void *gShotBeamQuadPrims[4] DISC_INIT(gShotBeamQuadPrims, MODEL);
void *gShotLargeRingPrims1[4] DISC_INIT(gShotLargeRingPrims1, MODEL);
void *gShotLargeRingPrims2[4] DISC_INIT(gShotLargeRingPrims2, MODEL);
void *gShotLargeRingPrims3[4] DISC_INIT(gShotLargeRingPrims3, MODEL);
void *gShotSmallRingPrims[4] DISC_INIT(gShotSmallRingPrims, MODEL);
SVECTOR gShotFireLargeRingVerts1[32] DISC_INIT(gShotFireLargeRingVerts1, MODEL);
SVECTOR gShotFireLargeRingVerts2[32] DISC_INIT(gShotFireLargeRingVerts2, MODEL);
SVECTOR gShotFireLargeRingVerts3[32] DISC_INIT(gShotFireLargeRingVerts3, MODEL);
SVECTOR gShotSmallRingVerts[16] DISC_INIT(gShotSmallRingVerts, MODEL);
s16 gShotFireLargeVertCount DISC_INIT(gShotFireLargeVertCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CA714[0xC] DISC_INIT(D_800CA714, UNKNOWN);
SVECTOR gShotFireLargeVerts[58] DISC_INIT(gShotFireLargeVerts, MODEL);
s16 gShotFireLargeTriCount DISC_INIT(gShotFireLargeTriCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CA8F4[0xC] DISC_INIT(D_800CA8F4, UNKNOWN);
s16 gShotFireLargeTris[16][3] DISC_INIT(gShotFireLargeTris, MODEL);
void *gShotFireLargeTriPrims[4] DISC_INIT(gShotFireLargeTriPrims, MODEL);
s16 gShotFireLargeQuadCount DISC_INIT(gShotFireLargeQuadCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CA974[0xC] DISC_INIT(D_800CA974, UNKNOWN);
s16 gShotFireLargeQuads[48][4] DISC_INIT(gShotFireLargeQuads, MODEL);
void *gShotFireLargeQuadPrims[4] DISC_INIT(gShotFireLargeQuadPrims, MODEL);
SVECTOR gShotAquaLargeRingVerts1[32] DISC_INIT(gShotAquaLargeRingVerts1, MODEL);
SVECTOR gShotAquaLargeRingVerts2[32] DISC_INIT(gShotAquaLargeRingVerts2, MODEL);
s16 gShotAquaLargeVertCount DISC_INIT(gShotAquaLargeVertCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CAD14[0xC] DISC_INIT(D_800CAD14, UNKNOWN);
SVECTOR gShotAquaLargeVerts[34] DISC_INIT(gShotAquaLargeVerts, MODEL);
s16 gShotAquaLargeTriCount DISC_INIT(gShotAquaLargeTriCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CAE34[0xC] DISC_INIT(D_800CAE34, UNKNOWN);
s16 gShotAquaLargeTris[64][3] DISC_INIT(gShotAquaLargeTris, MODEL);
void *gShotAquaLargeTriPrims[4] DISC_INIT(gShotAquaLargeTriPrims, MODEL);
s16 gShotStormLargeVertCount DISC_INIT(gShotStormLargeVertCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CAFD4[0xC] DISC_INIT(D_800CAFD4, UNKNOWN);
SVECTOR gShotStormLargeVerts[58] DISC_INIT(gShotStormLargeVerts, MODEL);
s16 gShotStormLargeTriCount DISC_INIT(gShotStormLargeTriCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CB1B4[0xC] DISC_INIT(D_800CB1B4, UNKNOWN);
s16 gShotStormLargeTris[16][3] DISC_INIT(gShotStormLargeTris, MODEL);
void *gShotStormLargeTriPrims[4] DISC_INIT(gShotStormLargeTriPrims, MODEL);
s16 gShotStormLargeQuadCount DISC_INIT(gShotStormLargeQuadCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CB234[0xC] DISC_INIT(D_800CB234, UNKNOWN);
s16 gShotStormLargeQuads[48][4] DISC_INIT(gShotStormLargeQuads, MODEL);
void *gShotStormLargeQuadPrims[4] DISC_INIT(gShotStormLargeQuadPrims, MODEL);
s16 gShotStormBallVertCount DISC_INIT(gShotStormBallVertCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CB3D4[0xC] DISC_INIT(D_800CB3D4, UNKNOWN);
SVECTOR gShotStormBallVerts[65] DISC_INIT(gShotStormBallVerts, MODEL);
s16 gShotStormBallTriCount DISC_INIT(gShotStormBallTriCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CB5EC[4] DISC_INIT(D_800CB5EC, UNKNOWN);
s16 gShotStormBallTris[16][3] DISC_INIT(gShotStormBallTris, MODEL);
POLY_FT3 *gShotStormBallTriPrims[4] DISC_INIT(gShotStormBallTriPrims, MODEL);
s16 gShotStormBallQuadCount DISC_INIT(gShotStormBallQuadCount, MODEL);
/* Type not known: no C reads it. */
u8 D_800CB664[0xC] DISC_INIT(D_800CB664, UNKNOWN);
s16 gShotStormBallQuads[48][4] DISC_INIT(gShotStormBallQuads, MODEL);
void *gShotStormBallQuadPrims[4] DISC_INIT(gShotStormBallQuadPrims, MODEL);
POLY_FT4 *gShotStormPrims[4] DISC_INIT(gShotStormPrims, MODEL);
POLY_FT4 *gShot9PuffPrims[4] DISC_INIT(gShot9PuffPrims, MODEL);
POLY_FT4 gAuraPrims[2] DISC_INIT(gAuraPrims, MODEL);
u8 gFxPrimPool[0x20000] DISC_INIT(gFxPrimPool, MEMORY);

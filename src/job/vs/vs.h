#ifndef VS_H
#define VS_H

/* What JOB/VS.X defines: its types and its data. Each C file declares the
   functions that it calls. The objects of the exe are in exe.h. */

#include "common.h"
#include "disc_types.h"
#include "layout.h"
#include "exe.h"

/* ------------------------------------------------- primitives of libgpu */

typedef struct {
    s16 vx, vy;
} DVECTOR;
LAYOUT_SIZE(DVECTOR, 4);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
} POLY_FT3;
LAYOUT_SIZE(POLY_FT3, 0x20);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;
LAYOUT_SIZE(POLY_FT4, 0x28);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
} POLY_GT3;
LAYOUT_SIZE(POLY_GT3, 0x28);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;
LAYOUT_SIZE(POLY_GT4, 0x34);

/* ------------------------------------------------------ types of .rodata */

/* The four arcs of effect 5 of Fx_DrawFighterEffects, which has a local copy: the y of
   the four points, and the z of the two ends. */
typedef struct {
    s16 v[4][6];
} Tbl30;
LAYOUT_SIZE(Tbl30, 0x30);

/* A panel of the battle intro. */
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u16 u;
    u16 v;
} IntroPanel;
LAYOUT_SIZE(IntroPanel, 0xC);

/* A sprite of the command menu: its place, its size and its texture place. */
typedef struct {
    u16 x, y, w, h;
    u8 u, pad9, v, padB;
} Row12;
LAYOUT_SIZE(Row12, 0xC);

typedef struct {
    Row12 a;
    Row12 b;
} Row24;
LAYOUT_SIZE(Row24, 0x18);

/* A sprite of the end of a battle, in the form of Row12. JP has two rows
   less. */
typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9;
    u8 unkA;
    u8 padB;
} EndSprite;
LAYOUT_SIZE(EndSprite, 0xC);

#ifdef VERSION_JP
#define END_SPRITES 6
#else
#define END_SPRITES 8
#endif

/* One digit of a number of the battle display. */
typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} DigitSprite;
LAYOUT_SIZE(DigitSprite, 0xC);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} VibrationStep;
LAYOUT_SIZE(VibrationStep, 0xC);

/* ------------------------------------------------- types of the effects */

/* One mote of the aura of a fighter. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} AuraMote;
LAYOUT_SIZE(AuraMote, 0xC);

/* The texture words of a POLY_FT4: point 0 with the CLUT, point 1 with the
   texture page, and points 2 and 3. */
typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
    u16 unkA;
} PrimUv;
LAYOUT_SIZE(PrimUv, 0xC);

/* One sprite of effect 15. */
typedef struct {
    u8 start;
    u8 end;
    u8 fade;
    u8 phase;
    s16 ox;
    s16 oy;
    u8 wtop;
    u8 wbot;
    u8 h;
    u8 rise;
} E15Part;
LAYOUT_SIZE(E15Part, 0xC);

/* One sprite of effect 16. */
typedef struct {
    u8 start;
    u8 end;
    u8 fade;
    u8 phase;
    s16 oy;
    s16 oz;
    s16 ang;
    u8 rise;
    u8 w;
    u8 h;
} E16Part;
LAYOUT_SIZE(E16Part, 0xE);

/* One sprite of effect 17. */
typedef struct {
    u8 start;
    u8 end;
    u8 unk2;
    u8 phase;
    s16 ox;
    s16 oy;
    u8 w;
    u8 h;
    u8 flip;
    u8 unkB;
} E17Part;
LAYOUT_SIZE(E17Part, 0xC);

/* One part of the effect of Fx_DrawChargeFire10. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u16 unk4;
} BeamPart;
LAYOUT_SIZE(BeamPart, 6);

/* One part of the effect of Fx_DrawChargeAqua10. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 unk6;
} ArcPart;
LAYOUT_SIZE(ArcPart, 8);

/* Two kinds of parts of the effect of Fx_DrawChargeStorm10. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} StormPart;
LAYOUT_SIZE(StormPart, 0x10);

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} StormArc;
LAYOUT_SIZE(StormArc, 0x12);

/* Two kinds of sprites of Fx_DrawShotLarge. */
typedef struct {
    u8 b0, b1, b2, b3;
    s16 e4;
    u16 e6;
    s16 e8;
    s16 eA;
    s16 eC;
} Rec14;
LAYOUT_SIZE(Rec14, 0xE);

typedef struct {
    u8 b0, b1, b2, b3;
    s16 e4;
    s8 b6;
    s8 b7;
    u8 b8;
    s8 b9;
} Rec10;
LAYOUT_SIZE(Rec10, 0xA);

/* A mesh of Fx_DrawShotLarge: its points, its faces of 3 points and its faces
   of 4 points. tp and qp are the primitives of the two kinds of faces. */
typedef struct {
    s16 *pn; /* the count of the points */
    SVECTOR *v;
    s16 *pt; /* the count of tri */
    s16 (*tri)[3];
    void **tp;
    s16 *pq; /* the count of quad */
    s16 (*quad)[4];
    void **qp;
} Mesh;
LAYOUT_SIZE_PS1(Mesh, 0x20);
/* The primitives of the faces of 4 points in a frame. The mesh 4 has no such faces, and its qp
   is null. The PS1 then reads a word near address 0, which nobody uses. A host has no memory
   there. */
#ifdef PSX
#define MESH_QP(mesh, frame) (mesh)->qp[frame]
#else
#define MESH_QP(mesh, frame) ((mesh)->qp != 0 ? (mesh)->qp[frame] : 0)
#endif

/* The texture places of one animation frame, as Fx_ReadUv writes them. */
typedef struct {
    s16 unk[10];
} UvList;
LAYOUT_SIZE(UvList, 0x14);

/* ------------------------------------------------- types of the battle */

/* The start of a model: its place and its rotation. */
typedef struct {
    s32 t[3];
    s32 r[3];
} CoordStart;
LAYOUT_SIZE(CoordStart, 0x18);

/* A light: its direction and its color. */
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 r;
    s32 g;
    s32 b;
} LightStart;
LAYOUT_SIZE(LightStart, 0x18);

/* One round, for the list that Battle_EnterCommands writes. */
typedef struct {
    u16 a, b, c;
    u8 d, e, f, g, h;
    u8 pad[1];
} LogRow;
LAYOUT_SIZE(LogRow, 0xC);

/* The values of a fighter that Battle_Init takes from the save. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} FighterStats;
LAYOUT_SIZE(FighterStats, 0x40);

/* The values of a fighter that change in a battle. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} FighterStatus;
LAYOUT_SIZE(FighterStatus, 0x24);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} FighterAnim;
LAYOUT_SIZE(FighterAnim, 0x14);

typedef struct {
    s32 unk0;
    s32 unk4;
} Vibration;
LAYOUT_SIZE(Vibration, 8);

/* The camera on a circle around its target. */
typedef struct {
    SVECTOR rot;
    SVECTOR pos;
} CamOrbit;
LAYOUT_SIZE(CamOrbit, 0x10);

/* The steps of the camera. unk0 is an angle, unk4 is its range. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} CamSwing;
LAYOUT_SIZE(CamSwing, 0x10);

/* The view as it was the last time: the place and the target. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} ViewLine;
LAYOUT_SIZE(ViewLine, 0x18);

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;
LAYOUT_SIZE(Rect, 8);

/* A primitive of libgpu that sets the draw area (DR_AREA). */
typedef struct {
    u32 unk0[3];
} ClipArea;
LAYOUT_SIZE(ClipArea, 0xC);

/* The phases of a battle. US has one more: the pause. */
#ifdef VERSION_JP
#define BATTLE_PHASES 8
#else
#define BATTLE_PHASES 9
#endif

/* The button sets of the command menu. */
#ifdef VERSION_JP
#define PAD_SETS 1
#else
#define PAD_SETS 4
#endif

/* ------------------------------------------------------ data_files.c */

#ifdef VERSION_JP
#define BATTLE_TEX_FILE_LEN 13
#else
#define BATTLE_TEX_FILE_LEN 10
#endif
extern DISC_CONST Tbl30 gStormArcShapesMedium;
extern DISC_CONST Tbl30 gStormArcShapesSmall;
extern u16 gScreenBufferTops[2][2];
extern DISC_CONST u8 gModelFileNames[2862];
extern DISC_CONST u8 gBattleTexFile[BATTLE_TEX_FILE_LEN];
extern DISC_CONST u8 gEffectTexFile[13];
extern DISC_CONST u8 gWeaponFile[10];
extern DISC_CONST u8 gReflectorFile[10];
extern DISC_CONST u8 gEffectModelFile[15];
extern DISC_CONST IntroPanel gIntroPanels[2];

/* ------------------------------------------------------- data_menu.c */

extern DISC_CONST Row12 D_8009E324[2];
extern DISC_CONST Row24 gHelpPanelSprites[2][2];
extern DISC_CONST s32 gHelpPanelTexIds[2][2];
extern DISC_CONST s32 gBattleTimeLimits[4];
extern DISC_CONST Row12 gCommandLabelSprites[6];
extern DISC_CONST EndSprite gEndSprites[END_SPRITES];

/* -------------------------------------------------------- data_hud.c */

extern DISC_CONST s32 gRangeMarkOrbits[3][2];
extern DISC_CONST DigitSprite gHudDigitSprites[3][10];
extern DISC_CONST s32 gHudDigitPalettes[3];

/* -------------------------------------------------- data_vibration.c */

extern DISC_CONST VibrationStep gVibrationPatterns[3];

/* ------------------------------------------------------------ data.c */

extern s16 gFxAuraType[2];
extern MATRIX gZeroTransMatrix;
extern MATRIX gIdentityMatrix;
extern u16 gStormUvFrames[5][4];
extern u16 gAquaUvFrames[8][4];
extern u16 gFireUvFrames[8][4];
extern s16 gShotAquaLargeQuadCount;
extern u16 gShotLargeDistances[3];
extern AuraMote gAuraMotes[2][16];
extern PrimUv gShotGlowUvs[3];
extern PrimUv gVirtualRingUv;
extern PrimUv gChargeAquaRingUv;
extern PrimUv gAquaRingUv;
extern PrimUv gStormRingUv;
extern PrimUv gShotRingUv;
extern PrimUv gFireRingUv;
extern PrimUv gChargeFireBeamUv;
extern PrimUv gShotFireSmallRingUv;
extern PrimUv gShotAquaSmallRingUv;
extern PrimUv gShotStormSmallRingUv[2];
extern u16 gShotLargeHeadLights[6];
extern u16 gShotLargeBeamLights[6];
extern s32 gShotLargeRingColors[6][3];
extern s16 gShotTrailDepths[20];
extern s16 gStormShotTrailDepths[20];
extern s16 gChargeRaySpeeds[16];
extern u16 gChargeRayAngles[16];
extern u16 gChargeRayWidths[16];
extern s16 gChargeRingRadii1[16];
extern s16 gChargeRingRadii2[16];
extern u16 gChargeRingAngles[16];
extern s16 gShotHitScaleZ[2][17];
extern s16 gShotHitScaleXy[2][17];
extern s16 gShotHitOffsets[18];
extern u16 gHitBurstOffsets[12];
extern u8 gHitBurstPictures[6][25];
extern u8 gHitBurstLights[6][25];
extern s16 gHitBurstSizes[6];
extern u16 gStrikeImpactStartX[50];
extern u16 gStrikeImpactStartY[50];
extern u16 gStrikeImpactStartZ[50];
extern u16 gCriticalImpactStartX[50];
extern u16 gCriticalImpactStartY[50];
extern u16 gCriticalImpactStartZ[50];
extern u16 gCriticalImpactSizes[50];
extern s16 gStrikeSparkFrames[14][91];
extern s16 gShotTrailPaths[50][36];
extern s16 gShotTrailSizes[64];
extern s16 gWaitPartLights[10];
extern s16 gWaitPartStartScales[10];
extern s16 gWaitPartSpeedScales[10];
extern s16 gWaitPartSizes[10];
extern u16 gCriticalTrailSmallCluts[4];
extern u16 gCriticalTrailLargeCluts[4];
extern E15Part gFireHitParts[30];
extern E16Part gAquaHitParts[20];
extern E17Part gStormHitParts[24];
#ifndef VERSION_JP
extern s16 gStormHitLastFrame[2];
#endif
extern SVECTOR gStormHitCenter;
extern s16 gShotStormBallDepths[4];
extern s16 gShotStormBallRadii[4];
extern BeamPart gChargeFireBeamParts[30];
#ifndef VERSION_JP
extern s16 gChargeFireLastFrame[2];
#endif
extern s16 gChargeFireRingFrames[8];
extern ArcPart gChargeAquaUprightParts[10];
#ifndef VERSION_JP
extern s16 gChargeAquaLastFrame[2];
#endif
extern s16 gChargeAquaRingFrames[4];
extern StormPart gChargeStormUprightParts[32];
extern StormArc gChargeStormArcs[8];
#ifndef VERSION_JP
extern s16 gChargeStormLastFrame[2];
#endif
extern u16 gChargeStormRingFrames[2];
extern s16 gShotLargeEndFrames[6];
extern u8 gShotLargeRingTimes[4][2];
extern SVECTOR gShotLargeOrigin;
extern s16 gShotLargeReach[6];
extern s32 gShotLargeScales[6];
/* Fx_DrawShotLarge gets 0 to 8, and these three tables have 6 entries. The PS1 reads the numbers
   for 6 to 8 in the object after each table, which a host can put in another place. */
#ifdef PSX
#define SHOT_LARGE_REACH(n) gShotLargeReach[n]
#define SHOT_LARGE_COLOR(n) gShotLargeHeadLights[n]
#define SHOT_LARGE_COLOR2(n) gShotLargeBeamLights[n]
#else
#define SHOT_LARGE_REACH(n) ((n) < 6 ? gShotLargeReach[n] : ((const s16 *)gShotLargeScales)[(n) - 6])
#define SHOT_LARGE_COLOR(n) ((n) < 6 ? gShotLargeHeadLights[n] : gShotLargeBeamLights[(n) - 6])
#define SHOT_LARGE_COLOR2(n) ((n) < 6 ? gShotLargeBeamLights[n] : ((const u16 *)gShotLargeRingColors)[(n) - 6])
#endif
extern s16 gShotStormPartCounts[10];
extern Rec14 gShotStorm10Parts[27];
extern Rec14 gShotStormLargeParts[16];
extern Rec14 gShotStorm9Parts[32];
extern Mesh gShotLargeMeshes[6];
extern s16 gShotLargeInsets[4];
extern Rec10 gShotFire9Puffs[32];
extern Rec10 gShotAqua9Puffs[32];
extern Rec10 gShotStorm9Puffs[4];
extern Rec10 *gShot9PuffTables[3];
extern u8 gShot9PuffCounts[4];
extern u8 gShot9PuffFades[4];
extern u8 gShot9PuffLives[4];
extern s16 gAuraUvIndices[4];
extern s32 D_800C78F4[2];
extern s16 gVirtualRingPhases[8];

/* ----------------------------------------------------- data_battle.c */

extern s32 gCamHideFighterModes[12];
extern void (*gBattlePhaseFuncs[BATTLE_PHASES])(void)
   ;
extern u32 *PS1_FIXED gFighterMotionData[2];
extern s32 gEvadeBits[2];
extern u32 *PS1_FIXED gWeaponModelData[4];
extern u32 *PS1_FIXED gReflectorModelData[2];
extern s32 gFighterSoundBanks[10][11];
extern u8 *gBattleDragonFiles[20][11];
extern u8 *gArenaFiles[4];
extern s32 gCommandButtons[PAD_SETS][8];
extern s32 gButtonCommands[7];
extern s32 gPadControlBits[2];
extern u8 gAiBehindGaps[8];
extern u8 gAiLowHpLimits[8];
extern u8 gAiAheadGaps[8];
extern u16 gAiCommandWeights[6][4][3][6];
extern u16 gAiCounterWeights[3][4][3][6][6];
extern s32 gAiRangeSteps[7];
extern u8 gAiCounterChances[8];
extern u8 gAiCounterHpLimits[8];
extern void (*gCommandFuncs[7])(void);
extern s32 gFighterPushSlots[2];
extern s32 gFighterStepDistances[2];
extern s32 gCriticalBits[2];
extern s32 gCommandAnimFrames[7];
extern s32 gCommandDamageFrames[7];
extern s32 gCommandVibrations[7];
extern s32 gCommandFxFrames[7];
extern s32 gDamageShownBits[2];
extern s32 gHitSounds[2];
extern s32 gHitAnims[2];
extern s32 gStrikeAnims[2];
extern s32 gWaitSounds[2];
extern u16 gCommandFxSeqs[8];
extern s32 gEvadeStates[4];
extern s32 gEvadeSounds[2];
extern u8 gEvadeStartFrames[12];
extern void (*gEvadeFuncs[5])(void);
extern s32 gEvadeTurns[4];
extern void (*gBattleEndFuncs[4])(void);
extern s32 gDefeatSounds[2];
extern s32 gDefeatFxSounds[2];
extern s32 gVictorySounds[2];
extern u8 gDefeatFxFrames[10][16];
extern u8 gDefeatCamModes[10][11];
extern u16 gDefeatCamYaws[2];
extern CoordStart gBattleStartCoords[6];
extern s32 gBattleMusic[5][5];
extern s32 gVersusMusic[4];
extern u8 gOpponentAiLevels[5][5];
extern LightStart gBattleLights[3];
extern s32 gArenaFogColors[4];
extern u32 *PS1_FIXED gFighterModelData[2];
extern s16 gFormSoundClasses[12];
extern s32 gCamShotPitches[5];
extern s32 gCamShotYaws[5];
extern s32 gCamShotHeights[5];
extern s32 gCamEvadeTargets[2];
extern s32 gCamEvadeOffsets[5];
extern s32 gCamSwingPitches[4];
extern s32 gCamOrbitSteps[2];
extern u32 gAnimRunBits[2];
extern u8 gArenaTopStripUs[2][4];
extern void (*gFxSeqFuncs[4])(void);
extern s32 gStrikeSounds[7][2];
extern s32 gShotSounds[6][3];

/* ---------------------------------------------------- data_effects.c */

extern s16 gDefeatFrame[2];
extern s16 gFireHitFrame[2];
extern s16 gFireHitTarget[2];
extern s16 gFireHitScale[2];
extern s16 gAquaHitFrame[2];
extern s16 gAquaHitTarget[2];
extern s16 gAquaHitScale[2];
extern SVECTOR gAquaHitVert;
extern s16 gStormHitFrame[2];
extern s16 gStormHitTarget[2];
extern s16 gStormHitScale[2];
extern s16 gStormHitSlots[2][8];
extern s16 gChargeFireRingAges[2][5];
extern s16 gChargeFireRingStarts[2][5];
extern s16 gChargeAquaRingAges[2][2];
extern s16 D_800C92D0;
extern s16 gChargeStormArcSlots[2][8];
extern s16 gChargeStormUprightSlots[2][8];
extern Rec10 *gShot9CurPuffs;
extern s32 gCriticalArcsFrame[2];
extern s16 gVirtualRingFrame;
extern u8 *gFxPrimAlloc;
extern POLY_FT4 *gChargeFireRingPrims[4];
extern POLY_FT4 *gChargeFireBeamPrims[4];
extern SVECTOR gChargeStormArcVerts[16];
extern POLY_FT4 *gChargeStormRingPrims[4];
extern POLY_FT4 *gChargeStormUprightPrims[4];
extern POLY_FT4 *gChargeStormArcPrims[4];
extern SVECTOR gChargeStormRingVerts[16];
extern SVECTOR gChargeAquaWallVerts[16];
extern SVECTOR gChargeAquaRingVerts[32];
extern POLY_GT4 *gChargeAquaUprightPrims[4];
extern POLY_FT4 *gChargeAquaRingPrims[4];
extern POLY_FT4 *gChargeAquaWallPrims[4];
extern POLY_FT3 *gDefeatDomeTris[4];
extern POLY_FT4 *gDefeatDomeQuads[4];
extern SVECTOR gDefeatDomeVerts[34];
extern SVECTOR gDefeatRingVerts[16];
extern POLY_FT4 *gHitPrims[4];
extern SVECTOR gShotRingVerts[32];
extern POLY_FT4 *gShotRingPrims[4];
extern POLY_FT4 *gShotGlowPrims[4];
extern s16 gShotHeadVertCount;
extern SVECTOR gShotHeadVerts[58];
extern s16 gShotHeadTriCount;
extern s16 gShotHeadTris[16][3];
extern void *gShotHeadTriPrims[4];
extern s16 gShotHeadQuadCount;
extern s16 gShotHeadQuads[48][4];
extern void *gShotHeadQuadPrims[4];
extern s16 gShotBeamVertCount;
extern SVECTOR gShotBeamVerts[97];
extern s16 gShotBeamTriCount;
extern s16 gShotBeamTris[16][3];
extern void *gShotBeamTriPrims[4];
extern s16 gShotBeamQuadCount;
extern s16 gShotBeamQuads[80][4];
extern void *gShotBeamQuadPrims[4];
extern void *gShotLargeRingPrims1[4];
extern void *gShotLargeRingPrims2[4];
extern void *gShotLargeRingPrims3[4];
extern void *gShotSmallRingPrims[4];
extern SVECTOR gShotFireLargeRingVerts1[32];
extern SVECTOR gShotFireLargeRingVerts2[32];
extern SVECTOR gShotFireLargeRingVerts3[32];
extern SVECTOR gShotSmallRingVerts[16];
extern s16 gShotFireLargeVertCount;
extern SVECTOR gShotFireLargeVerts[58];
extern s16 gShotFireLargeTriCount;
extern s16 gShotFireLargeTris[16][3];
extern void *gShotFireLargeTriPrims[4];
extern s16 gShotFireLargeQuadCount;
extern s16 gShotFireLargeQuads[48][4];
extern void *gShotFireLargeQuadPrims[4];
extern SVECTOR gShotAquaLargeRingVerts1[32];
extern SVECTOR gShotAquaLargeRingVerts2[32];
extern s16 gShotAquaLargeVertCount;
extern SVECTOR gShotAquaLargeVerts[34];
extern s16 gShotAquaLargeTriCount;
extern s16 gShotAquaLargeTris[64][3];
extern void *gShotAquaLargeTriPrims[4];
extern s16 gShotStormLargeVertCount;
extern SVECTOR gShotStormLargeVerts[58];
extern s16 gShotStormLargeTriCount;
extern s16 gShotStormLargeTris[16][3];
extern void *gShotStormLargeTriPrims[4];
extern s16 gShotStormLargeQuadCount;
extern s16 gShotStormLargeQuads[48][4];
extern void *gShotStormLargeQuadPrims[4];
extern s16 gShotStormBallVertCount;
extern SVECTOR gShotStormBallVerts[65];
extern s16 gShotStormBallTriCount;
extern s16 gShotStormBallTris[16][3];
extern POLY_FT3 *gShotStormBallTriPrims[4];
extern s16 gShotStormBallQuadCount;
extern s16 gShotStormBallQuads[48][4];
extern void *gShotStormBallQuadPrims[4];
extern POLY_FT4 *gShotStormPrims[4];
extern POLY_FT4 *gShot9PuffPrims[4];
extern POLY_FT4 gAuraPrims[2];
extern u8 gFxPrimPool[0x20000];

/* ------------------------------------------------------- data_work.c */

extern s16 D_800EB870[2];
extern s16 gFxDone[30][2];
extern u16 *gReflectBurstFaces;
extern u16 *gFxReadPtr;
extern SVECTOR gFxVerts[100];
extern s16 gFireShotSteps[2][50];
extern s16 D_800EBCE0[2][10];
extern SVECTOR gReflectBurstVerts[32];
extern s16 gFireShotAnglesX[2][40];
extern s16 gFxReflectFrame[2];
extern s16 gAquaShotReturnFrame[2];
extern UvList gFxUvList[20];
extern s16 gFxUvSingle[10];
extern s16 gStormShotReturnFrame[2];
extern s16 gChargeLargeFaceCount;
extern s16 gChargeMediumFaceCount;
extern s16 gChargeLargeVertCount;
extern s16 gVirtualBattle;
extern s16 gChargeMediumVertCount;
extern s16 gAquaShotAnglesY[2][24];
extern s16 gFxAction[6][2];
extern POLY_FT4 *gReflectBurstPrims[4];
extern s16 gFxType[2];
extern s16 gFxFrame[2];
extern s16 gFxActionPrev[6][2];
extern s16 gWaitPartAges[2][50];
extern s16 gStrikeDepth[2];
extern u16 *gReflectStormFaces;
extern SVECTOR gAquaShotPos[2];
extern s16 gHitBurstFrame[2];
extern s16 gChargeRingTurns[2][16];
extern u16 D_800EC240;
extern SVECTOR gStormShotPos[2];
extern s16 gStormShotSteps[2][50];
extern s16 gChargeRingMinRadius;
extern s16 gFxBufferSet;
extern s16 D_800EC328[2][20];
extern s16 gWaitPartSpeedX[2][50];
extern SVECTOR gReflectStormVerts[32];
extern s16 gWaitPartSpeedY[2][50];
extern s16 gWaitPartSpeedZ[2][50];
extern SVECTOR gStrikePos[2];
extern s16 gStrikeTargetX[2];
extern s16 gStrikeTargetY[2];
extern s16 gStrikeTargetZ[2];
extern s16 gStrikeAimOffsetX[2];
extern void *gFxCurPrim;
extern s16 gShotReturnFrame[2];
extern s16 gFxActionDone[6][2];
extern s16 gStormShotAnglesY[2][24];
extern s16 D_800EC798[2][24];
extern POLY_FT4 *gWaitPartPrims[4];
extern POLY_FT4 *gHitBurstPrims[4][8];
extern u16 gFxHitScale[2];
extern s16 gFireShotAnglesY[2][40];
extern s16 gAquaShotMediumSteps[2][24];
extern u16 *gChargeLargeFaces;
extern s16 gAquaShotAnglesX[2][24];
extern POLY_FT4 *gReflectStormPrims[4];
extern s16 gWaitFrame[2];
extern POLY_FT4 *gChargeRingPrims[4];
extern POLY_FT4 *gChargeRayPrims[4];
extern s16 gStormArcPicture;
extern u16 *gChargeMediumFaces;
extern s16 gShotLength[2];
extern SVECTOR gChargeLargeVerts[32];
extern s16 gStrikeFrame[2];
extern s16 gChargeRingSteps[2][16];
extern POLY_FT4 *gStrikeSparkPrims[4][4];
extern s16 gStrikeLength;
extern u16 gShotMediumPictureCount;
extern s16 gHitBurstPictureCount;
extern s16 gStrikeTrailCount;
extern u16 gWaitPartX[2][50];
extern u16 gWaitPartY[2][50];
extern u16 gWaitPartZ[2][50];
extern SVECTOR gChargeMediumVerts[32];
extern s16 gFxSizeClass[2];
extern s16 D_800ECF38[2][16];
extern s16 gFxChargeTimer[2];
extern SVECTOR gFireShotPos[2];
extern s16 gReflectBurstVertCount;
extern POLY_FT4 *gStormArcPrims[4][5];
extern POLY_GT4 *gChargeLargePrims[4];
extern s16 gAquaShotReturning[2];
extern s16 gAquaShotFrame[2];
extern POLY_FT4 *gShotMediumPrims[4];
extern SVECTOR gShotModelRot;
extern SVECTOR gFxRot;
extern SVECTOR gStrikeImpactSpeeds[2][50];
extern s16 gStormShotMediumSteps[2][24];
extern s16 gFxCritical[2];
extern s16 gAquaShotSteps[2][50];
extern s16 gStormArcPhases[2][15];
extern s16 gStormShotReturning[2];
extern s16 gStormShotAnglesX[2][24];
extern s16 D_800ED520[2][24];
extern s16 gStormShotFrame[2];
extern POLY_FT4 *gStrikeTrailSmallPrims[4];
extern s16 gStormArcAngles[2][15];
extern s16 D_800ED5D8[2][24];
extern POLY_GT4 *gChargeMediumPrims[4];
extern s16 gAquaShotLength[2];
extern s16 gStormShotLength[2];
extern SVECTOR gAquaShotStartPos[2];
extern s16 gShotReturnHitFrame[2];
extern s16 gReflectBurstFaceCount;
extern SVECTOR gStormShotStartPos[2];
extern s16 gShotHitFrame[2];
extern s16 gShotFrame[2];
extern SVECTOR gStrikeStartPos[2];
extern POLY_FT4 *gStrikeTrailLargePrims[4];
extern s16 gFxOn[30][2];
extern s16 gHitBurstPartCount;
extern POLY_FT4 *gFireShotPrims[4][2];
extern POLY_GT4 *gFireShotCorePrims[4];
extern POLY_FT4 *gStormShotPrims[4][2];
extern s16 gReflectStormVertCount;
extern s16 D_800ED772;
extern s16 gReflectBurstFrame[2];
extern POLY_FT4 *gAquaShotPrims[4][2];
extern s16 gFireShotCoreStep;
extern POLY_FT4 *gChargeGlowPrims[4];
extern SVECTOR gStrikeImpactPositions[2][50];
#ifndef VERSION_JP
extern s32 gFxPaused;
#endif
extern s16 gStrikeImpactFrame[2];
extern s16 gWaitGroupCount[2];
extern s16 gAquaShotReturnHitFrame[2];
extern s16 gStormShotReturnHitFrame[2];
extern s16 gWaitGroupMax[2];
extern s16 gAquaShotHitFrame[2];
extern s16 gStormShotHitFrame[2];
extern s16 gReflectStormFaceCount;
extern u16 D_800EDAFA;
extern u16 D_800EDAFC;
extern s16 gShotReturning[2];
extern SVECTOR gShotStartPos[2];
extern s32 gFlashStep;
extern s32 gFlashMode;
extern s32 gFighterPartCounts[2];
extern s32 gEffectPartCount;
extern s32 gPendingDamage[2];
extern s32 gCamOrbitMotion;
extern VECTOR gCamOrbitOffset;
extern s32 gEvadeState;
extern s32 gFlashLevel;
extern s32 gCommands[2][2];
extern s32 gBattleRound;
extern s16 gFxSeq[2];
extern CamSwing gCamSwing;
/* Battle_EndTwoPlayerWin (US) writes the entry 2 or 3 of gFxSeq, which has 2 entries. On the
   PS1 that place is the first number of gCamSwing. A host can put the two objects apart. */
#if defined(PSX) || defined(VERSION_JP)
#define END_FX_SEQ(n) gFxSeq[n]
#else
#define END_FX_SEQ(n) (*((n) < 2 ? &gFxSeq[n] : (s16 *)&gCamSwing + ((n) - 2)))
#endif
extern s32 gCommandInput[2][2];
extern s32 gDemoFrame;
extern Vibration gVibration[2];
extern FighterAnim gFighterAnim[2];
extern CamOrbit gCamOrbit;
extern s32 D_800EDBF0;
extern s32 gModelPartCount;
extern s32 D_800EDBF8;
extern s32 gFxSeqFighter;
extern s32 gBattleFlags;
extern LogRow gRoundLog[100];
extern void (*gCurCommandFunc)(void);
extern s16 gAiSettings[3];
extern void (*gFxSeqFunc)(void);
extern s32 gRoundLogIndex;
extern void (*gCurEndFunc)(void);
extern s32 gBattleOptions[5];
extern void (*gCurEvadeFunc)(void);
extern POLY_FT4 gArenaBackPrims[2][5];
extern POLY_FT4 gArenaNearPrims[2][10];
extern s32 gCommandUser;
extern FighterStats gFighterStats[2];
extern SVECTOR gArenaVert;
extern DVECTOR gArenaPoints[22][22];
extern s32 gBattleTurn;
extern FighterStatus gFighterStatus[2];
extern s16 gAiMood[2];
extern s32 gCamLastArenaYaw;
extern GsDOBJ2 gFighterModels[2][20];
extern ClipArea gHorizonClipPrims[2];
extern s32 gCamMode;
extern void (*gCurPhaseFunc)(void);
extern Rect gClipRect;
extern s32 gArenaDepthCues[22][22];
extern s32 gCommandTarget;
extern s32 gSeRequest[2];
extern GsCOORDINATE2 gFighterEffectCoords[2][20];
extern s32 gBattlePhase;
extern GsCOORDINATE2 gArenaFloorCoord;
#ifndef VERSION_JP
extern s32 gBattlePadPressed;
#endif
extern SVECTOR D_800F0578[2][20];
extern POLY_GT4 gArenaFloorPrims[2][441];
extern s32 gArenaId;
extern ClipArea gScreenClipPrims[2];
extern SVECTOR gArenaFloorRot;
#ifndef VERSION_JP
extern s32 gBattlePausedPhase;
#endif
extern ViewLine gCamLine;
#ifndef VERSION_JP
extern s32 gPausedFlashStep;
#endif

/* ------------------------------------- bytes that no C reads (UNKNOWN) */

extern u8 D_800C924C[4];
extern u8 D_800C9264[0xC];
extern u8 D_800C92A4[0xC];
extern u8 D_800C92C4[4];
extern u8 D_800C92D4[0xC];
extern u8 D_800C9324[4];
extern u8 D_800C9338[8];
extern u8 D_800C9924[0xC];
extern u8 D_800C9B04[0xC];
extern u8 D_800C9B84[0xC];
extern u8 D_800C9D24[0xC];
extern u8 D_800CA03C[4];
extern u8 D_800CA0B4[0xC];
extern u8 D_800CA714[0xC];
extern u8 D_800CA8F4[0xC];
extern u8 D_800CA974[0xC];
extern u8 D_800CAD14[0xC];
extern u8 D_800CAE34[0xC];
extern u8 D_800CAFD4[0xC];
extern u8 D_800CB1B4[0xC];
extern u8 D_800CB234[0xC];
extern u8 D_800CB3D4[0xC];
extern u8 D_800CB5EC[4];
extern u8 D_800CB664[0xC];
#ifdef VERSION_JP
extern u8 D_800C72E4_jp[4];
extern u8 D_800E99B4_jp[4];
extern u8 D_800E9F6C_jp[4];
extern u8 D_800E9F78_jp[4];
extern u8 D_800EA130_jp[4];
extern u8 D_800EA19C_jp[4];
extern u8 D_800EA1C0_jp[8];
extern u8 D_800EA1FC_jp[4];
extern u8 D_800EA2E4_jp[4];
extern u8 D_800EA32C_jp[4];
extern u8 D_800EA40C_jp[4];
extern u8 D_800EA7F8_jp[8];
extern u8 D_800EA818_jp[0x28];
extern u8 D_800EA914_jp[4];
extern u8 D_800EA9B0_jp[8];
extern u8 D_800EAABC_jp[4];
extern u8 D_800EAB54_jp[4];
extern u8 D_800EAB6C_jp[4];
extern u8 D_800EAB9C_jp[4];
extern u8 D_800EACA4_jp[4];
extern u8 D_800EAD6C_jp[4];
extern u8 D_800EB0CC_jp[4];
extern u8 D_800EB114_jp[4];
extern u8 D_800EB13C_jp[4];
extern u8 D_800EB5F4_jp[4];
extern u16 D_800EB5FE_jp;
extern u8 D_800EB660_jp[0x20];
extern u8 D_800EBA54_jp[4];
extern u8 D_800EBDB4_jp[4];
extern u8 D_800EBE04_jp[4];
extern u8 D_800EC12C_jp[4];
extern u8 D_800EC220_jp[8];
extern u8 D_800EC230_jp[0x18];
extern u8 D_800EC9E4_jp[4];
extern u8 D_800EC9FC_jp[4];
extern u8 D_800ECA48_jp[8];
extern u8 D_800ECA54_jp[4];
extern u8 D_800ECA74_jp[4];
extern u8 D_800ECA9C_jp[4];
extern u8 D_800ECB1C_jp[4];
extern u8 D_800ECDB8_jp[4];
extern u8 D_800ECDF4_jp[4];
extern u8 D_800ECE44_jp[4];
extern u8 D_800ED5E4_jp[4];
extern u8 D_800ED924_jp[0xC];
extern u8 D_800EE608_jp[4];
extern u8 D_800F9A8C_jp[4];
extern u8 D_800F9ABC_jp[4];
extern u8 D_800F9AD8_jp[8];
#else
extern u8 D_800EB874[4];
extern u8 D_800EC064[4];
extern u8 D_800EC0E0[8];
extern u8 D_800EC1FC[4];
extern u8 D_800EC244[4];
extern u8 D_800EC324[4];
extern u8 D_800EC710[0x28];
extern u8 D_800EC88C[0xC];
extern u8 D_800EC99C[4];
extern u8 D_800ECA14[4];
extern u8 D_800ECA44[4];
extern u8 D_800ECB4C[4];
extern u8 D_800ECF34[4];
extern u8 D_800ECF7C[4];
extern u8 D_800ECF94[4];
extern u8 D_800ECFE8[0x10];
extern u8 D_800ED3B4[4];
extern u8 D_800ED584[4];
extern u8 D_800ED5D4[4];
extern u8 D_800ED71C[4];
extern u8 D_800ED79C[4];
extern u8 D_800EDAD8[8];
extern u8 D_800EDB04[4];
extern u8 D_800EDB28[8];
extern u8 D_800EDB34[4];
extern u8 D_800EDB44[4];
extern u8 D_800EDB60[8];
extern u8 D_800EDBA4[4];
extern u8 D_800EDC04[4];
extern u8 D_800EE0BC[4];
extern u8 D_800EE0D4[0x14];
extern u8 D_800EE5B4[4];
extern u8 D_800EE638[8];
extern u8 D_800EE648[0x18];
extern u8 D_800EEDF4[4];
extern u8 D_800EEE40[8];
extern u8 D_800EF88C[4];
extern u8 D_800F051C[4];
extern u8 D_800F0574[4];
extern u8 D_800FB9E4[4];
extern u8 D_800FBA0C[4];
extern u8 D_800FBA28[8];
#endif

/* ------------------------- the functions that the tables point to */

void Battle_Load(void);
void Battle_Init(void);
void Battle_Intro(void);
void Battle_EnterCommands(void);
void Battle_ResolveRound(void);
void Battle_PlayRound(void);
void Battle_End(void);
void Battle_PauseMenu(void);
void Battle_CmdAdvance(void);
void Battle_CmdRetreat(void);
void Battle_CmdAttack(void);
void Battle_CmdSpecial(void);
void Battle_CmdReflect(void);
void Battle_CmdWait(void);
void Battle_EvadeRealign(void);
void Battle_EvadeCircle(void);
void Battle_EvadeBoth(void);
void Battle_EndOnePlayerWin(void);
void Battle_EndOnePlayer(void);
void Battle_EndTwoPlayerDraw(void);
void Battle_EndTwoPlayerWin(void);
void Fx_SeqAttack(void);
void Fx_SeqSpecial(void);
void Fx_SeqDefeat(void);
void Fx_SeqWait(void);
#ifndef VERSION_JP
void Battle_PadPause(void);
#endif

#endif

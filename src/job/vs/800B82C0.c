#include "vs.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
void Fx_ResetState(void);
/* Fx_InitDefeatDome, Fx_InitShotStorm9, Fx_InitChargeFire10, Fx_InitChargeAqua10 and Fx_InitChargeStorm10
   take one argument in src/job/vs, but retail passes arg0 in a1 to each: the
   caller saw a two-argument prototype. */
void Fx_InitHitBurst(s32 arg0, u8 *arg1);
void Fx_InitDefeatDome(s32 arg0, u8 *arg1);
void Fx_InitStrikeSparks(s16 arg0, u8 *arg1);
void Fx_InitReflectBurst(s16 arg0, u8 *arg1);
void Fx_InitReflectBurstStorm(s16 arg0, u8 *arg1);
void Fx_InitChargeGlow(s16 arg0, u8 *arg1);
void Fx_InitFireShotParts(s16 arg0, u8 *arg1);
void Fx_InitWaitParts(s32 arg0, u8 *arg1);
void Fx_InitChargeRings(s16 arg0, u8 *arg1);
void Fx_InitChargeRays(s16 arg0, u8 *arg1);
void Fx_InitFireShotCore(s16 arg0, u8 *arg1);
void Fx_InitStrikeTrailSmall(s16 arg0, u8 *arg1);
void Fx_InitStormShotParts(s16 arg0, u8 *arg1, s16 arg2);
void Fx_InitAquaShotParts(s16 arg0, u8 *arg1);
void Fx_InitStormShotArcs(s16 arg0, u8 *arg1);
void Fx_InitStrikeTrailLarge(s16 arg0, u8 *arg1);
void Fx_InitShotPartsMedium(s16 arg0, u8 *arg1);
void Fx_InitChargeMeshMedium(s16 arg0, u8 *arg1);
void Fx_InitChargeMeshLarge(s16 arg0, u8 *arg1);
void Fx_InitShotFireLarge(s32 arg0, u8 *arg1);
void Fx_InitShotAquaLarge(s32 arg0, u8 *arg1);
void Fx_InitShotStormLarge(s32 arg0, u8 *arg1);
void Fx_InitShotStorm9(s32 arg0, u8 *arg1);
void Fx_InitChargeFire10(s32 arg0, u8 *arg1);
void Fx_InitShotFire10(s32 arg0, u8 *arg1);
void Fx_InitChargeAqua10(s32 arg0, u8 *arg1);
void Fx_InitShotAqua10(s32 arg0, u8 *arg1);
void Fx_InitChargeStorm10(s32 arg0, u8 *arg1);
void Fx_InitShotStorm10(s32 arg0, u8 *arg1);

/* Fill both buffers of a pair of POLY_FT4 tables: tbl[idx * 2] and
   tbl[idx * 2 + 1]. The s32 copy n and the counters m and q are their own
   pseudos in each use (see NOTES.md): this sets the register choice. */
#define POLY_FILL(tbl, idx, cnt, c, t)               \
    {                                                \
        s32 n = (idx);                               \
        s32 m;                                       \
        s32 q;                                       \
        POLY_FT4 *p;                                 \
        for (m = 0; m < 2; m++) {                    \
            for (q = 0; q < (cnt); q++) {            \
                p = &(tbl)[n * 2 + m][q];            \
                p->tag = 0x09000000;                 \
                p->clut = (c);                       \
                p->code = 0x2E;                      \
                p->tpage = (t);                      \
            }                                        \
        }                                            \
    }

/* US 0x800B82C0 */
void Fx_BuildPrims(u8 *arg0) {
    s16 i;
    s16 j;
    s16 k;

    Fx_ResetState();
    for (i = 0; i < 2; i++) {
        if (gFighterStats[i].unk3C < 3) {
            gFxSizeClass[i] = 0;
        } else if (gFighterStats[i].unk3C < 5) {
            gFxSizeClass[i] = 1;
        } else if (gFighterStats[i].unk3C == 9) {
            gFxSizeClass[i] = 4;
        } else if (gFighterStats[i].unk3C < 10) {
            gFxSizeClass[i] = 2;
        } else {
            gFxSizeClass[i] = 3;
        }
        gFxType[i] = gFighterStats[i].unk0;
    }
    gFxPrimAlloc = gFxPrimPool;
    for (i = 0; i < 2; i++) {
        if (gFxType[i] == 0) {
            gHitPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x4B0;
            gHitPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x4B0;
            POLY_FILL(gHitPrims, i, 0x1E, 0x3C1C, 0x27);
        } else if (gFxType[i] == 1) {
            gHitPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x320;
            gHitPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x320;
            POLY_FILL(gHitPrims, i, 0x14, 0x3CDC, 0x29);
        } else {
            gHitPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x140;
            gHitPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x140;
            POLY_FILL(gHitPrims, i, 8, 0x3CDE, 0x29);
        }
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 8; k++) {
                gHitBurstPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0xF0;
            }
        }
        Fx_InitHitBurst(i, arg0);
        Fx_InitDefeatDome(i, arg0);
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 4; k++) {
                gStrikeSparkPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0x280;
            }
        }
        Fx_InitStrikeSparks(i, arg0);

        gReflectBurstPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
        gFxPrimAlloc += 0x500;
        gReflectBurstPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
        gFxPrimAlloc += 0x500;
        Fx_InitReflectBurst(i, arg0);

        gReflectStormPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
        gFxPrimAlloc += 0x500;
        gReflectStormPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
        gFxPrimAlloc += 0x500;
        Fx_InitReflectBurstStorm(i, arg0);

        gChargeGlowPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
        gFxPrimAlloc += 0x28;
        gChargeGlowPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
        gFxPrimAlloc += 0x28;
        Fx_InitChargeGlow(i, arg0);

        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                gFireShotPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0x7D0;
            }
        }
        Fx_InitFireShotParts(i, arg0);

        gWaitPartPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
        gFxPrimAlloc += 0x7D0;
        gWaitPartPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
        gFxPrimAlloc += 0x7D0;
        Fx_InitWaitParts(i, arg0);

        if (gFxSizeClass[i] < 2) {
            gChargeRingPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x280;
            gChargeRingPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x280;
            Fx_InitChargeRings(i, arg0);

            gChargeRayPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x280;
            gChargeRayPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x280;
            Fx_InitChargeRays(i, arg0);

            gFireShotCorePrims[i * 2] = (POLY_GT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x1A0;
            gFireShotCorePrims[i * 2 + 1] = (POLY_GT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x1A0;
            Fx_InitFireShotCore(i, arg0);

            if (gFxSizeClass[i] == 0) {
                gStrikeTrailSmallPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0xC8;
                gStrikeTrailSmallPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0xC8;
                Fx_InitStrikeTrailSmall(i, arg0);

                if (gFxType[i] == 1) {
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 2; k++) {
                            gAquaShotPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                            gFxPrimAlloc += 0x7D0;
                        }
                    }
                    Fx_InitAquaShotParts(i, arg0);
                } else if (gFxType[i] == 2) {
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 2; k++) {
                            gStormShotPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                            gFxPrimAlloc += 0x7D0;
                        }
                    }
                    Fx_InitStormShotParts(i, arg0, 0x32);
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 5; k++) {
                            gStormArcPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                            gFxPrimAlloc += 0x258;
                        }
                    }
                    Fx_InitStormShotArcs(i, arg0);
                }
            } else {
                gStrikeTrailLargePrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0xC8;
                gStrikeTrailLargePrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0xC8;
                Fx_InitStrikeTrailLarge(i, arg0);

                gShotMediumPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0x320;
                gShotMediumPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0x320;
                Fx_InitShotPartsMedium(i, arg0);

                gChargeMediumPrims[i * 2] = (POLY_GT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0x410;
                gChargeMediumPrims[i * 2 + 1] = (POLY_GT4 *)gFxPrimAlloc;
                gFxPrimAlloc += 0x410;
                Fx_InitChargeMeshMedium(i, arg0);

                if (gFxType[i] == 1) {
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 2; k++) {
                            gAquaShotPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                            gFxPrimAlloc += 0x7D0;
                        }
                    }
                    Fx_InitAquaShotParts(i, arg0);
                } else if (gFxType[i] == 2) {
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 2; k++) {
                            gStormShotPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                            gFxPrimAlloc += 0x7D0;
                        }
                    }
                    Fx_InitStormShotParts(i, arg0, 0x32);
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 5; k++) {
                            gStormArcPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                            gFxPrimAlloc += 0x258;
                        }
                    }
                    Fx_InitStormShotArcs(i, arg0);
                }
            }
        } else if (gFxSizeClass[i] == 2 || gFxSizeClass[i] == 4) {
            gChargeLargePrims[i * 2] = (POLY_GT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x410;
            gChargeLargePrims[i * 2 + 1] = (POLY_GT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x410;
            Fx_InitChargeMeshLarge(i, arg0);

            gChargeRingPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x280;
            gChargeRingPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x280;
            Fx_InitChargeRings(i, arg0);

            gChargeRayPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x280;
            gChargeRayPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0x280;
            Fx_InitChargeRays(i, arg0);

            gStrikeTrailLargePrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0xC8;
            gStrikeTrailLargePrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0xC8;
            Fx_InitStrikeTrailLarge(i, arg0);

            if (gFxType[i] == 0) {
                if (gFxSizeClass[i] == 2) {
                    Fx_InitShotFireLarge(i, arg0);
                } else {
                    gShot9PuffPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
                    gFxPrimAlloc += 0x500;
                    gShot9PuffPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
                    gFxPrimAlloc += 0x500;
                    POLY_FILL(gShot9PuffPrims, i, 0x20, 0x3C1C, 0x27);
                }
            } else if (gFxType[i] == 1) {
                for (j = 0; j < 2; j++) {
                    for (k = 0; k < 2; k++) {
                        gAquaShotPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                        gFxPrimAlloc += 0x7D0;
                    }
                }
                Fx_InitAquaShotParts(i, arg0);
                if (gFxSizeClass[i] == 2) {
                    Fx_InitShotAquaLarge(i, arg0);
                } else {
                    gShot9PuffPrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
                    gFxPrimAlloc += 0x500;
                    gShot9PuffPrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
                    gFxPrimAlloc += 0x500;
                    POLY_FILL(gShot9PuffPrims, i, 0x20, 0x3CDC, 0x29);
                }
            } else {
                for (j = 0; j < 2; j++) {
                    for (k = 0; k < 2; k++) {
                        gStormShotPrims[i * 2 + j][k] = (POLY_FT4 *)gFxPrimAlloc;
                        gFxPrimAlloc += 0x28;
                    }
                }
                Fx_InitStormShotParts(i, arg0, 1);
                if (gFxSizeClass[i] == 2) {
                    Fx_InitShotStormLarge(i, arg0);
                } else {
                    Fx_InitShotStorm9(i, arg0);
                }
            }
        } else {
            gStrikeTrailLargePrims[i * 2] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0xC8;
            gStrikeTrailLargePrims[i * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
            gFxPrimAlloc += 0xC8;
            Fx_InitStrikeTrailLarge(i, arg0);

            if (gFxType[i] == 0) {
                Fx_InitChargeFire10(i, arg0);
                Fx_InitShotFire10(i, arg0);
            } else if (gFxType[i] == 1) {
                Fx_InitChargeAqua10(i, arg0);
                Fx_InitShotAqua10(i, arg0);
            } else {
                Fx_InitChargeStorm10(i, arg0);
                Fx_InitShotStorm10(i, arg0);
            }
        }
    }
}

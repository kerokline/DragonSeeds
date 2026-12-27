#include "vs.h"
#include "smooth.h"

void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);
void GsSortSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);
s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
void Hud_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

#define ANG_HI (*(s16 *)((u8 *)gBattleState + 0x42))

#ifdef VERSION_JP
#define SPR_GAUGE 7
#else
#define SPR_GAUGE 6
#endif

/* US 0x800C1594 */
void Hud_Draw(void) {
    s32 s2;
    s32 s4;
    s32 s1;
    s32 s3;
    s16 size;
    FighterStats *p;

    if (!(gBattleFlags & 0x80)) {
        return;
    }
    SMOOTH_PLACE(1000, 0, 0);
    Tex_SetSprite(0, &gSprites[0], 1, 0);
    gSprites[0].u = 0;
    gSprites[0].x = -0x20;
    gSprites[0].y = -0x60;
    gSprites[0].w = 0x40;
    gSprites[0].h = 0x18;
    gSprites[0].v = 0x80;
    gSprites[0].cy += 2;
    GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
    if (gBattleState[2] == 0) {
        gSprites[0].attribute = 0x50000000;
        gSprites[0].x = -0x10;
        gSprites[0].y = -0x58;
        gSprites[0].w = 0x20;
        gSprites[0].h = 8;
        gSprites[0].u = 0x40;
        gSprites[0].v = 0x90;
        gSprites[0].r = (u32)(rsin(ANG_HI) + 0x1000) >> 6;
        gSprites[0].g = (u32)(rsin(ANG_HI) + 0x1000) >> 6;
        gSprites[0].b = (u32)(rsin(ANG_HI) + 0x1000) >> 6;
        SMOOTH_SPRITE(&gSprites[0], 0, 0);
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
    }
    Tex_SetSprite(0, &gSprites[0], 1, 1);
    gSprites[0].x = (gRangeMarkOrbits[gBattleState[2]][1] * rsin(gBattleState[16]) >> 12) - 8;
    gSprites[0].y = (gRangeMarkOrbits[gBattleState[2]][0] * rcos(gBattleState[16]) >> 12) - 0x5C;
    size = 0x10;
    gSprites[0].w = size;
    gSprites[0].h = size;
    gSprites[0].u = 0xC0;
    gSprites[0].v = 0x70;
    gSprites[0].r = (u32)(rsin(ANG_HI) + 0x1000) >> 6;
    gSprites[0].g = (u32)(rsin(ANG_HI) + 0x1000) >> 6;
    gSprites[0].b = (u32)(rsin(ANG_HI) + 0x1000) >> 6;
    gSprites[0].cy += 4;
    SMOOTH_SPRITE(&gSprites[0], 1, 0);
    GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
    gSprites[0].x = (gRangeMarkOrbits[gBattleState[2]][1] * rsin(gBattleState[16] + 0x800) >> 12) - 8;
    gSprites[0].y = (gRangeMarkOrbits[gBattleState[2]][0] * rcos(gBattleState[16] + 0x800) >> 12) - 0x5C;
    SMOOTH_SPRITE(&gSprites[0], 2, 0);
    GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
    gBattleState[16] = (gBattleState[16] + 0xB00040) & 0xFFF0FFF;
    Tex_SetSprite(SPR_GAUGE, &gSprites[0], 1, 0);
    gSprites[0].x = -0x48;
    gSprites[0].u += 0x20;
    s4 = gSprites[0].u;
    gSprites[0].w = size;
    gSprites[0].h = size;
    gSprites[0].y = -0x54;
    s3 = 0x10;
#ifdef VERSION_JP
    if ((u16)gBattlePhase == 3 || (u16)gBattlePhase == 7) {
#else
    if ((u16)gBattlePhase == 3 || (u16)gBattlePhase == 7 || (u16)gBattlePausedPhase == 3 || (u16)gBattlePausedPhase == 7) {
#endif
        for (s1 = 0; s1 < 2; s1++) {
            for (s2 = 0; s2 < 2; s2++) {
                gSprites[0].u = s4;
                if (gCommandInput[s1][s2] != -1) {
                    gSprites[0].u = s4 - 0x20;
                }
                GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
                gSprites[0].x += s3;
            }
            gSprites[0].x = 0x38;
            gSprites[0].y = -0x54;
            s3 = -0x10;
        }
    }
    if (gBattleState[1] >= 0 && gBattlePhase == 3) {
        s2 = gBattleState[1];
        s2 = s2 / 30;
        if (s2 < 16) {
            if (s2 > 10) {
                if (gBattleState[1] % 10 == 0) {
                    gBattleState[17] ^= 1;
                }
            } else if (s2 > 4) {
                if (gBattleState[1] % 5 == 0) {
                    gBattleState[17] ^= 1;
                }
            } else if (s2 > 1) {
                if (gBattleState[1] & 1) {
                    gBattleState[17] ^= 1;
                }
            } else {
                gBattleState[17] ^= 1;
            }
            if (gBattleState[17] == 1) {
                Tex_SetSprite(SPR_GAUGE, &gSprites[0], 1, 0);
                gSprites[0].x = -0x48;
                gSprites[0].y = -0x54;
                gSprites[0].w = 0x10;
                gSprites[0].h = 0x10;
                s3 = 0x10;
                gSprites[0].u += s3;
                for (s2 = 0; s2 < 2; s2++) {
                    for (s4 = 0; s4 < 2; s4++) {
                        if (gCommandInput[s2][s4] == -1) {
                            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
                        }
                        gSprites[0].x += s3;
                    }
                    gSprites[0].x = 0x38;
                    gSprites[0].y = -0x54;
                    s3 = -0x10;
                }
            }
        }
    }
    s2 = gBattleState[0] / 30;
    s4 = s2 / 60;
    Hud_DrawNumber(2, s4, 0x64, 0x54, 1);
    s4 = s2 - s4 * 60;
    if (s4 < 10) {
        Hud_DrawNumber(2, 0, 0x84, 0x54, 1);
    }
    Hud_DrawNumber(2, s4, 0x94, 0x54, 1);
    Tex_SetSprite(0, &gSprites[0], 0, 0);
    gSprites[0].x = 0x64;
    gSprites[0].y = 0x54;
    gSprites[0].w = 0x10;
    gSprites[0].h = 0x10;
    gSprites[0].u = 0xB0;
    gSprites[0].v = 0x70;
    gSprites[0].cy += 5;
    GsSortFastSprite(&gSprites[0], &gOt1[gActiveBuffer], 1);
    if ((gBattleFlags & 8) || gBattleSetup.unk2 != 2) {
        Hud_DrawNumber(0, gFighterStatus[0].unk0, -0x90, -0x64, 0);
        s2 = gFighterStats[0].unkC;
        if (s2 < gFighterStats[1].unkC) {
            s2 = gFighterStats[1].unkC;
        }
        s1 = gFighterStatus[0].unk0 * 100 / s2;
        if (s1 >= 0) {
            Tex_SetSprite(SPR_GAUGE, &gSprites[0], 0, 0);
            gSprites[0].x = -0x92;
            gSprites[0].y = -0x5C;
            gSprites[0].h = 8;
            gSprites[0].w = s1;
            gSprites[0].u += 6;
            gSprites[0].v += 0x18;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        }
        if (gBattleFlags & 0x800) {
            gSprites[0].x = gSprites[0].w - 0x92;
            gSprites[0].w = gPendingDamage[0];
            gSprites[0].v += 8;
            SMOOTH_BAR(&gSprites[0], 3, -gPendingDamage[0]);
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        }
        if (gFighterStats[0].unk34 > 0) {
            Hud_DrawNumber(1, gFighterStats[0].unk34, -0x28, -0x54, 1);
        }
        Tex_SetSprite(SPR_GAUGE, &gSprites[0], 0, 0);
        gSprites[0].x = -0x98;
        gSprites[0].y = -0x5C;
        gSprites[0].w = 0x70;
        gSprites[0].h = 8;
        gSprites[0].u += 0;
        gSprites[0].v += 0x10;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
    }
    if (gBattleFlags & 8) {
        Hud_DrawNumber(0, gFighterStatus[1].unk0, 0x90, -0x64, 1);
        s2 = gFighterStats[0].unkC;
        if (s2 < gFighterStats[1].unkC) {
            s2 = gFighterStats[1].unkC;
        }
        s1 = gFighterStatus[1].unk0 * 100 / s2;
        if (s1 >= 0) {
            Tex_SetSprite(SPR_GAUGE, &gSprites[0], 0, 0);
            gSprites[0].x = 0x92 - s1;
            gSprites[0].y = -0x5C;
            gSprites[0].w = s1;
            gSprites[0].h = 8;
            gSprites[0].u += 6;
            gSprites[0].v += 0x18;
            GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        }
        if (gBattleFlags & 0x1000) {
            gSprites[0].x = gSprites[0].x - gPendingDamage[1];
            gSprites[0].w = gPendingDamage[1];
            gSprites[0].v += 8;
            SMOOTH_BAR(&gSprites[0], 4, -gPendingDamage[1]);
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        }
        if (gFighterStats[1].unk34 > 0) {
            Hud_DrawNumber(1, gFighterStats[1].unk34, 0x28, -0x54, 0);
        }
        Tex_SetSprite(SPR_GAUGE, &gSprites[0], 0, 0);
        gSprites[0].x = 0x28;
        gSprites[0].y = -0x5C;
        gSprites[0].w = 0x70;
        gSprites[0].h = 8;
        gSprites[0].u += 0;
        gSprites[0].v += 0x10;
        GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
    }
#ifndef VERSION_JP
    if (!(gBattleFlags & 0x100000))
#endif
    {
        for (s2 = 0; s2 < 2; s2++) {
            if (gBattleFlags & gDamageShownBits[s2]) {
                gPendingDamage[s2]--;
                if (gPendingDamage[s2] < 0) {
                    gPendingDamage[s2] = -1;
                    gBattleFlags &= ~gDamageShownBits[s2];
                }
            }
        }
    }
    if ((gBattleFlags & 0x10) || gBattleSetup.unk2 != 2) {
        Tex_SetSprite(SPR_GAUGE, &gSprites[2], 0, 0);
        gSprites[2].x = -0x98;
        gSprites[2].y = -0x54;
        gSprites[2].w = 0x10;
        gSprites[2].h = 0x10;
        s4 = gSprites[2].u;
        gSprites[2].u = s4 + 0x40 + ((u8)gFighterStats[0].unk0 << 4);
        Tex_SetSprite(0, &gSprites[3], 0, 0);
        gSprites[3].x = -0x88;
        gSprites[3].y = -0x50;
        gSprites[3].w = 8;
        gSprites[3].h = 8;
        gSprites[3].u = 0xF8;
        gSprites[3].v = 0x40;
        GsSortFastSprite(&gSprites[2], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[3], &gOt0[gActiveBuffer], 1);
        Hud_DrawNumber(0, gFighterStats[0].unk4, -0x80, -0x50, 0);
    }
    if (gBattleFlags & 0x10) {
        p = gFighterStats;
        gSprites[2].x = 0x48;
        gSprites[3].x = 0x58;
        gSprites[2].u = s4 + 0x40 + (p[1].unk0 << 4);
        GsSortFastSprite(&gSprites[2], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[3], &gOt0[gActiveBuffer], 1);
        Hud_DrawNumber(0, p[1].unk4, 0x60, -0x50, 0);
    }
    if ((gBattleFlags & 0x2000) || gBattleSetup.unk2 != 2) {
        Tex_SetSprite(SPR_GAUGE, &gSprites[2], 0, 0);
        gSprites[2].x = -0x70;
        gSprites[2].y = -0x54;
        gSprites[2].w = 0x10;
        gSprites[2].h = 0x10;
        gSprites[2].u += 0x30;
        Tex_SetSprite(0, &gSprites[3], 0, 0);
        gSprites[3].x = -0x60;
        gSprites[3].y = -0x50;
        gSprites[3].w = 8;
        gSprites[3].h = 8;
        gSprites[3].u = 0xF8;
        gSprites[3].v = 0x40;
        GsSortFastSprite(&gSprites[2], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[3], &gOt0[gActiveBuffer], 1);
        Hud_DrawNumber(0, gFighterStats[0].unk2C, -0x58, -0x50, 0);
    }
    if (gBattleFlags & 0x2000) {
        gSprites[2].x = 0x70;
        gSprites[3].x = 0x80;
        GsSortFastSprite(&gSprites[2], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[3], &gOt0[gActiveBuffer], 1);
        Hud_DrawNumber(0, gFighterStats[1].unk2C, 0x88, -0x50, 0);
    }
}

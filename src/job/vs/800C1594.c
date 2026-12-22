#include "common.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    s32 unk0;
    u8 pad4[0x20];
} Struct_800EEDF8;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    s32 unk4;
    u8 pad8[4];
    s32 unkC;
    u8 pad10[0x24];
    s32 unk34;
    u8 pad38[8];
} Struct_800EE5B8;

typedef struct {
    u8 pad0[0x14];
} Struct_8005AC58;

void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_80035E30(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
void func_80035610(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);
void Hud_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern s32 gBattleFlags;
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern Struct_8005AC58 gOt0[];
extern Struct_8005AC58 gOt1[];
extern s32 D_8008D610[];
extern s32 D_8009E4E0[][2];
extern u16 gBattlePhase;
extern u16 gBattlePausedPhase;
extern s32 gCommandInput[2][2];
extern s16 D_80084342;
extern Struct_800EEDF8 gFighterStatus[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gPendingDamage[];
extern s32 D_800EDB3C;
extern s32 D_800C8DCC[];
extern s32 D_800EE5E4;
extern s32 D_800EE624;

#define ANG_HI (*(s16 *)((u8 *)D_8008D610 + 0x42))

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
    Struct_800EE5B8 *p;

    if (!(gBattleFlags & 0x80)) {
        return;
    }
    Tex_SetSprite(0, &gSprites[0], 1, 0);
    gSprites[0].u = 0;
    gSprites[0].x = -0x20;
    gSprites[0].y = -0x60;
    gSprites[0].w = 0x40;
    gSprites[0].h = 0x18;
    gSprites[0].v = 0x80;
    gSprites[0].cy += 2;
    func_80035E30(&gSprites[0], &gOt0[D_800972FC], 2);
    if (D_8008D610[2] == 0) {
        gSprites[0].attribute = 0x50000000;
        gSprites[0].x = -0x10;
        gSprites[0].y = -0x58;
        gSprites[0].w = 0x20;
        gSprites[0].h = 8;
        gSprites[0].u = 0x40;
        gSprites[0].v = 0x90;
        gSprites[0].r = (u32)(func_800340D0(ANG_HI) + 0x1000) >> 6;
        gSprites[0].g = (u32)(func_800340D0(ANG_HI) + 0x1000) >> 6;
        gSprites[0].b = (u32)(func_800340D0(ANG_HI) + 0x1000) >> 6;
        func_80035E30(&gSprites[0], &gOt0[D_800972FC], 2);
    }
    Tex_SetSprite(0, &gSprites[0], 1, 1);
    gSprites[0].x = (D_8009E4E0[D_8008D610[2]][1] * func_800340D0(D_8008D610[16]) >> 12) - 8;
    gSprites[0].y = (D_8009E4E0[D_8008D610[2]][0] * func_800341A0(D_8008D610[16]) >> 12) - 0x5C;
    size = 0x10;
    gSprites[0].w = size;
    gSprites[0].h = size;
    gSprites[0].u = 0xC0;
    gSprites[0].v = 0x70;
    gSprites[0].r = (u32)(func_800340D0(ANG_HI) + 0x1000) >> 6;
    gSprites[0].g = (u32)(func_800340D0(ANG_HI) + 0x1000) >> 6;
    gSprites[0].b = (u32)(func_800340D0(ANG_HI) + 0x1000) >> 6;
    gSprites[0].cy += 4;
    func_80035E30(&gSprites[0], &gOt0[D_800972FC], 1);
    gSprites[0].x = (D_8009E4E0[D_8008D610[2]][1] * func_800340D0(D_8008D610[16] + 0x800) >> 12) - 8;
    gSprites[0].y = (D_8009E4E0[D_8008D610[2]][0] * func_800341A0(D_8008D610[16] + 0x800) >> 12) - 0x5C;
    func_80035E30(&gSprites[0], &gOt0[D_800972FC], 1);
    D_8008D610[16] = (D_8008D610[16] + 0xB00040) & 0xFFF0FFF;
    Tex_SetSprite(SPR_GAUGE, &gSprites[0], 1, 0);
    gSprites[0].x = -0x48;
    gSprites[0].u += 0x20;
    s4 = gSprites[0].u;
    gSprites[0].w = size;
    gSprites[0].h = size;
    gSprites[0].y = -0x54;
    s3 = 0x10;
#ifdef VERSION_JP
    if (gBattlePhase == 3 || gBattlePhase == 7) {
#else
    if (gBattlePhase == 3 || gBattlePhase == 7 || gBattlePausedPhase == 3 || gBattlePausedPhase == 7) {
#endif
        for (s1 = 0; s1 < 2; s1++) {
            for (s2 = 0; s2 < 2; s2++) {
                gSprites[0].u = s4;
                if (gCommandInput[s1][s2] != -1) {
                    gSprites[0].u = s4 - 0x20;
                }
                func_80035E30(&gSprites[0], &gOt0[D_800972FC], 2);
                gSprites[0].x += s3;
            }
            gSprites[0].x = 0x38;
            gSprites[0].y = -0x54;
            s3 = -0x10;
        }
    }
    if (D_8008D610[1] >= 0 && *(s32 *)&gBattlePhase == 3) {
        s2 = D_8008D610[1];
        s2 = s2 / 30;
        if (s2 < 16) {
            if (s2 > 10) {
                if (D_8008D610[1] % 10 == 0) {
                    D_8008D610[17] ^= 1;
                }
            } else if (s2 > 4) {
                if (D_8008D610[1] % 5 == 0) {
                    D_8008D610[17] ^= 1;
                }
            } else if (s2 > 1) {
                if (D_8008D610[1] & 1) {
                    D_8008D610[17] ^= 1;
                }
            } else {
                D_8008D610[17] ^= 1;
            }
            if (D_8008D610[17] == 1) {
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
                            func_80035E30(&gSprites[0], &gOt0[D_800972FC], 1);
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
    s2 = D_8008D610[0] / 30;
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
    func_80035E30(&gSprites[0], &gOt1[D_800972FC], 1);
    if ((gBattleFlags & 8) || D_80084342 != 2) {
        Hud_DrawNumber(0, gFighterStatus[0].unk0, -0x90, -0x64, 0);
        s2 = D_800EE5B8[0].unkC;
        if (s2 < D_800EE5B8[1].unkC) {
            s2 = D_800EE5B8[1].unkC;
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
            func_80035E30(&gSprites[0], &gOt0[D_800972FC], 1);
        }
        if (gBattleFlags & 0x800) {
            gSprites[0].x = gSprites[0].w - 0x92;
            gSprites[0].w = gPendingDamage[0];
            gSprites[0].v += 8;
            func_80035E30(&gSprites[0], &gOt0[D_800972FC], 1);
        }
        if (D_800EE5B8[0].unk34 > 0) {
            Hud_DrawNumber(1, D_800EE5B8[0].unk34, -0x28, -0x54, 1);
        }
        Tex_SetSprite(SPR_GAUGE, &gSprites[0], 0, 0);
        gSprites[0].x = -0x98;
        gSprites[0].y = -0x5C;
        gSprites[0].w = 0x70;
        gSprites[0].h = 8;
        gSprites[0].u += 0;
        gSprites[0].v += 0x10;
        func_80035E30(&gSprites[0], &gOt0[D_800972FC], 1);
    }
    if (gBattleFlags & 8) {
        Hud_DrawNumber(0, gFighterStatus[1].unk0, 0x90, -0x64, 1);
        s2 = D_800EE5B8[0].unkC;
        if (s2 < D_800EE5B8[1].unkC) {
            s2 = D_800EE5B8[1].unkC;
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
            func_80035610(&gSprites[0], &gOt0[D_800972FC], 1);
        }
        if (gBattleFlags & 0x1000) {
            gSprites[0].x = gSprites[0].x - D_800EDB3C;
            gSprites[0].w = D_800EDB3C;
            gSprites[0].v += 8;
            func_80035E30(&gSprites[0], &gOt0[D_800972FC], 1);
        }
        if (D_800EE5B8[1].unk34 > 0) {
            Hud_DrawNumber(1, D_800EE5B8[1].unk34, 0x28, -0x54, 0);
        }
        Tex_SetSprite(SPR_GAUGE, &gSprites[0], 0, 0);
        gSprites[0].x = 0x28;
        gSprites[0].y = -0x5C;
        gSprites[0].w = 0x70;
        gSprites[0].h = 8;
        gSprites[0].u += 0;
        gSprites[0].v += 0x10;
        func_80035610(&gSprites[0], &gOt0[D_800972FC], 1);
    }
#ifndef VERSION_JP
    if (!(gBattleFlags & 0x100000))
#endif
    {
        for (s2 = 0; s2 < 2; s2++) {
            if (gBattleFlags & D_800C8DCC[s2]) {
                gPendingDamage[s2]--;
                if (gPendingDamage[s2] < 0) {
                    gPendingDamage[s2] = -1;
                    gBattleFlags &= ~D_800C8DCC[s2];
                }
            }
        }
    }
    if ((gBattleFlags & 0x10) || D_80084342 != 2) {
        Tex_SetSprite(SPR_GAUGE, &gSprites[2], 0, 0);
        gSprites[2].x = -0x98;
        gSprites[2].y = -0x54;
        gSprites[2].w = 0x10;
        gSprites[2].h = 0x10;
        s4 = gSprites[2].u;
        gSprites[2].u = s4 + 0x40 + (D_800EE5B8[0].unk0 << 4);
        Tex_SetSprite(0, &gSprites[3], 0, 0);
        gSprites[3].x = -0x88;
        gSprites[3].y = -0x50;
        gSprites[3].w = 8;
        gSprites[3].h = 8;
        gSprites[3].u = 0xF8;
        gSprites[3].v = 0x40;
        func_80035E30(&gSprites[2], &gOt0[D_800972FC], 1);
        func_80035E30(&gSprites[3], &gOt0[D_800972FC], 1);
        Hud_DrawNumber(0, D_800EE5B8[0].unk4, -0x80, -0x50, 0);
    }
    if (gBattleFlags & 0x10) {
        p = D_800EE5B8;
        gSprites[2].x = 0x48;
        gSprites[3].x = 0x58;
        gSprites[2].u = s4 + 0x40 + (p[1].unk0 << 4);
        func_80035E30(&gSprites[2], &gOt0[D_800972FC], 1);
        func_80035E30(&gSprites[3], &gOt0[D_800972FC], 1);
        Hud_DrawNumber(0, p[1].unk4, 0x60, -0x50, 0);
    }
    if ((gBattleFlags & 0x2000) || D_80084342 != 2) {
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
        func_80035E30(&gSprites[2], &gOt0[D_800972FC], 1);
        func_80035E30(&gSprites[3], &gOt0[D_800972FC], 1);
        Hud_DrawNumber(0, D_800EE5E4, -0x58, -0x50, 0);
    }
    if (gBattleFlags & 0x2000) {
        gSprites[2].x = 0x70;
        gSprites[3].x = 0x80;
        func_80035E30(&gSprites[2], &gOt0[D_800972FC], 1);
        func_80035E30(&gSprites[3], &gOt0[D_800972FC], 1);
        Hud_DrawNumber(0, D_800EE624, 0x88, -0x50, 0);
    }
}

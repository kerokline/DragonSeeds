#include "common.h"

/* A PsyQ GsSPRITE (libgs.h layout). */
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
    u16 x, y, w, h;
    u8 u, pad9, v, padB;
} Row12;

typedef struct {
    Row12 a;
    Row12 b;
} Row24;

typedef struct {
    s32 unk0;
    u8 pad4[0x18];
    s32 unk1C;
    u8 pad20[4];
} Struct_800EEDF8;

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[4];
    s32 unkC;
    u8 pad10[0x24];
    s32 unk34;
    u8 pad38[8];
} Struct_800EE5B8;

typedef struct {
    u16 a, b, c;
    u8 d, e, f, g, h;
    u8 pad[1];
} LogRow;

void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, void *arg1, s32 arg2);
void Ai_PickCommands(s32 p, s32 slot, s32 mood);

extern s32 gBattlePhase;
extern s32 gCommandInput[2][2];
extern s32 gCommands[2][2];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gCamOrbitMotion;
extern s32 D_8008D610[];
extern s32 D_8009E3AC[];
extern s32 D_800EE0F0[];
extern s32 gBattleFlags;
extern s32 gPadPressed;
extern s32 gBattlePadPressed;
extern s32 D_800C7EC0[][8];
extern u8 gOptions[];
extern u8 D_80088694;
extern u8 D_80088695;
extern s32 D_800C7F40[];
extern s32 gSeRequest[];
extern s32 D_800C7F5C[];
extern Struct_800EEDF8 gFighterStatus[];
extern s16 gAiMood[];
extern s16 D_80084342;
extern s16 D_800EE0C0[];
extern u8 D_800C7F64[];
extern u8 D_800C7F6C[];
extern u8 D_800C7F74[];
extern GsSPRITE gSprites[];
extern s32 D_8009E39C[][2];
extern const Row24 D_8009E33C[][2];
extern s32 gBattleTurn;
extern s16 D_800972FC;
extern u8 gOt0[][0x14];
extern LogRow D_800EDC08[];
extern s32 D_800EE0CC;

#ifdef VERSION_JP
/* JP draws a help panel when bit 4 of gBattleFlags is set. Its rectangle
 * table has no known US twin. */
extern u8 gBoxes[][16];
extern Row12 D_8009C744_jp[];
extern s32 D_800EDBF0;
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

/* JP 0x800B84B0. An older battle phase: one key table for both players,
 * a help panel toggle, and the arrow sprites at fixed places. */
void Battle_EnterCommands(void) {
    s32 i;
    s32 p;
    s32 k;
    s32 j;
    s32 n[2];
    s32 pad;

    if (gBattlePhase < 0) {
        gCommandInput[0][0] = -1;
        gCommandInput[0][1] = -1;
        gCommandInput[1][0] = -1;
        gCommandInput[1][1] = -1;
        D_800EE5B8[0].unk34 = -1;
        D_800EE5B8[1].unk34 = -1;
        gBattlePhase &= 0x7FFFFFFF;
        gCamOrbitMotion = 0;
        D_8008D610[1] = D_8009E3AC[D_800EE0F0[0]] * 30;
        D_8008D610[26] = 30;
        D_8008D610[17] = 0;
        D_8008D610[27] = 0;
        D_8008D610[15] = D_8008D610[2] + (D_8008D610[2] << 16);
    }
    n[1] = 0;
    n[0] = 0;
    if (gCommandInput[0][0] != -1) {
        n[0] = 1;
    }
    if (gCommandInput[1][0] != -1) {
        n[1] = 1;
    }
    if (gBattleFlags & 0x20) {
        if (gCommandInput[0][1] == -1) {
            s32 key = (u16)gPadPressed;

            for (i = 0; i < 7; i++) {
                if (key == D_800C7EC0[0][i]) {
                    gCommandInput[0][n[0]] = D_800C7F40[i];
                    gSeRequest[0] = 1;
                }
            }
        }
        if (n[0] > 0 && gPadPressed == D_800C7EC0[0][7]) {
            if (gCommandInput[0][1] == -1) {
                n[0]--;
            }
            gCommandInput[0][n[0]] = -1;
            gSeRequest[0] = 4;
        }
    }
    if (gBattleFlags & 0x40) {
        if (gCommandInput[1][1] == -1) {
            s32 key = gPadPressed & 0xFFFF0000;

            for (i = 0; i < 7; i++) {
                if (key == (D_800C7EC0[0][i] << 16)) {
                    gCommandInput[1][n[1]] = D_800C7F40[i];
                    gSeRequest[1] = 1;
                }
            }
        }
        if (n[1] > 0 && gPadPressed == (D_800C7EC0[0][7] << 16)) {
            if (gCommandInput[1][1] == -1) {
                n[1]--;
            }
            gCommandInput[1][n[1]] = -1;
            gSeRequest[1] = 4;
        }
    }
    if (--D_8008D610[26] < 0) {
        p = gFighterStatus[0].unk0 < gFighterStatus[1].unk0;
        for (k = 0; k < 2; k++) {
            if (!(gBattleFlags & D_800C7F5C[p])) {
                gAiMood[p] = 0;
                i = gFighterStatus[p].unk0 * 100 / D_800EE5B8[p].unkC;
                if (D_80084342 == 0) {
                    if (i < 80 || D_8008D610[0] < 1800) {
                        gAiMood[0] = 0;
                        gAiMood[1] = 1;
                    }
                } else {
                    j = gFighterStatus[p ^ 1].unk0 * 100 / D_800EE5B8[p ^ 1].unkC;
                    if (!(i - j < D_800C7F74[D_800EE0C0[0]])) {
                        gAiMood[p] = 2;
                    }
                    if (j - i >= D_800C7F64[D_800EE0C0[0]] || i < D_800C7F6C[D_800EE0C0[0]]
                        || gFighterStatus[p].unk1C >= 3) {
                        gAiMood[p] = 1;
                    }
                }
                Ai_PickCommands(p, n[p], gAiMood[p]);
            }
            p ^= 1;
        }
    }
    pad = gPadPressed;
    switch (D_80084342) {
    case 0:
    case 1:
        pad &= 0xFFFF;
        break;
    case 3:
        pad = 0;
        break;
    }
    if ((pad & 0x08000800) && D_80084342 != 0) {
        gAiMood[0] = -1;
        gAiMood[1] = -1;
        gBattlePhase = 0x80000007;
    }
    if (pad & 0x01000100) {
        gBattleFlags ^= 4;
    }
    if (D_8008D610[1] >= 0 && --D_8008D610[1] == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (gCommandInput[i][j] == -1) {
                    gCommandInput[i][j] = 6;
                }
            }
        }
    }
    if (D_80084342 == 0 && !(gBattleFlags & 0x20000)) {
        i = D_8008D610[27] >> 16;
        Tex_SetSprite(D_8009E39C[gBattleTurn][i], &gSprites[0], 0, 0);
        gSprites[0].x = D_8009E33C[gBattleTurn][i].a.x;
        gSprites[0].y = D_8009E33C[gBattleTurn][i].a.y;
        gSprites[0].w = D_8009E33C[gBattleTurn][i].a.w;
        gSprites[0].h = D_8009E33C[gBattleTurn][i].a.h;
        gSprites[0].u += D_8009E33C[gBattleTurn][i].a.u;
        gSprites[0].v += D_8009E33C[gBattleTurn][i].a.v;
        GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
        Tex_SetSprite(2, &gSprites[0], 0, 0);
        gSprites[0].x = D_8009E33C[gBattleTurn][i].b.x;
        gSprites[0].y = D_8009E33C[gBattleTurn][i].b.y;
        gSprites[0].w = D_8009E33C[gBattleTurn][i].b.w;
        gSprites[0].h = D_8009E33C[gBattleTurn][i].b.h;
        gSprites[0].u += D_8009E33C[gBattleTurn][i].b.u;
        gSprites[0].v += D_8009E33C[gBattleTurn][i].b.v;
        GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
        D_8008D610[27]++;
        if ((D_8008D610[27] & 0xFFFF) >= 150) {
            D_8008D610[27] = (D_8008D610[27] ^ 0x10000) & 0xF0000;
        }
        if (gBattleTurn == 1 && i == 0) {
            Tex_SetSprite(0, &gSprites[0], 1, 0);
            gSprites[0].u = 0;
            gSprites[0].x = -0x68;
            gSprites[0].y = -0x20;
            gSprites[0].w = 0x40;
            gSprites[0].h = 0x18;
            gSprites[0].v = 0x80;
            gSprites[0].cy += 2;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
            gSprites[0].attribute = 0x50000000;
            gSprites[0].u = 0x40;
            gSprites[0].x = -0x58;
            gSprites[0].y = -0x18;
            gSprites[0].w = 0x20;
            gSprites[0].h = 8;
            gSprites[0].v = 0x90;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
            Tex_SetSprite(0, &gSprites[0], 1, 1);
            gSprites[0].x = -0x5E;
            gSprites[0].y = -0x1C;
            gSprites[0].w = 0x10;
            gSprites[0].h = 0x10;
            gSprites[0].u = 0xC0;
            gSprites[0].v = 0x70;
            gSprites[0].cy += 4;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
            gSprites[0].x = -0x43;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
        }
    }
    if (gBattleFlags & 4) {
        Box_Set(D_800972FC, 0x60000000, -0x5F, 0x25, 0xBE, 0x3E, 0x96, 0x32, 0);
        GsSortBoxFill(gBoxes[D_800972FC], &gOt0[D_800972FC], 2);
        Tex_SetSprite(6, &gSprites[0], 0, 0);
        {
            u16 x = D_8009C744_jp[D_800EDBF0].x;
            u16 y = D_8009C744_jp[D_800EDBF0].y;
            u16 w = D_8009C744_jp[D_800EDBF0].w;
            u16 h = D_8009C744_jp[D_800EDBF0].h;
            u8 u = D_8009C744_jp[D_800EDBF0].u;
            u8 v = D_8009C744_jp[D_800EDBF0].v;

            gSprites[0].x = x;
            gSprites[0].y = y;
            gSprites[0].w = w;
            gSprites[0].h = h;
            gSprites[0].u = u;
            gSprites[0].v = v;
        }
        GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
    }
    if (gCommandInput[0][1] > 0 && gCommandInput[1][1] > 0) {
        for (i = 0; i < 2; i++) {
            gCommands[i][0] = gCommandInput[i][0];
            gCommands[i][1] = gCommandInput[i][1];
            if (gAiMood[i] == 2) {
                gFighterStatus[i].unk1C++;
            } else {
                gFighterStatus[i].unk1C = 0;
            }
        }
        D_8008D610[1] = -1;
        gBattlePhase = 0x80000004;
        gBattleTurn++;
        if (gBattleTurn >= 2) {
            gBattleFlags |= 0x20000;
        }
        if (D_80084342 == 1) {
            D_800EDC08[D_800EE0CC].a = D_8008D610[0];
            D_800EDC08[D_800EE0CC].b = gFighterStatus[0].unk0;
            D_800EDC08[D_800EE0CC].c = gFighterStatus[1].unk0;
            D_800EDC08[D_800EE0CC].d = gCommands[0][0];
            D_800EDC08[D_800EE0CC].e = gCommands[0][1];
            D_800EDC08[D_800EE0CC].f = D_8008D610[2];
            D_800EDC08[D_800EE0CC].g = D_800EE5B8[0].unk4;
            D_800EDC08[D_800EE0CC].h = D_800EE5B8[1].unk4;
            D_800EE0CC++;
            if (D_800EE0CC >= 100) {
                D_800EE0CC = 0;
            }
        }
    }
}
#else
/* US 0x800BA3B4 */
void Battle_EnterCommands(void) {
    s32 i;
    s32 p;
    s32 k;
    s32 j;
    s32 hp2;
    s32 n[2];
    s32 pad;
    s32 px;
    s32 py;

    if (gBattlePhase < 0) {
        gCommandInput[0][0] = -1;
        gCommandInput[0][1] = -1;
        gCommandInput[1][0] = -1;
        gCommandInput[1][1] = -1;
        D_800EE5B8[0].unk34 = -1;
        D_800EE5B8[1].unk34 = -1;
        gBattlePhase &= 0x7FFFFFFF;
        gCamOrbitMotion = 0;
        D_8008D610[26] = 30;
        D_8008D610[17] = 0;
        D_8008D610[27] = 0;
        D_8008D610[1] = D_8009E3AC[D_800EE0F0[0]] * 30;
        D_8008D610[15] = D_8008D610[2] + (D_8008D610[2] << 16);
    }
    n[1] = 0;
    n[0] = 0;
    if (gCommandInput[0][0] != -1) {
        n[0] = 1;
    }
    if (gCommandInput[1][0] != -1) {
        n[1] = 1;
    }
    if (gBattleFlags & 0x20) {
        if (gCommandInput[0][1] == -1) {
            j = (u16)gPadPressed;
            for (i = 0; i < 7; i++) {
                if (j == D_800C7EC0[gOptions[4]][i]) {
                    gCommandInput[0][n[0]] = D_800C7F40[i];
                    gSeRequest[0] = 1;
                }
            }
        }
        if (n[0] > 0 && gPadPressed == D_800C7EC0[D_80088694][7]) {
            if (gCommandInput[0][1] == -1) {
                n[0]--;
            }
            gCommandInput[0][n[0]] = -1;
            gSeRequest[0] = 4;
        }
    }
    if (gBattleFlags & 0x40) {
        if (gCommandInput[1][1] == -1) {
            for (i = 0; i < 7; i++) {
                if ((gPadPressed & 0xFFFF0000) == (D_800C7EC0[gOptions[5]][i] << 16)) {
                    gCommandInput[1][n[1]] = D_800C7F40[i];
                    gSeRequest[1] = 1;
                }
            }
        }
        if (n[1] > 0 && gPadPressed == (D_800C7EC0[D_80088695][7] << 16)) {
            if (gCommandInput[1][1] == -1) {
                n[1]--;
            }
            gCommandInput[1][n[1]] = -1;
            gSeRequest[1] = 4;
        }
    }
    if (--D_8008D610[26] < 0) {
        p = gFighterStatus[0].unk0 < gFighterStatus[1].unk0;
        for (k = 0; k < 2; k++) {
            if (!(gBattleFlags & D_800C7F5C[p])) {
                gAiMood[p] = 0;
                i = gFighterStatus[p].unk0 * 100 / D_800EE5B8[p].unkC;
                if (D_80084342 == 0) {
                    if (i < 80 || D_8008D610[0] < 1800) {
                        gAiMood[0] = 0;
                        gAiMood[1] = 1;
                    }
                } else {
                    hp2 = gFighterStatus[p ^ 1].unk0 * 100 / D_800EE5B8[p ^ 1].unkC;
                    if (!(i - hp2 < D_800C7F74[D_800EE0C0[0]])) {
                        gAiMood[p] = 2;
                    }
                    if (hp2 - i >= D_800C7F64[D_800EE0C0[0]] || i < D_800C7F6C[D_800EE0C0[0]]
                        || gFighterStatus[p].unk1C >= 3) {
                        gAiMood[p] = 1;
                    }
                }
                Ai_PickCommands(p, n[p], gAiMood[p]);
            }
            p ^= 1;
        }
    }
    pad = gBattlePadPressed;
    if (pad & 0x08000800) {
        gAiMood[0] = -1;
        gAiMood[1] = -1;
        gBattlePhase = 0x80000007;
        D_8008D610[19] = 3;
        if (pad & 0x08000000) {
            D_8008D610[19] = 4;
        }
    }
    if (D_8008D610[1] >= 0 && --D_8008D610[1] == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (gCommandInput[i][j] == -1) {
                    gCommandInput[i][j] = 6;
                }
            }
        }
    }
    if (D_80084342 == 0 && !(gBattleFlags & 0x20000)) {
        i = D_8008D610[27] >> 16;
        Tex_SetSprite(D_8009E39C[gBattleTurn][i], &gSprites[0], 0, 0);
        gSprites[0].x = D_8009E33C[gBattleTurn][i].a.x;
        gSprites[0].y = D_8009E33C[gBattleTurn][i].a.y;
        gSprites[0].w = D_8009E33C[gBattleTurn][i].a.w;
        gSprites[0].h = D_8009E33C[gBattleTurn][i].a.h;
        gSprites[0].u += D_8009E33C[gBattleTurn][i].a.u;
        gSprites[0].v += D_8009E33C[gBattleTurn][i].a.v;
        GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
        Tex_SetSprite(2, &gSprites[0], 0, 0);
        gSprites[0].x = D_8009E33C[gBattleTurn][i].b.x;
        gSprites[0].y = D_8009E33C[gBattleTurn][i].b.y;
        gSprites[0].w = D_8009E33C[gBattleTurn][i].b.w;
        gSprites[0].h = D_8009E33C[gBattleTurn][i].b.h;
        gSprites[0].u += D_8009E33C[gBattleTurn][i].b.u;
        gSprites[0].v += D_8009E33C[gBattleTurn][i].b.v;
        GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
        D_8008D610[27]++;
        if ((D_8008D610[27] & 0xFFFF) >= 150) {
            D_8008D610[27] = (D_8008D610[27] ^ 0x10000) & 0xF0000;
        }
        if (gBattleTurn == 1 && i == 0) {
            Tex_SetSprite(0, &gSprites[0], 1, 0);
            px = D_8009E33C[1][0].a.x;
            py = D_8009E33C[1][0].a.y;
            gSprites[0].u = 0;
            gSprites[0].w = 0x40;
            gSprites[0].h = 0x18;
            gSprites[0].v = 0x80;
            gSprites[0].x = px + 0xC;
            gSprites[0].y = py;
            gSprites[0].cy += 2;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
            gSprites[0].attribute = 0x50000000;
            gSprites[0].u = 0x40;
            gSprites[0].x = px + 0x1C;
            gSprites[0].y = py + 8;
            gSprites[0].w = 0x20;
            gSprites[0].h = 8;
            gSprites[0].v = 0x90;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
            Tex_SetSprite(0, &gSprites[0], 1, 1);
            gSprites[0].x = px + 0x16;
            gSprites[0].w = 0x10;
            gSprites[0].h = 0x10;
            gSprites[0].u = 0xC0;
            gSprites[0].y = py + 4;
            gSprites[0].v = 0x70;
            gSprites[0].cy += 4;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
            gSprites[0].x = px + 0x31;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
        }
    }
    if (gCommandInput[0][1] > 0 && gCommandInput[1][1] > 0) {
        for (i = 0; i < 2; i++) {
            gCommands[i][0] = gCommandInput[i][0];
            gCommands[i][1] = gCommandInput[i][1];
            if (gAiMood[i] == 2) {
                gFighterStatus[i].unk1C++;
            } else {
                gFighterStatus[i].unk1C = 0;
            }
        }
        D_8008D610[1] = -1;
        gBattlePhase = 0x80000004;
        gBattleTurn++;
        if (gBattleTurn >= 2) {
            gBattleFlags |= 0x20000;
        }
        if (D_80084342 == 1) {
            D_800EDC08[D_800EE0CC].a = D_8008D610[0];
            D_800EDC08[D_800EE0CC].b = gFighterStatus[0].unk0;
            D_800EDC08[D_800EE0CC].c = gFighterStatus[1].unk0;
            D_800EDC08[D_800EE0CC].d = gCommands[0][0];
            D_800EDC08[D_800EE0CC].e = gCommands[0][1];
            D_800EDC08[D_800EE0CC].f = D_8008D610[2];
            D_800EDC08[D_800EE0CC].g = D_800EE5B8[0].unk4;
            D_800EDC08[D_800EE0CC].h = D_800EE5B8[1].unk4;
            D_800EE0CC++;
            if (D_800EE0CC >= 100) {
                D_800EE0CC = 0;
            }
        }
    }
}
#endif

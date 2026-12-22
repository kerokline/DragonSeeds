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
    u8 pad4[0x18];
    s32 unk1C;
    s32 unk20;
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
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x2C];
} Struct_80091DF8;

typedef struct {
    u8 pad0[4];
    u16 w, h;
    u8 u, pad9, v, padB;
} Row12;

void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_80035E30(GsSPRITE *arg0, void *arg1, s32 arg2);
void Cam_SelectMode(s32 arg0);
void Battle_UpdateEvade(void);
void Fighter_SetAnim(s32 arg0, s32 arg1);
s32 func_80049D70(void);

extern s32 gBattlePhase;
extern s32 gBattleFlags;
extern s32 gCommands[2][2];
extern s32 gBattleRound;
extern s32 D_800C8D5C[];
extern s32 D_8008D660;
extern Struct_800EEDF8 gFighterStatus[];
extern s16 D_80084342;
extern GsSPRITE gSprites[];
extern Row12 D_8009E3BC[];
extern s32 gCommandInput[2][2];
extern u8 gOt0[][0x14];
extern s16 D_800972FC;
extern s32 D_8008D610[];
extern s32 gPendingDamage[];
extern s32 D_800C7968[];
extern s32 D_800C8D78[];
extern Struct_80091DF8 gModelCoords[];
extern s32 D_800C8D44[];
extern s32 D_800C8DDC[];
extern s32 gVibration[][2];
extern s32 D_800C8D94[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800C8DCC[];
extern s32 gBattleCtx[];
extern s32 gFighterAnim[][5];
extern s32 D_800C8DE4[];
extern s32 gSeRequest[];
extern s32 D_800C8DEC[];
extern s16 gFxSeq[];
extern s32 D_800C8DB0[];
extern u16 D_800C8DF4[];
extern s16 gModelRots[];
extern s32 D_800C8DD4[];
extern s32 gEvadeState;

#ifdef VERSION_JP
#define NAME_X2 0x64
#else
#define NAME_X2 0x94
#endif

/* US 0x800BC248 */
void Battle_PlayRound(void) {
    s32 i;
    s32 s0;
    s32 a;
    s32 b;
    s32 n;
    s32 dmg;
    s32 h;

    if (gBattlePhase < 0) {
        gBattleFlags |= 3;
        gBattlePhase &= 0x7FFFFFFF;
        a = D_800C8D5C[gCommands[0][gBattleRound]];
        b = D_800C8D5C[gCommands[1][gBattleRound]];
        if (b < a) {
            a = b;
        }
        D_8008D660 = a;
        Cam_SelectMode(0);
        gFighterStatus[0].unk20 = gFighterStatus[0].unk0;
        gFighterStatus[1].unk20 = gFighterStatus[1].unk0;
    }
    if (D_80084342 == 0) {
        s0 = -0x98;
        for (i = 0; i < 2; i++) {
            Tex_SetSprite(0, &gSprites[0], 0, 0);
            gSprites[0].x = s0;
#ifndef VERSION_JP
            if (i == 1) {
                gSprites[0].x = s0 - D_8009E3BC[gCommandInput[1][gBattleRound] - 1].w;
            }
#endif
            gSprites[0].y = -0x46;
            gSprites[0].w = D_8009E3BC[gCommandInput[i][gBattleRound] - 1].w;
            gSprites[0].h = D_8009E3BC[gCommandInput[i][gBattleRound] - 1].h;
            gSprites[0].u += D_8009E3BC[gCommandInput[i][gBattleRound] - 1].u;
            gSprites[0].v += D_8009E3BC[gCommandInput[i][gBattleRound] - 1].v;
            func_80035E30(&gSprites[0], &gOt0[D_800972FC], 1);
            s0 = NAME_X2;
        }
    }
    for (i = 0; i < 2; i++) {
        if (!(gBattleFlags & D_800C7968[i]) && gPendingDamage[i] != -1
            && D_8008D610[20] == D_800C8D78[gCommands[i ^ 1][gBattleRound]]) {
            gBattleFlags &= ~D_800C7968[i];
            gModelCoords[i].unk20 += D_8008D610[D_800C8D44[i]];
            D_8008D610[D_800C8D44[i]] = 0;
            s0 = func_80049D70() & 1;
            Fighter_SetAnim(i, D_800C8DDC[s0]);
            gVibration[i][0] = D_800C8D94[gCommands[i ^ 1][gBattleRound]];
            b = gFighterStatus[i].unk0;
            D_800EE5B8[i].unk34 = gPendingDamage[i];
            gFighterStatus[i].unk0 -= gPendingDamage[i];
            s0 = D_800EE5B8[0].unkC;
            if (s0 < D_800EE5B8[1].unkC) {
                s0 = D_800EE5B8[1].unkC;
            }
            if (gFighterStatus[i].unk0 <= 0) {
                gFighterStatus[i].unk0 = 0;
                dmg = b * 100;
            } else {
                dmg = gPendingDamage[i] * 100;
            }
            gBattleFlags |= D_800C8DCC[i];
            a = dmg / s0;
            gPendingDamage[i] = a;
            h = gFighterStatus[0].unk0;
            if (h <= 0) {
                gVibration[0][0] = 3;
                gBattlePhase = 0x80000006;
                gBattleFlags &= ~0x4000;
                gBattleCtx[8] = 1;
                /* REFACTOR(weight): dead store. It ends the life of the value
                   in cse2, so that the player-1 block loads unk0 again. */
                h = 0;
            }
            if (gFighterStatus[1].unk0 <= 0) {
                gVibration[1][0] = 3;
                gBattlePhase = 0x80000006;
                gBattleCtx[9] = 1;
                if (gFighterStatus[0].unk0 <= 0) {
                    gBattleFlags |= 0x8000;
                } else {
                    gBattleFlags |= 0x4000;
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (gFighterAnim[i][0] != 7 && gFighterAnim[i][0] != 10) {
            s0 = gCommands[i][gBattleRound];
            if (D_8008D610[20] == D_800C8D5C[s0]) {
                if (s0 == 3) {
                    a = func_80049D70() & 1;
                    s0 = D_800C8DE4[a];
                }
                Fighter_SetAnim(i, s0);
                if (gFighterAnim[i][0] == 6) {
                    gSeRequest[i] = D_800C8DEC[i];
                    gFxSeq[i] = 0x8003;
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (D_8008D610[20] == D_800C8DB0[n = gCommands[i][gBattleRound]] && gFxSeq[i] == -1) {
            gFxSeq[i] = D_800C8DF4[n];
        }
    }
    a = D_800C8D5C[gCommands[0][gBattleRound]];
    b = D_800C8D5C[gCommands[1][gBattleRound]];
    if (a < b) {
        a = b;
    }
    if (a < D_8008D610[20] && gFighterAnim[0][0] == 0 && gFighterAnim[1][0] == 0
        && gPendingDamage[0] == -1 && gPendingDamage[1] == -1 && gModelRots[5] == 0
        && gModelRots[1] == 0x800) {
        gBattlePhase = 0x80000004;
        gCommands[0][gBattleRound] = -1;
        gCommands[1][gBattleRound] = -1;
        if (gBattleRound == 1) {
            gCommandInput[0][0] = -1;
            gCommandInput[0][1] = -1;
            gCommandInput[1][0] = -1;
            gCommandInput[1][1] = -1;
            gBattlePhase = 0x80000003;
        }
        if (D_8008D610[0] <= 0) {
            gBattlePhase = 0x80000006;
            gBattleFlags &= ~0x4000;
            if (gFighterStatus[0].unk0 == gFighterStatus[1].unk0) {
                gBattleFlags |= 0x8000;
            } else if (gFighterStatus[1].unk0 < gFighterStatus[0].unk0) {
                gBattleFlags |= 0x4000;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if ((gFighterAnim[i][0] == 7 || gFighterAnim[i][0] == 10) && gFighterAnim[i][1] == 10) {
            gSeRequest[i] = D_800C8DD4[i];
        }
    }
    D_8008D610[20]++;
    if (--D_8008D610[0] < 0) {
        D_8008D610[0] = 0;
    }
    if (gEvadeState != 0) {
        Battle_UpdateEvade();
    }
}

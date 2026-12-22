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
    u8 pad;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9;
    u8 unkA;
    u8 padB;
} Struct_8009E404;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_800EDBE0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_800EC0C8;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

typedef struct {
    u8 unk0[0x14];
} Struct_8005AC58;

typedef struct {
    s16 x, y, w, h;
} RECT;

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlayXa(s32 arg0);
void Snd_StopXa(void);
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
void MoveImage(RECT *arg0, s32 arg1, s32 arg2);
void Fighter_SetAnim(s32 arg0, s32 arg1);

extern Struct_8005AC58 gOt0[];
extern s16 gBattleSetup[];
extern s16 D_80084344;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern s32 gPadHeld;

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BE254_SKIP_PAD (gPadHeld & 0x08000800)
#else
#define BE254_SKIP_PAD (gPadPressed & 0x08400840)
#endif

/* The first D_8009E404 row of these sprites. The JP table has two rows less before it. */
#ifdef VERSION_JP
#define BE254_ROW 0
#else
#define BE254_ROW 2
#endif
typedef struct {
    s32 unk0[6];
    s32 unk18[2];
    s32 unk20[2];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Struct_8008A998;

extern Struct_8008A998 gBattleCtx;
extern s32 D_8008A9B0;
extern s32 D_8008A9B4;
extern s32 D_8008D610[];
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern const Struct_8009E404 D_8009E404[];
extern s32 D_800C8E5C[];
extern s32 D_800C8E60;
extern u8 D_800C8F14[][11];
extern s16 gFxAction[][2];
extern s32 gFlashMode;
extern s32 gCamOrbitMotion;
typedef struct {
    s32 unk0[2];
    s32 unk8[2];
} Struct_800EDB68;

extern s32 gCommands[][2];
extern s32 gBattleRound;
extern s16 gFxSeq[];
extern Struct_800EDBA8 gVibration[];
extern s32 D_800EDBC0;
extern s32 D_800EDBD4;
extern Struct_800EDBE0 gCamOrbit;
extern s32 gBattleFlags;
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gFighterStatus[];
extern s32 D_800EEE1C;
extern s32 gCamMode;
extern s32 gSeRequest;
extern s32 D_800EF894;

/* A PsyQ GsCOORDINATE2 (libgs.h layout), only coord.t used here. */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    u8 rest[0x50 - 0x24];
} GsCOORDINATE2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

extern GsCOORDINATE2 gModelCoords[];
extern s32 D_800C8E6C[];
extern s16 D_800EDBE2;
extern Struct_800EDBB8 gFighterAnim[];


/* US 0x800BE254 */
void Battle_EndTwoPlayerWin(void) {
    s32 n;
    s32 k;
    GsSPRITE *sp;
    s32 hi;

    hi = 0x80000000;

    if (D_8008D610[21] & hi) {
        D_8008D610[21] &= 0x7FFFFFFF;
        D_8008D610[22] = 0;
        D_8008D610[20] = 0;
    }
    n = D_8008D610[22] & 0xFFFF;

    switch (n) {
    case 0:
        if (!(D_8008D610[22] & hi)) {
            D_8008D610[22] |= 0x80000000;
            if (gBattleFlags & 0x4000) {
                if (D_800EEE1C > 0) {
                    D_8008D610[22] = 1;
                    D_8008D610[23] = 1;
                } else {
                    Fighter_SetAnim(1, 8);
                    D_8008D610[23] = 1;
                    gCamOrbit.unk0 = 0xC0;
                    gCamOrbit.unk2 = 0x780;
                    gCamOrbitMotion = 0;
                    D_800EF894 = D_800C8E60;
                    gCamMode = D_800C8F14[D_800EE5B8[1].unk38][D_800EE5B8[1].unk3C] + 1;
                }
            } else if (gFighterStatus[0] > 0) {
                D_8008D610[22] = 1;
                D_8008D610[23] = 0;
            } else {
                Fighter_SetAnim(0, 8);
                gCamOrbit.unk0 = 0xC0;
                gCamOrbit.unk2 = 0x80;
                gCamOrbitMotion = 0;
                D_8008D610[23] = 0;
                gSeRequest = D_800C8E5C[0];
                gCamMode = D_800C8F14[D_800EE5B8[0].unk38][D_800EE5B8[0].unk3C];
            }
            gBattleCtx.unk18[D_8008D610[23]] = 1;
            gBattleCtx.unk18[D_8008D610[23] ^ 1] = 0;
            gBattleCtx.unk34 = gFighterStatus[0];
            gBattleCtx.unk38 = gFighterStatus[9];
            if (gCommands[1][gBattleRound] != 5) {
                for (n = 0; n < 4; n++) {
                    gFxAction[n][D_8008D610[23]] = 0;
                }
            }
        }
        if (D_8008D610[20] >= 10 && BE254_SKIP_PAD) {
            D_8008D610[22] = 1;
            gFlashMode = -1;
            D_8008D610[20] = 0;
            gFighterAnim[D_8008D610[23]].unk4 = gFighterAnim[D_8008D610[23]].unk8 - 1;
            gBattleFlags |= 0x02000000;
            gFxSeq[0] = -1;
            gFxSeq[1] = -1;
            for (n = 0; n < 6; n++) {
                gFxAction[n][0] = 0;
                gFxAction[n][1] = 0;
            }
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
        }
        if (D_8008D610[20] >= gFighterAnim[D_8008D610[23]].unk8 + 40) {
            D_8008D610[22] = 1;
            D_8008D610[20] = 0;
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
        }
        break;
    case 1:
        if (!(D_8008D610[22] & hi)) {
            D_8008D610[22] |= 0x80000000;
            if (gBattleFlags & 0x4000) {
                Fighter_SetAnim(0, 9);
                n = BE254_ROW;
                gCamMode = 0x10;
                gCamOrbitMotion = 5;
                D_8008D610[23] = 0;
                D_800EDBE2 = 0x200;
                gModelCoords[0].t[2] -= gModelCoords[5].t[2];
            } else {
                Fighter_SetAnim(1, 9);
                n = BE254_ROW + 1;
                gCamMode = 0xF;
                gCamOrbitMotion = 5;
                D_8008D610[23] = 1;
                D_800EDBE2 = 0x600;
                gModelCoords[1].t[2] += gModelCoords[4].t[2];
            }
            gFxSeq[n] = -0x7FFD;
            for (k = 8; k < 10; k++) {
                Tex_SetSprite(3, &gSprites[k], 0, 0);
                gSprites[k].x = D_8009E404[n].unk0;
                gSprites[k].y = D_8009E404[n].unk2;
                gSprites[k].w = D_8009E404[n].unk4;
                gSprites[k].h = D_8009E404[n].unk6;
                gSprites[k].u += D_8009E404[n].unk8;
                gSprites[k].v += D_8009E404[n].unkA;
                n = BE254_ROW + 2;
            }
            Snd_StopXa();
            Snd_PlayXa(0x10001);
        }
        if (gFighterAnim[D_8008D610[23]].unk0 == 9 && gFighterAnim[D_8008D610[23]].unk4 == 0x13) {
            (&gSeRequest)[D_8008D610[23]] = D_800C8E6C[D_8008D610[23]];
        }
        GsSortFastSprite(&gSprites[8], &gOt0[D_800972FC], 1);
        GsSortFastSprite(&gSprites[9], &gOt0[D_800972FC], 1);
        if (D_8008D610[20] >= 10) {
            if (BE254_SKIP_PAD || D_8008D610[20] >= 0x1CD) {
                D_800EE5B8[0].unk34 = -1;
                D_800EE5B8[1].unk34 = -1;
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                gBattleFlags |= 0x80000;
            }
            if (((gBattleFlags & 0x80000) && D_8008A756 == 0) || D_8008D610[20] >= 0x1D7) {
                gBattleFlags &= ~0x80000;
                D_80084344 = -1;
                Snd_StopXa();
                gVibration[0].unk0 = -1;
                gVibration[1].unk0 = -1;
            }
        }
        break;
    }
    D_8008D610[20]++;
}

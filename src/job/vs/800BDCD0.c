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
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x14];
    s32 unk34;
    s32 unk38;
} Struct_8008A998;

typedef struct {
    s32 unk0;
    u8 pad4[0x1C];
    s32 unk20;
} Struct_800EEDF8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

typedef struct {
    s16 unk0;
    u16 unk2;
} Struct_800EDBE0;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

/* JP: the table has two rows (0x18 bytes) less before this sprite. */
typedef struct {
#ifdef VERSION_JP
    u8 pad0[0x30];
#else
    u8 pad0[0x48];
#endif
    u16 unk48;
    u16 unk4A;
    u16 unk4C;
    u16 unk4E;
    u16 unk50;
    u16 unk52;
} Struct_8009E404;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x4C];
    s32 unk70;
    u8 pad74[0xEC];
    s32 unk160;
    u8 pad164[0x4C];
    s32 unk1B0;
} Struct_80091DF8;

typedef struct {
    u8 pad0[0x14];
} Struct_8005AC58;

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlayXa(s32 arg0);
void Snd_StopXa();
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
void Fighter_SetAnim(s32 arg0, s32 arg1);

extern s32 D_8008D610[];
extern Struct_8008A998 gBattleCtx;
extern Struct_800EEDF8 gFighterStatus[];
extern s32 gCamMode;
extern s32 gCamOrbitMotion;
extern s32 D_800EDB88[];
extern Struct_800EDBE0 gCamOrbit;
extern GsSPRITE gSprites[];
extern Struct_800EE5B8 D_800EE5B8[];
extern const Struct_8009E404 D_8009E404;
extern Struct_80091DF8 gModelCoords;
extern Struct_8005AC58 gOt0[];
extern s16 D_800972FC;
extern s32 gPadPressed;
extern s32 gPadHeld;

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BDCD0_SKIP_PAD (gPadHeld & 0x08000800)
#else
#define BDCD0_SKIP_PAD (gPadPressed & 0x08400840)
#endif
extern s32 gBattleFlags;
extern s16 D_8008A756;
extern s32 D_8008D660;
extern s16 D_80084344;
extern Struct_800EDBA8 gVibration[];
extern s16 gFxAction[][2];
extern s16 gFxSeq[];
extern s16 D_800EDB7E;
#ifdef VERSION_JP
extern u8 D_800C8F14[][11];
#else
extern u8 D_800C8F14[];
#endif
extern u16 D_800C8F84[];
extern s32 gSeRequest[];
extern s32 D_800C8E5C[];
extern s32 gFlashMode;
extern Struct_800EDBB8 gFighterAnim[];

/* US 0x800BDCD0 */
void Battle_EndTwoPlayerDraw(void) {
    s32 i;
    s32 j;
    s32 k;
    Struct_800EE5B8 *e;
    s32 hb;

    hb = 0x80000000;
    if (D_8008D610[21] < 0) {
        D_8008D610[21] &= 0x7FFFFFFF;
        D_8008D610[22] = 0;
        D_8008D610[20] = 0;
        gBattleCtx.unk18 = 2;
        gBattleCtx.unk1C = 2;
        gBattleCtx.unk34 = gFighterStatus[0].unk0;
        gBattleCtx.unk38 = gFighterStatus[1].unk0;
    }
    j = D_8008D610[22] & 0xFFFF;
    switch (j) {
    case 0:
        if (!(D_8008D610[22] & hb)) {
            if (gFighterStatus[0].unk0 > 0) {
                D_8008D610[22] = 1;
            } else {
                D_8008D610[22] |= hb;
                D_8008D610[23] = 0;
                if (gFighterStatus[0].unk20 < gFighterStatus[1].unk20) {
                    D_8008D610[23] = 1;
                    D_800EDB7E = -1;
                    for (i = 5; i >= 0; i--) {
                        gFxAction[i][1] = 0;
                    }
                } else {
                    gFxSeq[0] = -1;
                    for (i = 5; i >= 0; i--) {
                        gFxAction[i][0] = 0;
                    }
                }
                gCamOrbitMotion = 0;
#ifdef VERSION_JP
                gCamMode = D_800C8F14[D_800EE5B8[D_8008D610[23]].unk38][D_800EE5B8[D_8008D610[23]].unk3C] + D_8008D610[23];
#else
                gCamMode = D_800C8F14[D_800EE5B8[D_8008D610[23]].unk3C + D_800EE5B8[D_8008D610[23]].unk38 * 11] + D_8008D610[23];
#endif
                gCamOrbit.unk0 = 0xC0;
                gCamOrbit.unk2 = D_800C8F84[D_8008D610[23]];
                Fighter_SetAnim(D_8008D610[23], 8);
                gSeRequest[D_8008D610[23]] = D_800C8E5C[D_8008D610[23]];
            }
        }
        if (D_8008D610[20] >= 5 && BDCD0_SKIP_PAD) {
            Fighter_SetAnim(D_8008D610[23] ^ 1, 8);
            D_8008D610[22] = 1;
            gFlashMode = -1;
            gFxSeq[0] = -1;
            gFxSeq[1] = -1;
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
            gFighterAnim[0].unk4 = gFighterAnim[0].unk8 - 1;
            gFighterAnim[1].unk4 = gFighterAnim[1].unk8 - 1;
            gBattleFlags |= 0x2000000;
            for (j = 0; j < 6; j++) {
                gFxAction[j][0] = 0;
                gFxAction[j][1] = 0;
            }
        }
        if (D_8008D610[20] >= gFighterAnim[D_8008D610[23]].unk8 + 40) {
            D_8008D610[22] = 1;
            Fighter_SetAnim(D_8008D610[23] ^ 1, 8);
            gFighterAnim[D_8008D610[23] ^ 1].unk4 = gFighterAnim[D_8008D610[23] ^ 1].unk8 - 1;
        }
        break;
    case 1:
        if (!(D_8008D610[22] & hb)) {
            D_8008D610[22] |= hb;
            gCamMode = 7;
            gCamOrbitMotion = 0;
            D_8008D610[20] = 0;
            D_800EDB88[0] = 5000;
            gCamOrbit.unk0 = 0x78;
            gCamOrbit.unk2 = 0x400;
            Tex_SetSprite(3, &gSprites[9], 0, 0);
            D_800EE5B8[0].unk34 = -1;
            D_800EE5B8[1].unk34 = -1;
            gSprites[9].x = D_8009E404.unk48;
            gSprites[9].y = D_8009E404.unk4A;
            gSprites[9].w = D_8009E404.unk4C;
            gSprites[9].h = D_8009E404.unk4E;
            gSprites[9].u += D_8009E404.unk50;
            gSprites[9].v += D_8009E404.unk52;
            gModelCoords.unk20 -= gModelCoords.unk160;
            gModelCoords.unk70 += gModelCoords.unk1B0;
            Snd_StopXa();
            Snd_PlayXa(0x40001);
        }
        GsSortFastSprite(&gSprites[9], &gOt0[D_800972FC], 1);
        if ((D_8008D610[20] >= 5 && BDCD0_SKIP_PAD) || D_8008D610[20] >= 301) {
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gBattleFlags |= 0x80000;
        }
        if (((gBattleFlags & 0x80000) && D_8008A756 == 0) || D_8008D660 >= 0x137) {
            gBattleFlags &= ~0x80000;
            D_80084344 = -1;
            Snd_StopXa();
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
        }
        break;
    }
    D_8008D610[20]++;
}

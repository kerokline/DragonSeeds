#include "common.h"

/* A PsyQ GsCOORDINATE2 (libgs.h layout), only coord.t used here. */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    u8 rest[0x50 - 0x24];
} GsCOORDINATE2;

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
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    u8 pad38[0x8];
} Struct_800EE5B8;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
    s32 unk54;
} Struct_8008D610;

typedef struct {
    u8 pad0[0x14];
} Struct_8005AC58;

void Fighter_SetAnim(s32 arg0, s32 arg1);
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void Snd_StopXa();
void Snd_PlayXa(s32 arg0);
void GsSortFastSprite(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern Struct_8008D610 D_8008D610;
extern s16 gFxSeq;
extern GsSPRITE D_80092290[];

typedef struct {
    u8 pad0[0x120];
    GsSPRITE spr[2];
} Struct_80092170;

/* The code addresses the sprites from a base 0x120 bytes below D_80092290. */
#define gSprites (*(Struct_80092170 *)((u8 *)D_80092290 - 0x120))
extern const s16 D_8009E404[];
extern s32 gCamMode;
extern s32 gCamOrbitMotion;
extern s16 D_800EDBE2;
extern s32 D_8008A9B0;
extern GsCOORDINATE2 gModelCoords[];
extern Struct_800EDBB8 gFighterAnim[];
extern s32 gSeRequest[];
extern s32 D_800C8E6C;
extern s16 D_800972FC;
extern Struct_8005AC58 gOt0[];
extern s32 gPadPressed;
extern s32 gPadHeld;

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BD9CC_SKIP_PAD (gPadHeld & 0x800)
#else
#define BD9CC_SKIP_PAD (gPadPressed & 0x840)
#endif
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gBattleFlags;
extern s16 D_8008A756;
extern s32 D_8008D660;
extern s16 D_80084344;
extern s32 gVibration[];

/* US 0x800BD9CC */
void Battle_EndOnePlayerWin(void) {
    s32 n;

    if (D_8008D610.unk54 < 0) {
        D_8008D610.unk54 &= 0x7FFFFFFF;
        D_8008D610.unk50 = 0;
        Fighter_SetAnim(0, 9);
        gFxSeq = -0x7FFD;
#ifdef VERSION_JP
        Tex_SetSprite(3, &gSprites.spr[1], 0, 0);
        gSprites.spr[1].x = -0x30;
        gSprites.spr[1].y = D_8009E404[13];
        gSprites.spr[1].w = D_8009E404[14];
        gSprites.spr[1].h = D_8009E404[15];
        gSprites.spr[1].u += D_8009E404[16];
        gSprites.spr[1].v += D_8009E404[17];
#else
        Tex_SetSprite(3, &gSprites.spr[0], 0, 0);
        gSprites.spr[0].x = -0x60;
        gSprites.spr[0].y = D_8009E404[1];
        gSprites.spr[0].w = D_8009E404[2];
        gSprites.spr[0].h = D_8009E404[3];
        gSprites.spr[0].u += D_8009E404[4];
        gSprites.spr[0].v += D_8009E404[5];
        Tex_SetSprite(3, &gSprites.spr[1], 0, 0);
        gSprites.spr[1].x = 0;
        gSprites.spr[1].y = D_8009E404[7];
        gSprites.spr[1].w = D_8009E404[8];
        gSprites.spr[1].h = D_8009E404[9];
        gSprites.spr[1].u += D_8009E404[10];
        gSprites.spr[1].v += D_8009E404[11];
#endif
        Snd_StopXa();
        Snd_PlayXa(0x10001);
        gCamMode = 0x10;
        gCamOrbitMotion = 5;
        D_800EDBE2 = 0x200;
        D_8008A9B0 = 0;
        gModelCoords[0].t[2] -= gModelCoords[5].t[2];
    }
    if (gFighterAnim[0].unk0 == 9 && gFighterAnim[0].unk4 == 0x13) {
        gSeRequest[0] = D_800C8E6C;
    }
#ifndef VERSION_JP
    GsSortFastSprite(&D_80092290[0], &gOt0[D_800972FC], 1);
#endif
    GsSortFastSprite(&D_80092290[1], &gOt0[D_800972FC], 1);
    n = ++D_8008D610.unk50;
    if (n >= 10) {
        if (BD9CC_SKIP_PAD || n >= 0x1CC) {
            D_800EE5B8[0].unk34 = -1;
            D_800EE5B8[1].unk34 = -1;
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gBattleFlags |= 0x80000;
        }
        if (((gBattleFlags & 0x80000) && D_8008A756 == 0) || D_8008D660 >= 0x1D6) {
            gBattleFlags &= ~0x80000;
            D_80084344 = -1;
            Snd_StopXa();
            gVibration[0] = -1;
            gVibration[2] = -1;
        }
    }
}

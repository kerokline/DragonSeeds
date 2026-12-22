#include "common.h"
#include "exe.h"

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

void Fighter_SetAnim(s32 arg0, s32 arg1);
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void Snd_StopXa();
void Snd_PlayXa(s32 arg0);
void GsSortFastSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern s16 gFxSeq;

extern const s16 D_8009E404[];
extern s32 gCamMode;
extern s32 gCamOrbitMotion;
extern s16 D_800EDBE2;
extern Struct_800EDBB8 gFighterAnim[];
extern s32 gSeRequest[];
extern s32 D_800C8E6C;

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BD9CC_SKIP_PAD (gPadHeld & 0x800)
#else
#define BD9CC_SKIP_PAD (gPadPressed & 0x840)
#endif
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gBattleFlags;
extern s32 gVibration[];

/* US 0x800BD9CC */
void Battle_EndOnePlayerWin(void) {
    s32 n;

    if (D_8008D610[21] < 0) {
        D_8008D610[21] &= 0x7FFFFFFF;
        D_8008D610[20] = 0;
        Fighter_SetAnim(0, 9);
        gFxSeq = -0x7FFD;
#ifdef VERSION_JP
        Tex_SetSprite(3, &gSprites[9], 0, 0);
        gSprites[9].x = -0x30;
        gSprites[9].y = D_8009E404[13];
        gSprites[9].w = D_8009E404[14];
        gSprites[9].h = D_8009E404[15];
        gSprites[9].u += D_8009E404[16];
        gSprites[9].v += D_8009E404[17];
#else
        Tex_SetSprite(3, &gSprites[8], 0, 0);
        gSprites[8].x = -0x60;
        gSprites[8].y = D_8009E404[1];
        gSprites[8].w = D_8009E404[2];
        gSprites[8].h = D_8009E404[3];
        gSprites[8].u += D_8009E404[4];
        gSprites[8].v += D_8009E404[5];
        Tex_SetSprite(3, &gSprites[9], 0, 0);
        gSprites[9].x = 0;
        gSprites[9].y = D_8009E404[7];
        gSprites[9].w = D_8009E404[8];
        gSprites[9].h = D_8009E404[9];
        gSprites[9].u += D_8009E404[10];
        gSprites[9].v += D_8009E404[11];
#endif
        Snd_StopXa();
        Snd_PlayXa(0x10001);
        gCamMode = 0x10;
        gCamOrbitMotion = 5;
        D_800EDBE2 = 0x200;
        gBattleCtx[6] = 0;
        gModelCoords[0].coord.t[2] -= gModelCoords[5].coord.t[2];
    }
    if (gFighterAnim[0].unk0 == 9 && gFighterAnim[0].unk4 == 0x13) {
        gSeRequest[0] = D_800C8E6C;
    }
#ifndef VERSION_JP
    GsSortFastSprite(&gSprites[8], &gOt0[D_800972FC], 1);
#endif
    GsSortFastSprite(&gSprites[9], &gOt0[D_800972FC], 1);
    n = ++D_8008D610[20];
    if (n >= 10) {
        if (BD9CC_SKIP_PAD || n >= 0x1CC) {
            D_800EE5B8[0].unk34 = -1;
            D_800EE5B8[1].unk34 = -1;
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gBattleFlags |= 0x80000;
        }
        if (((gBattleFlags & 0x80000) && gFade.unk6 == 0) || D_8008D610[20] >= 0x1D6) {
            gBattleFlags &= ~0x80000;
            gBattleSetup.unk4 = -1;
            Snd_StopXa();
            gVibration[0] = -1;
            gVibration[2] = -1;
        }
    }
}

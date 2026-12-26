#include "vs.h"

void Fighter_SetAnim(s32 arg0, s32 arg1);
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void Snd_StopXa();
void Snd_PlayXa(s32 arg0);
void GsSortFastSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BD9CC_SKIP_PAD (gPadHeld & 0x800)
#else
#define BD9CC_SKIP_PAD (gPadPressed & 0x840)
#endif

/* US 0x800BD9CC */
void Battle_EndOnePlayerWin(void) {
    s32 n;

    if (gBattleState[21] < 0) {
        gBattleState[21] &= 0x7FFFFFFF;
        gBattleState[20] = 0;
        Fighter_SetAnim(0, 9);
        gFxSeq[0] = -0x7FFD;
#ifdef VERSION_JP
        Tex_SetSprite(3, &gSprites[9], 0, 0);
        gSprites[9].x = -0x30;
        gSprites[9].y = gEndSprites[2].unk2;
        gSprites[9].w = gEndSprites[2].unk4;
        gSprites[9].h = gEndSprites[2].unk6;
        gSprites[9].u += gEndSprites[2].unk8;
        gSprites[9].v += gEndSprites[2].unkA;
#else
        Tex_SetSprite(3, &gSprites[8], 0, 0);
        gSprites[8].x = -0x60;
        gSprites[8].y = gEndSprites[0].unk2;
        gSprites[8].w = gEndSprites[0].unk4;
        gSprites[8].h = gEndSprites[0].unk6;
        gSprites[8].u += gEndSprites[0].unk8;
        gSprites[8].v += gEndSprites[0].unkA;
        Tex_SetSprite(3, &gSprites[9], 0, 0);
        gSprites[9].x = 0;
        gSprites[9].y = gEndSprites[1].unk2;
        gSprites[9].w = gEndSprites[1].unk4;
        gSprites[9].h = gEndSprites[1].unk6;
        gSprites[9].u += gEndSprites[1].unk8;
        gSprites[9].v += gEndSprites[1].unkA;
#endif
        Snd_StopXa();
        Snd_PlayXa(0x10001);
        gCamMode = 0x10;
        gCamOrbitMotion = 5;
        gCamOrbit.rot.vy = 0x200;
        gBattleCtx[6] = 0;
        gModelCoords[0].coord.t[2] -= gModelCoords[5].coord.t[2];
    }
    if (gFighterAnim[0].unk0 == 9 && gFighterAnim[0].unk4 == 0x13) {
        gSeRequest[0] = gVictorySounds[0];
    }
#ifndef VERSION_JP
    GsSortFastSprite(&gSprites[8], &gOt0[gActiveBuffer], 1);
#endif
    GsSortFastSprite(&gSprites[9], &gOt0[gActiveBuffer], 1);
    n = ++gBattleState[20];
    if (n >= 10) {
        if (BD9CC_SKIP_PAD || n >= 0x1CC) {
            gFighterStats[0].unk34 = -1;
            gFighterStats[1].unk34 = -1;
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gBattleFlags |= 0x80000;
        }
        if (((gBattleFlags & 0x80000) && gFade.unk6 == 0) || gBattleState[20] >= 0x1D6) {
            gBattleFlags &= ~0x80000;
            gBattleSetup.unk4 = -1;
            Snd_StopXa();
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
        }
    }
}

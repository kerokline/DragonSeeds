#include "vs.h"

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlayXa(s32 arg0);
void Snd_StopXa(void);
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);
void MoveImage(RECT *arg0, s32 arg1, s32 arg2);
void Fighter_SetAnim(s32 arg0, s32 arg1);

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BD314_SKIP_PAD (gPadHeld & 0x800)
#else
#define BD314_SKIP_PAD (gPadPressed & 0x840)
#endif

/*
 * JP draws sprite 9 only. Its gEndSprites table has two rows less
 * before these sprites, and sprite 9 starts at another x.
 */
#ifdef VERSION_JP
#define BD314_ROW 3
#define BD314_X9 -0x44
#else
#define BD314_ROW 5
#define BD314_X9 -8
#endif

/* US 0x800BD314 */
void Battle_EndOnePlayer(void) {
    RECT rect;
    s32 i;
    s32 n;
    s32 hi;
    s32 mode;
    s32 flags;

    hi = 0x80000000;
    if (gBattleState[21] & 0x80000000) {
        gBattleState[21] &= 0x7FFFFFFF;
        gBattleState[20] = 0;
        gBattleState[24] = 0x14A;
        if (gBattleFlags & 0x4000) {
            if (gFighterStatus[1].unk0 > 0) {
                gBattleState[21] = hi;
#ifndef VERSION_JP
                gSprites[8].attribute = hi;
#endif
                gSprites[9].attribute = hi;
            } else {
                Fighter_SetAnim(1, 8);
                gCamMode = gDefeatCamModes[gFighterStats[1].unk38][gFighterStats[1].unk3C] + 1;
                gCamOrbit.rot.vx = 0xC0;
                gCamOrbit.rot.vy = 0x780;
                Tex_SetSprite(3, &gSprites[9], 0, 0);
#ifndef VERSION_JP
                gSprites[8].attribute = hi;
#endif
                gSprites[9].attribute = hi;
                gBattleCtx[7] = 1;
                gSeRequest[1] = gDefeatSounds[1];
                if (gCommands[0][gBattleRound] != 5) {
                    for (n = 3; n >= 0; n--) {
                        gFxAction[n][1] = 0;
                    }
                }
            }
        } else {
#ifndef VERSION_JP
            Tex_SetSprite(3, &gSprites[8], 0, 0);
#endif
            Tex_SetSprite(3, &gSprites[9], 0, 0);
            n = BD314_ROW;
            mode = 0x20001;
            gSprites[9].x = BD314_X9;
            if (gFighterStatus[0].unk0 > 0) {
                gCamMode = 8;
                gBattleState[24] = 0x14A;
                if (gBattleFlags & 0x8000) {
                    n = BD314_ROW + 2;
#ifdef VERSION_JP
                    gSprites[9].x = -0x4C;
                    mode = 0x40001;
#else
                    mode = 0x40001;
                    gSprites[8].attribute = hi;
                    gSprites[9].x = -0x4C;
#endif
                }
            } else {
                Fighter_SetAnim(0, 8);
                gCamMode = gDefeatCamModes[gFighterStats[0].unk38][gFighterStats[0].unk3C];
                gSeRequest[0] = gDefeatSounds[0];
            }
            gCamOrbit.rot.vx = 0xC0;
            gCamOrbit.rot.vy = 0x80;
#ifndef VERSION_JP
            if (n == 5) {
                gSprites[8].x = -0x68;
                gSprites[8].y = gEndSprites[0].unk2;
                gSprites[8].w = gEndSprites[0].unk4;
                gSprites[8].h = gEndSprites[0].unk6;
                gSprites[8].u += gEndSprites[0].unk8;
                gSprites[8].v += gEndSprites[0].unkA;
            }
#endif
            gSprites[9].y = gEndSprites[n].unk2;
            gSprites[9].w = gEndSprites[n].unk4;
            gSprites[9].h = gEndSprites[n].unk6;
            gSprites[9].u += gEndSprites[n].unk8;
            gSprites[9].v += gEndSprites[n].unkA;
            Snd_StopXa();
            Snd_PlayXa(mode);
            gBattleCtx[6] = 1;
            if (gCommands[1][gBattleRound] != 5) {
                for (n = 3; n >= 0; n--) {
                    gFxAction[n][0] = 0;
                }
            }
        }
        gCamOrbitMotion = 0;
        gBattleCtx[10] = gFighterStatus[0].unk18;
        gBattleCtx[11] = gFighterStatus[0].unkC;
        gBattleCtx[12] = gFighterStatus[0].unk10;
    }
    if (gBattleSetup.unk2 == 1) {
#ifndef VERSION_JP
        GsSortFastSprite(&gSprites[8], &gOt0[gActiveBuffer], 1);
#endif
        GsSortFastSprite(&gSprites[9], &gOt0[gActiveBuffer], 1);
    }
    i = ++gBattleState[20];
    flags = gBattleFlags;
    if (flags & 0x4000) {
        if (i >= gFighterAnim[1].unk8 + 40) {
            gBattleState[21] = 0x80000000;
        }
        if (i >= 10 && BD314_SKIP_PAD) {
            gBattleFlags = flags | 0x02000000;
            gFlashMode = -1;
            gFxSeq[0] = -1;
            gFxSeq[1] = -1;
            for (n = 0; n < 6; n++) {
                gFxAction[n][0] = 0;
                gFxAction[n][1] = 0;
            }
            gBattleState[21] = 0x80000000;
            gFighterAnim[1].unk4 = gFighterAnim[1].unk8 - 1;
        }
    } else if (gBattleSetup.unk2 == 1) {
        if (i >= 10) {
            if (BD314_SKIP_PAD || i >= gBattleState[24]) {
                gFighterStats[0].unk34 = -1;
                gFighterStats[1].unk34 = -1;
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                gBattleFlags |= 0x80000;
            }
            if (((gBattleFlags & 0x80000) && gFade.unk6 == 0) || gBattleState[20] >= gBattleState[24] + 10) {
                gBattleFlags &= ~0x80000;
                gBattleSetup.unk4 = -1;
                goto end;
            }
        }
    } else if (i >= gFighterAnim[0].unk8 + 10) {
        gCamOrbitMotion = 0;
        gCamMode = 0x11;
        gCamOrbit.rot.vx = 0x20;
        gCamOrbit.rot.vy = 0x780;
        gBattleFlags = flags & ~0x80;
        gBattleFlags &= ~2;
        if (i == 0x14A) {
            rect.x = 0;
            rect.y = 0;
            rect.w = 0x140;
            rect.h = 0xF0;
            MoveImage(&rect, 0x1C0, 0);
            WIDE_KEEP_SIDES(rect.y);
            gBattleSetup.unk4 = -1;
        end:
            Snd_StopXa();
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
        }
    }
}

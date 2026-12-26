#include "vs.h"

/* JP: the table has two rows (0x18 bytes) less before this sprite. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlayXa(s32 arg0);
void Snd_StopXa();
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);
void Fighter_SetAnim(s32 arg0, s32 arg1);

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BDCD0_SKIP_PAD (gPadHeld & 0x08000800)
#else
#define BDCD0_SKIP_PAD (gPadPressed & 0x08400840)
#endif

/* US 0x800BDCD0 */
void Battle_EndTwoPlayerDraw(void) {
    s32 i;
    s32 j;
    s32 k;
    FighterStats *e;
    s32 hb;

    hb = 0x80000000;
    if (gBattleState[21] < 0) {
        gBattleState[21] &= 0x7FFFFFFF;
        gBattleState[22] = 0;
        gBattleState[20] = 0;
        gBattleCtx[6] = 2;
        gBattleCtx[7] = 2;
        gBattleCtx[13] = gFighterStatus[0].unk0;
        gBattleCtx[14] = gFighterStatus[1].unk0;
    }
    j = gBattleState[22] & 0xFFFF;
    switch (j) {
    case 0:
        if (!(gBattleState[22] & hb)) {
            if (gFighterStatus[0].unk0 > 0) {
                gBattleState[22] = 1;
            } else {
                gBattleState[22] |= hb;
                gBattleState[23] = 0;
                if (gFighterStatus[0].unk20 < gFighterStatus[1].unk20) {
                    gBattleState[23] = 1;
                    gFxSeq[1] = -1;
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
                gCamMode = gDefeatCamModes[gFighterStats[gBattleState[23]].unk38][gFighterStats[gBattleState[23]].unk3C] + gBattleState[23];
#else
                gCamMode = gDefeatCamModes[0][gFighterStats[gBattleState[23]].unk3C + gFighterStats[gBattleState[23]].unk38 * 11] + gBattleState[23];
#endif
                gCamOrbit.rot.vx = 0xC0;
                gCamOrbit.rot.vy = gDefeatCamYaws[gBattleState[23]];
                Fighter_SetAnim(gBattleState[23], 8);
                gSeRequest[gBattleState[23]] = gDefeatSounds[gBattleState[23]];
            }
        }
        if (gBattleState[20] >= 5 && BDCD0_SKIP_PAD) {
            Fighter_SetAnim(gBattleState[23] ^ 1, 8);
            gBattleState[22] = 1;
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
        if (gBattleState[20] >= gFighterAnim[gBattleState[23]].unk8 + 40) {
            gBattleState[22] = 1;
            Fighter_SetAnim(gBattleState[23] ^ 1, 8);
            gFighterAnim[gBattleState[23] ^ 1].unk4 = gFighterAnim[gBattleState[23] ^ 1].unk8 - 1;
        }
        break;
    case 1:
        if (!(gBattleState[22] & hb)) {
            gBattleState[22] |= hb;
            gCamMode = 7;
            gCamOrbitMotion = 0;
            gBattleState[20] = 0;
            gCamSwing.unk8 = 5000;
            gCamOrbit.rot.vx = 0x78;
            gCamOrbit.rot.vy = 0x400;
            Tex_SetSprite(3, &gSprites[9], 0, 0);
            gFighterStats[0].unk34 = -1;
            gFighterStats[1].unk34 = -1;
            gSprites[9].x = gEndSprites[END_SPRITES - 2].unk0;
            gSprites[9].y = gEndSprites[END_SPRITES - 2].unk2;
            gSprites[9].w = gEndSprites[END_SPRITES - 2].unk4;
            gSprites[9].h = gEndSprites[END_SPRITES - 2].unk6;
            gSprites[9].u += gEndSprites[END_SPRITES - 2].unk8;
            gSprites[9].v += gEndSprites[END_SPRITES - 2].unkA;
            gModelCoords[0].coord.t[2] -= gModelCoords[4].coord.t[2];
            gModelCoords[1].coord.t[2] += gModelCoords[5].coord.t[2];
            Snd_StopXa();
            Snd_PlayXa(0x40001);
        }
        GsSortFastSprite(&gSprites[9], &gOt0[gActiveBuffer], 1);
        if ((gBattleState[20] >= 5 && BDCD0_SKIP_PAD) || gBattleState[20] >= 301) {
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gBattleFlags |= 0x80000;
        }
        if (((gBattleFlags & 0x80000) && gFade.unk6 == 0) || gBattleState[20] >= 0x137) {
            gBattleFlags &= ~0x80000;
            gBattleSetup.unk4 = -1;
            Snd_StopXa();
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
        }
        break;
    }
    gBattleState[20]++;
}

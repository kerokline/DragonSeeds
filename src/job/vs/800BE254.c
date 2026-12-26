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
#define BE254_SKIP_PAD (gPadHeld & 0x08000800)
#else
#define BE254_SKIP_PAD (gPadPressed & 0x08400840)
#endif

/* The first gEndSprites row of these sprites. The JP table has two rows less before it. */
#ifdef VERSION_JP
#define BE254_ROW 0
#else
#define BE254_ROW 2
#endif

/* REFACTOR(view): gBattleCtx with the results of the two players as a
   member array. The index is then not joined with the offset. */
typedef struct {
    s32 unk0[6];
    s32 unk18[2];
} BattleResult;

/* US 0x800BE254 */
void Battle_EndTwoPlayerWin(void) {
    s32 n;
    s32 k;
    GsSPRITE *sp;
    s32 hi;

    hi = 0x80000000;

    if (gBattleState[21] & hi) {
        gBattleState[21] &= 0x7FFFFFFF;
        gBattleState[22] = 0;
        gBattleState[20] = 0;
    }
    n = gBattleState[22] & 0xFFFF;

    switch (n) {
    case 0:
        if (!(gBattleState[22] & hi)) {
            gBattleState[22] |= 0x80000000;
            if (gBattleFlags & 0x4000) {
                if (gFighterStatus[1].unk0 > 0) {
                    gBattleState[22] = 1;
                    gBattleState[23] = 1;
                } else {
                    Fighter_SetAnim(1, 8);
                    gBattleState[23] = 1;
                    gCamOrbit.rot.vx = 0xC0;
                    gCamOrbit.rot.vy = 0x780;
                    gCamOrbitMotion = 0;
                    gSeRequest[1] = gDefeatSounds[1];
                    gCamMode = gDefeatCamModes[gFighterStats[1].unk38][gFighterStats[1].unk3C] + 1;
                }
            } else if (gFighterStatus[0].unk0 > 0) {
                gBattleState[22] = 1;
                gBattleState[23] = 0;
            } else {
                Fighter_SetAnim(0, 8);
                gCamOrbit.rot.vx = 0xC0;
                gCamOrbit.rot.vy = 0x80;
                gCamOrbitMotion = 0;
                gBattleState[23] = 0;
                gSeRequest[0] = gDefeatSounds[0];
                gCamMode = gDefeatCamModes[gFighterStats[0].unk38][gFighterStats[0].unk3C];
            }
            ((BattleResult *)gBattleCtx)->unk18[gBattleState[23]] = 1;
            ((BattleResult *)gBattleCtx)->unk18[gBattleState[23] ^ 1] = 0;
            gBattleCtx[13] = gFighterStatus[0].unk0;
            gBattleCtx[14] = gFighterStatus[1].unk0;
            if (gCommands[1][gBattleRound] != 5) {
                for (n = 0; n < 4; n++) {
                    gFxAction[n][gBattleState[23]] = 0;
                }
            }
        }
        if (gBattleState[20] >= 10 && BE254_SKIP_PAD) {
            gBattleState[22] = 1;
            gFlashMode = -1;
            gBattleState[20] = 0;
            gFighterAnim[gBattleState[23]].unk4 = gFighterAnim[gBattleState[23]].unk8 - 1;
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
        if (gBattleState[20] >= gFighterAnim[gBattleState[23]].unk8 + 40) {
            gBattleState[22] = 1;
            gBattleState[20] = 0;
            gVibration[0].unk0 = -1;
            gVibration[1].unk0 = -1;
        }
        break;
    case 1:
        if (!(gBattleState[22] & hi)) {
            gBattleState[22] |= 0x80000000;
            if (gBattleFlags & 0x4000) {
                Fighter_SetAnim(0, 9);
                n = BE254_ROW;
                gCamMode = 0x10;
                gCamOrbitMotion = 5;
                gBattleState[23] = 0;
                gCamOrbit.rot.vy = 0x200;
                gModelCoords[0].coord.t[2] -= gModelCoords[5].coord.t[2];
            } else {
                Fighter_SetAnim(1, 9);
                n = BE254_ROW + 1;
                gCamMode = 0xF;
                gCamOrbitMotion = 5;
                gBattleState[23] = 1;
                gCamOrbit.rot.vy = 0x600;
                gModelCoords[1].coord.t[2] += gModelCoords[4].coord.t[2];
            }
            END_FX_SEQ(n) = -0x7FFD;
            for (k = 8; k < 10; k++) {
                Tex_SetSprite(3, &gSprites[k], 0, 0);
                gSprites[k].x = gEndSprites[n].unk0;
                gSprites[k].y = gEndSprites[n].unk2;
                gSprites[k].w = gEndSprites[n].unk4;
                gSprites[k].h = gEndSprites[n].unk6;
                gSprites[k].u += gEndSprites[n].unk8;
                gSprites[k].v += gEndSprites[n].unkA;
                n = BE254_ROW + 2;
            }
            Snd_StopXa();
            Snd_PlayXa(0x10001);
        }
        if (gFighterAnim[gBattleState[23]].unk0 == 9 && gFighterAnim[gBattleState[23]].unk4 == 0x13) {
            gSeRequest[gBattleState[23]] = gVictorySounds[gBattleState[23]];
        }
        GsSortFastSprite(&gSprites[8], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[9], &gOt0[gActiveBuffer], 1);
        if (gBattleState[20] >= 10) {
            if (BE254_SKIP_PAD || gBattleState[20] >= 0x1CD) {
                gFighterStats[0].unk34 = -1;
                gFighterStats[1].unk34 = -1;
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                gBattleFlags |= 0x80000;
            }
            if (((gBattleFlags & 0x80000) && gFade.unk6 == 0) || gBattleState[20] >= 0x1D7) {
                gBattleFlags &= ~0x80000;
                gBattleSetup.unk4 = -1;
                Snd_StopXa();
                gVibration[0].unk0 = -1;
                gVibration[1].unk0 = -1;
            }
        }
        break;
    }
    gBattleState[20]++;
}

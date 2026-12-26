#include "vs.h"

void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, void *arg1, s32 arg2);
void Cam_SelectMode(s32 arg0);
void Battle_UpdateEvade(void);
void Fighter_SetAnim(s32 arg0, s32 arg1);
s32 rand(void);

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
        a = gCommandAnimFrames[gCommands[0][gBattleRound]];
        b = gCommandAnimFrames[gCommands[1][gBattleRound]];
        if (b < a) {
            a = b;
        }
        gBattleState[20] = a;
        Cam_SelectMode(0);
        gFighterStatus[0].unk20 = gFighterStatus[0].unk0;
        gFighterStatus[1].unk20 = gFighterStatus[1].unk0;
    }
    if (gBattleSetup.unk2 == 0) {
        s0 = -0x98;
        for (i = 0; i < 2; i++) {
            Tex_SetSprite(0, &gSprites[0], 0, 0);
            gSprites[0].x = s0;
#ifndef VERSION_JP
            if (i == 1) {
                gSprites[0].x = s0 - gCommandLabelSprites[gCommandInput[1][gBattleRound] - 1].w;
            }
#endif
            gSprites[0].y = -0x46;
            gSprites[0].w = gCommandLabelSprites[gCommandInput[i][gBattleRound] - 1].w;
            gSprites[0].h = gCommandLabelSprites[gCommandInput[i][gBattleRound] - 1].h;
            gSprites[0].u += gCommandLabelSprites[gCommandInput[i][gBattleRound] - 1].u;
            gSprites[0].v += gCommandLabelSprites[gCommandInput[i][gBattleRound] - 1].v;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
            s0 = NAME_X2;
        }
    }
    for (i = 0; i < 2; i++) {
        if (!(gBattleFlags & gEvadeBits[i]) && gPendingDamage[i] != -1
            && gBattleState[20] == gCommandDamageFrames[gCommands[i ^ 1][gBattleRound]]) {
            gBattleFlags &= ~gEvadeBits[i];
            gModelCoords[i].coord.t[2] += gBattleState[gFighterPushSlots[i]];
            gBattleState[gFighterPushSlots[i]] = 0;
            s0 = rand() & 1;
            Fighter_SetAnim(i, gHitAnims[s0]);
            gVibration[i].unk0 = gCommandVibrations[gCommands[i ^ 1][gBattleRound]];
            b = gFighterStatus[i].unk0;
            gFighterStats[i].unk34 = gPendingDamage[i];
            gFighterStatus[i].unk0 -= gPendingDamage[i];
            s0 = gFighterStats[0].unkC;
            if (s0 < gFighterStats[1].unkC) {
                s0 = gFighterStats[1].unkC;
            }
            if (gFighterStatus[i].unk0 <= 0) {
                gFighterStatus[i].unk0 = 0;
                dmg = b * 100;
            } else {
                dmg = gPendingDamage[i] * 100;
            }
            gBattleFlags |= gDamageShownBits[i];
            a = dmg / s0;
            gPendingDamage[i] = a;
            h = gFighterStatus[0].unk0;
            if (h <= 0) {
                gVibration[0].unk0 = 3;
                gBattlePhase = 0x80000006;
                gBattleFlags &= ~0x4000;
                gBattleCtx[8] = 1;
                /* REFACTOR(weight): dead store. It ends the life of the value
                   in cse2, so that the player-1 block loads unk0 again. */
                h = 0;
            }
            if (gFighterStatus[1].unk0 <= 0) {
                gVibration[1].unk0 = 3;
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
        if (gFighterAnim[i].unk0 != 7 && gFighterAnim[i].unk0 != 10) {
            s0 = gCommands[i][gBattleRound];
            if (gBattleState[20] == gCommandAnimFrames[s0]) {
                if (s0 == 3) {
                    a = rand() & 1;
                    s0 = gStrikeAnims[a];
                }
                Fighter_SetAnim(i, s0);
                if (gFighterAnim[i].unk0 == 6) {
                    gSeRequest[i] = gWaitSounds[i];
                    gFxSeq[i] = 0x8003;
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (gBattleState[20] == gCommandFxFrames[n = gCommands[i][gBattleRound]] && gFxSeq[i] == -1) {
            gFxSeq[i] = gCommandFxSeqs[n];
        }
    }
    a = gCommandAnimFrames[gCommands[0][gBattleRound]];
    b = gCommandAnimFrames[gCommands[1][gBattleRound]];
    if (a < b) {
        a = b;
    }
    if (a < gBattleState[20] && gFighterAnim[0].unk0 == 0 && gFighterAnim[1].unk0 == 0
        && gPendingDamage[0] == -1 && gPendingDamage[1] == -1 && gModelRots[1].vy == 0
        && gModelRots[0].vy == 0x800) {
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
        if (gBattleState[0] <= 0) {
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
        if ((gFighterAnim[i].unk0 == 7 || gFighterAnim[i].unk0 == 10) && gFighterAnim[i].unk4 == 10) {
            gSeRequest[i] = gHitSounds[i];
        }
    }
    gBattleState[20]++;
    if (--gBattleState[0] < 0) {
        gBattleState[0] = 0;
    }
    if (gEvadeState != 0) {
        Battle_UpdateEvade();
    }
}

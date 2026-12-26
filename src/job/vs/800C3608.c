#include "vs.h"

void Cam_SelectMode(s32 arg0);

/* US 0x800C3608 */
void Fx_SeqSpecial(void) {
    s32 m;

    if (gFxSeq[gFxSeqFighter] & 0x8000) {
        gFxSeq[gFxSeqFighter] &= 0x7FFF;
        m = gFighterStats[gFxSeqFighter].unk0;
        gFxFrame[gFxSeqFighter] = 0;
        gFxAction[m][gFxSeqFighter] = 1;
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] == 5) {
            if (gFighterStats[gFxSeqFighter ^ 1].unk2C > 0) {
                gFxAction[m][gFxSeqFighter] = 2;
            } else {
                gFxAction[m][gFxSeqFighter] = 4;
            }
        }
        if (gFighterStats[gFxSeqFighter].unk4 <= 0) {
            gFxAction[m][gFxSeqFighter] = 3;
        }
        D_800EB870[gFxSeqFighter] = 0;
        gSeRequest[gFxSeqFighter] = gShotSounds[0][gFxSeqFighter];
    }
    if (gFxFrame[gFxSeqFighter] == 0xD) {
        gFlashMode = 0;
        gFlashStep = 0x10;
    }
    if (gFxFrame[gFxSeqFighter] == 0x11) {
        Cam_SelectMode(1);
    }
    if (gFxFrame[gFxSeqFighter] == 0x23) {
        if (gFighterStats[gFxSeqFighter].unk4 > 0) {
            gFighterStats[gFxSeqFighter].unk4--;
            gSeRequest[gFxSeqFighter] = gShotSounds[gFxSeqFighter + 1][gFighterStats[gFxSeqFighter].unk0];
        }
        gFlashMode = 3;
        gFlashStep = 0x80;
        gFlashLevel = 0;
        Cam_SelectMode(5);
    }
    if (gFxFrame[gFxSeqFighter] == 0x2F && !(gBattleFlags & gEvadeBits[gFxSeqFighter ^ 1])) {
        gFlashMode = 3;
        gFlashStep = 0x80;
        gFlashLevel = 0;
        Cam_SelectMode(3);
        Cam_SelectMode(4);
        Cam_SelectMode(2);
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] == 5) {
            gVibration[gFxSeqFighter ^ 1].unk0 = 2;
            if (gFighterStats[gFxSeqFighter ^ 1].unk2C > 0) {
                gFighterStats[gFxSeqFighter ^ 1].unk2C--;
                gBattleFlags |= 0x40000;
            }
            gSeRequest[gFxSeqFighter] = gShotSounds[5][gFxSeqFighter];
        } else {
            gSeRequest[gFxSeqFighter] = gShotSounds[gFxSeqFighter + 3][gFighterStats[gFxSeqFighter].unk0];
        }
    }
    if (gFxFrame[gFxSeqFighter] == 0x39) {
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] != 5) {
            gFlashMode = 1;
            gFlashStep = 0x18;
            gFlashLevel = 0xFF;
        }
    }
    if (gFxFrame[gFxSeqFighter] == 0x3F) {
        Cam_SelectMode(5);
        if (gBattleFlags & 0x40000) {
            gBattleFlags &= ~0x40000;
            gSeRequest[gFxSeqFighter] = gShotSounds[gFxSeqFighter + 1][gFighterStats[gFxSeqFighter].unk0];
        }
    }
    if (gFxFrame[gFxSeqFighter] == 0x49) {
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] == 5 && gCommands[gFxSeqFighter][gBattleRound] == 4) {
            gFlashMode = 3;
            gFlashStep = 0x80;
            gFlashLevel = 0;
            gSeRequest[gFxSeqFighter] = gShotSounds[gFxSeqFighter + 3][gFighterStats[gFxSeqFighter].unk0];
        }
    }
    if (gFxFrame[gFxSeqFighter] == 0x51) {
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] == 5) {
            gFlashMode = 1;
            gFlashStep = 0x18;
            gFlashLevel = 0xFF;
        }
    }
    if (gFxAction[gFighterStats[gFxSeqFighter].unk0][gFxSeqFighter] == 0) {
        Cam_SelectMode(5);
        gFxSeq[gFxSeqFighter] = -1;
        if (gFxSeq[gFxSeqFighter ^ 1] != 1 && !(gBattleFlags & 0x2000000)) {
            gFlashMode = 1;
            gFlashStep = 0x18;
            gFlashLevel = 0xFF;
        }
    }
}

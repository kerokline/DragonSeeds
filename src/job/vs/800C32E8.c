#include "vs.h"

/* JP (JP disc) has another layout of gSave: 0xD80 bytes for each
   element, and entries of 0x72 bytes from offset 0x36E (the entry count
   is a guess). The member keeps its US name. */
#ifdef VERSION_JP
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x70];
} Struct_80084350_e;

#else
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x80];
} Struct_80084350_e;

#endif

/* US 0x800C32E8 */
void Fx_SeqAttack(void) {
    s32 i;
    u32 lv;

    if (gFxSeq[gFxSeqFighter] & 0x8000) {
        gFxSeq[gFxSeqFighter] &= 0x7FFF;
        gFxFrame[gFxSeqFighter] = 0;
        gFxAction[3][gFxSeqFighter] = 2;
        if (gBattleState[2] == 0) {
            gFxAction[3][gFxSeqFighter] = 1;
        }
        D_800EB870[gFxSeqFighter] = 0;
        if (gBattleFlags & gCriticalBits[gFxSeqFighter]) {
            gSeRequest[gFxSeqFighter] = gStrikeSounds[3][gFxSeqFighter];
            gFxAction[3][gFxSeqFighter] = 3;
        } else {
            lv = gSave[gFxSeqFighter].unk320[gBattleSetup.unk8[gFxSeqFighter]].gear[0].unk0 >> 1;
            if (lv < 13) {
                gSeRequest[gFxSeqFighter] = gStrikeSounds[0][gFxSeqFighter];
            } else if (lv < 26) {
                gSeRequest[gFxSeqFighter] = gStrikeSounds[1][gFxSeqFighter];
            } else {
                gSeRequest[gFxSeqFighter] = gStrikeSounds[2][gFxSeqFighter];
            }
        }
    }
    if (gBattleState[2] == 0 && gFxFrame[gFxSeqFighter] == 10 &&
        !(gBattleFlags & gEvadeBits[gFxSeqFighter ^ 1])) {
        gFlashMode = 2;
        gFlashStep = 0x80;
        gFlashLevel = 0;
        for (i = 0; i < 3; i++) {
            gFxAction[i][0] = 0;
            gFxAction[i][1] = 0;
        }
        lv = gSave[gFxSeqFighter].unk320[gBattleSetup.unk8[gFxSeqFighter]].gear[0].unk0 >> 1;
        if (lv < 13) {
            gSeRequest[gFxSeqFighter] = gStrikeSounds[4][gFxSeqFighter];
        } else if (lv < 26) {
            gSeRequest[gFxSeqFighter] = gStrikeSounds[5][gFxSeqFighter];
        } else {
            gSeRequest[gFxSeqFighter] = gStrikeSounds[6][gFxSeqFighter];
        }
    }
    if (gFxAction[3][gFxSeqFighter] == 0) {
        gFxSeq[gFxSeqFighter] = -1;
    }
}

#include "common.h"

/* JP (JP disc) has another layout of gSave: 0xD80 bytes for each
   element, and entries of 0x72 bytes from offset 0x36E (the entry count
   is a guess). The member keeps its US name. */
#ifdef VERSION_JP
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x70];
} Struct_80084350_e;

typedef struct {
    u8 pad0[0x36E];
    Struct_80084350_e unk38E[22];
    u8 padD3A[0x46];
} Struct_80084350;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x80];
} Struct_80084350_e;

typedef struct {
    u8 pad0[0x38E];
    Struct_80084350_e unk38E[24];
    u8 padFBE[0x42];
} Struct_80084350;
#endif

typedef struct {
    s16 unk0[3][2];
    s16 unkC[2];
} Struct_800EC0C8;

typedef struct {
    s16 unk0[4];
    s16 unk8[2];
} Struct_80084340;

extern s32 gFxSeqFighter;
extern s16 gFxSeq[];
extern s16 gFxFrame[];
extern Struct_800EC0C8 gFxAction;
extern s32 D_8008D610[];
extern s16 D_800EB870[];
extern s32 gBattleFlags;
extern s32 D_800C8D54[];
extern s32 gSeRequest[];
extern s32 D_800C91B0[][2];
extern Struct_80084340 gBattleSetup;
extern Struct_80084350 gSave[];
extern s32 D_800C7968[];
extern s32 gFlashMode;
extern s32 gFlashStep;
extern s32 gFlashLevel;

/* US 0x800C32E8 */
void Fx_SeqAttack(void) {
    s32 i;
    u32 lv;

    if (gFxSeq[gFxSeqFighter] & 0x8000) {
        gFxSeq[gFxSeqFighter] &= 0x7FFF;
        gFxFrame[gFxSeqFighter] = 0;
        gFxAction.unkC[gFxSeqFighter] = 2;
        if (D_8008D610[2] == 0) {
            gFxAction.unkC[gFxSeqFighter] = 1;
        }
        D_800EB870[gFxSeqFighter] = 0;
        if (gBattleFlags & D_800C8D54[gFxSeqFighter]) {
            gSeRequest[gFxSeqFighter] = D_800C91B0[3][gFxSeqFighter];
            gFxAction.unkC[gFxSeqFighter] = 3;
        } else {
            lv = gSave[gFxSeqFighter].unk38E[gBattleSetup.unk8[gFxSeqFighter]].unk1 >> 1;
            if (lv < 13) {
                gSeRequest[gFxSeqFighter] = D_800C91B0[0][gFxSeqFighter];
            } else if (lv < 26) {
                gSeRequest[gFxSeqFighter] = D_800C91B0[1][gFxSeqFighter];
            } else {
                gSeRequest[gFxSeqFighter] = D_800C91B0[2][gFxSeqFighter];
            }
        }
    }
    if (D_8008D610[2] == 0 && gFxFrame[gFxSeqFighter] == 10 &&
        !(gBattleFlags & D_800C7968[gFxSeqFighter ^ 1])) {
        gFlashMode = 2;
        gFlashStep = 0x80;
        gFlashLevel = 0;
        for (i = 0; i < 3; i++) {
            gFxAction.unk0[i][0] = 0;
            gFxAction.unk0[i][1] = 0;
        }
        lv = gSave[gFxSeqFighter].unk38E[gBattleSetup.unk8[gFxSeqFighter]].unk1 >> 1;
        if (lv < 13) {
            gSeRequest[gFxSeqFighter] = D_800C91B0[4][gFxSeqFighter];
        } else if (lv < 26) {
            gSeRequest[gFxSeqFighter] = D_800C91B0[5][gFxSeqFighter];
        } else {
            gSeRequest[gFxSeqFighter] = D_800C91B0[6][gFxSeqFighter];
        }
    }
    if (gFxAction.unkC[gFxSeqFighter] == 0) {
        gFxSeq[gFxSeqFighter] = -1;
    }
}

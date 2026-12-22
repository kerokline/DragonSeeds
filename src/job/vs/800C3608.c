#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x24];
    s32 unk2C;
    u8 pad30[0x10];
} Struct_800EE5B8;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

void Cam_SelectMode(s32 arg0);

extern s32 gFxSeqFighter;
extern s16 gFxSeq[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s16 gFxFrame[];
extern s16 gFxAction[][2];
extern s32 gCommands[][2];
extern s32 gBattleRound;
extern s16 D_800EB870[];
extern s32 gSeRequest[];
extern s32 D_800C91E8[][3];
extern s32 gFlashMode;
extern s32 gFlashStep;
extern s32 gFlashLevel;
extern s32 gBattleFlags;
extern s32 D_800C7968[];
extern Struct_800EDBA8 gVibration[];

/* US 0x800C3608 */
void Fx_SeqSpecial(void) {
    s32 m;

    if (gFxSeq[gFxSeqFighter] & 0x8000) {
        gFxSeq[gFxSeqFighter] &= 0x7FFF;
        m = D_800EE5B8[gFxSeqFighter].unk0;
        gFxFrame[gFxSeqFighter] = 0;
        gFxAction[m][gFxSeqFighter] = 1;
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] == 5) {
            if (D_800EE5B8[gFxSeqFighter ^ 1].unk2C > 0) {
                gFxAction[m][gFxSeqFighter] = 2;
            } else {
                gFxAction[m][gFxSeqFighter] = 4;
            }
        }
        if (D_800EE5B8[gFxSeqFighter].unk4 <= 0) {
            gFxAction[m][gFxSeqFighter] = 3;
        }
        D_800EB870[gFxSeqFighter] = 0;
        gSeRequest[gFxSeqFighter] = D_800C91E8[0][gFxSeqFighter];
    }
    if (gFxFrame[gFxSeqFighter] == 0xD) {
        gFlashMode = 0;
        gFlashStep = 0x10;
    }
    if (gFxFrame[gFxSeqFighter] == 0x11) {
        Cam_SelectMode(1);
    }
    if (gFxFrame[gFxSeqFighter] == 0x23) {
        if (D_800EE5B8[gFxSeqFighter].unk4 > 0) {
            D_800EE5B8[gFxSeqFighter].unk4--;
            gSeRequest[gFxSeqFighter] = D_800C91E8[gFxSeqFighter + 1][D_800EE5B8[gFxSeqFighter].unk0];
        }
        gFlashMode = 3;
        gFlashStep = 0x80;
        gFlashLevel = 0;
        Cam_SelectMode(5);
    }
    if (gFxFrame[gFxSeqFighter] == 0x2F && !(gBattleFlags & D_800C7968[gFxSeqFighter ^ 1])) {
        gFlashMode = 3;
        gFlashStep = 0x80;
        gFlashLevel = 0;
        Cam_SelectMode(3);
        Cam_SelectMode(4);
        Cam_SelectMode(2);
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] == 5) {
            gVibration[gFxSeqFighter ^ 1].unk0 = 2;
            if (D_800EE5B8[gFxSeqFighter ^ 1].unk2C > 0) {
                D_800EE5B8[gFxSeqFighter ^ 1].unk2C--;
                gBattleFlags |= 0x40000;
            }
            gSeRequest[gFxSeqFighter] = D_800C91E8[5][gFxSeqFighter];
        } else {
            gSeRequest[gFxSeqFighter] = D_800C91E8[gFxSeqFighter + 3][D_800EE5B8[gFxSeqFighter].unk0];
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
            gSeRequest[gFxSeqFighter] = D_800C91E8[gFxSeqFighter + 1][D_800EE5B8[gFxSeqFighter].unk0];
        }
    }
    if (gFxFrame[gFxSeqFighter] == 0x49) {
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] == 5 && gCommands[gFxSeqFighter][gBattleRound] == 4) {
            gFlashMode = 3;
            gFlashStep = 0x80;
            gFlashLevel = 0;
            gSeRequest[gFxSeqFighter] = D_800C91E8[gFxSeqFighter + 3][D_800EE5B8[gFxSeqFighter].unk0];
        }
    }
    if (gFxFrame[gFxSeqFighter] == 0x51) {
        if (gCommands[gFxSeqFighter ^ 1][gBattleRound] == 5) {
            gFlashMode = 1;
            gFlashStep = 0x18;
            gFlashLevel = 0xFF;
        }
    }
    if (gFxAction[D_800EE5B8[gFxSeqFighter].unk0][gFxSeqFighter] == 0) {
        Cam_SelectMode(5);
        gFxSeq[gFxSeqFighter] = -1;
        if (gFxSeq[gFxSeqFighter ^ 1] != 1 && !(gBattleFlags & 0x2000000)) {
            gFlashMode = 1;
            gFlashStep = 0x18;
            gFlashLevel = 0xFF;
        }
    }
}

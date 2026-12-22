#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct_80092028;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    u8 pad0[0x38];
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

typedef struct {
    s16 unk0[4][2];
} Struct_800EC0C8;

extern s32 gBattlePhase;
extern s32 gBattleFlags;
extern s32 D_800EDBA0;
extern Struct_80092028 gModelRots;
extern s32 D_800884A4;
extern s32 gEvadeState;
extern s32 D_8008D610[];
extern s16 D_80084342[];
extern s32 D_8008D664;
extern void (*gBattleEndFuncs[])(void);
extern void (*D_800EE0D0)(void);
extern Struct_800EDBB8 gFighterAnim[];
extern Struct_800EE5B8 D_800EE5B8[];
extern u8 D_800C8E74[][16];
extern s32 gSeRequest[];
extern s32 D_800C8E64[];
extern s16 gFxSeq[];
extern Struct_800EC0C8 gFxAction;
extern s32 gFlashMode;
extern s32 gFlashStep;
extern s32 gFlashLevel;

/* US 0x800BD118 */
void Battle_End(void) {
    s32 i;
    s32 j;

    if (gBattlePhase < 0) {
        if (gBattleFlags & 0x1000000) {
            D_800EDBA0 = 0x708;
        }
        gModelRots.unk2 = 0x800;
        gModelRots.unkA = 0;
        gBattlePhase &= 0x7FFFFFFF;
        D_8008D610[21] = 0x80000001;
        D_800884A4 = -1;
        gBattleFlags &= ~0x600;
        gEvadeState = 0;
        if (D_80084342[0] == 2) {
            if (gBattleFlags & 0x8000) {
                D_8008D610[21] = 0x80000002;
            } else {
                D_8008D610[21] = 0x80000003;
            }
        }
    }
    D_800EE0D0 = gBattleEndFuncs[D_8008D664];
    D_800EE0D0();
    for (i = 0; i < 2; i++) {
        if (gFighterAnim[i].unk0 == 8 &&
            gFighterAnim[i].unk4 == D_800C8E74[D_800EE5B8[i].unk38][D_800EE5B8[i].unk3C]) {
            gSeRequest[i] = D_800C8E64[i];
            gFxSeq[i] = 0x8002;
            for (j = 0; j < 4; j++) {
                gFxAction.unk0[j][i] = 0;
            }
            if (!(gBattleFlags & 0x2000000)) {
                gBattleFlags |= 0x2000000;
                gFlashMode = 1;
                gFlashStep = 0x18;
                gFlashLevel = 0xFF;
            }
        }
    }
}

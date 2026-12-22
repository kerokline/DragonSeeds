#include "common.h"

typedef struct {
    u32 unk0;
    u8 pad4[0xC];
} Struct_800931F8;

typedef struct {
    u8 unk0[20];
} Struct_8005AC58;

void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
void func_80035360(Struct_800931F8 *arg0, Struct_8005AC58 *arg1, u16 arg2);

extern s16 D_800972FC;
extern s32 gFlashLevel;
extern s32 gFlashMode;
extern s32 gFlashStep;
extern u32 gBattleFlags;
extern Struct_800931F8 gBoxes[];
extern Struct_8005AC58 gOt0[];
extern u16 D_8008A848;

/* US 0x800C3E58 */
void Fx_UpdateScreenFlash(void) {
    Box_Set(D_800972FC, 0, -0xA0, -0x78, 0x140, 0xF0, gFlashLevel, gFlashLevel, gFlashLevel);
    switch (gFlashMode) {
    case 0:
        gFlashLevel += gFlashStep;
        if (gFlashLevel >= 0xFF) {
            gFlashStep = 0;
            gFlashLevel = 0xFF;
            gFlashMode = -1;
            gBattleFlags &= ~0x2000000;
        }
        gBoxes[D_800972FC].unk0 = 0x60000000;
        func_80035360(&gBoxes[D_800972FC], &gOt0[D_800972FC], D_8008A848 - 2);
        break;
    case 1:
        gBattleFlags |= 0x2000000;
        gFlashLevel -= gFlashStep;
        if (gFlashLevel <= 0) {
            gFlashLevel = 0;
            gFlashStep = 0;
            gFlashMode = -1;
        }
        gBoxes[D_800972FC].unk0 = 0x60000000;
        func_80035360(&gBoxes[D_800972FC], &gOt0[D_800972FC], D_8008A848 - 2);
        break;
    case 2:
    case 3:
        gFlashLevel += gFlashStep;
        if (gFlashLevel >= 0xFF) {
            gFlashLevel = 0xFF;
            gFlashStep = -gFlashStep;
            if (gFlashMode == 2) {
                gBattleFlags |= 0x2000000;
            }
        }
        if (gFlashLevel <= 0) {
            gFlashLevel = 0;
            gFlashStep = 0;
            gFlashMode = -1;
        }
        func_80035360(&gBoxes[D_800972FC], &gOt0[D_800972FC], 0);
        gBoxes[D_800972FC].unk0 = 0x50000000;
        break;
    }
}

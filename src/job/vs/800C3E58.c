#include "vs.h"
#include "smooth.h"

void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(GsBOXF *arg0, GsOT *arg1, u16 arg2);

/* US 0x800C3E58 */
void Fx_UpdateScreenFlash(void) {
    Box_Set(gActiveBuffer, 0, -0xA0, -0x78, 0x140, 0xF0, gFlashLevel, gFlashLevel, gFlashLevel);
    SMOOTH_PLACE(1001, 0, 0);
    switch (gFlashMode) {
    case 0:
        gFlashLevel += gFlashStep;
        if (gFlashLevel >= 0xFF) {
            gFlashStep = 0;
            gFlashLevel = 0xFF;
            gFlashMode = -1;
            gBattleFlags &= ~0x2000000;
        }
        gBoxes[gActiveBuffer].attribute = 0x60000000;
        SMOOTH_POLY(0, 0);
        GsSortBoxFill(&gBoxes[gActiveBuffer], &gOt0[gActiveBuffer], gOt2Point - 2);
        break;
    case 1:
        gBattleFlags |= 0x2000000;
        gFlashLevel -= gFlashStep;
        if (gFlashLevel <= 0) {
            gFlashLevel = 0;
            gFlashStep = 0;
            gFlashMode = -1;
        }
        gBoxes[gActiveBuffer].attribute = 0x60000000;
        SMOOTH_POLY(0, 0);
        GsSortBoxFill(&gBoxes[gActiveBuffer], &gOt0[gActiveBuffer], gOt2Point - 2);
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
        SMOOTH_POLY(0, 0);
        GsSortBoxFill(&gBoxes[gActiveBuffer], &gOt0[gActiveBuffer], 0);
        gBoxes[gActiveBuffer].attribute = 0x50000000;
        break;
    }
}

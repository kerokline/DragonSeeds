#include "common.h"
#include "exe.h"

/* US 0x8001AF50 */
void Box_Set(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, u8 arg7, u8 arg8) {
    gBoxes[arg0].attribute = arg1;
    gBoxes[arg0].x = arg2;
    gBoxes[arg0].y = arg3;
    gBoxes[arg0].w = arg4;
    gBoxes[arg0].h = arg5;
    gBoxes[arg0].r = arg6;
    gBoxes[arg0].g = arg7;
    gBoxes[arg0].b = arg8;
}

#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);

extern s32 gReceptionStep;
extern s16 D_8008A750[];
extern void *gDlgText;
extern u8 D_80101AE8[];
extern u8 gDlgLineDone;
extern s32 gPadPressed;
extern s32 D_8010D140;
extern s32 D_8008A778;

/* US 0x800CC870 */
void Reception_Leave(void) {
    if (gReceptionStep < 0 && D_8008A750[3] == 0) {
        gReceptionStep &= 0x7FFFFFFF;
        gDlgText = D_80101AE8;
        gDlgLineDone = 0;
    }
#ifdef VERSION_JP
    if (D_8008A750[3] == 0) {
        if (D_8008A750[0] == 0) {
            if ((gPadPressed & 0x60) && D_8010D140 != 0) {
#else
    if (gDlgLineDone != 0 && D_8008A750[3] == 0) {
        if (D_8008A750[0] == 0) {
            if ((gPadPressed & 0x80) && D_8010D140 != 0) {
#endif
                func_80014A68(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
            }
        } else if (D_8010D140 != 0) {
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            D_8008A778 = 0x10001;
        }
    }
}

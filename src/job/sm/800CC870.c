#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void func_800BE048(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);

extern s32 D_8010DAA8;
extern s16 D_8008A750[];
extern void *D_8010DAF0;
extern u8 D_80101AE8[];
extern u8 D_80100CDD;
extern s32 D_8008A938;
extern s32 D_8010D140;
extern s32 D_8008A778;

/* US 0x800CC870 */
void func_800CC870(void) {
    if (D_8010DAA8 < 0 && D_8008A750[3] == 0) {
        D_8010DAA8 &= 0x7FFFFFFF;
        D_8010DAF0 = D_80101AE8;
        D_80100CDD = 0;
    }
#ifdef VERSION_JP
    if (D_8008A750[3] == 0) {
        if (D_8008A750[0] == 0) {
            if ((D_8008A938 & 0x60) && D_8010D140 != 0) {
#else
    if (D_80100CDD != 0 && D_8008A750[3] == 0) {
        if (D_8008A750[0] == 0) {
            if ((D_8008A938 & 0x80) && D_8010D140 != 0) {
#endif
                func_80014A68(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
            }
        } else if (D_8010D140 != 0) {
            func_800BE048(0, 0, 0, 1, 0, 0, 0);
            D_8008A778 = 0x10001;
        }
    }
}

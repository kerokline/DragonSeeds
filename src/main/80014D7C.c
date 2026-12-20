#include "common.h"

void func_80019060(void);
void func_8001A798(void);
void func_8001A7F0(s32 arg0);
void func_8001A8E4(s32 arg0);
void func_8001A938(void);
void func_8004A140(u8 *arg0);
extern u8 D_800100A0[];
extern u8 D_800100B0[];
extern s32 D_8005AC48;
extern s32 gPadPaused;
extern s32 D_800884DC;
extern s32 D_8008A84C;

/* US 0x80014D7C */
void func_80014D7C(void) {
    if (gPadPaused != D_8008A84C) {
        if (gPadPaused == 0) {
            func_8004A140(D_800100A0);
            D_8005AC48 &= 3;
            if (D_8005AC48 & 1) {
                func_80019060();
            }
            if (D_8005AC48 & 2) {
                func_8001A8E4(0);
            }
            D_8005AC48 = 0;
        } else {
            D_8005AC48 = D_800884DC;
            func_8004A140(D_800100B0);
            func_8001A938();
            func_8001A7F0(0);
            func_8001A798();
        }
    }
    D_8008A84C = gPadPaused;
}

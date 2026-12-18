#include "common.h"

void func_800168F4(u8 *name, u8 *dst);
void func_80018BBC(s32 mask);
s16 func_8002B180(u8 *data, s16 arg1);
s16 func_8002B940(u8 *data);
void func_8002BAF0(s32 arg0);
s32 func_8004A140(u8 *fmt, ...);
extern u8 D_80010B60[];
extern u8 D_80010B6C[];
extern u8 *D_80051B9C[][2];
extern u8 *D_80051E74[];
extern u8 *D_80051E84[];
extern s32 D_80051E94[];
extern s32 D_80092118[][2];
extern s32 D_80092154;
extern u8 D_80092168[];
extern u8 D_8009216C[];
extern s16 D_800922D8[];

/* US 0x800189FC */
void func_800189FC(s32 id, s32 ch) {
    s16 r;

    if (D_80092168[ch] == 1) {
        if (D_80092118[ch][0] == 0 && D_80092118[ch][1] == id) {
            return;
        }
        func_80018BBC(1 << (ch - 1));
    }
    func_800168F4(D_80051B9C[id][0], D_80051E74[ch]);
    func_800168F4(D_80051B9C[id][1], D_80051E84[ch]);
    r = D_800922D8[ch] = func_8002B180(D_80051E74[ch], D_80051E94[ch]);
    if (r < 0) {
        D_80092154 = 1;
        func_8004A140(D_80010B60, r);
        return;
    }
    if (func_8002B940(D_80051E84[ch]) != D_800922D8[ch]) {
        D_80092154 = 2;
        func_8004A140(D_80010B6C);
        return;
    }
    func_8002BAF0(1);
    D_80092168[ch] = 1;
    D_8009216C[ch] = 0;
    D_80092118[ch][0] = 0;
    D_80092118[ch][1] = id;
}

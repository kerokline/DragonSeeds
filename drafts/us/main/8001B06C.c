// 5 differences (try.py --aligned, round 7), first: the if block (lw a0,0(s1) before move a2,zero and the lui of D_80051EFC). The 6-level weight fixes the p/n swap (s1/s2) but its loop notes move that load. Plain *p in the if gives the retail if order, and 14 (p/n swap only). See drafts/notes/r7-cse.md.
#include "common.h"

void func_800168F4(s32 file, u8 *dst);
void func_80016AE0(u8 *src, u8 *dst, s32 arg2);
void func_8001A098(u8 *data, s32 arg1, s32 arg2);
extern s32 D_80051F1C[][11];
extern u8 *D_80051EF4[];
extern u8 *D_80051EEC[];
extern u8 *D_80051EFC;
extern s32 D_80160000;
extern s32 D_80160004;
extern s32 D_80160008;

/* US 0x8001B06C */
void func_8001B06C(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p;
    s32 n;
    s32 n0;

    func_800168F4(D_80051F1C[arg1][arg2], (u8 *)0x80160000);
    p = (s32 *)0x8016000C;
    n = 0x80160000;
    n = *(s32 *)n;
    func_80016AE0((u8 *)0x80160000 + *(s32 *)0x80160004, D_80051EF4[arg0], 0);
    func_80016AE0((u8 *)0x80160000 + *(s32 *)0x80160008, D_80051EEC[arg0], 0);
    if (arg0 == 0) {
        do { do { do { do { do { do { n0 = *p; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
        func_80016AE0((u8 *)0x80160000 + n0, D_80051EFC, 0);
    }
    for (; n >= 4; n--) {
        p++;
        func_80016AE0((u8 *)0x80160000 + *p, (u8 *)0x80150000, 0);
        func_8001A098((u8 *)0x80150000, arg0, 0x13);
    }
}

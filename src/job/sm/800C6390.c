#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80046C6C(s32 arg0);
void func_800468F0(s32 arg0);

void func_800BC434(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800BF980(void);
void func_800C3C00(void);
void func_800C4070(void);
void func_800C3DDC(void);

extern s32 D_8005ACA8;
extern u8 D_80100BD0;
extern u8 D_8010D350;
extern u8 D_8010D351;
extern u8 D_8010D322;
extern s16 D_8008A750[];
extern u8 D_80100CDD;
extern s16 D_80092270;
extern u8 *D_8010DAF0;
extern u8 D_800FD8E8[];
extern u8 D_800FDBBC[];
extern u8 D_800FDC54[];
extern u8 D_800FD628[];
extern s32 D_8010D384;
extern void (*D_800FCF84[])(void);
#ifdef VERSION_JP
/* JP-only text objects (JP addresses). */
extern u8 D_800F2714_jp[];
extern u8 D_800F2A4C_jp[];
extern u8 D_800F28AC_jp[];
extern u8 D_800F2AB4_jp[];
#endif

/* US 0x800C6390 */
void func_800C6390(void) {
#ifndef VERSION_JP
    if (D_8005ACA8 == 0) {
        D_8010D350 = D_80100BD0;
        D_8010D351 = D_8010D322;
    } else {
        D_80100BD0 = D_8010D350;
        D_8010D322 = D_8010D351;
    }
#endif
    if (D_8008A750[3] == 0 && D_8008A750[0] == 0) {
        if (D_80100CDD != 0) {
            if (D_80092270 == 0) {
#ifdef VERSION_JP
                if (D_8010DAF0 == D_800F2714_jp || D_8010DAF0 == D_800F2A4C_jp) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0, -1);
                } else if (D_8010DAF0 == D_800F28AC_jp) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 3, -1);
                } else if (D_8010DAF0 == D_800F2AB4_jp) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 2, -1);
                } else {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, -1);
                }
#else
                if (D_8010DAF0 == D_800FD8E8 || D_8010DAF0 == D_800FDBBC ||
                    D_8010DAF0 == D_800FDC54) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0, -1);
                } else if (D_8010DAF0 == D_800FD628) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0x13, -1);
                } else {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, -1);
                }
#endif
            }
            if (D_80100CDD != 0) {
                goto end;
            }
        }
        D_80100CDD = 1;
        func_800BF980();
    }
end:
    func_800C3C00();
    D_800FCF84[D_8010D384 & 0xF]();
    func_800C4070();
    func_800C3DDC();
    func_80046C6C(0);
    func_800468F0(1);
}

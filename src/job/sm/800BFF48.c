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
extern u8 D_8010D290;
extern u8 D_8010D291;
extern u8 D_8010D322;
extern s16 D_8008A750[];
extern u8 D_80100CDD;
extern s16 D_80092270;
extern u8 *D_8010DAF0;
extern u8 D_800F8E4C[];
extern u8 D_800F92C4[];
extern u8 D_800F95C0[];
extern u8 D_800F9A84[];
extern u8 D_800FB214[];
extern s32 D_8010D31C;
extern void (*D_800F898C[])(void);

/* US 0x800BFF48 */
void func_800BFF48(void) {
    if (D_8005ACA8 == 0) {
        D_8010D290 = D_80100BD0;
        D_8010D291 = D_8010D322;
    } else {
        D_80100BD0 = D_8010D290;
        D_8010D322 = D_8010D291;
    }
    if (D_8008A750[3] == 0 && D_8008A750[0] == 0) {
        if (D_80100CDD != 0) {
            if (D_80092270 == 0) {
                if (D_8010DAF0 == D_800F8E4C || D_8010DAF0 == D_800F92C4 ||
                    D_8010DAF0 == D_800F95C0) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0x13, -1);
                } else if (D_8010DAF0 == D_800F9A84) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x85);
                } else if (D_8010DAF0 == D_800FB214) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0, 0x13);
                } else {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, -1);
                }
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
    D_800F898C[D_8010D31C]();
    func_800C4070();
    func_800C3DDC();
    func_80046C6C(0);
    func_800468F0(1);
}

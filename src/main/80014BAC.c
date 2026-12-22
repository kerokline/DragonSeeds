#include "common.h"

void func_800311F0(void);
void func_800332D4(s32 arg0);
s32 Host_IsPresent(void);
void Cd_ReadFileNoToc(u8 *arg0, u8 *arg1);
void func_80033368(s32 arg0, s32 arg1, u8 *arg2);
s32 func_80031D08(void);
s32 func_80033440(u8 *arg0);
void func_8004A140(u8 *arg0);
void func_800333D0(s32 arg0, s32 arg1, s32 arg2);
void func_80031C78(void);

extern s32 D_8005193C;
extern u8 *D_80051938;
extern u8 D_80010018[];
extern u8 D_8001002C[];
extern u8 D_80010038[];
extern u8 D_800864A0[];
extern u8 *D_8008AA78;
extern u8 D_80086358[];
extern u8 D_80088500[];
extern s32 D_8008A850;

/* US 0x80014BAC */
void Cd_Init(void) {
    s32 r;

    func_800311F0();
    func_800332D4(0);
    D_8005193C = -1;
    D_80051938 = D_80010018;
    Host_IsPresent();
    D_8008AA78 = D_800864A0;
    Cd_ReadFileNoToc(D_8001002C, D_800864A0);
    func_80033368(1, 0, D_80086358);
    if (D_80086358[0] & 0x10) {
        while (func_80031D08() != 1) {
        }
    }
    r = func_80033440(D_80088500);
    D_8008A850 = r;
    if (r == 0) {
        func_8004A140(D_80010038);
        func_800333D0(9, 0, 0);
        func_80031C78();
    }
}

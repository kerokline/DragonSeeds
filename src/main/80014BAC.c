#include "common.h"

void DsInit(void);
void DsSetDebug(s32 arg0);
s32 Host_IsPresent(void);
void Cd_ReadFileNoToc(u8 *arg0, u8 *arg1);
void DsControl(s32 arg0, s32 arg1, u8 *arg2);
s32 DsSystemStatus(void);
s32 DsGetToc(u8 *arg0);
void printf(u8 *arg0);
void DsControlB(s32 arg0, s32 arg1, s32 arg2);
void DsFlush(void);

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

    DsInit();
    DsSetDebug(0);
    D_8005193C = -1;
    D_80051938 = D_80010018;
    Host_IsPresent();
    D_8008AA78 = D_800864A0;
    Cd_ReadFileNoToc(D_8001002C, D_800864A0);
    DsControl(1, 0, D_80086358);
    if (D_80086358[0] & 0x10) {
        while (DsSystemStatus() != 1) {
        }
    }
    r = DsGetToc(D_80088500);
    D_8008A850 = r;
    if (r == 0) {
        printf(D_80010038);
        DsControlB(9, 0, 0);
        DsFlush();
    }
}

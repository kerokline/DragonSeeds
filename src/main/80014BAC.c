#include "common.h"
#include "exe.h"

void DsInit(void);
void DsSetDebug(s32 arg0);
s32 Host_IsPresent(void);
void Cd_ReadFileNoToc(u8 *arg0, u8 *arg1);
void DsControl(s32 com, u8 *param, u8 *result);
s32 DsSystemStatus(void);
s32 DsGetToc(u8 *arg0);
void printf(u8 *arg0);
void DsControlB(s32 com, u8 *param, u8 *result);
void DsFlush(void);

/* US 0x80014BAC */
void Cd_Init(void) {
    s32 r;

    DsInit();
    DsSetDebug(0);
    gHostPresent = -1;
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

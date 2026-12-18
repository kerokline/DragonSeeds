#include "common.h"

extern s32 D_8005ACB0;
extern s32 D_800C28B8;
void func_80024EE0(s32, s32, s32);
void func_800A8DB8(s32);
void func_8002FCB0(void);
s32 func_8002CE5C(s32, s32, s32);

/* US 0x800A8744 (JOB/DM.X) */
s32 func_800A8744(void) {
    s32 ret;

    D_8005ACB0 = 0;
    func_80024EE0(0, 0, 0);
    func_800A8DB8(0);
    func_8002FCB0();
    ret = func_8002CE5C(9, 0, 0);
    if (ret == 0) {
        ret = D_800C28B8 != 0;
    }
    return ret;
}

#include "common.h"

void func_800A8B1C(s32);
void func_800A8DB8(s32);
void func_8002CA10(s32, s32);
void func_8002FE20(s32, s32, s32, s32, s32);
void func_800A89C4(s32);

/* US 0x800A8814 (JOB/DM.X) */
void func_800A8814(s32 arg0, s32 arg1) {
    func_800A8B1C(0);
    func_800A8DB8(arg1);
    func_8002CA10(0x80185200, 0x20);
    func_8002FE20(1, 1, -1, 0, 0);
    func_800A89C4(arg0);
}

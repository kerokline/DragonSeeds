#include "common.h"
void func_8002BF60(void);
void func_800A8DDC(s32);
/* US 0x800A8B1C (JOB/DM.X) */
void func_800A8B1C(s32 arg0) {
    if (arg0 == 0) {
        func_8002BF60();
    }
    func_800A8DDC(arg0);
}

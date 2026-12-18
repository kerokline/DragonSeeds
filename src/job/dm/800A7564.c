#include "common.h"

void func_8001AD7C(s32, s32, s32, s32, s32);
extern s16 D_800C2818[];
extern s16 D_800C2848[];
extern s32 D_800C2874;

#ifdef VERSION_JP
#define ROWS 12
#else
#define ROWS 17
#endif

/* US 0x800A7564 (JOB/DM.X) */
void func_800A7564(void) {
    s16 i = 0;

    func_8001AD7C(0x12, 0x200, 0, 0x3B0, 0x1E0);
    func_8001AD7C(0x11, 0x1C0, 0, 0x3B0, 0x1E0);
    func_8001AD7C(0x10, 0x180, 0, 0x3B0, 0x1E0);
    func_8001AD7C(0xF, 0x140, 0, 0x3B0, 0x1E0);
    for (; i < ROWS; i++) {
        D_800C2818[i] = i * 24 + 0x38;
        D_800C2848[i] = 0;
    }
    D_800C2874 = 0;
}

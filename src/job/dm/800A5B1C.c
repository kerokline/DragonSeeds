#include "common.h"

typedef struct {
    char s[31];
} Str31;

extern s32 D_800C2680[];
extern s16 D_800C26B8[];
extern Str31 D_800C2698;
extern Str31 D_8009DCAC;
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* US 0x800A5B1C (JOB/DM.X) */
void func_800A5B1C(void) {
    s32 i;

    func_8001AE4C(0, 0, 0x3B0, 0x188, 0, 0, 0, 0x20, 0x20, 0xC0, 0, 0x380, 0x1EC);
    func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 8, 0x10, 0xE8, 0x80, 0x380, 0x1E4);
    func_8001AE4C(3, 0, 0x300, 0x100, 0, 0, 0, 8, 0x10, 0xF8, 0x80, 0x380, 0x1E4);
    for (i = 3; i >= 0; i--) {
        D_800C2680[i] = 0;
    }
    for (i = 15; i >= 0; i--) {
        D_800C26B8[i] = 0;
    }
    D_800C2698 = D_8009DCAC;
}

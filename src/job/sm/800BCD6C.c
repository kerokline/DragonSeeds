#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);

/* A 0x1F-byte block with no alignment (it is copied with lwl/lwr). */
typedef struct {
    u8 unk0[0x1F];
} Unk1F;

extern s32 D_8010D160[4];
extern s16 D_8010D1C0[16];
extern Unk1F D_8010D1A0;
extern Unk1F D_8009E050;

/* US 0x800BCD6C */
void func_800BCD6C(void) {
    s32 i;

    func_8001AE4C(0, 0, 0x3B0, 0x188, 0, 0, 0, 0x20, 0x20, 0xC0, 0, 0x380, 0x1EC);
    func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 8, 0x10, 0xE8, 0x80, 0x380, 0x1E4);
    func_8001AE4C(3, 0, 0x300, 0x100, 0, 0, 0, 8, 0x10, 0xF8, 0x80, 0x380, 0x1E4);
    for (i = 3; i >= 0; i--) {
        D_8010D160[i] = 0;
    }
    for (i = 15; i >= 0; i--) {
        D_8010D1C0[i] = 0;
    }
    D_8010D1A0 = D_8009E050;
}

#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);

extern UnkAE40 D_8010AE40;
extern s16 D_8010D0B0[8];
extern s32 D_8010D0AC;

/* US 0x800D9268 */
void func_800D9268(void) {
    D_8010AE40.unk0 = 0;
    D_8010AE40.unkE = 5;
    D_8010AE40.unk2 = 0;
    D_8010AE40.unk4 = 0;
    D_8010AE40.unk6 = 0;
    D_8010AE40.unk8 = 0;
    D_8010AE40.unkC = 0;
    D_8010AE40.unk10 = 0;
    D_8010AE40.unk12 = 0;
    D_8010AE40.unk14 = 0;
    D_8010AE40.unk16 = -8;
    D_8010AE40.unk18 = 0;
    D_8010AE40.unk1A = 0;
    D_8010AE40.unk1C = 0;
    D_8010AE40.unk20 = 0;
    D_8010D0B0[0] = 0;
    D_8010D0B0[1] = 0;
    D_8010D0B0[2] = 0;
    D_8010D0B0[3] = 0;
    D_8010D0B0[4] = 0;
    D_8010D0B0[6] = 0;
    D_8010D0B0[7] = 0;
    D_8010D0AC = 0;
    func_8001AE4C(0, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380,
                  0x1E4);
}

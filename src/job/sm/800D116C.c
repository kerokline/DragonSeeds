#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001ACC4(s32 arg0);
void func_80019130(s32 arg0);

extern s32 gLabRoom;
extern s16 D_8008A756;
extern Unk24 D_80092170[];
extern u8 D_80100BD0;
extern u8 D_80100BD2;
extern s32 gNurseryStep;
extern void (*gNurserySteps[])(void);

/* US 0x800D116C */
void Lab_Nursery(void) {
    if (gLabRoom < 0 && D_8008A756 == 0) {
        gLabRoom &= 0x7FFFFFFF;
        func_8001ACC4(0x13);
        func_80019130(0xC);
        D_80092170[7].unk4 = 0xC4;
        D_80092170[8].unk4 = 0xC4;
        D_80092170[8].unk6 = -0x2C;
        D_80092170[9].unk4 = 0xC4;
        D_80092170[9].unkA = 0x28;
        D_80092170[9].unk6 = -0xC;
        D_80100BD0 = 0;
        D_80100BD2 = 0;
    }
    gNurserySteps[gNurseryStep]();
}

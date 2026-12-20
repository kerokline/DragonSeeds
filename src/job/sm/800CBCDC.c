#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001ACC4(s32 arg0);
void func_80019130(s32 arg0);

extern s32 gLabRoom;
extern s16 D_8008A756;
extern Unk24 D_80092170[];
extern u8 D_8010DAF4;
extern u8 D_80100BD0;
extern s32 gReceptionStep;
extern s32 gBreedStep;
extern s32 gBiobankStep;
extern s32 gNurseryStep;
extern void (*gReceptionSteps[])(void);

/* US 0x800CBCDC */
void Lab_Reception(void) {
    s32 flag = 0x80000000;

    if ((gLabRoom & flag) && D_8008A756 == 0) {
        gLabRoom &= ~flag;
        func_8001ACC4(0x10);
        func_80019130(0);
        D_80092170[7].unk4 = 0xC4;
        D_80092170[8].unk4 = 0xC4;
#ifdef VERSION_JP
        D_80092170[8].unk6 = -0x30;
#else
        D_80092170[8].unk6 = -0x28;
#endif
        D_80092170[9].unk4 = 0xC4;
        D_80092170[9].unkA = 0x20;
#ifdef VERSION_JP
        D_80092170[9].unk6 = -0x10;
#else
        D_80092170[9].unk6 = -8;
#endif
        D_8010DAF4 = 0;
        D_80100BD0 = 0;
        gBreedStep = flag;
        gBiobankStep = flag;
        gNurseryStep = flag;
    }
    gReceptionSteps[gReceptionStep]();
}

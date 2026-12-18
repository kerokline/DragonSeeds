#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001ACC4(s32 arg0);
void func_80019130(s32 arg0);

extern s32 D_8010DAA4;
extern s16 D_8008A756;
extern Unk24 D_80092170[];
extern u8 D_80100BD0;
extern u8 D_80100BD2;
extern s32 D_8010DAB0;
extern void (*D_80100CB8[])(void);

/* US 0x800CF554 */
void func_800CF554(void) {
    s32 flag = 0x80000000;

    if ((D_8010DAA4 & flag) && D_8008A756 == 0) {
        D_8010DAA4 &= ~flag;
        func_8001ACC4(0x12);
        func_80019130(8);
        D_80092170[7].unk4 = 0xC4;
        D_80092170[8].unk4 = 0xC4;
        D_80092170[8].unk6 = -0x40;
        D_80092170[9].unk4 = 0xC4;
        D_80092170[9].unkA = 0x20;
        D_80092170[9].unk6 = -0x20;
        D_80100BD0 = 0;
        D_80100BD2 = 0;
        D_8010DAB0 = flag;
    }
    D_80100CB8[D_8010DAB0]();
}

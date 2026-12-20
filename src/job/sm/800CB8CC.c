#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80019130(s32 arg0);
void func_8001ACC4(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_8001B3FC(void);

void func_800BF980(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern Unk24 D_80092170[];
extern Unk24 D_8010DB20;
extern Unk24 D_8010DAF8;
extern Unk24 D_8010DB48;
extern s32 D_8010DAE0;
extern u8 D_8010DAA0;
extern u8 D_8010DAF4;
extern u8 D_80100BD0;
extern s32 D_8010DB44;
extern u8 D_80100BD1;
extern u8 D_80100BD2;
extern s16 gBreedPhrase;
extern s16 D_80100BE8;
extern u8 D_80100BDA;
extern u8 D_80100BE5;
extern u8 gNurseryBoosts[];
extern u8 D_80100BDE;
extern s16 D_80100BDC;
extern u8 gBreedNameSum;
extern s32 gBreedSpecies;
extern u8 D_80100BD8;
extern s32 gLabRoom;
extern s32 gReceptionStep;

/* US 0x800CB8CC */
void Lab_Init(void) {
    func_800D6FCC(&D_80092170[6], 0x1000000, 0, 0, 0, 0x2C0, 0x1F0);
    func_800D6FCC(&D_80092170[7], 0x1000000, 0x17, 0, 0, 0x2C0, 0x1F2);
    D_80092170[7].unk8 = 0xB0;
    D_80092170[7].unkA = 0xE0;
    D_80092170[7].unk4 = 0xC4;
    D_80092170[7].unk6 = -0x68;
    func_800D6FCC(&D_80092170[8], 0x1000000, 0x19, 0, 0, 0x2C0, 0x1F2);
    D_80092170[8].unk8 = 0x80;
    D_80092170[8].unkA = 0x20;
    D_80092170[8].unk4 = 0xC4;
    D_80092170[8].unk6 = -0x30;
    func_800D6FCC(&D_80092170[9], 0x1000000, 0x19, 0, 0x20, 0x2C0, 0x1F2);
    D_80092170[9].unk8 = 0x80;
    D_80092170[9].unkA = 0x20;
    D_80092170[9].unk4 = 0xC4;
    D_80092170[9].unk6 = -0x10;
    func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
    func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
    D_80092170[2].unk1A = 8;
    D_80092170[3].unk1A = 0xC;
    D_80092170[3].unk1E = 0;
    D_80092170[2].unk1E = 0;
    func_800D6FCC(&D_8010DB20, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    D_8010DB20.unk8 = 0x10;
    D_8010DB20.unkA = 0x10;
    D_8010DB20.unk4 = -8;
    D_8010DB20.unk6 = 0x58;
    func_800D6FCC(&D_8010DAF8, 0, 0x19, 0, 0x70, 0x3A0, 0x1E1);
    D_8010DAF8.unk4 = -0x154;
    D_8010DAF8.unk6 = -0x58;
    D_8010DAF8.unk8 = 0x80;
    D_8010DAF8.unkA = 0x58;
    func_800D6FCC(&D_8010DB48, 0, 0x1B, 0, 0, 0x380, 0x1E9);
    D_8010DAE0 = 0x40000000;
    func_8001ACC4(0x10);
    func_80019130(0);
    D_80092170[7].unk4 = 0xC4;
    D_80092170[8].unk4 = 0xC4;
    D_80092170[8].unk6 = -0x30;
    D_80092170[9].unkA = 0x20;
    D_80092170[9].unk4 = 0xC4;
    D_80092170[9].unk6 = -0x10;
    func_8001AD7C(0x14, 0x260, 0x60, 0x2C0, 0x1F8);
    func_8001AD7C(0x15, 0x2C0, 0, 0x2C0, 0x1F9);
    func_8001AD7C(0x1F, 0x240, 0x170, 0x3A0, 0x1E1);
    func_8001AD7C(0x20, 0x240, 0x1C8, 0x3A0, 0x1E2);
    func_8001B3FC();
    D_8010DAA0 = 0;
    D_8010DAF4 = 0;
    D_80100BD0 = 0;
    D_8010DB44 = 0;
    D_80100BD1 = 1;
    D_80100BD2 = 0;
    gBreedPhrase = 0;
    D_80100BE8 = 0;
    func_800BF980();
    D_80100BDA = 0;
    D_80100BE5 = 0;
    gNurseryBoosts[1] = 0;
    gNurseryBoosts[0] = 0;
    D_80100BDE = 0;
    D_80100BDC = 0x240;
    gBreedNameSum = 0;
    gBreedSpecies = 0;
    D_80100BD8 = 0;
    gLabRoom = 0x80000001;
    gReceptionStep = 0x80000000;
    func_80014A68(0x10000, 0x20, 0x50000000, 0);
}

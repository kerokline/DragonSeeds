#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A6DC(s32 arg0);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
s32 func_800BFCCC(s32 arg0, s32 arg1);

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkA778;

extern UnkA778 D_8008A778;
extern Unk24 D_80092170[];
extern Unk24 D_80092290[];
extern s32 D_8010D1F8[];
extern s32 D_8010D1FC;
extern s32 D_8010D200;
extern s32 D_8010D230[];
extern s32 D_8005ACA8;
extern s32 D_8008A940;
extern s32 D_8008A938;
extern s16 D_8008A756;
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern u8 D_8008A7B0[][20];
extern u8 D_800E4E88[][4];

/* US 0x800A2C80 */
void func_800A2C80(void) {
    s32 i;

    if (D_8008A778.unk2 != 0) {
        func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        func_8001AE4C(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001AE4C(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        D_80092170[9].unk16 = 0x80;
        D_80092170[9].unk15 = 0x80;
        D_80092170[9].unk14 = 0x80;
        D_80092170[8].unk16 = 0x80;
        D_80092170[8].unk15 = 0x80;
        D_80092170[8].unk14 = 0x80;
        func_80014A68(0x10000, 0x20, 0x50000000, 0);
        D_8008A778.unk2 = 0;
        D_8010D1F8[1] = 0;
        D_8010D1F8[3] = 0;
    }
    switch (D_8010D1F8[1]) {
    case 0:
        D_8010D1F8[1] = 1;
    case 1:
        switch (D_8010D1F8[3]) {
        case 0:
            D_80092170[2].unk1A = 8;
            D_80092170[2].unk18 = 0;
            D_80092170[2].unk1E = 0;
            D_80092170[3].unk18 = 0;
            D_80092170[3].unk1A = 0xC;
            D_80092170[3].unk1E = 0;
            D_8010D230[0] = 0;
            D_8010D230[1] = 0;
            D_8010D1F8[3] = 1;
        case 1:
#ifndef VERSION_JP
            if (D_8005ACA8 == 0)
#endif
            {
                D_8010D230[0]++;
            }
            if (D_8010D230[0] >= 0x10) {
                D_8010D1F8[3]++;
            }
            break;
        case 2:
            D_8010D230[0] = 0x14;
            D_8010D230[1] = 1;
            D_8010D1F8[3] = 3;
        case 3:
#ifndef VERSION_JP
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0xF0, 0xB0, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 2);
#endif
            if (D_8008A940 & 0x1000) {
                if (D_8010D1F8[2] > 0) {
                    D_8010D1F8[2]--;
                } else {
                    D_8010D1F8[2] = 6;
                }
                func_8001A6DC(0);
            } else if (D_8008A940 & 0x4000) {
                if (D_8010D1F8[2] >= 6) {
                    D_8010D1F8[2] = 0;
                } else {
                    D_8010D1F8[2]++;
                }
                func_8001A6DC(0);
            }
            if (D_8008A938 & SM_PAD_OK) {
                if (D_8010D1F8[2] != 6) {
                    func_8001A6DC(1);
                    *(s32 *)&D_8008A778 = D_8010D1F8[2] + 0x10003;
                } else {
                    func_8001A6DC(1);
                    D_8010D1F8[1] = 2;
                }
            } else if (D_8008A938 & SM_PAD_BACK) {
                func_8001A6DC(4);
                D_8010D1FC = 2;
            }
            break;
        }
        break;
    case 2:
        D_8010D230[0] = 0x14;
        D_8010D230[1] = 1;
        func_80014A68(0x10001, 0x20, 0x50000000, 0);
        func_8001A840(1, 0, 0x10E, 0x1E);
        D_8010D1F8[1]++;
    case 3:
        if (D_8008A756 == 0) {
            D_8010D1F8[1]++;
        }
        break;
    default:
        *(s32 *)&D_8008A778 = 0x10001;
        break;
    }
    for (i = 0; i < 7; i++) {
        D_80092170[2].unk1E = D_80092170[3].unk1E = func_800BFCCC(D_8010D230[0], i);
        D_80092170[2].unkE = D_800E4E88[i][0];
        D_80092170[2].unkF = D_800E4E88[i][2];
        D_80092170[2].unk4 = -0x8C;
        D_80092170[2].unk6 = i * 0x18 - 0x54;
        func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
        if (D_8010D200 == i && D_8010D230[1] != 0) {
            D_80092170[3].unk12 = 0x1E7;
        } else {
            D_80092170[3].unk12 = 0x1E6;
        }
        D_80092170[3].unk6 = i * 0x18 - 0x54;
        D_80092170[3].unk4 = -0x90;
        func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
    }
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], D_8008A7B0[D_800972FC], 0);
    }
}

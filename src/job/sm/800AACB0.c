#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001B324(s32 *arg0, s32 *arg1);
void func_8001B490(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001B834(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_80035610(void *arg0, void *arg1, s32 arg2);

void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    /* 0x00 */ s16 unk0[20];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 unk34[0x4C];
} Unk80;

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
} Unk4;

extern Unk80 D_800922F0[][15];
extern s32 D_8010D278[2];
extern s16 D_800E4CD8[][9];
extern Unk4 D_800E4B44[];
extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];

/* US 0x800AACB0 */
void func_800AACB0(s32 arg0) {
    s32 buf[8];
    s32 v;
    s32 i;

    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    v = D_800922F0[arg0][D_8010D278[0] + D_8010D278[1]].unk2C - 1;
    for (i = 0; i < 9; i++) {
        func_8001B490(D_800E4CD8[v][i], (s16)(i * 8 + 0x80), 0x81, 3);
    }
    v = D_800922F0[arg0][D_8010D278[0] + D_8010D278[1]].unk30;
    func_800BF5CC(v, 0xC8, 0x80, 2);
    func_8001B490(0x5AF, 0xD8, 0x7F, 3);
    func_8001AE4C(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    v = D_800922F0[arg0][D_8010D278[0] + D_8010D278[1]].unk28;
    func_8001B324(&v, buf);
    for (v = 0; v < 4; v++) {
        D_80092170[0].unk6 = 8;
        D_80092170[0].unk4 = v * 8 + 0x48;
        D_80092170[0].unkE = D_800E4B44[buf[v + 4]].unk0;
        D_80092170[0].unkF = D_800E4B44[buf[v + 4]].unk2;
        func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
    }
    for (v = 0; v < 10; v++) {
        func_8001B490(D_800922F0[arg0][D_8010D278[0] + D_8010D278[1]].unk0[v],
                      (s16)(v * 8 + 0x80), 0x90, 3);
    }
}

#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001B324(s32 *arg0, s32 *arg1);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_80035610(void *arg0, void *arg1, s32 arg2);

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
} Unk4;

extern Unk4 D_800E4B44[];
extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];

/* US 0x800BF5CC */
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 buf[8];
    s32 v;
    s32 n;
    s32 i;

    func_8001AE4C(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    v = arg0;
    func_8001B324(&v, buf);
    n = 8 - arg3;
    if (n > 0) {
        for (v = 0; v < n; v++) {
            buf[v] = 0;
        }
    }
    for (v = n, i = 0; v < 8; v++, i++) {
        if (v == 0 && buf[0] == 0) {
            continue;
        }
        if (v == 1 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (v == 2 && buf[2] == 0 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (v == 3 && buf[3] == 0 && buf[2] == 0 && buf[1] == 0) {
            continue;
        }
        if (v == 4 && buf[4] == 0 && buf[3] == 0 && buf[2] == 0 && buf[1] == 0 &&
            buf[0] == 0) {
            continue;
        }
        if (v == 5 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0 && buf[2] == 0 &&
            buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (v == 6 && buf[6] == 0 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0 &&
            buf[2] == 0 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        D_80092170[0].unk4 = arg1 + (s16)(i * 8 - 0xA0);
        D_80092170[0].unk6 = arg2 - 0x78;
        D_80092170[0].unkE = D_800E4B44[buf[v]].unk0;
        D_80092170[0].unkF = D_800E4B44[buf[v]].unk2;
        func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
    }
}

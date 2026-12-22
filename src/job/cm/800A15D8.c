#include "common.h"

typedef struct {
    u8 unk0[4];
    s16 unk4;
    s16 unk6;
    u8 unk8[6];
    u8 unkE;
    u8 unkF;
    u8 unk10[0x14];
} D_80092170_t;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} D_800A83F0_t;

typedef struct {
    u8 unk0[0x14];
} D_8005AC58_t;

extern D_80092170_t gSprites[];
extern D_800A83F0_t gDigitUv[];
extern s16 D_800972FC;
extern D_8005AC58_t gOt0[];

void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void func_80035610(D_80092170_t *arg0, D_8005AC58_t *arg1, s32 arg2);

/* US 0x800A15D8 (JOB/CM.X) */
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 buf[8];
    s32 n;
    s32 start;
    s32 i;

    Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    n = arg0;
    Num_SplitDigits(&n, buf);
    start = 8 - arg3;
    if (start > 0) {
        for (n = 0; n < start; n++) {
            buf[n] = 0;
        }
    }
    for (n = start, i = 0; n < 8; n++, i++) {
        if (n == 0 && buf[0] == 0) {
            continue;
        }
        if (n == 1 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (n == 2 && buf[2] == 0 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (n == 3 && buf[3] == 0 && buf[2] == 0 && buf[1] == 0) {
            continue;
        }
        if (n == 4 && buf[4] == 0 && buf[3] == 0 && buf[2] == 0 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (n == 5 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0 && buf[2] == 0 && buf[1] == 0 &&
            buf[0] == 0) {
            continue;
        }
        if (n == 6 && buf[6] == 0 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0 && buf[2] == 0 &&
            buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        gSprites[0].unk4 = arg1 - 0xA0 + i * 8;
        gSprites[0].unk6 = arg2 - 0x78;
        gSprites[0].unkE = gDigitUv[buf[n]].unk0;
        gSprites[0].unkF = gDigitUv[buf[n]].unk2;
        func_80035610(gSprites, &gOt0[D_800972FC], 3);
    }
}

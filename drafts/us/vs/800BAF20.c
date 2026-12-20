/* 256 diffs (102 with registers masked); first: frame 0x40 vs 0x38 (one more saved reg), and loop.c hoists D_8008D610 / D_800C7F40 / arg0*16 out of the draw loops where retail does not. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[12];
} Struct_800EE5B8;

typedef struct {
    s32 unk0;
    s32 unk4[8];
} Struct_800EEDF8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC[12];
    s32 unk3C;
} Struct_8008D610;

s32 func_80049D70(void);

extern s16 D_80084342;
extern Struct_8008D610 D_8008D610;
extern s32 D_800C7F40[];
extern s32 D_800C7F5C[];
extern u16 D_800C7F7C[][4][3][6];
extern u16 D_800C82DC[][4][3][6][6];
extern s32 D_800C8CFC[];
extern u8 D_800C8D18[];
extern u8 D_800C8D20[];
extern s32 D_800EDB90[2][2];
extern s32 D_800EDC00;
extern s32 D_8008D64C;
extern s16 D_800EE0C0[];
extern Struct_800EE5B8 D_800EE5B8[];
extern Struct_800EEDF8 D_800EEDF8[];
extern s16 D_800EEE48[];

/* US 0x800BAF20 */
void func_800BAF20(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p;
    s32 *q;
    s32 idx;
    s32 j;
    s32 k;
    s32 v;
    s32 level;
    s16 r;

    p = &D_800EDB90[arg0][arg1];
    if (*p == -1) {
        if (!(func_80049D70() & 0x1F) || D_800EDB90[arg0 ^ 1][1] != -1) {
            r = func_80049D70() & 0x3FF;
            level = (D_8008D64C >> (arg0 * 16)) & 0xFFFF;
            j = 0;
            if ((s16)level < 0) {
                level = 0;
            }
            if ((s16)level >= 3) {
                level = 2;
            }
            idx = (D_800EE5B8[arg0 ^ 1].unk4 == 0) * 2;
            if (D_800EE5B8[arg0].unk4 == 0) {
                idx++;
            }
            if (*p <= 0) {
            loop:
                r -= D_800C7F7C[D_800EE0C0[arg0 + 1]][idx][level][j];
                if (r < 0) {
                    *p = D_800C7F40[j];
                    if (j == 0) {
                        D_8008D610.unk3C -= 1 << (arg0 * 16);
                    }
                    if (j == 1) {
                        D_8008D610.unk3C += j << (arg0 * 16);
                    }
                }
                j++;
                if (*p <= 0) {
                    goto loop;
                }
            }
            if (arg1 != 0) {
                q = D_800EDB90[arg0];
                if (q[0] == 1 && q[1] == 2) {
                    q[1] = -1;
                    D_8008D610.unk3C -= q[0] << (arg0 * 16);
                }
                q = D_800EDB90[arg0];
                k = q[0];
                if (k == 2) {
                    v = q[1];
                    if (v == 1) {
                        q[1] = -1;
                        D_8008D610.unk3C += v << (arg0 * 16);
                    }
                    if (q[0] == k && q[1] == 3) {
                        q[1] = -1;
                    }
                }
                q = D_800EDB90[arg0];
                if (q[0] == 3) {
                    v = q[1];
                    if (v == 1) {
                        q[1] = -1;
                        D_8008D610.unk3C += v << (arg0 * 16);
                    }
                }
            }
        }
    }
    if (D_800EDC00 & D_800C7F5C[arg0 ^ 1]) {
        if (arg2 == 0 && D_800EDB90[arg0 ^ 1][1] != -1 &&
            D_800C8D20[D_800EE0C0[0]] < D_800EEDF8[arg0 ^ 1].unk0 * 100 / D_800EE5B8[arg0 ^ 1].unkC &&
            (func_80049D70() & 0xFF) < D_800C8D18[D_800EE0C0[0]]) {
            arg2 = 1;
            D_800EEE48[arg0] = 1;
        }
    }
    if (arg2 == 0) {
        return;
    }
    if (D_800EDB90[arg0 ^ 1][1] == -1) {
        return;
    }
    v = D_8008D610.unk8 + (D_8008D610.unk8 << 16);
    D_8008D610.unk3C = v;
    idx = (D_800EE5B8[arg0 ^ 1].unk4 == 0) * 2;
    if (D_800EE5B8[arg0].unk4 == 0) {
        idx++;
    }
    level = (v >> (arg0 * 16)) & 0xFFFF;
    if (D_80084342 == 0 && D_8008D610.unk0 < 900) {
        arg2 = 3;
    }
    for (k = 0; k < 2; k++) {
        q = &D_800EDB90[arg0 ^ 1][k];
        level += D_800C8CFC[*q];
        if ((s16)level < 0) {
            level = 0;
        }
        if ((s16)level >= 3) {
            level = 2;
        }
        r = func_80049D70() & 0x3FF;
        j = 0;
        while (r >= 0) {
            r -= D_800C82DC[arg2 - 1][idx][level][*q - 1][j];
            if (r < 0) {
                D_800EDB90[arg0][k] = D_800C7F40[j];
                if (j == 0) {
                    level--;
                    D_8008D610.unk3C -= 1 << (arg0 * 16);
                }
                if (j == 1) {
                    level++;
                    D_8008D610.unk3C += j << (arg0 * 16);
                }
            }
            j++;
        }
    }
}

/* 800BC434: 202 diffs, first difference regalloc (retail spills arg1, arg4 parts, n1, n2 and keeps arg3 in fp; ours keeps n1 in s8). Outer loop not strength-reduced in retail (y<<16, (arg1+x)<<16 recomputed); 0x1000 hoisted to s7. */
#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ s16 unk4[10];
    /* 0x18 */ u8 unk18[0x6A];
} Rec;

typedef struct {
    /* 0x000 */ u8 unk0[0x200];
    /* 0x200 */ s16 unk200[10];
    /* 0x214 */ u8 unk214[0x10C];
    /* 0x320 */ Rec unk320[1];
} Unk84350;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} UnkD128;

void func_8001B834(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001A6DC(s32 arg0);

extern Unk84350 gSave;
extern UnkD128 gDlgTextState;
extern s32 D_8008A774;
extern s32 gPadPaused;
extern s32 D_8008A938;
extern s32 gDlgTextDone;

/* US 0x800BC434 */
void Dlg_DrawText(s16 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 b;
    s32 bLo;
    s32 bHi;
    s32 n1;
    s32 n2;
    s32 i;
    s32 j;
    s32 col;
    s32 x;
    s32 y;
    s16 v;

    b = arg4;
    bLo = arg4 & 0xFFFF;
    n1 = 0;
    n2 = 0;
    bHi = (arg4 >> 16) & 0xFF;
    if (arg3 != -1) {
        for (j = 0; j < 10; j++) {
            if (gSave.unk200[9 - j] != 0) {
                break;
            }
            n1++;
        }
    }
    if (b != -1) {
        for (j = 0; j < 10; j++) {
            if (gSave.unk320[bHi].unk4[9 - j] != 0) {
                break;
            }
            n2++;
        }
    }
    switch (gDlgTextState.unk0) {
    case 0:
        gDlgTextState.unk4 += gDlgTextState.unk8;
        gDlgTextState.unk8 = 0;
        gDlgTextState.unkC = 0x39;
        gDlgTextState.unk10 = 0;
        gDlgTextState.unk1C = 0;
        gDlgTextState.unk0 = 1;
    case 1:
        v = (arg0 + gDlgTextState.unk4)[gDlgTextState.unk8];
        if (v == 0) {
            gDlgTextState.unk10++;
            gDlgTextState.unk8 = gDlgTextState.unk10 * 19;
        } else {
            if ((D_8008A774 & 1) && gPadPaused == 0) {
                gDlgTextState.unk8++;
            }
            if (gDlgTextState.unk8 == arg3 + 9 - n1) {
                gDlgTextState.unk8 += n1;
            }
            if (gDlgTextState.unk8 == bLo + 9 - n2) {
                gDlgTextState.unk8 += n2;
            }
        }
        if (D_8008A938 & 0x80) {
            gDlgTextState.unk0 = 2;
        }
        if (gDlgTextState.unk10 >= 3) {
            gDlgTextState.unk0 = 2;
        }
        break;
    case 2:
        gDlgTextState.unk8 = 0x39;
        gDlgTextState.unkC = 0x39;
        if (arg0[gDlgTextState.unk4 + 0x39] == 0) {
            gDlgTextState.unk0 = 10;
            break;
        }
        gDlgTextState.unk0 = 3;
        gDlgTextState.unk1C = 1;
    case 3:
        if (D_8008A938 & 0x80) {
            func_8001A6DC(3);
            gDlgTextState.unk0 = 0;
        }
        break;
    default:
        gDlgTextDone = 1;
        break;
    }
    x = 0;
    col = x;
    y = arg2;
    for (i = gDlgTextState.unk4; i < gDlgTextState.unk4 + gDlgTextState.unk8; i++) {
        j = 0;
        if (arg3 != -1) {
            if (i >= arg3 && arg3 + 9 >= i) {
                for (j = 0; j < 10; j++) {
                    if (arg3 + j == i) {
                        func_8001B834(0, 0x80, 0x28, 0x28, 0, 0, 0x1000, 0x1000, 0);
                        func_8001B490(gSave.unk200[j], arg1 + x, y, 3);
                        break;
                    }
                }
                j = 1;
            }
            if (i == arg3 + 9 - n1) {
                col += n1;
                i += n1;
            }
        }
        if (b != -1) {
            if (i >= bLo && bLo + 9 >= i) {
                for (j = 0; j < 10; j++) {
                    if (bLo + j == i) {
                        func_8001B834(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
                        func_8001B490(gSave.unk320[bHi].unk4[j], arg1 + x, y, 3);
                        break;
                    }
                }
                j = 1;
            }
            if (i == bLo + 9 - n2) {
                col += n2;
                i += n2;
            }
        }
        if (j == 0) {
            v = arg0[i];
            if (v == 4000) {
                v = 0;
            }
            func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            func_8001B490(v, arg1 + x, y, 3);
        }
        col++;
        x += 8;
        if (col >= 19) {
            x = 0;
            y += 16;
            col = x;
        }
    }
}

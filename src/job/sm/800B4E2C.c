#include "sm.h"

void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_8001B324(s32 *arg0, s32 *arg1);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} Unk8A998;

extern Unk24 D_80092224;
extern u8 D_8005AC58[][20];
extern s16 D_800972FC;
extern u8 D_800F0B54[][4];
extern u8 D_800F0C88[][2];
#ifdef VERSION_JP
/* JP adds the row of 3 pairs first, then the pair */
typedef struct {
    u8 p[3][2];
} PairRow;
extern PairRow D_800F0C4C[];
#else
extern u8 D_800F0C4C[][2];
#endif
extern Unk8A998 gBattleCtx;
extern s32 D_8010D230[];
extern s32 D_8010D244;

#ifdef VERSION_JP
/* JP 0x800B2E78. JP has an older layout: other x offsets and tile sizes,
 * one tile less in the arg8 block, and one tile for unk8 != 0 in the arg6
 * block (logic). */
void Tournament_DrawPanel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    s32 buf[8];
    s32 n;

    if (arg10 < 3) {
        s32 y;

        y = arg2 + arg10 * 0x30;
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x10, y + 4, D_800F0B54[48][0], D_800F0B54[48][1], D_800F0B54[48][2], D_800F0B54[48][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x50, y + 4, D_800F0B54[49][0], D_800F0B54[49][1], D_800F0B54[49][2], D_800F0B54[49][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x40, y + 0x18, D_800F0B54[50][0], D_800F0B54[50][1], D_800F0B54[50][2], D_800F0B54[50][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
    }
    if (arg8 <= 0) {
        if (gBattleCtx.unk14 >= 2) {
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x30, arg2 + arg8 * 0x30 + 0x18, D_800F0B54[46][0], D_800F0B54[46][1], D_800F0B54[46][2], D_800F0B54[46][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        } else {
            s32 y;

            y = arg2 + arg8 * 0x30 + 0x18;
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x30, y, 0x10, 0x18, D_800F0B54[7][2] + (gBattleCtx.unk14 + 1) * 16, D_800F0B54[7][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x40, y, D_800F0B54[9][0], D_800F0B54[9][1], D_800F0B54[9][2], D_800F0B54[9][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        }
    }
    if (arg9 < 3) {
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x28, arg2 + arg9 * 0x30 + 4, D_800F0B54[47][0], D_800F0B54[47][1], D_800F0B54[47][2], D_800F0B54[47][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
    }
    if (arg6 < 3) {
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + D_800F0C88[gBattleCtx.unk8][0], arg2 + arg6 * 0x30 + arg7, D_800F0B54[gBattleCtx.unk8][0], D_800F0B54[gBattleCtx.unk8][1], D_800F0B54[gBattleCtx.unk8][2], D_800F0B54[gBattleCtx.unk8][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        if (gBattleCtx.unk8 == 0) {
            if (gBattleCtx.unkC != 0) {
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x4C, arg2 + arg6 * 0x30 + arg7, 0x20, 0x18, 0x40, 0x60, 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x68, arg2 + arg6 * 0x30 + arg7, 0x10, 0x18, D_800F0B54[7][2] + gBattleCtx.unkC * 16, D_800F0B54[7][3], 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
            } else if (D_8010D244 == 0) {
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x4C, arg2 + arg6 * 0x30 + arg7, 0x50, 0x18, 0x80, 0x30, 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
            } else {
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x4C, arg2 + arg6 * 0x30 + arg7, 0x40, 0x18, 0x50, 0x78, 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
            }
        } else {
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + D_800F0C88[gBattleCtx.unk8][0] + D_800F0C88[gBattleCtx.unk8][1], arg2 + arg6 * 0x30 + arg7, 0x10, 0x18, D_800F0B54[5][2] + gBattleCtx.unkC * 16, D_800F0B54[5][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        }
    }
    if (arg5 < 3) {
        s32 w;
        s32 k;
        /* One row local for each call: a local that is set once dies once, so
           local-alloc ties it to the register of D8 * 6. The sum puts the pair
           offset first, as retail does, and the local stops fold() from joining
           the two multiplies. */
        PairRow *row1;
        PairRow *row2;
        PairRow *row3;
        PairRow *tb;

        /* k keeps D_8010D230[7] + 16 as its own add (as on US) */
        k = 16;
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x18, arg2 + arg5 * 0x30 + 4, D_800F0B54[10][0], D_800F0B54[10][1], D_800F0B54[10][2], D_800F0B54[10][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        w = 0x300;
        if (D_8010D230[8] < 8) {
            w = 0x340;
        }
        /* The table address in a local, set here: its insns then come
           before the D_8010D230[8] * 6 chain, and sched1 keeps the zero
           argument store before the load of D_8010D230[8], as retail does. */
        tb = D_800F0C4C;
        func_8001AE4C(5, 0, w, 0x100, 0, arg1 + *(u8 *)(D_8010D230[7] * 2 + (s32)(row1 = tb + D_8010D230[8])), arg2 + arg5 * 0x30 + 0x18,
                      D_800F0B54[D_8010D230[8] * 3 + (D_8010D230[7] + k)][0], D_800F0B54[D_8010D230[8] * 3 + (D_8010D230[7] + k)][1], D_800F0B54[D_8010D230[8] * 3 + (D_8010D230[7] + k)][2], D_800F0B54[D_8010D230[8] * 3 + (D_8010D230[7] + k)][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        func_8001AE4C(5, 0, 0x300, 0x100, 0, arg1 + *(u8 *)(D_8010D230[7] * 2 + (s32)(row2 = tb + D_8010D230[8])) + *((u8 *)(D_8010D230[7] * 2 + (s32)row2) + 1), arg2 + arg5 * 0x30 + 0x18,
                      D_800F0B54[11][0], D_800F0B54[11][1], D_800F0B54[11][2], D_800F0B54[11][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        func_8001AE4C(5, 0, 0x300, 0x100, 0, arg1 + *(u8 *)(D_8010D230[7] * 2 + (s32)(row3 = tb + D_8010D230[8])) + *((u8 *)(D_8010D230[7] * 2 + (s32)row3) + 1) + 0x10, arg2 + arg5 * 0x30 + 0x18,
                      D_800F0B54[D_8010D230[9] + 12][0], D_800F0B54[D_8010D230[9] + 12][1], D_800F0B54[D_8010D230[9] + 12][2], D_800F0B54[D_8010D230[9] + 12][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
    }
    if (arg3 < 3) {
        s32 y;
        s32 yy;
        s32 x;

        y = arg2 + arg3 * 0x30;
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x10, y + 4, D_800F0B54[6][0], D_800F0B54[6][1], D_800F0B54[6][2], D_800F0B54[6][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        n = arg4;
        func_8001B324(&n, buf);
        for (n = 0; n < 5; n++) {
            yy = y + 0x18;
            if (n == 0 && buf[3] == 0) continue;
            if (n == 1 && buf[4] == 0 && buf[3] == 0) continue;
            if (n == 2 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0) continue;
            if (n == 3 && buf[6] == 0 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0) continue;
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + (x = n * 16 + 0x18), yy, 0x10, 0x18, D_800F0B54[7][2] + buf[n + 3] * 16, D_800F0B54[7][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        }
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x68, arg2 + arg3 * 0x30 + 0x18, D_800F0B54[8][0], D_800F0B54[8][1], D_800F0B54[8][2], D_800F0B54[8][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
    }
    for (n = 0; n < arg0; n++) {
        func_8001AE4C(5, 0, 0x380, 0x1B0, 0, arg1, arg2 + n * 0x30, 0xA0, 0x30, 0, 0x1B0, 0x390, 0x1E4);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
    }
}
#else
/* US 0x800B4E2C */
void Tournament_DrawPanel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    s32 buf[8];
    s32 n;

    if (arg10 < 3) {
        s32 y;

        y = arg2 + arg10 * 0x30;
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 8, y + 4, D_800F0B54[48][0], D_800F0B54[48][1], D_800F0B54[48][2], D_800F0B54[48][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x38, y + 4, D_800F0B54[49][0], D_800F0B54[49][1], D_800F0B54[49][2], D_800F0B54[49][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x10, y + 0x10, D_800F0B54[50][0], D_800F0B54[50][1], D_800F0B54[50][2], D_800F0B54[50][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
    }
    if (arg8 <= 0) {
        if (gBattleCtx.unk14 >= 2) {
            s32 y;

            y = arg2 + arg8 * 0x30;
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 8, y + 0x18, D_800F0B54[46][0], D_800F0B54[46][1], D_800F0B54[46][2], D_800F0B54[46][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x38, y + 0x18, D_800F0B54[9][0], D_800F0B54[9][1], D_800F0B54[9][2], D_800F0B54[9][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        } else {
            {
                s32 y;

                y = arg2 + arg8 * 0x30;
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x48, y + 0x18, 0x10, 0x18, D_800F0B54[7][2] + (gBattleCtx.unk14 + 1) * 16, D_800F0B54[7][3], 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 8, y + 0x18, D_800F0B54[9][0], D_800F0B54[9][1], D_800F0B54[9][2], D_800F0B54[9][3], 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
            }
        }
    }
    if (arg9 < 3) {
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 8, arg2 + arg9 * 0x30 + 4, D_800F0B54[47][0], D_800F0B54[47][1], D_800F0B54[47][2], D_800F0B54[47][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
    }
    if (arg6 < 3) {
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + D_800F0C88[gBattleCtx.unk8][0], arg2 + arg6 * 0x30 + arg7, D_800F0B54[gBattleCtx.unk8][0], D_800F0B54[gBattleCtx.unk8][1], D_800F0B54[gBattleCtx.unk8][2], D_800F0B54[gBattleCtx.unk8][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        if (gBattleCtx.unk8 != 0) {
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + D_800F0C88[gBattleCtx.unk8][0] + D_800F0B54[gBattleCtx.unk8][0], arg2 + arg6 * 0x30 + arg7, 0x30, 0x18, 0x30, 0, 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        }
        if (gBattleCtx.unk8 == 0) {
            if (gBattleCtx.unkC != 0) {
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x38, arg2 + arg6 * 0x30 + arg7, 0x20, 0x18, 0x40, 0x60, 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x54, arg2 + arg6 * 0x30 + arg7, 0x10, 0x18, D_800F0B54[7][2] + gBattleCtx.unkC * 16, D_800F0B54[7][3], 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
            } else if (D_8010D244 == 0) {
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x38, arg2 + arg6 * 0x30 + arg7, 0x40, 0x18, 0x50, 0x30, 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
            } else {
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x38, arg2 + arg6 * 0x30 + arg7, 0x50, 0x18, 0x90, 0x30, 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
                func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x18, arg2 + arg6 * 0x30 + arg7 + 0x10, 0x40, 0x18, 0x50, 0x78, 0x380, 0x1E5);
                func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
            }
        } else {
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + D_800F0C88[gBattleCtx.unk8][0] + D_800F0B54[gBattleCtx.unk8][0] + 0x30, arg2 + arg6 * 0x30 + arg7, 0x10, 0x18, D_800F0B54[5][2] + gBattleCtx.unkC * 16, D_800F0B54[5][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        }
    }
    if (arg5 < 3) {
        s32 w;
        s32 k;
        s32 k1;

        /* REFACTOR(count): k keeps D_8010D230[7] + 16 as its own add, which
           fold() and cse otherwise join with D_8010D230[8] * 3. */
        k = 16;
        /* REFACTOR(count): k1 keeps the + 1 on the row offset, not on the
           byte address. */
        k1 = 1;
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 8, arg2 + arg5 * 0x30 + 4, D_800F0B54[10][0], D_800F0B54[10][1], D_800F0B54[10][2], D_800F0B54[10][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        w = 0x300;
        if (D_8010D230[8] < 8) {
            w = 0x340;
        }
        func_8001AE4C(5, 0, w, 0x100, 0, arg1 + D_800F0C4C[D_8010D230[8] * 3 + D_8010D230[7]][0], arg2 + arg5 * 0x30 + 0x18,
                      D_800F0B54[D_8010D230[8] * 3 + (D_8010D230[7] + k)][0], D_800F0B54[D_8010D230[8] * 3 + (D_8010D230[7] + k)][1], D_800F0B54[D_8010D230[8] * 3 + (D_8010D230[7] + k)][2], D_800F0B54[D_8010D230[8] * 3 + (D_8010D230[7] + k)][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        func_8001AE4C(5, 0, 0x300, 0x100, 0, arg1 + ((u8 *)D_800F0C4C)[D_8010D230[8] * 6 + D_8010D230[7] * 2] + ((u8 *)D_800F0C4C)[(D_8010D230[8] * 6 + k1) + D_8010D230[7] * 2], arg2 + arg5 * 0x30 + 0x18,
                      D_800F0B54[11][0], D_800F0B54[11][1], D_800F0B54[11][2], D_800F0B54[11][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
        func_8001AE4C(5, 0, 0x300, 0x100, 0, arg1 + ((u8 *)D_800F0C4C)[D_8010D230[8] * 6 + D_8010D230[7] * 2] + ((u8 *)D_800F0C4C)[(D_8010D230[8] * 6 + k1) + D_8010D230[7] * 2] + 0x10, arg2 + arg5 * 0x30 + 0x18,
                      D_800F0B54[D_8010D230[9] + 12][0], D_800F0B54[D_8010D230[9] + 12][1], D_800F0B54[D_8010D230[9] + 12][2], D_800F0B54[D_8010D230[9] + 12][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
    }
    if (arg3 < 3) {
        s32 y;
        s32 yy;
        s32 x;

        y = arg2 + arg3 * 0x30;
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 8, y + 4, D_800F0B54[6][0], D_800F0B54[6][1], D_800F0B54[6][2], D_800F0B54[6][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        n = arg4;
        func_8001B324(&n, buf);
        for (n = 0; n < 5; n++) {
            /* REFACTOR(count): loop.c moves this set out of the loop. That
               move lowers its threshold, so the D_8005AC58 address stays in
               the loop. */
            yy = y + 0x18;
            if (n == 0 && buf[3] == 0) continue;
            if (n == 1 && buf[4] == 0 && buf[3] == 0) continue;
            if (n == 2 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0) continue;
            if (n == 3 && buf[6] == 0 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0) continue;
            /* REFACTOR(count): the assignment stops fold() from making
               arg1 + 0x18, which loop.c then moves out of the loop. */
            func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + (x = n * 16 + 0x18), yy, 0x10, 0x18, D_800F0B54[7][2] + buf[n + 3] * 16, D_800F0B54[7][3], 0x380, 0x1E5);
            func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
        }
        func_8001AE4C(5, 0, 0x340, 0x100, 0, arg1 + 0x68, arg2 + arg3 * 0x30 + 0x18, D_800F0B54[8][0], D_800F0B54[8][1], D_800F0B54[8][2], D_800F0B54[8][3], 0x380, 0x1E5);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 3);
    }
    for (n = 0; n < arg0; n++) {
        func_8001AE4C(5, 0, 0x390, 0x170, 0, arg1, arg2 + n * 0x30, 0xA8, 0x30, 0x40, 0x70, 0x390, 0x1E4);
        func_80035610(&D_80092224, D_8005AC58[D_800972FC], 4);
    }
}
#endif

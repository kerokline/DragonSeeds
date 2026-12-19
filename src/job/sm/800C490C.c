#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

void func_800C3EE0(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

typedef struct {
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[0x6E];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
} Unk84350;

extern u8 D_800F874D;
extern Unk84350 D_80084350;
extern s16 D_800F7EDC[][6];
extern s16 D_800F8398[][6];
extern s16 D_800F6DF4[][7];
extern s16 D_800F8780[][34];
extern s16 D_800F884C[][35];
extern u8 D_800846DF;
extern u8 D_800846E5;
extern u8 D_80084670;

/* US 0x800C490C */
void func_800C490C(s32 arg0) {
    s32 id;
    s16 i;
    s16 j;
    float base;
    float cur;

    i = 0;
    /* REFACTOR(count): the copy of arg0 moves its register copy after
     * i = 0, as in retail. */
    id = arg0;
    switch (D_800F874D & 1) {
    case 0:
        for (; i < 3; i++) {
            for (j = 0; j < 34; j++) {
                func_8001B490(D_800F8780[i][j], j * 8 + 8, i * 16 + 0xB0, 0x30000);
            }
        }
        func_800C3EE0(D_800F7EDC[(u8)id][1], 0x60, 0xB0, 0x80);
        if (D_80084350.unk320 == 0) {
            func_8001B490(0x4D7, 0x80, 0xB0, 0x30000);
            func_800C3EE0(D_800F7EDC[(u8)id][1], 0xA0, 0xB0, 0x80);
        } else if (D_800F7EDC[(u8)id][1] >= D_800F7EDC[D_80084350.unk38F][1]) {
            func_8001B490(0x4D7, 0x80, 0xB0, 0x30000);
            func_800C3EE0(D_800F7EDC[(u8)id][1] - D_800F7EDC[D_80084350.unk38F][1],
                          0xA0, 0xB0, 0x80);
        } else {
            func_8001B490(0x4DA, 0x80, 0xB0, 0x30000);
            func_800C3EE0(D_800F7EDC[D_80084350.unk38F][1] - D_800F7EDC[(u8)id][1],
                          0xA0, 0xB0, 0x80);
        }
        for (i = 0; D_800F6DF4[D_800F7EDC[(u8)id][5]][i] != 0 && i < 7; i++) {
            func_8001B490(D_800F6DF4[D_800F7EDC[(u8)id][5]][i], i * 8 + 0xF8, 0xB0, 0x30000);
        }
        func_8001B490(0x2F - (D_800F7EDC[(u8)id][2] - 1) / 2, 0x68, 0xC0, 0x30000);
        if (D_80084350.unk320 == 0 || D_80084350.unk38F == 100) {
            func_8001B490(0x5AC, 0x80, 0xC0, 0x30000);
        } else {
            func_8001B490(0x2F - (D_800F7EDC[D_80084350.unk38F][2] - 1) / 2, 0x7C, 0xC0, 0x30000);
        }
        func_800C3EE0(D_800F7EDC[(u8)id][3], 0x50, 0xD0, 0x80);
        func_800C3EE0((s16)(D_800F7EDC[(u8)id][4] / 10), 0x60, 0xD0, 0x80);
        base = D_800F7EDC[D_800846DF][3] + D_800F7EDC[D_800846DF][4] * 0.01;
        if (D_800F7EDC[(u8)id][3] >= 0) {
            cur = D_800F7EDC[(u8)id][3] + D_800F7EDC[(u8)id][4] * 0.01;
        } else {
            cur = D_800F7EDC[(u8)id][3];
        }
        if (D_80084670 == 0) {
            func_8001B490(0x4D7, 0x80, 0xD0, 0x30000);
            func_800C3EE0((s16)cur, 0x98, 0xD0, 0x80);
            i = cur * 10.0f;
            while (i >= 10) {
                i -= 10;
            }
            func_800C3EE0(i, 0xA8, 0xD0, 0x80);
        } else if (cur >= base) {
            func_8001B490(0x4D7, 0x80, 0xD0, 0x30000);
            func_800C3EE0((s16)(cur - base), 0x98, 0xD0, 0x80);
            i = (s32)(cur * 10.0f) - (s32)(base * 10.0f);
            while (i >= 10) {
                i -= 10;
            }
            func_800C3EE0(i, 0xA8, 0xD0, 0x80);
        } else {
            func_8001B490(0x4DA, 0x80, 0xD0, 0x30000);
            func_800C3EE0((s16)(base - cur), 0x98, 0xD0, 0x80);
            i = (s32)(base * 10.0f) - (s32)(cur * 10.0f);
            while (i >= 10) {
                i -= 10;
            }
            func_800C3EE0(i, 0xA8, 0xD0, 0x80);
        }
        func_800C3EE0(D_800F7EDC[(u8)id][0] / 4, 0x108, 0xD0, 0x80);
        break;
    case 1:
        for (; i < 3; i++) {
            for (j = 0; j < 35; j++) {
                func_8001B490(D_800F884C[i][j], j * 8 + 8, i * 16 + 0xB0, 0x30000);
            }
        }
        func_800C3EE0(D_800F8398[(u8)id][2], 0x60, 0xB0, 0x80);
        if (D_80084350.unk320 == 0) {
            func_8001B490(0x4D7, 0x80, 0xB0, 0x30000);
            func_800C3EE0(D_800F8398[(u8)id][2], 0x98, 0xB0, 0x80);
        } else if (D_800F8398[(u8)id][2] >= D_800F8398[D_80084350.unk395][2]) {
            func_8001B490(0x4D7, 0x80, 0xB0, 0x30000);
            func_800C3EE0(D_800F8398[(u8)id][2] - D_800F8398[D_80084350.unk395][2],
                          0x98, 0xB0, 0x80);
        } else {
            func_8001B490(0x4DA, 0x80, 0xB0, 0x30000);
            func_800C3EE0(D_800F8398[D_80084350.unk395][2] - D_800F8398[(u8)id][2],
                          0x98, 0xB0, 0x80);
        }
        func_800C3EE0(D_800F8398[(u8)id][1], 0x60, 0xC0, 0x80);
        if (D_80084350.unk320 == 0) {
            func_8001B490(0x4D7, 0x80, 0xC0, 0x30000);
            func_800C3EE0(D_800F8398[(u8)id][1], 0xA0, 0xC0, 0x80);
        } else if (D_800F8398[(u8)id][1] >= D_800F8398[D_80084350.unk395][1]) {
            func_8001B490(0x4D7, 0x80, 0xC0, 0x30000);
            func_800C3EE0(D_800F8398[(u8)id][1] - D_800F8398[D_80084350.unk395][1],
                          0xA0, 0xC0, 0x80);
        } else {
            func_8001B490(0x4DA, 0x80, 0xC0, 0x30000);
            func_800C3EE0(D_800F8398[D_80084350.unk395][1] - D_800F8398[(u8)id][1],
                          0xA0, 0xC0, 0x80);
        }
        func_800C3EE0(D_800F8398[(u8)id][3], 0x50, 0xD0, 0x80);
        func_800C3EE0((s16)(D_800F8398[(u8)id][4] / 10), 0x60, 0xD0, 0x80);
        base = D_800F8398[D_800846E5][3] + D_800F8398[D_800846E5][4] * 0.01;
        if (D_800F8398[(u8)id][3] >= 0) {
            cur = D_800F8398[(u8)id][3] + D_800F8398[(u8)id][4] * 0.01;
        } else {
            cur = D_800F8398[(u8)id][3];
        }
        if (D_80084670 == 0) {
            func_8001B490(0x4D7, 0x80, 0xD0, 0x30000);
            func_800C3EE0((s16)cur, 0x98, 0xD0, 0x80);
            i = cur * 10.0f;
            while (i >= 10) {
                i -= 10;
            }
            func_800C3EE0(i, 0xA8, 0xD0, 0x80);
        } else if (cur >= base) {
            func_8001B490(0x4D7, 0x80, 0xD0, 0x30000);
            func_800C3EE0((s16)(cur - base), 0x98, 0xD0, 0x80);
            i = (s32)(cur * 10.0f) - (s32)(base * 10.0f);
            while (i >= 10) {
                i -= 10;
            }
            func_800C3EE0(i, 0xA8, 0xD0, 0x80);
        } else {
            func_8001B490(0x4DA, 0x80, 0xD0, 0x30000);
            func_800C3EE0((s16)(base - cur), 0x98, 0xD0, 0x80);
            i = (s32)(base * 10.0f) - (s32)(cur * 10.0f);
            while (i >= 10) {
                i -= 10;
            }
            func_800C3EE0(i, 0xA8, 0xD0, 0x80);
        }
        func_800C3EE0(D_800F8398[(u8)id][0] / 4, 0x108, 0xD0, 0x80);
        break;
    }
}

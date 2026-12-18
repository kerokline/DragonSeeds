#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4[10];
    u8 unk18[0x6A];
} D_80084350_entry_t;

typedef struct {
    u8 unk0[0x320];
    D_80084350_entry_t unk320[25];
    u8 unkFD2[0x2E];
} D_80084350_t;

typedef struct {
    s16 unk0;
    s16 unk2;
} D_800A81C4_t;

extern D_80084350_t D_80084350[];
extern D_800A81C4_t D_800A81C4[];
extern s16 D_800A7B6C[][12];
extern s16 D_800A6214[][7];

void func_8001B834(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A58EC (JOB/TM.X) */
void func_800A58EC(s32 arg0, s32 arg1) {
    s32 i;
    s32 n;
    s32 v;

    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 10; i++) {
        func_8001B490(D_80084350[arg0].unk320[arg1].unk4[i], i * 8 + 0x28 + arg0 * 160, 0x60, 3);
    }
    n = D_80084350[arg0].unk320[arg1].unk1;
    if (n >= 10) {
        n -= 10;
    }
    n *= 3;
    for (i = 0; i < D_800A81C4[n].unk2; i++) {
        func_8001B490(D_800A7B6C[n][i], D_800A81C4[n].unk0 + 0x10 + i * 8 + arg0 * 160, 0x70, 3);
    }
    func_8001B490(0x5A7, D_800A81C4[n].unk0 + (s16)(D_800A81C4[n].unk2 * 8 + 0x10) + arg0 * 160, 0x70, 3);
    v = D_80084350[arg0].unk320[arg1].unk2;
    for (i = 0; i < 4; i++) {
        func_8001B490(D_800A6214[v][i], D_800A81C4[n].unk0 + (s16)(D_800A81C4[n].unk2 * 8 + 0x10) + (s16)(i * 8 + 8) + arg0 * 160, 0x70, 3);
    }
}

#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4[2];
    s32 unkC[2][4];
} D_800A84E8_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[4];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C[7];
} D_8008D770_t;

typedef struct {
    s32 unk0[11];
} D_8008D800_t;

extern s32 D_800A8490;
extern D_800A84E8_t D_800A84E8;
extern D_8008D770_t D_8008D770[];
extern D_8008D800_t D_8008D800;

s32 func_8001A624(void);
void func_80018218(D_8008D800_t arg0);

/* US 0x8009F1DC (JOB/CM.X) */
void func_8009F1DC(void) {
    s32 idx;

    idx = D_800A84E8.unk0;
    switch (D_800A8490) {
    case 0:
        D_800A84E8.unk4[idx] = 0;
        D_800A8490 = 1;
    case 1:
        if (func_8001A624() == -1) {
            D_800A8490++;
        }
        break;
    case 2:
        D_8008D770[idx].unk20 = 0;
        D_800A84E8.unk4[0] = 0;
        D_800A84E8.unk4[1] = 0;
        D_8008D800.unk0[0] = idx;
        D_800A8490 = 3;
    case 3:
        func_80018218(D_8008D800);
        if (D_8008D770[idx].unk0 != 3 && D_8008D770[idx].unk28 == 0) {
            D_800A84E8.unk4[idx] = 1;
            D_800A84E8.unkC[idx][0] = D_8008D770[idx].unk0;
            D_800A84E8.unkC[idx][1] = D_8008D770[idx].unk4;
            D_800A84E8.unkC[idx][2] = D_8008D770[idx].unk18;
            if (D_8008D770[idx].unk0 == 1 && D_8008D770[idx].unk18 == 0) {
                D_800A84E8.unkC[idx][3] = 4;
            } else if (D_8008D770[idx].unk0 == 2) {
                D_800A84E8.unkC[idx][3] = 2;
            } else if (D_8008D770[idx].unk4 == 4) {
                D_800A84E8.unkC[idx][3] = 3;
            } else {
                D_800A84E8.unkC[idx][3] = 1;
            }
            D_800A84E8.unk0 = (D_800A84E8.unk0 + 1) & 1;
            D_800A8490 = 2;
        }
        break;
    default:
        D_800A8490 = 0;
        break;
    }
}

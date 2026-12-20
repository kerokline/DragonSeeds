/* CM 0x800A03D8 near miss: 209 diffs by cmp.py (386 vs 376 insns). First diff: y + (yy - 0x70) is reassociated to (y - 0x70) + yy; retail adds y last. Flags&8 loop allocation also differs. */
#include "common.h"

typedef struct {
    u8 unk0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17[0xD];
} D_80092170_t;

typedef struct {
    u8 unk0[0x14];
} D_8005AC58_t;

typedef struct {
    s32 unk0;
    s32 unk4[3];
    s32 unk10;
    s32 unk14;
    s32 unk18[2];
} D_800A84A8_t;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} D_800A8460_t;

typedef struct {
    s16 unk0;
    s16 unk2[3];
} D_80091DB8_e;

typedef struct {
    D_80091DB8_e unk0[3];
    u8 unk18;
    u8 unk19;
} D_80091DB8_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} D_800A815C_t;

typedef struct {
    u8 unk0[0x14];
    s16 unk14;
    s16 unk16;
} D_800931F8_t;

extern s32 D_8008A938;
extern s32 gPad2Pressed;
extern D_800A84A8_t D_800A84A8[];
extern D_800A8460_t D_800A8460[];
extern D_80091DB8_t gTeam[];
extern s16 D_800A37A8[][10];
extern s16 D_800972FC;
extern D_8005AC58_t D_8005AC58[];
extern D_8005AC58_t D_8008A7B0[];
extern D_800931F8_t D_800931F8;
extern D_800A815C_t D_800A815C[];
extern D_80092170_t D_80092170[];
extern s16 D_800A83BC[];

void func_8001A6DC(s32 arg0);
void func_800351E0(D_800A8460_t *arg0, D_8005AC58_t *arg1, s32 arg2);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8);
void func_80035360(void *arg0, D_8005AC58_t *arg1, s32 arg2, void *arg3);
void func_800A09E0(s32 arg0, s32 arg1, s16 arg2, s16 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(D_80092170_t *arg0, D_8005AC58_t *arg1, s32 arg2);

/* US 0x800A03D8 (JOB/CM.X) */
s32 func_800A03D8(s32 arg0, s32 arg1) {
    s32 pad;
    s32 ret;
    s32 flags;
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    s32 yy;
    s32 xx;
    s32 sel;
    D_800A84A8_t *e;
    u8 c;

    if (arg1 != 0) {
        pad = 0;
    } else if (arg0 == 0) {
        pad = D_8008A938;
    } else {
        pad = gPad2Pressed;
    }
    ret = 0;
    flags = 0;
    switch (D_800A84A8[arg0].unk0) {
    case 0:
        D_800A84A8[arg0].unk10 = 0;
        D_800A84A8[arg0].unk0++;
    case 1:
        if (pad & 0x5000) {
            func_8001A6DC(0);
            D_800A84A8[arg0].unk10 = (D_800A84A8[arg0].unk10 + 1) & 1;
        } else if (pad & 0x40) {
            func_8001A6DC(1);
            D_800A84A8[arg0].unk0++;
        }
        flags |= 8;
        break;
    default:
        ret = D_800A84A8[arg0].unk10 + 1;
        if (D_800A84A8[arg0].unk10 == 0) {
            flags |= 0x20;
        }
        break;
    }
    y = 0x60;
    x = arg0 * 160 + 0x10;
    for (i = 0, yy = 0; i < 3; i++, yy += 16) {
        if (i < gTeam[arg0].unk18) {
            D_800A8460[0].unk0 = 0;
            D_800A8460[0].unkC = 0xF0;
            D_800A8460[0].unk4 = x - 0xA0;
            D_800A8460[0].unk6 = y + (yy - 0x70);
            D_800A8460[0].unk8 = x - 0x20;
            D_800A8460[0].unkA = y + (yy - 0x60);
            D_800A8460[0].unkD = 0x80;
            D_800A8460[0].unkE = 0x80;
            D_800A8460[1].unk4 = x - 0xA0;
            D_800A8460[1].unk6 = y + (yy - 0x60);
            D_800A8460[1].unk8 = x - 0x20;
            D_800A8460[1].unkA = y + (yy - 0x70);
            D_800A8460[1].unkC = 0xF0;
            D_800A8460[1].unkD = 0x80;
            D_800A8460[1].unkE = 0x80;
            func_800351E0(&D_800A8460[0], &D_8005AC58[D_800972FC], 3);
            func_800351E0(&D_800A8460[1], &D_8005AC58[D_800972FC], 3);
        }
        for (j = 0, xx = 0x18; j < 10; j++) {
            func_8001B490(D_800A37A8[gTeam[arg0].unk0[i].unk0][j], x + xx, y + (yy + 8), 3);
            xx += 8;
        }
    }
    func_8001AF50(1, 0x50000000, -0xA0, -0x78, 0x60, 0x10, 0x80, 0x80, 0x80);
    e = &D_800A84A8[arg0];
    D_800931F8.unk14 = x - 0x90;
    D_800931F8.unk16 = y + ((e->unk14 << 4) - 0x70);
    func_80035360(&D_800931F8.unk0[0x10], &D_8005AC58[D_800972FC], 4, &D_800931F8);
    if (flags & 8) {
        for (i = 0; i < 2; i++) {
            sel = 0;
            if (i == e->unk10) {
                sel = 1;
            }
            func_800A09E0(sel, D_800A815C[i + 2].unk0 + arg0 * 160, D_800A815C[i + 2].unk2, D_800A815C[i + 2].unkC);
            func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[i + 2].unk0 + arg0 * 160, D_800A815C[i + 2].unk2,
                          D_800A815C[i + 2].unk4, D_800A815C[i + 2].unk6, D_800A815C[i + 2].unk8, D_800A815C[i + 2].unkA, 0x3B0, 0x1E0);
            if (i == e->unk10) {
                c = 0xA0;
            } else {
                c = 0x30;
            }
            D_80092170[6].unk16 = c;
            D_80092170[6].unk15 = c;
            D_80092170[6].unk14 = c;
            func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
            func_8001AE4C(6, 0, 0x280, 0, 0, D_800A815C[i + 2].unk0 + arg0 * 160, D_800A815C[i + 2].unk2,
                          D_800A815C[i + 2].unk4, D_800A815C[i + 2].unk6, D_800A815C[i + 2].unk8, D_800A815C[i + 2].unkA, 0x3B0, 0x1E0);
            D_80092170[6].unk16 = 0x40;
            D_80092170[6].unk15 = 0x40;
            D_80092170[6].unk14 = 0x40;
            func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        }
    }
    if (flags & 0x20) {
        for (i = 0; i < 16; i++) {
            func_8001B490(D_800A83BC[i], arg0 * 160 + 0x10 + i * 8, 0xC0, 3);
        }
    }
    return ret;
}

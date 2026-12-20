/* 12 differences (vs-b r5 cmp.py), all in case 1 sched: retail loads gCamView[0] before the sum addu and puts sw/sra after lw 8(a1); ours does sw unk60 and sra right after the addu. Case 0 fixed (sum in function-wide t shared with case 4); case 1 uses a block-local u: u = unk60; u += unk5C; unk60 = u; A790[0] += 0x1C; u >>= 6; t1 = u. Statement perm of those 5 lines: no valid order below 12. */
#include "common.h"

/* A PsyQ GsSPRITE (libgs.h layout). */
typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
} Struct_8008D610;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Struct_8009E2F4;

typedef struct {
    u8 pad0[0x14];
} Struct_8005AC58;

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001E1E8(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_80035E30(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);

extern s32 D_800F0518;
extern s32 D_800EDC00;
extern Struct_8008D610 D_8008D610;
extern s32 gCamView[];
extern Struct_800EDBB8 D_800EDBB8[];
extern s16 D_80084342;
extern u16 D_8008D664;
extern s32 D_800EF0E8;
extern GsSPRITE D_80092170;
extern const Struct_8009E2F4 D_8009E2F4[];
extern s16 D_800972FC;
extern Struct_8005AC58 D_8005AC58[];

/* US 0x800B9F70 */
void func_800B9F70(void) {
    s32 s;
    s32 t;

    if (D_800F0518 < 0) {
        D_800F0518 &= 0x7FFFFFFF;
        D_800EDC00 |= 0x10000;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_8008D610.unk50 = 0;
        D_8008D610.unk54 = 0;
        gCamView[0] = 0;
        gCamView[1] = -0x7D0;
        gCamView[4] = -0x7D0;
        gCamView[2] = 0;
        gCamView[3] = 0;
        gCamView[5] = 0xBB8;
        D_8008D610.unk60 = 0xFFFE0C00;
        D_8008D610.unk5C = 0x8D4 - D_800EDBB8[1].unk10;
        if (D_80084342 == 2) {
            D_8008D610.unk54 = 3;
            D_8008D610.unk60 = (0x104 - D_800EDBB8[1].unk10) << 6;
        }
    }
    switch (D_8008D664) {
    case 0: {
        s32 t0;

        D_800EF0E8 = 0xB;
        t = D_8008D610.unk60 + D_8008D610.unk5C;
        D_8008D610.unk60 = t;
        t0 = t >> 6;
        gCamView[1] = t0;
        gCamView[4] = t0;
        if (++D_8008D610.unk50 >= 0x40) {
            D_8008D610.unk54 = 1;
            D_8008D610.unk50 = 0;
            D_8008D610.unk5C = -t0 - ((D_800EDBB8[0].unk10 + D_800EDBB8[1].unk10) >> 1);
        }
        break;
    }
    case 1: {
        s32 t1;

        {
            s32 u = D_8008D610.unk60;
            u += D_8008D610.unk5C;
            D_8008D610.unk60 = u;
            gCamView[0] += 0x1C;
            u >>= 6;
            t1 = u;
        }
        gCamView[1] = t1;
        gCamView[4] = t1;
        gCamView[2] -= 0x3D;
        gCamView[5] -= 0x2F;
        if (++D_8008D610.unk50 >= 0x40) {
            gCamView[0] = 0x715;
            gCamView[2] = -0xF76;
            gCamView[3] = 0;
            gCamView[5] = 0;
            D_8008D610.unk54 = 2;
            D_8008D610.unk50 = 0;
            t1 = -(D_800EDBB8[0].unk10 + D_800EDBB8[1].unk10) >> 1;
            gCamView[1] = t1;
            gCamView[4] = t1;
        }
        break;
    }
    case 2:
        D_800EF0E8 = 0;
        s = D_8008D610.unk50 >= 0x1E;
        func_8001E1E8(3, &D_80092170, 0, 0);
        D_80092170.x = D_8009E2F4[s].unk0;
        D_80092170.y = D_8009E2F4[s].unk2;
        D_80092170.w = D_8009E2F4[s].unk4;
        D_80092170.h = D_8009E2F4[s].unk6;
        D_80092170.u += D_8009E2F4[s].unk8;
        D_80092170.v += D_8009E2F4[s].unkA;
        func_80035E30(&D_80092170, &D_8005AC58[D_800972FC], 2);
        if (++D_8008D610.unk50 >= 0x3C) {
            D_800F0518 = 0x80000003;
            D_800EDC00 |= 0x80;
        }
        break;
    case 3: {
        s32 t3;

        D_800EF0E8 = 0xB;
        gCamView[0] = 0;
        gCamView[2] = 0x1F4;
        gCamView[5] = -0xBB8;
        gCamView[3] = 0;
        t3 = 0x104 - D_800EDBB8[0].unk10;
        gCamView[1] = t3;
        gCamView[4] = t3;
        if (++D_8008D610.unk50 >= 0x2E) {
            D_8008D610.unk54 = 4;
            D_8008D610.unk50 = 0;
        }
        break;
    }
    case 4: {
        D_800EF0E8 = 0xB;
        gCamView[0] = 0;
        gCamView[5] = 0xBB8;
        gCamView[2] = 0;
        gCamView[3] = 0;
        t = 0x104 - D_800EDBB8[1].unk10;
        gCamView[1] = t;
        gCamView[4] = t;
        if (++D_8008D610.unk50 >= 0x10) {
            D_8008D610.unk54 = 1;
            D_8008D610.unk50 = 0;
            D_8008D610.unk5C = -t - ((D_800EDBB8[0].unk10 + D_800EDBB8[1].unk10) >> 1);
        }
        break;
    }
    }
}

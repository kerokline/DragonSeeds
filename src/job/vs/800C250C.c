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
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Struct_8009E4F8;

typedef struct {
    u8 pad0[0x14];
} Struct_8005AC58;

void func_8001E1E8(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_80035E30(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);

extern GsSPRITE D_80092170;
extern const Struct_8009E4F8 D_8009E4F8[][10];
extern const s32 D_8009E660[];
extern s16 D_800972FC;
extern Struct_8005AC58 D_8005AC58[];

/* US 0x800C250C */
void func_800C250C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 n;
    s32 t;

    n = 0;
    t = arg1;
    do {
        t /= 10;
        n++;
    } while (t != 0);
    if (n == 0) {
        n = 1;
    }
    switch (arg4) {
    case 0:
        arg2 += (n - 1) * D_8009E4F8[arg0][0].unk4;
        break;
    case 1:
        arg2 -= D_8009E4F8[arg0][0].unk4;
        break;
    case 2:
        arg2 += (n - 2) * D_8009E4F8[arg0][0].unk4 >> 1;
        break;
    }
    while (n > 0) {
        t = arg1 % 10;
        func_8001E1E8(0, &D_80092170, 0, 0);
        D_80092170.x = arg2;
        D_80092170.y = arg3;
        D_80092170.w = D_8009E4F8[arg0][t].unk4;
        D_80092170.h = D_8009E4F8[arg0][t].unk6;
        D_80092170.u = D_8009E4F8[arg0][t].unk8;
        D_80092170.v = D_8009E4F8[arg0][t].unkA;
        D_80092170.cy += D_8009E660[arg0];
        func_80035E30(&D_80092170, &D_8005AC58[D_800972FC], 3);
        arg1 /= 10;
        n--;
        arg2 -= D_8009E4F8[arg0][t].unk4;
    }
}

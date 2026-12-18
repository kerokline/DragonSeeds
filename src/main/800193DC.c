#include "common.h"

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
    u8 unk0[0x14];
} GsOT;

void func_80035610(GsSPRITE *sp, GsOT *ot, s32 pri);
extern GsSPRITE D_80092170[];
extern GsOT D_8005AC58[];
extern s16 D_800972FC;

/* US 0x800193DC */
void func_800193DC(s32 x, s32 y, s32 flags, s32 dy) {
    s32 t;

    t = (flags >> 4) & 1;
    if (t) {
        D_80092170[6].x = x;
        D_80092170[6].y = y + dy;
        D_80092170[6].v = 0;
        func_80035610(&D_80092170[6], &D_8005AC58[D_800972FC], 2);
    }
    t = flags & 0xF;
    switch (t) {
    case 1:
        D_80092170[6].x = x;
        D_80092170[6].y = y + dy + 0x20;
        D_80092170[6].v = 0x20;
        func_80035610(&D_80092170[6], &D_8005AC58[D_800972FC], 2);
        break;
    case 2:
        D_80092170[6].x = x;
        D_80092170[6].y = y + dy + 0x20;
        D_80092170[6].v = 0x48;
        func_80035610(&D_80092170[6], &D_8005AC58[D_800972FC], 2);
        break;
    }
    D_80092170[7].x = x;
    D_80092170[7].y = y;
    func_80035610(&D_80092170[7], &D_8005AC58[D_800972FC], 2);
}

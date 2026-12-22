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
extern GsSPRITE gSprites[];
extern GsOT gOt0[];
extern s16 D_800972FC;

/* US 0x800193DC */
void Portrait_Draw(s32 x, s32 y, s32 flags, s32 dy) {
    s32 t;

    t = (flags >> 4) & 1;
    if (t) {
        gSprites[6].x = x;
        gSprites[6].y = y + dy;
        gSprites[6].v = 0;
        func_80035610(&gSprites[6], &gOt0[D_800972FC], 2);
    }
    t = flags & 0xF;
    switch (t) {
    case 1:
        gSprites[6].x = x;
        gSprites[6].y = y + dy + 0x20;
        gSprites[6].v = 0x20;
        func_80035610(&gSprites[6], &gOt0[D_800972FC], 2);
        break;
    case 2:
        gSprites[6].x = x;
        gSprites[6].y = y + dy + 0x20;
        gSprites[6].v = 0x48;
        func_80035610(&gSprites[6], &gOt0[D_800972FC], 2);
        break;
    }
    gSprites[7].x = x;
    gSprites[7].y = y;
    func_80035610(&gSprites[7], &gOt0[D_800972FC], 2);
}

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

u16 func_80049900(s32 tp, s32 abr, s32 x, s32 y);
void func_80035610(GsSPRITE *sp, u8 *ot, s32 pri);
extern u8 D_800884C0;
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];

/* The VRAM row of the texture page and the v of the sprite. */
#ifdef VERSION_JP
#define TP_Y 0x188
#define SP_V 0x88
#else
#define TP_Y 0x120
#define SP_V 0x20
#endif

/* US 0x80014A8C */
void func_80014A8C(void) {
    GsSPRITE sp;
    u16 tp;

    if (D_800884C0 != 0) {
        tp = func_80049900(0, 0, 0x380, TP_Y);
        sp.attribute = 0x40000000;
        sp.x = 0x10;
        sp.y = 0x48;
        sp.w = 0x80;
        sp.h = 0x10;
        sp.tpage = tp;
        sp.u = 0x80;
        sp.v = SP_V;
        sp.cx = 0x380;
        sp.cy = 0x1ED;
        sp.r = 0x80;
        sp.g = 0x80;
        sp.b = 0x80;
        sp.mx = 0;
        sp.my = 0;
        sp.scalex = 0x1000;
        sp.scaley = 0x1000;
        sp.rotate = 0;
        func_80035610(&sp, D_8005AC58[D_800972FC], 0);
    }
}

#include "common.h"
#include "exe.h"

u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void GsSortSprite(GsSPRITE *sp, u8 *ot, s32 pri);

/* The VRAM row of the texture page and the v of the sprite. */
#ifdef VERSION_JP
#define TP_Y 0x188
#define SP_V 0x88
#else
#define TP_Y 0x120
#define SP_V 0x20
#endif

/* US 0x80014A8C */
void Load_DrawNowLoading(void) {
    GsSPRITE sp;
    u16 tp;

    if (gNowLoading != 0) {
        tp = GetTPage(0, 0, 0x380, TP_Y);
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
        GsSortSprite(&sp, (u8 *)&gOt0[gActiveBuffer], 0);
    }
}

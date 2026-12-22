#include "common.h"
#include "exe.h"

/* US 0x8001E1E8 */
void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate) {
    sp->attribute = ((gTextures[idx].mode & 3) << 24) | (trans << 30) | (rate << 28);
    sp->x = 0;
    sp->y = 0;
    sp->w = 0x100;
    sp->h = 0x100;
    sp->tpage = (gTextures[idx].x >> 6) + ((gTextures[idx].y >> 8) << 4);
    sp->u = gTextures[idx].x % 64;
    sp->v = gTextures[idx].y % 256;
    sp->cx = gTextures[idx].cx;
    sp->cy = gTextures[idx].cy;
    sp->r = 0x80;
    sp->g = 0x80;
    sp->b = 0x80;
    sp->mx = 0;
    sp->my = 0;
    sp->scalex = 0x1000;
    sp->scaley = 0x1000;
    sp->rotate = 0;
}

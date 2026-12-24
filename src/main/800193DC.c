#include "common.h"
#include "exe.h"

void GsSortSprite(GsSPRITE *sp, GsOT *ot, s32 pri);

/* US 0x800193DC */
void Portrait_Draw(s32 x, s32 y, s32 flags, s32 dy) {
    s32 t;

    t = (flags >> 4) & 1;
    if (t) {
        gSprites[6].x = x;
        gSprites[6].y = y + dy;
        gSprites[6].v = 0;
        GsSortSprite(&gSprites[6], &gOt0[gActiveBuffer], 2);
    }
    t = flags & 0xF;
    switch (t) {
    case 1:
        gSprites[6].x = x;
        gSprites[6].y = y + dy + 0x20;
        gSprites[6].v = 0x20;
        GsSortSprite(&gSprites[6], &gOt0[gActiveBuffer], 2);
        break;
    case 2:
        gSprites[6].x = x;
        gSprites[6].y = y + dy + 0x20;
        gSprites[6].v = 0x48;
        GsSortSprite(&gSprites[6], &gOt0[gActiveBuffer], 2);
        break;
    }
    gSprites[7].x = x;
    gSprites[7].y = y;
    GsSortSprite(&gSprites[7], &gOt0[gActiveBuffer], 2);
}

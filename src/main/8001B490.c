#include "common.h"
#include "exe.h"

void Text_SetGlyphSprite(s16 id, PS1_PARAM(s16, s32) x, PS1_PARAM(s16, s32) y, GsSPRITE *sp);
void GsSortSprite(GsSPRITE *sp, GsOT *ot, s32 pri);

/* US 0x8001B490 */
void Text_DrawGlyph(s16 id, s16 x, s16 y, u32 mode) {
    s32 pri;
    u32 sel;

#ifdef VERSION_JP
    /* JP draws every glyph id, at the same y. */
    Text_SetGlyphSprite(id, x, y, &gTextSprite);
#else
    if (id == 0xFA0) {
        return;
    }
    if (id < 0x5AD) {
        Text_SetGlyphSprite(id, x, y, &gTextSprite);
    } else {
        Text_SetGlyphSprite(id, x, PS1_ARG(s16, y + 2), &gTextSprite);
    }
#endif
    sel = mode >> 16;
    pri = mode & 0xF;
    switch (sel) {
    case 0:
        GsSortSprite(&gTextSprite, &gOt0[gActiveBuffer], pri);
        break;
    case 1:
        GsSortSprite(&gTextSprite, &gOt1[gActiveBuffer], pri);
        break;
    case 2:
        GsSortSprite(&gTextSprite, &gOt2[gActiveBuffer], pri);
        break;
    case 3:
        GsSortSprite(&gTextSprite, &gOt3[gActiveBuffer], pri);
        break;
    }
}

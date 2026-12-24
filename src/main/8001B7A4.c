#include "common.h"
#include "exe.h"

void Text_SetGlyphSprite(s16 arg0, PS1_PARAM(s16, s32) arg1, PS1_PARAM(s16, s32) arg2, GsSPRITE *sp);
void GsSortSprite(GsSPRITE *sp, u8 *ot, s32 pri);

/* US 0x8001B7A4 */
void Text_DrawGlyphOt2(s16 arg0, s32 arg1, s32 arg2) {
#ifdef VERSION_JP
    /* JP draws every glyph id, at the same y. */
    Text_SetGlyphSprite(arg0, PS1_ARG(s16, arg1), PS1_ARG(s16, arg2), &gTextSpriteOt2);
    GsSortSprite(&gTextSpriteOt2, (u8 *)&gOt2[gActiveBuffer], 0);
#else
    if (arg0 != 0xFA0) {
        if (arg0 < 0x5AD) {
            Text_SetGlyphSprite(arg0, PS1_ARG(s16, arg1), PS1_ARG(s16, arg2), &gTextSpriteOt2);
        } else {
            Text_SetGlyphSprite(arg0, PS1_ARG(s16, arg1), PS1_ARG(s16, arg2 + 2), &gTextSpriteOt2);
        }
        GsSortSprite(&gTextSpriteOt2, (u8 *)&gOt2[gActiveBuffer], 0);
    }
#endif
}

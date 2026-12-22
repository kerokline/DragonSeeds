#include "common.h"
#include "exe.h"

/* US 0x8001B834 */
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8) {
    gTextSprite.attribute = arg0;
    gTextSprite.r = arg1;
    gTextSprite.g = arg2;
    gTextSprite.b = arg3;
    gTextSprite.mx = arg4;
    gTextSprite.my = arg5;
    gTextSprite.scalex = arg6;
    gTextSprite.scaley = arg7;
    gTextSprite.rotate = arg8;
}

#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
} S800937F8;

extern S800937F8 gTextSprite;

/* US 0x8001B834 */
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8) {
    gTextSprite.unk0 = arg0;
    gTextSprite.unk14 = arg1;
    gTextSprite.unk15 = arg2;
    gTextSprite.unk16 = arg3;
    gTextSprite.unk18 = arg4;
    gTextSprite.unk1A = arg5;
    gTextSprite.unk1C = arg6;
    gTextSprite.unk1E = arg7;
    gTextSprite.unk20 = arg8;
}
